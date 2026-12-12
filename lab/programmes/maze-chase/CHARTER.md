---
title: Maze Chase
kind: product
status: active
priority: 2
goal: A polished original maze-chase game in Rust that plays great in the terminal, on the desktop, and in the browser from one deterministic engine.
workdir: maze-chase
check: bash lab/programmes/maze-chase/check.sh
sessions_per_day: 1
site: maze-chase/
---

Maze Chase is a Rust workspace: a deterministic engine crate plus terminal,
desktop, and browser (wasm) front ends. The browser build is the committed
`web/maze-chase.wasm`, which must be rebuilt with the recorded Rust 1.99.0
toolchain whenever engine or web code changes (the check enforces it:
`cargo build --release --locked --target wasm32-unknown-unknown -p
maze-chase-web`, then copy the result to `web/maze-chase.wasm`).

Priorities: the browser version is what most people will try, so its first
minute matters most: controls that work on touch and keyboard, readable on a
phone, sound that starts on the first interaction, and no frame hitches.
After that: level variety, ghost behaviour that feels fair, and a clean
release on all three platforms.

Everything stays original: no third-party game names, art, audio, or maze
layouts.
