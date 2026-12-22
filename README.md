# Aether – KI-native Sprache für leichte LLMs

Aether ist eine kleine, lesbare Sprache für leichtgewichtige, effiziente Sprachmodelle.  
Sie folgt dem Ansatz von Kerno und setzt auf **MLIR**.

## Warum MLIR

Hohe Informationen (benannte Dimensionen, Quantisierungs-Codecs, Schedules, Differenzierbarkeit) bleiben bis zur Codegenerierung erhalten. Ein direkter C-Transpiler würde sie verlieren.

## Übernommene Ansätze aus Kerno

- Explizite `{}`-Blöcke (Zero-Surprise Grammar)
- Benannte Dimensionen und `where`-Verträge
- Drei-Achsen-Entkopplung: `op` × `codec` × `schedule`
- Jagged-Hinweise und Alignment-Checks
- Strukturierte Verträge für Agenten

## Bauen

```bash
make
```

## Parser testen

```bash
./aether_parser examples/tiny.ae
./aether_parser examples/bitlinear.ae
```

## Aktueller Stand

- Sprachdefinition und Beispiele
- Minimaler Parser (`aether_parser.c`)
- Design-Dokument (`DESIGN.md`)
- C-Laufzeit als Referenz für einfache Operationen

Ein vollständiger MLIR-Frontend (Dialekte + Lowering) ist noch nicht enthalten. Der Parser und die Spezifikation bilden die Grundlage dafür.
