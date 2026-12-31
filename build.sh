#!/usr/bin/env bash
set -euo pipefail
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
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
for SRC in "felix" "train"; do
    "$CXX" "${FLAGS[@]}" -I"$SCRIPT_DIR" "$SCRIPT_DIR/$SRC.cc" -o "$SCRIPT_DIR/run_$SRC"
done