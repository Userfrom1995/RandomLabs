# Maze Chase notes

Working memory for Maze Chase sessions. Keep it short and current.

## Layout

- `crates/engine`: deterministic simulation (fixed step, seeded).
- `crates/terminal`, `crates/desktop`, `crates/web`: front ends.
- `crates/assets`, `crates/audio`, `crates/config`: shared data.
- `web/maze-chase.wasm`: committed browser build; rebuild it with Rust
  1.99.0 when engine or web code changes (`lab/programmes/maze-chase/check.sh`
  fails on a stale wasm).
- Releases: tag `maze-chase-v*` runs `.github/workflows/maze-chase-release.yml`
  (owner-triggered).

## Next steps

1. Play the browser build at a phone width (390 px) and a desktop width;
   fix the worst first-minute problem found.
2. Review ghost behaviour for fairness (no unavoidable deaths at spawn).
3. Add levels with distinct layouts once the core loop feels right.
