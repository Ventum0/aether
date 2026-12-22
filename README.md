# Aether – C-Transpiler und Laufzeit

Aether ist eine kleine Sprache für leichte, effiziente Modelle.  
Dieser Paket enthält alles, was nötig ist, um Aether-Code in schnellen C-Code zu übersetzen und auszuführen.

## Inhalt

- `aether_transpiler.c` – Einfacher Transpiler (Aether → C)
- `aether_runtime.h` / `aether_runtime.c` – Kernlaufzeit (Tensoren, Matmul, Attention-Grundlagen)
- `examples/` – Beispiel-Aether-Dateien und generierter C-Code
- `Makefile` – Bauen und Ausführen

## Voraussetzungen

- C-Compiler (gcc oder clang)
- Make

## Bauen

```bash
make
```

## Verwendung

1. Schreibe eine `.ae`-Datei (siehe `examples/tiny.ae`)
2. Übersetze:
   ```bash
   ./aether_transpiler examples/tiny.ae > generated.c
   ```
3. Kompiliere und linke mit der Laufzeit:
   ```bash
   gcc -O3 -o model generated.c aether_runtime.c -lm
   ./model
   ```

## Einschränkungen (aktuelle Version)

- Nur Inferenz, CPU
- Feste Formen (keine dynamischen Batch-Größen zur Laufzeit)
- Grundoperationen: Embedding, Matmul, Residual, Softmax, GELU, einfaches Multi-Head-Attention
- Der Transpiler ist absichtlich klein und leicht erweiterbar

## Erweiterung

Die Laufzeit ist in reinem C geschrieben. Neue Operationen können direkt in `aether_runtime.c` hinzugefügt werden. Der Transpiler erkennt einfache Muster und kann bei Bedarf erweitert werden.
