#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Minimaler Aether → C Transpiler
// Unterstützt eine stark eingeschränkte Teilmenge:
//   model Name:
//     embed: ...
//     layer Block (N times):
//       ...
//     final: ...

static void emit_header(FILE *out) {
    fprintf(out,
        "#include \"aether_runtime.h\"\n"
        "#include <stdio.h>\n"
        "#include <stdlib.h>\n\n"
        "int main(void) {\n"
        "    printf(\"Aether model running...\\n\");\n"
        "    // Generierter Code folgt\n"
    );
}

static void emit_footer(FILE *out) {
    fprintf(out,
        "    printf(\"Done.\\n\");\n"
        "    return 0;\n"
        "}\n"
    );
}

// Sehr einfacher Zeilen-basierter Parser für Demo-Zwecke
void transpile(const char *filename, FILE *out) {
    FILE *in = fopen(filename, "r");
    if (!in) {
        fprintf(stderr, "Cannot open %s\n", filename);
        exit(1);
    }

    emit_header(out);

    char line[512];
    int in_model = 0;
    while (fgets(line, sizeof(line), in)) {
        // Whitespace trimmen
        char *p = line;
        while (*p && isspace(*p)) p++;
        if (*p == '#' || *p == '\0' || *p == '\n') continue;

        if (strncmp(p, "model ", 6) == 0) {
            in_model = 1;
            fprintf(out, "    // Model: %s", p + 6);
            continue;
        }

        if (strstr(p, "embed:")) {
            fprintf(out, "    // TODO: Embedding-Tabelle und Lookup erzeugen\n");
            fprintf(out, "    // Tensor *embed_table = ...;\n");
            continue;
        }

        if (strstr(p, "layer ") || strstr(p, "Block")) {
            fprintf(out, "    // Layer-Block erkannt – manuelle Implementierung nötig\n");
            continue;
        }

        if (strstr(p, "multi_head") || strstr(p, "feed_forward") || strstr(p, "residual")) {
            fprintf(out, "    // Operation: %s", p);
            continue;
        }
    }

    fprintf(out, "    // Hinweis: Dies ist ein Skelett. Erweitere den Transpiler\n");
    fprintf(out, "    // für vollständige Codegenerierung der Operationen.\n");

    emit_footer(out);
    fclose(in);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file.ae>\n", argv[0]);
        return 1;
    }
    transpile(argv[1], stdout);
    return 0;
}
