# Roadmap – Aether / KernoLM

**Stand: 22. Dezember 2026 (nach Integration von Gemini v0.2 & v0.3)**

## Aktueller Stand (v0.3)

### Erledigt / funktionsfähig
- [x] Frontend-Parser mit AST, Stage-0-`where`-Verträgen, Named Dims, Jagged-Symbol-Checks, MVS-Prüfungen und JSON-Diagnostik
- [x] Erweiterte Sprachkonstrukte (if/else, for/parallel for, codec-Bodies, Schedules)
- [x] Multi-Codec-CPU-Engine mit starken SIMD-Pfaden (BitNet5Trit, BitNetI2S, BITCOS + NVFP4/MXFP4-Grundlagen)
- [x] Dynamische Arena, Top-P-Sampling, Zero-Copy-`.aem`-Lader
- [x] Direct-Load-Unterstützung für `.aem`, Safetensors (F32/F16/BF16/I8) und GGUF v3 (teilweise)
- [x] Hybrid-3:1-KernoLM-Pfad (`.aemh`: GatedDeltaNet + MLA + DroplessMoE)
- [x] Stage-4 SMT-LIB2-Export (`emit-smt2`) + SymPy-Vorabcheck
- [x] Unit-Tests für Codecs, MVS, Jagged und Hybrid-Module
- [x] Mini-QAT-Checkpoint mit verständlicher Textausgabe + Hybrid-Demo
- [x] Mobile-Cross-Compile-Skript (noch nicht auf Zielhardware getestet)
- [x] MCP-Server-Skript (Basis)

### Teilweise vorhanden
- [~] Textuelle MLIR-Emission und Lowering (kein echtes MLIR/LLVM)
- [~] Hybrid-Pfad (nur BitNet5Trit; MLA ohne volle Matrix-Absorption)
- [~] Modell-Lader (Direct-Load funktioniert, aber Mapping und große Checkpoints begrenzt)

## Offene Punkte (priorisiert)

### 1. Frontend & IR
- [ ] Versionsstrings auf 0.3 angleichen
- [ ] Weitere semantische Checks und Fehlermeldungen verfeinern
- [ ] Echte MLIR-Dialekte + TableGen gegen lokale LLVM/MLIR-Installation bauen
- [ ] Textuellen Emitter schrittweise durch echte Lowering-Passes ersetzen

### 2. Runtime & KernoLM-Framework
- [ ] I2_S und BITCOS im `.aemh`-Hybrid-Pfad unterstützen
- [ ] MLA-Matrix-Absorption vollständig umsetzen
- [ ] Top-P-Flag auch im Hybrid-Modus
- [ ] Perceus-RC und vollständigere MVS-Runtime
- [ ] Weitere Codecs (NVFP4/MXFP4) in Produktionsqualität
- [ ] Hybride Sequenzblöcke und Dropless-MoE weiter ausbauen

### 3. Modelle & Training
- [ ] Echtes externes Checkpoint (z. B. TinyStories-33M oder vergleichbar) konvertieren und end-to-end testen
- [ ] Tokenizer-Integration verbessern
- [ ] Größere trainierte Modelle unterstützen

### 4. Ausführung & Performance
- [ ] ARM-NEON-Pfad auf realer Hardware verifizieren
- [ ] Android-NDK- und Apple-Silicon-Builds testen
- [ ] Benchmarks gegen llama.cpp / MLC
- [ ] Optional: GPU-Backends (CUDA/Metal)

### 5. Tooling & Verifikation
- [ ] SMT-Output mit echtem Z3/CVC5 prüfen
- [ ] MCP-Server auf Version 0.3 und aktuelle Pfade aktualisieren
- [ ] Bessere Agenten-Diagnostik und Reparaturvorschläge

## Realistische nächste Schritte
1. Lokalen Build aus dem v0.3-Archiv ausführen und gegen dieses Repo abgleichen.
2. Kleine Restpunkte (Versionsstrings, Hybrid-Top-P, MLA-Absorption) beheben.
3. Echtes HuggingFace-Checkpoint konvertieren und Textausgaben prüfen.
4. Mobile-Builds auf realer ARM-Hardware testen.
5. MLIR-TableGen-Baupläne gegen lokale Installation validieren.

---

*Zuletzt aktualisiert nach Integration der Gemini v0.3-Artefakte und dem Statusbericht v0.3.*
