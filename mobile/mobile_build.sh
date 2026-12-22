#!/usr/bin/env bash
# mobile/mobile_build.sh
# Baut die Aether-Edge-Runtime (<50 KB Binary, ARM64 NEON) für Android/iOS/Apple Silicon
# und bereitet den Vergleichspfad zu llama.cpp (GGUF) / MLC vor.
set -euo pipefail

TARGET="${1:-host}"

case "$TARGET" in
  host)
    echo "[aether-mobile] Baue Host-Binary mit nativem SIMD (AVX2/NEON)..."
    cc -O3 -std=c11 -march=native -Wall -Wextra runtime/aether_engine.c -lm -o aether-run
    ls -lh aether-run
    ;;
  android-arm64)
    : "${ANDROID_NDK_HOME:?Bitte ANDROID_NDK_HOME setzen (z.B. ~/Android/Sdk/ndk/27.0.12077973)}"
    CC="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android28-clang"
    echo "[aether-mobile] Cross-Compile ARM64 NEON für Android..."
    "$CC" -O3 -std=c11 -march=armv8.2-a+dotprod -flto -s runtime/aether_engine.c -lm -o aether-run-android-arm64
    ls -lh aether-run-android-arm64
    echo "Deployment via ADB:"
    echo "  adb push aether-run-android-arm64 tinystories_bitnet.aem /data/local/tmp/"
    echo "  adb shell '/data/local/tmp/aether-run-android-arm64 --model /data/local/tmp/tinystories_bitnet.aem --steps 64'"
    ;;
  apple-silicon)
    echo "[aether-mobile] Baue Apple Silicon ARM64 NEON Binary..."
    clang -O3 -std=c11 -arch arm64 -mcpu=apple-m3 -flto runtime/aether_engine.c -lm -o aether-run-macos-arm64
    strip aether-run-macos-arm64
    ls -lh aether-run-macos-arm64
    ;;
  gguf-bridge)
    echo "[aether-mobile] Erzeuge GGUF-v3 & .aem Testartefakte für llama.cpp / MLC-Vergleich..."
    python3 tools/export_tinystories_aem.py \
      --out tinystories_bitnet.aem \
      --emit-safetensors tinystories_sample.safetensors \
      --emit-gguf tinystories_mobile.gguf
    ./aether-run --safetensors tinystories_sample.safetensors --gguf tinystories_mobile.gguf
    ;;
  *)
    echo "Verwendung: $0 {host|android-arm64|apple-silicon|gguf-bridge}"
    exit 1
    ;;
esac
