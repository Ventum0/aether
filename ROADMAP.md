# Roadmap – Was noch fehlt

## Aktueller Stand
- Sprachsyntax (Kerno-nah, MLIR-orientiert)
- Minimaler Parser
- Design-Dokument für MLIR-Dialekte
- Einfache C-Laufzeit als Referenz
- Beispiele

## Fehlende Kernkomponenten für eine erste nutzbare Version

### 1. Frontend & IR
- [ ] Vollständiger Parser → AST
- [ ] Semantische Analyse (Shapes, `where`-Verträge, benannte Dimensionen)
- [ ] Emission in MLIR (oder zunächst eine eigene einfache IR)

### 2. MLIR-Integration
- [ ] Dialekte: `aether.tensor`, `aether.shape`, `aether.codec`, `aether.schedule`
- [ ] Lowering-Passes zu `linalg` / `tensor` / `arith`
- [ ] LLVM-Backend für CPU

### 3. KernoLM-Framework (erste Version)
- [ ] Einfache Layer-Primitive (RMSNorm, Attention, FFN)
- [ ] Unterstützung für mindestens ein quantisiertes Format (z. B. int8 oder ternär)
- [ ] Modell-Lader (Safetensors / GGUF)
- [ ] Inferenz-Loop (Token → Logits)

### 4. Ausführung
- [ ] CPU-Inferenz (über LLVM oder die bestehende C-Laufzeit)
- [ ] Optional: einfache GPU-/Mobile-Pfade

### 5. Tooling
- [ ] Bessere Fehlermeldungen mit Alternativen (Agenten-freundlich)
- [ ] Einfaches CLI (`aether run model.ae`)

## Realistische nächste Schritte
1. Parser so erweitern, dass er einen vollständigen AST baut.
2. Eine minimale Inferenz-Engine in C schreiben, die ein festes kleines Modell ausführt.
3. Ein Beispielmodell (z. B. TinyStories-ähnlich, stark quantisiert) bereitstellen.
4. Mobile-Testpfad über bestehende Engines (llama.cpp / MLC) vorbereiten.
