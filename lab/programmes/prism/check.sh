#!/usr/bin/env bash
# Correctness gate for the Prism programme: full build with warnings, the
# unit and property test suite, and a randomized round-trip fuzz pass.
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
build=${PRISM_BUILD_DIR:-$root/research/prism/build}

cmake -S "$root/research/prism" -B "$build" -DCMAKE_BUILD_TYPE=Release -DPRISM_BUILD_TESTS=ON
cmake --build "$build" -j"$(nproc)"
ctest --test-dir "$build" --output-on-failure -j"$(nproc)"
"$build/prism" fuzz --iters 300
