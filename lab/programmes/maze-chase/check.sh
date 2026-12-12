#!/usr/bin/env bash
# Correctness gate for the Maze Chase programme: the pinned toolchain, the
# whole workspace test suite, the deterministic verifier, and a reproducible
# rebuild of the committed browser wasm (same steps as the release workflow).
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)

if command -v rustup >/dev/null 2>&1; then
  rustup toolchain install 1.99.0 --profile minimal --no-self-update >/dev/null
  rustup default 1.99.0 >/dev/null
  rustup target add wasm32-unknown-unknown >/dev/null
fi
if command -v apt-get >/dev/null 2>&1 && ! dpkg -s libasound2-dev libudev-dev >/dev/null 2>&1; then
  sudo apt-get update -qq
  sudo apt-get install -y -qq libasound2-dev libudev-dev libxkbcommon-x11-0
fi

cd "$root/maze-chase"
cargo test --workspace --no-fail-fast --locked
cargo run --release --locked --bin maze-chase-verify
bash packaging/release/check-wasm.sh
