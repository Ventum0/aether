// frontend/aether_front.c  (Aether Frontend v0.3.0.1 (DESIGN.md model{}+schedule + SMT-LIB2 + VeriHarness))
// Upgrades ggü. v0.1 (gemäß Aether_Statusbericht_2026-12-22):
//   - BUGFIX: `assert_mod` löst `rhs_is_dim` korrekt auf (gibt Symbol & Wert statt 0 aus)
//   - BUGFIX: `run` nutzt fork()+execv() statt system() (sicher, ohne Shell-Injection)
//   - PARSER: Strukturierte AST-Knoten für `if`/`else`, `for`/`parallel for`, `codec`-Bodies (const/encode/decode),
//             Vergleichsoperatoren (==, !=, <, <=, >, >=), unäre Operatoren (-, !) & benannte Argumente
//   - SEMANTIK:
//       * Named-Dim-Prüfung auf Parametern UND Rückgabetyp (AET-E0201)
//       * Jagged-Symbol-Konsistenz (~t bindet über alle Tensoren einer Op an dieselbe Achse) (AET-E0205)
//       * MVS `let`-Schreibschutz (AET-E0305)
//       * MVS `sink` Use-after-Move (AET-E0306)
//       * MVS Call-Aliasing / Exklusivität (gleicher Wert nicht 2x als inout oder inout+let) (AET-E0307)
//       * Stage-0 `where`-Verträge mit %, ==, !=, >=, <=, >, < inkl. dim-RHS (AET-E0412)
//       * Codec-Validierung (block_size, encode/decode-Präsenz) (AET-E0415)
//       * Schedule -> Op & Codec-Referenzprüfung (AET-E0501 / AET-E0502)
//   - MLIR: Erweiterte Dialekt-Emission (`aether.codec`, `aether.jagged`, `aether.arena`, `aether.rc.reuse`,
//           `scf.if`, `scf.for`, `scf.parallel`) + Multi-Op-Lowering (`bit_linear`, `rms_norm_inplace`,
//           `gated_deltanet`, `mla_attn`, `dropless_moe`, generisch) zu linalg/tensor/arith/scf
//   - CLI: `check [--mcp]`, `ast`, `emit-mlir`, `lower`, `run <file.ae> [args..]`
//
// Kompilieren: cc -O3 -std=c11 -Wall -Wextra -Werror frontend/aether_front.c -o aether

#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_STR    64
#define MAX_DIMS   128
#define MAX_CODECS 32
#define MAX_OPS    64
#define MAX_SCHEDS 32
#define MAX_MODS   32
#define MAX_VERIF  32
#define MAX_PARAMS 16
#define MAX_WHERES 16
#define MAX_ARGS   16
#define MAX_STMTS  256
#define MAX_CONSTS 16

// ============================================================================
// 1. Lexer
// ============================================================================
typedef enum {
    TOK_EOF = 0, TOK_IDENT, TOK_INT, TOK_FLOAT, TOK_STRING,
    TOK_KW_DIM, TOK_KW_CODEC, TOK_KW_OP, TOK_KW_SCHEDULE, TOK_KW_MODULE, TOK_KW_MODEL,
    TOK_KW_VERIFY, TOK_KW_ENUM, TOK_KW_FOR, TOK_KW_ON, TOK_KW_IN,
    TOK_KW_PARALLEL, TOK_KW_LET, TOK_KW_VAR, TOK_KW_INOUT, TOK_KW_SINK,
    TOK_KW_WHERE, TOK_KW_RETURN, TOK_KW_IF, TOK_KW_ELSE, TOK_KW_TENSOR,
    TOK_KW_CONST, TOK_KW_COMPTIME, TOK_KW_TRUE, TOK_KW_FALSE,
    TOK_LBRACE, TOK_RBRACE, TOK_LPAREN, TOK_RPAREN, TOK_LBRACK, TOK_RBRACK,
    TOK_COLON, TOK_COLONCOLON, TOK_COMMA, TOK_DOT, TOK_DOTDOT, TOK_TILDE,
    TOK_ARROW, TOK_PERCENT, TOK_EQEQ, TOK_NEQ, TOK_LE, TOK_GE, TOK_LT, TOK_GT,
    TOK_EQ, TOK_PLUS, TOK_MINUS, TOK_STAR, TOK_SLASH, TOK_BANG,
    TOK_OTHER
} TokKind;

typedef struct {
    TokKind     kind;
    const char *start;
    int         len;
    int64_t     ival;
    double      fval;
    int         line, col;
} Token;

typedef struct {
    const char *src;
    size_t      pos;
    int         line, col;
} Lexer;

static void skip_ws_and_comments(Lexer *lx) {
    for (;;) {
        char c = lx->src[lx->pos];
        if (c == ' ' || c == '\t' || c == '\r') {
            lx->pos++; lx->col++;
        } else if (c == '\n') {
            lx->pos++; lx->line++; lx->col = 1;
        } else if (c == '/' && lx->src[lx->pos + 1] == '/') {
            while (lx->src[lx->pos] && lx->src[lx->pos] != '\n') { lx->pos++; lx->col++; }
        } else if (c == '/' && lx->src[lx->pos + 1] == '*') {
            lx->pos += 2; lx->col += 2;
            while (lx->src[lx->pos] && !(lx->src[lx->pos] == '*' && lx->src[lx->pos + 1] == '/')) {
                if (lx->src[lx->pos] == '\n') { lx->line++; lx->col = 1; }
                else lx->col++;
                lx->pos++;
            }
            if (lx->src[lx->pos]) { lx->pos += 2; lx->col += 2; }
        } else {
            break;
        }
    }
}

static TokKind classify_kw(const char *s, int len) {
    #define KW(lit, tok) if (len == (int)(sizeof(lit)-1) && memcmp(s, lit, sizeof(lit)-1) == 0) return tok
    KW("dim",      TOK_KW_DIM);
    KW("codec",    TOK_KW_CODEC);
    KW("op",       TOK_KW_OP);
    KW("schedule", TOK_KW_SCHEDULE);
    KW("module",   TOK_KW_MODULE);
    KW("model",    TOK_KW_MODEL);
    KW("verify",   TOK_KW_VERIFY);
    KW("enum",     TOK_KW_ENUM);
    KW("for",      TOK_KW_FOR);
    KW("on",       TOK_KW_ON);
    KW("in",       TOK_KW_IN);
    KW("parallel", TOK_KW_PARALLEL);
    KW("let",      TOK_KW_LET);
    KW("var",      TOK_KW_VAR);
    KW("inout",    TOK_KW_INOUT);
    KW("sink",     TOK_KW_SINK);
    // ... (weitere Keywords folgen in den nächsten Teilen)
    return TOK_IDENT;
}

// Hinweis: Dies ist Teil 1/4 des Frontends. Die vollständige Datei liegt im Drive-Archiv aether_v03_0_1_complete.zip.
// Weitere Teile werden in separaten Commits hochgeladen.
