# Aether – KI-native Sprache für leichte LLMs

Aether ist eine kleine, lesbare Sprache für leichtgewichtige, effiziente Sprachmodelle.  
Sie folgt dem Ansatz von Kerno und setzt auf **MLIR** statt auf einen direkten C-Transpiler.

## Warum MLIR statt C

Ein direkter C-Transpiler verliert hohe Informationen (Shapes, Quantisierung, Tile-Struktur, Differenzierbarkeit) beim Absenken.  
MLIR erlaubt progressive Lowering: Die gleichen benannten Dimensionen, `where`-Verträge, Codecs und Schedules bleiben als Dialekte erhalten, bis der Zielcode erzeugt wird. Das ermöglicht bessere Fusion, Tile-Optimierung und quantisierungsbewusste Codegenerierung.

## Übernommene Ansätze aus Kerno

- **Zero-Surprise Grammar**: Explizite `{}`-Blöcke
- **Benannte Dimensionen** und Stage-0-Verträge (`where`)
- **Drei-Achsen-Entkopplung**: `op` (Mathematik) × `codec` (Bit-Repräsentation) × `schedule` (Hardware)
- **Gestufte Shape-Typen** und Jagged-Hinweise
- **Strukturierte Diagnostik** für Agenten (zulässige Alternativen)
- Mutable-Value-ähnliche Klarheit bei Mutation (ohne Lifetime-Annotationen)

## Syntax-Beispiel

```
model TinyDecoder {
  dim Batch, Seq, DModel = 768, Heads = 12

  op forward(
    let x: Tensor[bf16, (Batch, ~t: Seq, DModel)]
  ) -> Tensor[bf16, (Batch, ~t: Seq, DModel)]
  where DModel % 256 == 0
  {
    // Layer-Logik
  }
}
```

## Aktueller Stand

Dieses Repository enthält die Sprachdefinition und Beispiele im Kerno-nahen Stil.  
Ein vollständiger MLIR-Frontend und Compiler ist noch nicht implementiert – der Entwurf ist jetzt aber auf diesen Weg ausgerichtet.

## Nächste Schritte (optional)

- MLIR-Dialekt für Tensoren, Shapes und Codecs
- Einfacher Frontend-Parser → MLIR
- Lowering-Pfade für CPU (über LLVM) und später GPU
