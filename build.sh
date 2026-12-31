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
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -pipe
    -ffunction-sections
    -fdata-sections
)
LDFLAGS=()
if [ "$(uname -s)" = "Darwin" ]; then
    LDFLAGS+=(-Wl,-dead_strip)
else
    LDFLAGS+=(
        -Wl,--gc-sections
        -fno-semantic-interposition
    )
fi
if "$CXX" --version | grep -qi clang; then
    FLAGS+=(
        -fvectorize
        -fslp-vectorize
    )
fi
compile_one() {
    local src="$1"
    "$CXX" "${FLAGS[@]}" "${LDFLAGS[@]}" -I"$SCRIPT_DIR" "$SCRIPT_DIR/$src.cc" -o "$SCRIPT_DIR/run_$src"
}
compile_one "train"
#./run_train
compile_one "felix"