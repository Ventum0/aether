# Aether Design (MLIR-orientiert)

## Ziele

- Lesbare, agentenfreundliche Oberflächensyntax
- Erhalt hoher Informationen bis zur Codegenerierung (Shapes, Codecs, Schedules)
- Progressive Lowering über MLIR
- Geeignet für leichtgewichtige, quantisierte LLMs

## Syntax-Kern

```
model Name {
  dim Batch, Seq, DModel = 768

  op forward(
    let x: Tensor[bf16, (Batch, ~t: Seq, DModel)]
  ) -> Tensor[bf16, (Batch, ~t: Seq, DModel)]
  where DModel % 256 == 0
  {
    // body
  }

  codec SomeCodec { ... }
  schedule some_op on target::cpu { ... }
}
```

## Geplante MLIR-Dialekte

1. **aether.tensor**  
   Tensor-Typen mit benannten Dimensionen und Jagged-Markern (`~t`).

2. **aether.shape**  
   Stage-0-Verträge (`where`), Alignment-Prädikate.

3. **aether.codec**  
   Encode/Decode-Paare für Quantisierung (BitNet, MXFP4, NVFP4 etc.).

4. **aether.schedule**  
   Tile-, Pipeline- und Memory-Hinweise.

## Lowering-Pfad (vereinfacht)

```
Aether AST
  → aether.* Dialekte (hohe Ebene)
  → tensor / linalg / arith (MLIR Standard)
  → LLVM Dialect
  → Objektcode / ausführbare Datei
```

## Aktueller Implementierungsstand

- Parser-Skelett (`aether_parser.c`) erkennt die wichtigsten Konstrukte
- Vollständige MLIR-Integration erfordert LLVM/MLIR-Build und Dialekt-Definitionen
- Die C-Laufzeit bleibt als Referenz für einfache Operationen erhalten
