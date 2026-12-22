#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Minimaler Aether-Parser (MLIR-orientiert)
// Erkennt model, dim, op, codec, schedule, where, Blöcke
// Gibt eine strukturierte Übersicht aus (Vorstufe zu MLIR-Emission)

typedef enum {
    TOK_EOF, TOK_IDENT, TOK_LBRACE, TOK_RBRACE, TOK_LPAREN, TOK_RPAREN,
    TOK_COLON, TOK_ARROW, TOK_COMMA, TOK_EQ, TOK_OTHER
} TokenKind;

typedef struct {
    TokenKind kind;
    char text[128];
} Token;

static char *src;
static char *cur;

static void skip_ws(void) {
    while (*cur && isspace(*cur)) cur++;
    if (*cur == '#') {
        while (*cur && *cur != '\n') cur++;
        skip_ws();
    }
}

static Token next_token(void) {
    skip_ws();
    Token t = {TOK_EOF, ""};
    if (!*cur) return t;

    if (*cur == '{') { t.kind = TOK_LBRACE; cur++; return t; }
    if (*cur == '}') { t.kind = TOK_RBRACE; cur++; return t; }
    if (*cur == '(') { t.kind = TOK_LPAREN; cur++; return t; }
    if (*cur == ')') { t.kind = TOK_RPAREN; cur++; return t; }
    if (*cur == ':') { t.kind = TOK_COLON; cur++; return t; }
    if (*cur == ',') { t.kind = TOK_COMMA; cur++; return t; }
    if (*cur == '=') { t.kind = TOK_EQ; cur++; return t; }
    if (strncmp(cur, "->", 2) == 0) { t.kind = TOK_ARROW; cur += 2; return t; }

    if (isalpha(*cur) || *cur == '_') {
        t.kind = TOK_IDENT;
        int i = 0;
        while (isalnum(*cur) || *cur == '_') {
            if (i < 127) t.text[i++] = *cur;
            cur++;
        }
        t.text[i] = 0;
        return t;
    }

    t.kind = TOK_OTHER;
    t.text[0] = *cur++;
    t.text[1] = 0;
    return t;
}

static void parse_block(int indent);

static void parse_file(void) {
    printf("=== Aether Parse Tree ===\n");
    while (*cur) {
        Token t = next_token();
        if (t.kind == TOK_EOF) break;
        if (t.kind == TOK_IDENT && strcmp(t.text, "model") == 0) {
            Token name = next_token();
            printf("model %s\n", name.text);
            Token lb = next_token();
            if (lb.kind == TOK_LBRACE) parse_block(1);
        }
    }
}

static void parse_block(int indent) {
    while (1) {
        Token t = next_token();
        if (t.kind == TOK_RBRACE || t.kind == TOK_EOF) break;

        for (int i = 0; i < indent; i++) printf("  ");

        if (t.kind == TOK_IDENT) {
            if (strcmp(t.text, "dim") == 0) {
                printf("dim ");
                Token rest = next_token();
                printf("%s\n", rest.text);
            } else if (strcmp(t.text, "op") == 0 || strcmp(t.text, "codec") == 0 || strcmp(t.text, "schedule") == 0) {
                printf("%s ", t.text);
                Token name = next_token();
                printf("%s\n", name.text);
                Token next = next_token();
                if (next.kind == TOK_LBRACE) parse_block(indent + 1);
            } else if (strcmp(t.text, "where") == 0) {
                printf("where ...\n");
            } else {
                printf("%s\n", t.text);
            }
        } else {
            printf("(other)\n");
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file.ae>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f) { perror("fopen"); return 1; }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    src = malloc(len + 1);
    fread(src, 1, len, f);
    src[len] = 0;
    fclose(f);
    cur = src;
    parse_file();
    free(src);
    return 0;
}
