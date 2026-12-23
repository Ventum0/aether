# Große Quelldateien (v0.3.0.1)

Die folgenden Dateien sind zu groß für einzelne GitHub-Pushes über die API und liegen vollständig im Google-Drive-Archiv:

**`aether_v03_0_1_complete.zip`** (im Drive-Ordner `aether`)

## Enthaltene Dateien

| Datei | Größe | Beschreibung |
|-------|-------|--------------|
| `frontend/aether_front.c` | ~82 KB | Vollständiger C11-Lexer + Parser + Semantik + MLIR/SMT-Emitter |
| `runtime/aether_engine.c` | ~101 KB | Inferenz-Engine mit 5 Codecs, Hybrid-Pfad, Direct-Load |
| `runtime/aether_codecs.h` | ~32 KB | SIMD-Kernels für BitNet5Trit, I2S, BITCOS, NVFP4, MXFP4 |
| `runtime/aether_mvs.h` | ~7.6 KB | Perceus RC, Arena, Jagged Tensors |
| `runtime/aether_hybrid.h` | ~12.7 KB | GatedDeltaNet, MLA (mit Absorption), DroplessMoE |
| `tools/export_*.py` | ~16–23 KB | Exporter für .aem und .aemh |
| `tools/aether_mcp_server.py` | ~10 KB | MCP-Server mit 8 Tools |
| `tests/test_aether_suite.c` | ~9.5 KB | Unit-Tests |

## Schnellstart

```bash
# Aus dem Drive-Ordner herunterladen und entpacken
unzip aether_v03_0_1_complete.zip
cd aether
make test
make bench

# Modell testen
./aether-run --model tinystories_mini.aem --prompt "Once upon a time" --tokens 40
./aether-run --hybrid-model hybrid_slm_mini.aemh --prompt "Once upon a time" --tokens 32 --top-p 0.9
```

Die bereits hochgeladenen Teile (Beispiele, Mobile-Skript, SMT-Tool, Hybrid-Header-Kern) sind im Repo verfügbar und können mit den vollständigen Dateien aus dem Archiv kombiniert werden.
