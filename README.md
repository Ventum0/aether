# Aether – KI-native Sprache für leichte LLMs

Aether ist eine kleine, lesbare Sprache für leichtgewichtige, effiziente Sprachmodelle (inspiriert von Kerno / KernoLM).  
Sie setzt auf explizite Syntax, benannte Dimensionen, Stage-0-Verträge, Drei-Achsen-Trennung (op/codec/schedule) und eine C11-Implementierung mit BitNet-b1.58-Unterstützung.

## Aktueller Stand (nach Integration der Gemini-Artefakte)

Die Dateien aus dem Google-Drive-Ordner „aether“ (erstellt von Gemini am 22.12.2026) wurden gesichtet, angepasst und integriert:

- Vollständiger C11-Frontend-Parser mit AST, Stage-0-/MVS-Checks und JSON-Diagnostik
- C11-Inferenz-Engine mit 5-Trit-Packing, SIMD (AVX2/NEON), Arena, INT8-KV-Cache, mmap-Lader
- Beispielmodell `tinystories_bitnet.ae`
- Exporter und Mobile-Build-Skript

Details und bekannte Einschränkungen stehen in `STATUS.md` und `ROADMAP.md`.

## Schnellstart

```bash
make test
make bench
```

Siehe die projektspezifische README unter der integrierten Struktur oder die Dateien in `frontend/`, `runtime/` etc.

## Repository-Struktur (nach Integration)

- `frontend/aether_front.c` – Parser, Checker, MLIR-Text-Emitter
- `runtime/aether_engine.c` – Inferenz-Engine
- `examples/tinystories_bitnet.ae`
- `tools/export_tinystories_aem.py`
- `mobile/mobile_build.sh`
- Ältere minimale Parser-/Runtime-Dateien bleiben als Referenz erhalten
