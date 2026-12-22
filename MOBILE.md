# Erste Version auf dem Smartphone testen

Eine vollständige KernoLM-Implementierung existiert noch nicht.  
Für einen ersten praktischen Test auf dem Smartphone gibt es zwei realistische Wege:

## Weg 1: Bestehende leichte Engines nutzen (empfohlen für sofortigen Test)

1. **Modell besorgen**  
   Lade ein kleines quantisiertes Modell (z. B. 1B–3B Parameter, Q4 oder kleiner) von Hugging Face.  
   Beispiele: TinyLlama, Phi-3-mini, Gemma-2-2B (GGUF-Format).

2. **Auf Android**  
   - App: **llama.cpp** (Termux) oder **MLC LLM** / **ChatterUI** / **Maid**  
   - Termux installieren → `pkg install git cmake` → llama.cpp bauen oder fertige Builds nutzen.  
   - Modell als `.gguf` auf das Gerät kopieren und mit `./main -m model.gguf` starten.

3. **Auf iOS**  
   - Apps wie **LLM Farm**, **Private LLM** oder MLC-basierte Apps.  
   - Modell per Files-App oder iTunes/Finder übertragen.

## Weg 2: Eigene minimale Aether/KernoLM-Version (längerfristig)

Sobald eine minimale Inferenz-Engine existiert:
- C-Code zu WebAssembly kompilieren (für Browser/PWA)
- Oder als native Android/iOS-Library einbinden
- Modellgewichte separat laden

## Was du jetzt konkret tun kannst

1. Repository klonen:  
   ```bash
   git clone https://github.com/Ventum0/aether.git
   ```
2. Parser lokal testen (`make && ./aether_parser examples/tiny.ae`).
3. Für Smartphone-Inferenz zunächst einen der oben genannten Wege mit einem fertigen kleinen GGUF-Modell nutzen.
4. Die Roadmap (`ROADMAP.md`) zeigt, was noch gebaut werden muss, bevor eine eigene Engine sinnvoll ist.

Eine eigene, auf dem Smartphone lauffähige KernoLM-Version erfordert noch die Punkte aus der Roadmap (insbesondere Inferenz-Engine + Modellformat).
