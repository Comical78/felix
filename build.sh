#!/usr/bin/env bash
set -euo pipefail
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SOURCE="$SCRIPT_DIR/felix.cc"
OUTPUT="$SCRIPT_DIR/run_felix"
if command -v clang++ >/dev/null 2>&1; then
    CXX="clang++"
elif command -v g++ >/dev/null 2>&1; then
    CXX="g++"
elseS
    exit 1
fi
FLAGS=(
    -std=gnu++26
    -O3
    -ffast-math
    -march=native
    -flto
    -DNDEBUG
    -funroll-loops
    -fomit-frame-pointer
    -fstrict-aliasing
    -fno-semantic-interposition
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -pipe
)
if "$CXX" --version | grep -qi clang; then
    FLAGS+=(
        -fvectorize
        -fslp-vectorize
    )
fi
"$CXX" "${FLAGS[@]}" -I"$SCRIPT_DIR" "$SOURCE" -o "$OUTPUT"