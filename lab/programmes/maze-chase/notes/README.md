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

## Done (2026-12-18 session): score strip above the board on stacked phones

Probe before (headless Chrome CDP, playing, scroll 0, same method as
prior sessions): 375x667 HUD y597..735, bottom clipped by the 667
viewport; 320x568 full HUD score only 14 of 24 px visible (HUD
y542..680); 320x480 HUD score y577..601 fully below the fold. Fix,
web layer only:

- `index.html`: `#mini-hud` strip (Score, Wicks, Level, tabular
  values) above the canvas in `#canvas-wrap`; flex at width at most
  760 px, hidden again in the short-landscape block and on desktop.
  `aria-hidden`: the full HUD carries the same values accessibly.
- `web/maze-chase.js`: `sizeCanvas` reserves the measured strip
  height plus its 8 px margin in the non-landscape cap (constant
  one-line height, so the reserve cannot resize the board mid-play);
  `updateHud` mirrors score/wicks/level into the strip on the same
  tick as the full HUD.

Measured after (same probe): strip is 32 px and fully visible at
390x844 (y135..167; canvas 357x395 at y175..570, essentially the
358x396 before; full HUD still fits at y652..790), at 375x667
(canvas unchanged 343x380 at y175..555), at 320x568 (strip y164..196;
canvas 231x256, down from 267x296, at y204..460 so the whole board
stays visible below the strip), and at 320x480 (strip y164..196;
canvas unchanged 288x319 through the 240 px floor fallback, board
bottom scrolls as before). Desktop 1440x900 and short landscape
568x320 and 844x390: strip hidden, canvas and HUD measurements
unchanged. Worst-case digits at 320 px wide (Score 123456, Level
12): the strip widens to 259 px with scrollWidth equal to
clientWidth, nothing clipped. A coarse-pointer probe (touch
emulation plus pointer:coarse media, dpad grid shown) shows the
strip at 390x844 (canvas 333x369 y175..544, dpad y556..736), 375x667
(canvas 343x380 y175..555), and 320x568 (canvas 288x319 y204..523)
while the full HUD sits at y797..967, below the fold in all three.
Tradeoff accepted: at 320x568 with a fine pointer the board is
about 13 percent smaller linearly to keep the whole maze below the
strip. New `browser-e2e.js` section asserts the strip at 390x844,
375x667, 320x568, and 320x480 (inside the viewport, hit-testable,
mirroring HUD score/wicks/level, directly above a wholly visible
board where the budget allows, board never under 240 px tall) and
hidden at 1440x900 and 568x320. Full check green (645 tests listed,
verify 19/19, wasm byte-identical at 212,732 bytes: no Rust
changed) and all five browser E2E suites green.

## Next steps

1. Fright and relish badges plus the pickups bar still live only in
   the full HUD below the fold on short stacked phones. Consider a
   fright state in the strip with a fixed-height slot once a compact
   form fits 320 px beside Score/Wicks/Level.
2. Add levels with distinct layouts once the core loop feels right.
