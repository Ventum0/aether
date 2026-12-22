# Statusbericht – Aether nach Integration der Gemini-Artefakte (22.12.2026)

## Was funktioniert

- **Frontend (`aether_front.c`)**: Lexer, Recursive-Descent-Parser für die wichtigsten Konstrukte (dim, codec, op, schedule, module, verify, Expressions/Statements). Semantische Checks für Named Dims, Stage-0-`where`-Verträge und einfache MVS-Prüfung. JSON-Diagnostik im VeriHarness-Stil mit Alternativen. Textuelle Emission von aether.*-Dialekten und einfachem linalg-Lowering.
- **Runtime (`aether_engine.c`)**: BitNet b1.58 5-Trit-Packing mit L1-LUT, SIMD-Pfade (AVX2 / NEON / Scalar), statische Arena, INT8-KV-Cache, GQA, RoPE, SwiGLU, Zero-Copy-mmap für .aem. Header-Inspektion für Safetensors und GGUF. Eingebauter Sampler (Greedy / Temperature).
- **Beispiel**: `tinystories_bitnet.ae` (synthetische 5,77M-Konfiguration) wird geparst, geprüft und kann mit der Engine laufen (Durchsatz in Sandbox gemessen).
- **Build**: Makefile mit `make test` und `make bench`. Mobile-Cross-Compile-Skript vorhanden.
- **Integrationstests** (laut Gemini-Protokoll): 8 Tests bestanden (check, ast, emit-mlir, lower, Export, mmap-Inspektion, End-to-End-Inferenz).

## Was noch klemmt / hakt

- **Kein echtes MLIR**: Emission ist textbasiert. Kein C++-Dialekt, kein `mlir-opt`, kein echtes Lowering zu LLVM.
- **Synthetische Gewichte**: Das TinyStories-Beispiel verwendet Zufallsgewichte. Kein trainiertes Checkpoint, keine sinnvollen Textausgaben.
- **Modell-Lader**: .aem funktioniert für Inferenz. Safetensors/GGUF haben nur Header-Inspektion + begrenzte Testquantisierung, keinen vollständigen End-to-End-Pfad ohne Konvertierung.
- **Bekannte kleine Bugs** (aus dem Audit):
  - `assert_mod` gibt bei Dimensions-RHS 0 aus statt des Werts.
  - Safetensors-Header-Schleife ist um 2 Bytes zu knapp.
  - SIMD-Entpacken der Trits erfolgt skalar in einen Puffer, nur die Akkumulation ist vektorisiert.
  - Top-P-Sampling ist im Kommentar erwähnt, aber nicht implementiert.
  - Arena-Größe ist fest (nicht aus Modellconfig abgeleitet).
- **Fehlende Kerno-Features**: Echte MLIR-Pipeline, Enzyme-AD, Perceus, vollständige Jagged-Runtime, GPU-Backends, weitere Codecs (NVFP4 etc.), Mamba/MLA/MoE, spekulatives Dekodieren, MCP-Server.
- **Mobile**: Skript vorhanden, aber nicht auf realer Hardware getestet. ARM-NEON-Pfad im Code, aber nur auf x86-Sandbox verifiziert.

## Nächste sinnvolle Schritte

1. Kleine Bugfixes (assert_mod, Header-Bound, Top-P oder Kommentar anpassen).
2. Echten TinyStories- oder Llama2.c-Checkpoint konvertieren und mit Tokenizer testen.
3. Parser um fehlende Kontrollfluss-Knoten erweitern.
4. Arena dynamisch machen.
5. Auf realer ARM-Hardware (Android/iOS) bauen und benchmarken.

Die Grundlage ist deutlich weiter als der vorherige minimale Parser. Eine lauffähige, quantisierte CPU-Inferenz für synthetische Modelle existiert.
