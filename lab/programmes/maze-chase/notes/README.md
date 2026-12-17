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

## Done (2026-12-17 session): short landscape shows the whole board

Probe before (headless Chrome, CDP device metrics DPR2, playing):
568x320 canvas 523x579 CSS px with only 28% of its height in the
viewport (header 142 px tall, HUD at y819..957); 480x320 canvas
442x489 (35%); 844x390 canvas 541x599 (49%). The bottom of the maze
was off-screen in landscape. Fix, web layer only:

- `index.html` CSS at `(max-height: 420px) and (orientation:
  landscape)`: header compresses to one row (nowrap, subtitle
  hidden, 36 px controls), main padding shrinks, `.stage` becomes a
  row (board beside HUD, HUD back to the two-column list, 176 px
  basis at widths up to 560), and `#dpad` hides (swipe steers; the
  higher-specificity `body.pad-force` rule still shows it when the
  pad is toggled on).
- `web/maze-chase.js` `sizeCanvas`: short landscape skips the pad,
  pad-toggle and HUD reserves and the 240 px floor, capping board
  height to the viewport below the compressed header (96 px guard
  for degenerate heights), and reads available width from the
  flex-sized wrap beside the HUD.

Measured after (same probe): 568x320 and 480x320 canvas 229x254
(y58..312 of 320), HUD and its score (y68..92) fully in the viewport,
header 50 px; 844x390 canvas 293x324 (y58..382 of 390), HUD beside
it. Portrait and desktop probe numbers unchanged (390x844 canvas
358x396, 375x667 343x380, 320x568 267x296, 1440x900 630x698). New
`browser-e2e.js` section asserts board, HUD score (hit-tested),
header height, hidden pad, a fired swipe and a forced pad at all
three landscape sizes. Full check green (645 tests, verify 19/19,
wasm byte-identical at 212,732 bytes: no Rust changed) and all five
browser E2E suites green (site-e2e 680 assertions, including the
opened Site menu at 480x320 and 568x320 under the compressed
header). Tradeoff accepted: tiles are smaller in short landscape,
but the maze is fully visible instead of mostly off-screen.

## Next steps

1. Short stacked viewports (375x667, 320x568) now put the HUD below the
   fold to keep the board large; consider a compact score strip above
   the board on narrow layouts, or accept and document.
2. Add levels with distinct layouts once the core loop feels right.
