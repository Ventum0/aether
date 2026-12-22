# Aether (Kerno / KernoLM) Build- & Test-System
CC      ?= cc
CFLAGS   = -O3 -std=c11 -Wall -Wextra
SIMFLAGS = -march=native

.PHONY: all test bench model clean mobile-android mobile-apple

all: aether aether-run

aether: frontend/aether_front.c
	$(CC) $(CFLAGS) $< -o $@

aether-run: runtime/aether_engine.c
	$(CC) $(CFLAGS) $(SIMFLAGS) $< -lm -o $@

model:
	python3 tools/export_tinystories_aem.py \
		--out tinystories_bitnet.aem \
		--emit-safetensors tinystories_sample.safetensors \
		--emit-gguf tinystories_mobile.gguf

test: all model
	./aether check examples/tinystories_bitnet.ae
	./aether ast examples/tinystories_bitnet.ae
	./aether emit-mlir examples/tinystories_bitnet.ae
	./aether lower examples/tinystories_bitnet.ae
	./aether-run --safetensors tinystories_sample.safetensors --gguf tinystories_mobile.gguf
	./aether-run --model tinystories_bitnet.aem --prompt "Once upon a time" --steps 32

bench: aether-run
	./aether-run --demo 128

mobile-android:
	bash mobile/mobile_build.sh android-arm64

mobile-apple:
	bash mobile/mobile_build.sh apple-silicon

clean:
	rm -f aether aether-run aether-run-android-arm64 aether-run-macos-arm64 \
	      tinystories_bitnet.aem tinystories_sample.safetensors tinystories_mobile.gguf
