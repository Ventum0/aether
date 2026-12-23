# Aether – Statusbericht v0.3.0.1  
**Stand: 23. Dezember 2026**  
**Nach Sichtung und Integration der neuen Gemini-Artefakte (v0.3.0.1)**

## 1. Ausgangslage

Im Drive-Ordner wurden neue Dateien mit der Bezeichnung v0.3.0.1 abgelegt (Protokoll, vollständiges Archiv und Einzeldateien). Diese wurden gesichtet und die relevanten Quellen in die Projektstruktur integriert.

## 2. Was in v0.3.0.1 neu bzw. verbessert wurde

### Behobene / erweiterte Punkte
- Einheitliche Versionierung auf `0.3.0.1` in Frontend, Engine, MCP, Exportern und Tests.
- **DESIGN.md-Konformität**: Unterstützung für `model Name { ... }` und Kurzform `schedule <op> on target::hw`.
- Neue Semantik-Checks (`AET-E0202`, `AET-E0209`) und Primfaktorzerlegung in Vertragsfehlern.
- **Volle MLA-Matrix-Absorption** (verifiziert gegen naive Referenz, max_diff ≈ 2,38e-07).
- Hybrid-Pfad (`.aemh`) unterstützt jetzt `5trit`, `i2s` und `bitcos` + vollständige CLI-Optionen (`--prompt`, `--top-p`, `--temp`, `--seed`, `--json`).
- **NVFP4 und MXFP4** als echte AVX2-Laufzeit-Codecs (inkl. FWHT-16 für NVFP4).
- Perceus RC mit Leak-Telemetrie und Copy-on-Write Jagged RMSNorm.
- MCP-Server auf 8 Tools erweitert (neu: `aether_smt_check`).

### Neue Artefakte
- Trainiertes Mini-Hybrid-Modell (`hybrid_slm_mini.aemh`) und 4-Layer-3:1-Demo.
- Beispiel `examples/design_model.ae` für die neue Syntax.
- Aktualisierte STATUS.md und README.md im Archiv.

## 3. Was bereits funktioniert

- Frontend parst die DESIGN.md-Syntax und führt erweiterte Checks durch.
- Engine unterstützt 5 Codecs mit SIMD und den ausgebauten Hybrid-Pfad.
- MLA-Absorption ist mathematisch äquivalent zur Referenzimplementierung.
- Unit-Tests für Codecs, MVS, Jagged und Hybrid bestehen.
- Mini-QAT- und Hybrid-Checkpoints sind im Archiv enthalten.

## 4. Was noch klemmt oder hakt

- Kein echtes MLIR/LLVM (TableGen bleibt Bauplan, Emitter textbasiert).
- Keine großen externen Checkpoints (Sandbox ohne Internetzugang).
- Keine Zielhardware-Tests (ARM, Android, Apple Silicon, GPU).
- Nativer Z3/CVC5-Lauf und Enzyme-MLIR-Autodiff fehlen weiterhin.

## 5. Empfohlene nächste Schritte

1. Lokalen Build aus `aether_v03_0_1_complete.zip` ausführen (`make test && make bench`).
2. SMT-Output mit echtem Z3 prüfen.
3. Echtes HuggingFace-Checkpoint konvertieren und über alle Codecs testen.
4. Mobile-Builds auf realer ARM-Hardware verifizieren.
5. MLIR-TableGen gegen lokale Installation bauen.

## 6. Gesamtbewertung

v0.3.0.1 ist ein gezielter, sauberer Ausbauschritt. Die DESIGN.md-Konformität, volle MLA-Absorption, Multi-Codec-Hybrid-Pfad und die neuen Quantisierungsformate bringen Aether deutlich näher an eine nutzbare, effiziente Grundlage für leichte LLMs. Die Sandbox-Grenzen (kein echtes MLIR, keine großen Modelle, keine Zielhardware) bleiben bestehen.

Das Repository wird mit den v0.3.0.1-Quellen aktualisiert.

---

*Bericht erstellt nach Sichtung des Protokolls v0.3.0.1 und des vollständigen Archivs.*
