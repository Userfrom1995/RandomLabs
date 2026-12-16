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

## Done (2026-12-13 session): board fills the canvas

Worst first-minute problem measured in headless Chrome: at 390x844 the
board drew only 224x248 CSS px (63% of canvas width) because the canvas
aspect (w x 0.72h) mismatched the portrait 224x248 board and `fit_canvas`
used whole-pixel integer scale. Fix, all in the web layer:

- Rust `web::video::fit_canvas`/`blit_scaled`: fractional nearest-neighbor
  fit (board fills the canvas preserving aspect; tiny canvases shrink the
  whole board instead of clipping). Fixed-point stepping, no per-pixel
  division. wasm rebuilt (212,732 bytes, sha256 in docs/web.md).
- JS `sizeCanvas`: canvas takes the board aspect, width-driven from the
  stage width (not the shrink-wrapping wrap in stacked layout, which
  would stick a capped size forever), capped by viewport height below
  the sticky header after reserving the touch-pad block; the stacked HUD
  reserve only tightens the cap while the board stays >= 340 px tall, and
  under a 240 px budget the page scrolls instead. CSS 280 px canvas
  minimums removed (JS owns the size). JS reuses one ImageData buffer
  instead of allocating per frame.

Measured after (headless Chrome, board bbox from canvas pixels):
390x844 DPR2 board ~358x388 CSS px (was 224x248); 1440x900 DPR1 board
~629x686 (was 448x496); 375x667 board 343x380. mc_frame render cost at
the new 716x792 backing: 1.34 ms/frame in Node (was 0.86 ms at 716x560).
Full check green (645 tests, verify 19/19, wasm byte-identical) and all
five browser E2E suites green. One unrelated flake seen once under full
parallel load: terminal `trace_storm` layout test (passes standalone).

Ruled out by simulation (Node driving the shipped wasm ABI):
unavoidable spawn deaths. Idle player first death reported at 12.5 s,
then every ~12.4 s (respawn resets wardens to the gatehouse); holding Up
dies at 7.3 s reported. No change needed there.

## Done (2026-12-16 session): swipe steering fires mid-drag

`web/maze-chase.js` touch handling: `onTouchMove` fires `mc_swipe` as
soon as a drag crosses the 24 px deadzone (matching Rust
`SWIPE_DEADZONE_PX`) and re-anchors, so one held drag steers through
corners without lifting. `onTouchEnd` still fires a leftover segment
that itself crossed the deadzone, never re-fires an already-steered
drag, and never reads one as a tap; taps and slow end-only flicks keep
the old path. `touchcancel` clears the drag. A capped
`window.__mcSwipeLog` seam records forwarded deltas for the E2E.

Measured in headless Chrome (CDP, `browser-e2e.js` touch section):
diagonal flick (5 x 20 px steps) logged `[[40,-40],[40,-40]]` before
touchend; a held L-drag logged `[[60,0],[0,60]]` before touchend (the
second segment is down, proving re-anchor: cumulative would read
`[60,60]`, a rightward tie), and touchend added nothing. First test
version read the log in the dispatch tick and saw only `[[60,0]]`; a
page-side probe showed all touch events delivered correctly, so the
test now polls for the expected count. Full check green (645 tests,
verify 19/19, wasm byte-identical: no Rust changed) and all five
browser E2E suites green.

## Next steps

1. Short stacked viewports (375x667, 320x568) now put the HUD below the
   fold to keep the board large; consider a compact score strip above
   the board on narrow layouts, or accept and document.
2. Short landscape viewports (568x320) keep the scroll fallback: the
   board top is visible but the page scrolls. A landscape-specific cap
   (board height = viewport minus header) would trade size for a fully
   visible maze.
3. Add levels with distinct layouts once the core loop feels right.
