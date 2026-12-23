# Aether v0.3.0.1 – KI-native Sprache für leichte LLMs

Aether ist eine lesbare, MLIR-orientierte Sprache und abhängigkeitsfreie C11-Runtime für leichtgewichtige, stark quantisierte Sprachmodelle (inspiriert von Kerno / KernoLM).

## Kernfunktionen (v0.3.0.1)

- **DESIGN.md-konformes Frontend**: Unterstützung für `model Name { ... }`, Schedules, Stage-0-Verträge mit Primfaktorzerlegung, erweiterte Semantik-Checks und SMT-LIB2-Export.
- **5-Codec-SIMD-Runtime**: BitNet5Trit, BitNetI2S, BITCOS, NVFP4 (mit FWHT-16) und MXFP4 mit AVX2/NEON-Pfaden.
- **Hybrid-KernoLM mit voller MLA-Matrix-Absorption**: GatedDeltaNet + MLA (absorbierte W_UK/W_UV) + DroplessMoE, Multi-Codec (5trit/i2s/bitcos) und vollständige CLI-Optionen.
- **Perceus RC & Jagged Runtime** mit Leak-Telemetrie und Copy-on-Write RMSNorm.
- Direct-Load für `.aem`, `.aemh`, Safetensors und GGUF; MCP-Server mit 8 Tools; Mobile-Skript.

Details und bekannte Einschränkungen stehen in `Aether_Statusbericht_v0301_2026-12-23.md` und `ROADMAP.md`.

## Schnellstart

Die vollständigen Quellen und Checkpoints liegen im Google-Drive-Archiv `aether_v03_0_1_complete.zip`.

```bash
unzip aether_v03_0_1_complete.zip
cd aether
make test
make bench
```

## Repository-Struktur

Die v0.3.0.1-Quellen werden schrittweise in die Verzeichnisse `frontend/`, `runtime/`, `tools/`, `examples/` etc. integriert.
