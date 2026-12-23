#!/usr/bin/env bash
# mobile/mobile_build.sh (v0.3.0.1)
set -euo pipefail
TARGET="${1:-host}"

case "$TARGET" in
  host)
    cc -O3 -std=c11 -march=native -Wall -Wextra -Werror runtime/aether_engine.c -lm -o aether-run
    ls -lh aether-run
    ;;
  android-arm64)
    : "${ANDROID_NDK_HOME:?Bitte ANDROID_NDK_HOME setzen}"
    CC="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android28-clang"
    "$CC" -O3 -std=c11 -march=armv8.2-a+dotprod -flto -s runtime/aether_engine.c -lm -o aether-run-android-arm64
    ls -lh aether-run-android-arm64
    ;;
  apple-silicon)
    clang -O3 -std=c11 -arch arm64 -mcpu=apple-m3 -flto runtime/aether_engine.c -lm -o aether-run-macos-arm64
    strip aether-run-macos-arm64
    ls -lh aether-run-macos-arm64
    ;;
  gguf-bridge)
    python3 tools/export_tinystories_aem.py --train-mini \
      --out tinystories_mini.aem \
      --emit-safetensors tinystories_mini.safetensors \
      --emit-gguf tinystories_mini.gguf --gguf-q8
    ./aether-run --gguf tinystories_mini.gguf --prompt "Once upon a time" --steps 20
    ;;
  *)
    echo "Verwendung: $0 {host|android-arm64|apple-silicon|gguf-bridge}"
    exit 1
    ;;
esac
