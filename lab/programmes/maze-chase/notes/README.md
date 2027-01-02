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

## Done (2026-12-19 session): fright groove in the score strip

Probe before (headless Chrome CDP, same method as prior sessions):
the strip showed only Score/Wicks/Level (32.4 px tall); the fright
badge and segment meter live in the full HUD, which sits at
y542..680 at 320x568 and y818+ under coarse pointer, below the fold
on short stacked phones, so a sunseed turn and its ending were
invisible there without scrolling. Fix, web layer only:

- `index.html`: `#mini-fright-bar` groove (5 px track, 5 px above it)
  always laid out under the strip score line; while a turn runs the
  strip tints to the fright badge colours (accent background, dark
  text) and the dark fill sits full, then drains in the final 1.5 s
  tail.
- `web/maze-chase.js`: `updateHud` mirrors the existing fright state
  into the strip on the same 4 Hz tick as the full HUD (full fill
  while `mc_fright_segments` is 0 outside the tail, then
  segments/30). No Rust change: the wasm stays byte-identical
  (212,732 bytes, sha256 e7f43405...c9cb).
- First attempt measured +22 px strip height: the flex `gap: 12px`
  also applies between wrapped rows. `row-gap: 0` on the strip fixed
  it to the intended +10 px (5 px track + 5 px margin).

Measured after (headless Chrome CDP; fine pointer unless noted):
strip 42.4 px at every stacked size (390x844 y134.8..177.2, canvas
348x385 at y185.2..570.2, was 357x395; 375x667 canvas 338x374, was
343x380; 320x568 canvas 222x246 at y214..460, was 231x256, still
above the 240 px floor and wholly visible; 320x480 canvas unchanged
288x319 through the floor fallback). Coarse pointer: strip in view
at 390x844 (canvas 324x359, dpad y556..736, full HUD top y818 below
the fold), 375x667 (canvas 343x380 unchanged), and 320x568 (canvas
288x319 unchanged fallback), full HUD below the fold in all three.
Deterministic fright route at 390x844 (`browser-e2e.js`, fake clock):
baseline strip 42.39 px and canvas 385 px before the turn; early
window strip tinted with fill 100 percent and identical strip and
canvas heights; tail sample at 23 segments shows fill 83.3 percent
(the previous 4 Hz tick at 25/30). Worst-case digits injected at
320x568 (Score 123456, Level 12): strip right edge 287.5 px,
scrollWidth equal to clientWidth (271), height unchanged at
42.39 px, and canvas height unchanged at 246 px after the HUD tick
restored the real values. New assertions in `browser-e2e.js` (idle
groove empty, early tint/full/no-resize, tail drain, groove laid out
and strip height constant at all four stacked sizes, worst-case fit)
and in `docs/web.md` / `web/e2e/README.md`. Full check green (645
tests, verify 19/19, wasm byte-identical) and all five browser E2E
suites green (site-e2e 680 assertions).

Ruled out by measurement: a same-line `FRIGHT!` text badge. At the
strip font it measures 55.8 px, and worst-case strip content already
uses 259 px of the 288 px available at 320 px wide, leaving 29 px,
less than badge plus gap (68 px), so it would clip at Score 123456 /
Level 12. A second text row (+20 px) would also push the 320x568
size cap to 236 px, below the 240 px floor, flipping that size to
the uncapped scroll fallback. The groove reuses the segment
countdown the full HUD already publishes, so no new engine data was
needed. Tradeoff accepted: the strip is 10 px taller, costing about
4 percent linear board size at 320x568 and about 3 percent at
390x844 (cap-bound sizes), unchanged at 320x480 and where the
width-driven size already fit.

## Done (2026-12-20 session): pickups groove beside the fright groove

Probe before (headless Chrome CDP, same method as prior sessions):
strip 42.4 px at all stacked sizes, but the full HUD pickups count
sat at y606..630 at 320x568 (viewport 568) and y705..729 at 375x667
(viewport 667), with its completion bar at y660 and y759, below the
fold in both. A phone player had no level-progress signal without
scrolling mid-hunt. Fix, web layer only:

- `index.html`: the fright groove becomes a groove row
  (`#mini-groove-row`, its own flex row) holding `#mini-dots-bar`
  (left) and `#mini-fright-bar` (right) as equal 5 px tracks. The
  pickups fill uses the accent colour, matching the full HUD
  completion bar; in fright tint both fills turn dark like the
  fright fill did. The Help panel now names the two bars.
- `web/maze-chase.js`: `updateHud` computes the cleared percentage
  once and writes the same string to the full HUD fill and to
  `#mini-dots-fill` on the same 4 Hz tick. No Rust change: the wasm
  stays byte-identical (212,732 bytes, sha256 e7f43405...c9cb).

Measured after (same probe): strip height and board size unchanged
at every stacked size (390x844 strip y134.8..177.2, canvas 348x385;
375x667 canvas 338x374; 320x568 strip y163.6..206, canvas 246 tall;
320x480 canvas 288x319 through the floor fallback). Groove tracks
are 5 px tall with pickups left of fright: 156 px wide each at
390x844, 151 at 375x667, 100.1 at 320x568, 126 at 320x480. Fresh
board fills mirror exactly (both 0.222717 percent, 1 of 449 cleared,
Pickups 448). Worst-case digits at 320x568 (Score 123456, Wicks 3,
Level 12): scrollWidth equals clientWidth (283), strip height
unchanged at 42.4 px, pickups track 123.7x5. New assertions in
`browser-e2e.js` (track laid out, fill mirroring, track order and
widths at all four stacked sizes, mirroring during the fright early
window, worst-case track and settled mirror) and docs regenerated
(`docs/web.md`, `web.html`, `web/e2e/README.md`). Full check green
(645 tests, verify 19/19, wasm byte-identical) and all five browser
E2E suites green, plus the node suites (wasm-smoke,
tester-regression, macos-case-audit, e2e tests 29/29).

First attempt caught by the probe: bare tracks with `flex: 1 1 0%`
in the strip rode on the score line (a zero basis fits there), so
the strip shrank to 32.4 px and the tracks measured 0 to 60 px wide.
The row container with `flex-basis: 100%` forces its own row; that
is the form shipped.

Ruled out by measurement: a relish value in the strip. At the
320 px worst case the existing spans alone measure Score 123456
94.3 px, Wicks 52.3, Level 12 57.5, plus 24 px of gaps: 228.1 of
the 264 px content maximum (288 strip minus padding). The shortest
meaningful relish forms measure "+5000" at 46 px and "R+5000" at
55.4 px, plus a 12 px gap: 10 to 22 px over, and trial insertions
wrapped the strip from 42.4 to 62.8 px. Fitting it would need
font, gap, or padding compression at narrow widths, leaving
single-digit px slack that varies with the platform UI font, and a
wrap on some font would grow the strip mid-play exactly when a
relish appears. A second text row (+20 px) hits the same 240 px
floor ruling as the fright badge text last session. Teal was also
ruled out for the pickups fill: teal is the relish badge colour in
this UI, and accent matches the full HUD completion bar exactly.
Tradeoff accepted: the fright track is now half the groove row
(100 px at 320x568, where the strip shrink-wraps to 236 px) instead
of full width; its drain is a continuous percentage fill and the
strip tint stays the primary turn signal.

## Done (2026-12-21 session): teal relish ring on the score strip

Probe before (headless Chrome CDP, worst-case digits Score 123456,
Wicks 3, Level 12 injected): the strip spans measure 99.2, 53.1 and
59.1 px. Candidate relish forms measure +5000 at 46.0 px, R+5000 at
55.4, +5k at 27.9 and 5k at 16.5. Trial-inserting a relish span at
320x568 and 320x480 grew the strip from 42.4 to 62.8 px for +5000,
R+5000 and even +5k (content needs 275.3 of the 264 px available;
5k fits by 0.1 px, leaving no platform-font margin), while 390x844
and 375x667 absorbed the same inserts at 42.4 px. So the ripe
relish (9.5 s expiry, spawns at 70/170 crumbs) still had no signal
in the strip on narrow phones: its badge sits in the full HUD
below the fold. Fix, web layer only:

- `index.html`: `#mini-hud.relish` paints an inset 2 px ring in the
  relish badge teal (`var(--teal)`); the Help panel names it. An
  inset shadow takes no layout space, so the ring can appear and
  vanish without resizing the strip or the board.
- `web/maze-chase.js`: `updateHud` toggles the ring from
  `mc_relish_active` on the same 4 Hz tick as the full HUD relish
  badge. No Rust change: the wasm stays byte-identical (212,732
  bytes, sha256 e7f43405...c9cb).

Route search first (Node on the shipped wasm, seed as in
`browser-e2e.js`): the fright legs then a right/down/left/up cycle
of 0.5 s legs ripens a relish on leg 28, 14.7 s after the legs,
with 70 crumbs eaten (dots left 379), 2 wicks left and value 300.
Shorter cycles (0.15 s, 0.25 s), UDLR and RLDU orders died to zero
wicks before the spawn; a 1.0 s RDLU cycle also worked (leg 16).

Measured after (headless Chrome CDP, `browser-e2e.js`): the
deterministic drive at 390x844 samples the ripe state with the
ring computed as teal inset 2 px, the full HUD badge reading
RELISH +300 in agreement, strip 42.390625 px and canvas 385 px
before and after, strip at y134.8..177.2 of 844. Worst-case digits
at 320x568: the ring fits (scrollWidth within clientWidth) at the
unchanged 42.390625 px strip height, and with the fright tint at
the same time the strip background is the accent colour under the
teal ring at the same height. Idle strips carry no ring class.
Full check green (645 tests, verify 19/19, wasm byte-identical)
and all five browser E2E suites green, plus the node suites
(wasm-smoke, tester-regression, macos-case-audit, e2e tests 29/29).

Ruled out by measurement: a third groove track carrying a relish
countdown. At 320 px worst case the two existing tracks measure
123.7 px each with the 12 px gap; a third track would shrink all
three to about 80 px, and a draining fill needs the relish timer
exported over the bridge (new export, wasm rebuild) for a signal
the ring already gives at zero layout cost. Recolouring the
pickups fill teal while ripe was also ruled out: it spends the
progress colour and still vanishes under the fright tint, where
the ring remains visible. Tradeoff accepted: the ring signals
that a relish is ripe and urgent, not its value; the value stays
in the full HUD badge, and the pickup score jump shows in the
strip score itself.

## Done (2026-12-22 session): ripe-relish countdown drains in the strip groove

Probe before (headless Chrome CDP and a Node wasm exports audit,
same methods as prior sessions): strip 42.4 px at every stacked
size (390x844 canvas 348x385; 320x568 strip 236.2 px wide, canvas
222x246; groove tracks 156 px at 390x844, 100.1 px at 320x568,
123.7 px at worst-case digits). Worst-case spans measure Score
123456 99.2 px, Wicks 3 53.1, Level 12 59.1 (211.4 plus 24 px of
gaps against a 264 px content maximum, about 29 px of slack;
"+5000" measures 46.0 px, so value text still does not fit with
margin). Exports audit on the shipped wasm: the only
relish/clock/time-shaped exports are `mc_relish_active` and
`mc_relish_value`, so the 9.5 s expiry had no visible signal
anywhere in the browser (the board icon bobs but never fades, and
the full HUD badge shows the value only). Fix:

- Rust `mc_relish_window_left` (new bridge export, session method
  `relish_window_left`): timer/`RELISH_EXPIRE_S` clamped to 0..1,
  0 while none waits or the timer is not finite, so the expiry
  constant stays in the engine tuning table. The wasm rebuilt
  with Rust 1.99.0: 213,020 bytes, sha256
  2154ae21f322a61811e21205a6e63e2423326545e7cc6629dc090e75588bd9e3
  (docs updated in web/release/scoreboard/feature-matrix and
  releases.html, HTML regenerated).
- JS `updateHud` settles the right groove track's duty in one
  place after both flags are known: a running turn owns it (full
  early, draining in the tail, dark on the tint); with no turn
  running and a relish ripe, it drains teal by the exported
  fraction (`relish-count` class). CSS puts the teal rule before
  the fright fill rules at equal specificity, so fright wins the
  tie while a turn runs and the ring still marks the relish.
  The Help panel names the drain. Not added to the boot `need`
  list, following the `mc_relish_active` precedent; the Node
  tester-regression suite pins the export instead.

Route search first (Node on the pre-change wasm, 62.5 Hz stepping
as in tester-regression): the fright legs then a right/down/left/up
cycle of 0.5 s legs ripens a relish on leg 27 (dots left 379,
value 300, 2 wicks left), and restarting that cycle at right then
keeps it ripe 9.75 s from leg-end detection (other continuations
measured 6.75 to 9.5 s; one died at 7.75 s). The in-page route is
not identical because between-leg HUD polls advance a few frames
on the last heading (one fixed ten-leg browser continuation died
mid-window; the probe route survived the full window), so the
browser test samples leg by leg and stops at the first drained
sample instead of fixing a leg count.

Measured after (headless Chrome CDP, `browser-e2e.js`, 390x844):
ripe sample frac 0.973, fill 98.9 percent, fill background teal
rgb(79, 209, 197), count class on, no fright tint, strip
42.390625 px and canvas 385 px as at baseline; drained sample a
few cycle legs later frac 0.663, fill 68.6 percent, still teal,
strip and canvas unchanged. Worst-case digits at 320x568: the
teal fill paints at unchanged strip height, and with the fright
tint also on, the fill reads rgb(17, 17, 17) (fright wins the
tie); idle samples carry no `relish-count` class. Rust session
route test: fresh fraction above 0.8, still ripe after ten more
legs with a drop above 0.35 (web crate 56 tests). Node
tester-regression on the new wasm: early 0.9965, late 0.4237
after ten legs (5.5 s), export and harness call pinned. Full
check green (647 tests, verify 19/19, wasm byte-identical at
213,020 bytes) and all five browser E2E suites green, plus the
node suites (wasm-smoke, tester-regression, macos-case-audit 576
targets, e2e tests 29/29).

Ruled out by measurement or precedent: a third groove track
(prior ruling stands: three tracks at 320 px worst case shrink
to about 80 px each, and the borrowed track drains at full
width); ring-thickness urgency stages (binary only, less readable
than a continuous drain); a JS-side expiry estimate from the
first tick that sees the ring (drifts whenever the engine clock
freezes on pause or death beats; the exported fraction is exact
and keeps one source for the window length). Tradeoff accepted:
while a turn runs, the right track returns to fright duty, so in
that overlap only the ring and tint mark the relish (measured
routes reach the spawn long after the sunseed legs' turn ends).

Also probed this session (no change made): the browser HUD has
no mode-clock element or export at any width (HUD ids are Score,
Best, Wicks, Level, Mode, Pickups, diagnostics FPS, Tune), yet
Sprint is reachable in the browser through the Harsh difficulty
preset (probe: `mc_set_difficulty(2)` plus preset reset reads
mode Sprint) and banks 10 points per spare second against a
300 s par, and the desktop GUI HUD likewise has no clock row;
only the terminal side panel shows the elapsed CLOCK for
Time Attack/Sprint.

## Done (2026-12-23 session): mode clock in the browser HUD and strip

Probe before (headless Chrome CDP plus a Node wasm exports audit,
same methods as prior sessions): the HUD rows are Score, Best,
Wicks, Level, Mode, Pickups, FPS (diagnostic), Tune - no clock
element at any width - and the shipped wasm exports no
clock/elapsed-shaped name (only `mc_mode`). `mc_set_difficulty(2)`
plus a preset reset reads mode Sprint (probe: mode 2, HUD Mode
"Sprint" after 1.2 s of play) and `mc_reset(...,1,1)` reads Time
Attack, both with their budgets (300 s par banking 10 points per
spare second, 120 s time-up) entirely invisible in the browser;
only the terminal side panel and compact top bar show CLOCK.
Candidate strip clock texts measured at 320x568 worst-case digits
(Score 123456 99.2 px, Wicks 53.1, Level 12 59.1, strip 283.5 px
wide, 42.4 px tall): a bare "0.0s" span measures 32.2 px and a
labelled "Clock 0.0s" 73.5 px, and trial-inserting either (or
"300.0s" at 51.1 px, or "42.3/120s" at 75 px) wrapped the strip
from 42.4 to 62.8 px, so text in the strip is ruled out by the
same measurement that ruled out the relish value. Fix:

- Rust `mc_mode_elapsed` / `mc_mode_limit` (session methods
  `mode_elapsed` / `mode_limit`): elapsed `mode_t` clamped finite
  and non-negative for TimeAttack/Sprint only, budget from the
  tuning table (120 s time-up limit, 300 s sprint par, 0 untimed),
  so neither constant is duplicated in JS. The wasm rebuilt with
  Rust 1.99.0: 213,544 bytes, sha256
  3c7e160aace9a4c4184b1351c28e146922b61d9bcd477cc75191b37af6286fdb
  (docs updated in web/release/scoreboard/feature-matrix and
  releases.html, HTML regenerated).
- JS `updateHud` reads both exports behind a `typeof` guard (not
  the boot `need` list, following the relish precedent, so a stale
  wasm hides the clock instead of breaking the HUD tick): the
  full HUD gains a Clock row (tenths, "2.2s / 300s" form, hidden
  when the budget is 0, following the FPS diag-row pattern), and
  the strip's right groove track settles in one place with duty
  priority fright, then relish countdown, then clock: while a
  timed mode runs and neither a turn nor a ripe relish owns the
  track, it rises in ink (`--ink`, a new `mode-clock` class) by
  elapsed/budget. CSS order encodes the same priority (clock rule
  first, then relish-count, then fright at equal specificity).
  The Help panel names both.
- First attempt caught by the E2E: the clock rule sat after the
  relish-count rule, so forced classes let ink beat teal at
  worst-case digits, and the clock drive left a Time Attack run
  playing into the stacked-strip section, whose tint/fill
  agreement invariant failed at all four sizes (fill about 9
  percent, no tint). Fixed by ordering the CSS clock-first and by
  restoring a classic run (plus a short-landscape pin) at the end
  of the clock drive.

Measured after (headless Chrome CDP, `browser-e2e.js`, 390x844
fake clock): classic hides the row and carries no clock duty
(fill 0). Sprint sample: elapsed 2.2167 s, HUD text "2.0s / 300s"
(one 4 Hz tick stale), fill 0.664 percent in rgb(242, 234, 216)
against elapsed/par 0.739 percent, strip 42.390625 px and canvas
385 px as baseline, strip y134.8..177.2; a later sample at
4.2167 s reads fill 1.386 percent, still rising. Time Attack:
elapsed 1.725 s, text "1.6s / 120s", fill 1.340 percent against
1.437 percent. Short landscape 568x320 under Sprint: Clock row
y198..222 and the whole HUD y58..296 inside the 320 px viewport,
row hit-testable, so the extra row fits beside the board. Node
on the shipped wasm: classic 0/0 after 1 s, sprint fresh 0/300
then 0.9917 after 1 s of 62.5 Hz steps, time-attack 0/120 then
0.9917, frenzy 0/0, Harsh preset reset reads Sprint/300. Rust
session and bridge tests pin the same contract (web crate 58
tests). Full check green (649 tests, verify 19/19, wasm
byte-identical at 213,544 bytes) and all five browser E2E suites
green (site-e2e 680 assertions), plus the node suites
(wasm-smoke, tester-regression, macos-case-audit 576 targets,
e2e tests 29/29).

Ruled out by measurement: any text clock in the strip (above);
a JS-side budget table duplicating 120/300 (the exports keep one
source, as with the relish window); appending the clock to the
Mode value instead of a row (a dedicated row matches the FPS
diag pattern and the terminal CLOCK line, and the landscape pin
above shows the extra row fits). Tradeoff accepted: early in a
Sprint the strip fill is under a percent (about 1 px of the
156 px track at 2.2 s), so the strip bar only gains visible
width as the budget is consumed; the exact seconds always ride
in the full HUD row, and a turn or ripe relish still borrows the
track first (Sprint has no fright windows, so there only a ripe
relish's 9.5 s teal drain preempts the clock, ring intact).

Also probed this session (no change made): the desktop GUI still
has no clock anywhere (`Clock`/`mode_t` grep over
`crates/desktop/src` is empty), so Sprint and Time Attack hide
their budgets there too; only the terminal shows CLOCK.

## Done (2026-12-25 session): mode clock in the desktop HUD

Probe before (temporary desktop pixel probe in a scratch copy,
same render path as `tester_hud_floor`): Sprint and Time Attack
frames at 1100x760 with `mode_t` 0 and 42.3 were pixel-identical
(0 differing px, so the desktop HUD had no clock at any size),
and the tallest HUD stack (flashing fright, ripe relish, game
over, FPS) put its lowest ink at row 251 at the 492x296 minimum
(hint bar at 277, slack 26) and row 345 at the 365 px full-stack
switch (hint at 346, slack 1), so a plain extra row at the full
step would paint through the hint bar at 365. Fix, desktop
layer only (no engine or wasm change):

- `crates/desktop/src/render.rs`: a `mode_clock` helper reads
  `mode_t` against the tuning-table budgets (120 s time attack,
  300 s sprint par; untimed modes return none, non-finite or
  negative elapsed reads as 0) and `render_hud` paints
  `CLOCK 42.3S / 300S` in text colour directly under MODE, at
  compact and full sizes alike. When a clock row is present the
  full step tightens from 22 px to 19 px per row, so the existing
  365 px switch still clears for timed modes with every row
  shown; untimed modes keep the old step and paint identical
  frames.
- Docs: `docs/desktop.md` and the extra-modes row of
  `docs/feature-matrix.md`, HTML regenerated (15 docs current).

Measured after (same pixel probe): Sprint frames at `mode_t` 0
vs 42.3 differ by 576 px and Time Attack by 632 px at 1100x760
(classic still 0); the tallest timed stack puts lowest ink at
row 268 at 296 px (slack 9) and row 328 at 365 px and 760 px
(hint at 346 and 741), classic unchanged at 251/345. The clock
string measures 214 px at HUD scale 2 for `42.3S / 300S` (226 px
at a sprint `999.9S`), inside the 232 px HUD panel. Three new
render tests pin the helper (timed only, budgets, hostile
values, panel fit), the pixels (mode_t changes timed frames
only inside the HUD panel at full and minimum sizes, classic
frames identical), and the tallest timed stack clearing the
hint bar at both 296 and 365 px. The committed
`tester_hud_floor` suite still passes unchanged. Full check
green (652 tests, verify 19/19, wasm byte-identical at 213,544
bytes, sha256 3c7e160a...fdb).

Ruled out: raising `FULL_HUD_MIN_H` to fit the row (that would
delay FPS/TUNE for every mode at 365..386 px to fit a timed-only
row, and move the switch `tester_hud_floor` pins); a same-line
`TIME ATTACK 42.3S / 120S` form (25 cells at 298 px, past the
232 px panel). Tradeoff accepted: timed full stacks space rows
19 px instead of 22 px; an elapsed past 999.9 s widens past the
panel but frame text is clip-safe, and Time Attack ends at
120 s (the sprint clock only advances in Play, so only a very
long sprint gets there).

## Done (2026-12-26 session): mode clock budget in the terminal HUD

Probe before (string lengths against the layout caps, plus a read of
the CLOCK-token parser in `tester_macos_e2e.rs`): the terminal was the
last layer showing elapsed only. The side panel CLOCK row and the
compact top-bar MODE line both came from `mode_clock` in
`crates/terminal/src/chrome.rs`, which formatted `mode_t` raw in
tenths with no budget and no finite or negative guard. Proposed
elapsed/budget lines measure 18 to 21 cells in the 26-column side
panel (`CLOCK  0.0s / 300s` at the short end, `CLOCK  1234.5s / 300s`
for a very long sprint) and 24 to 30 cells in the 56-column compact
band at the 62x35 minimum (`MODE TIME-ATTACK 119.9s / 120s` is the
longest realistic form), so both surfaces fit with slack. The PTY
e2e parser captured a clock token only up to the first `s`, so it
would have kept passing on elapsed alone and could not catch a
budget regression. Fix, terminal layer only (no engine or wasm
change):

- `crates/terminal/src/chrome.rs`: `mode_clock` now reads the budget
  from the engine tuning table (120 s time-attack limit, 300 s sprint
  par, fraction-aware formatting like the desktop helper) and returns
  `42.3s / 300s` style text for timed modes only, with a non-finite
  or negative elapsed reading as 0. Both surfaces share the helper:
  the side panel CLOCK row and the compact MODE line. Untimed modes
  return no clock, and untimed frames are unchanged.
- `crates/terminal/tests/tester_macos_e2e.rs`: `wait_clock` now
  requires the full `CLOCK  X.Ys / Zs` token, the resize test asserts
  the Sprint token ends in ` / 300s`, and the seconds parser splits
  the elapsed part off the budget. This is a strengthening: the old
  token stops at the first `s`.
- Docs: `docs/terminal.md` (side panel and compact MODE line),
  `docs/desktop.md` (terminal row now shows the same pair), and the
  extra-modes row of `docs/feature-matrix.md`, HTML regenerated
  (15 docs current, 425 internal links verified).

Measured after: the new `mode_clock_shows_the_budget_in_panel_and_top_bar`
test pins Sprint `42.3s / 300s` and Time Attack `42.3s / 120s` in both
the side panel and the compact bar, no clock for Classic or Fright
Frenzy, hostile `mode_t` (NaN, infinities, -5.0) reading `0.0s / 300s`,
and sprint elapsed 999.9 and 1234.5 fitting the 26-column panel. The
PTY `live_resize_too_small_card_recovers_mid_play` test passes with
the budget token and still proves the frozen Sprint clock survives
the resize round trip. Full check green (653 tests, verify 19/19,
wasm byte-identical at 213,544 bytes, sha256 3c7e160a...fdb).

Ruled out: appending the budget to the side panel only and leaving
the compact MODE line elapsed-only (the shared helper fits the
56-column band at 30 cells worst realistic, so there is no width
reason to diverge). Tradeoff accepted, unchanged from before: in the
compact band a fright badge still takes the MODE row, hiding the
clock during a turn there (the side panel shows CLOCK and fright
together, and the compact band has only three rows).

## Done (2026-12-27 session): relish countdown in the desktop HUD

Probe before (temporary desktop pixel probe in a scratch test,
deleted after measuring; same render path as the render tests): a
ripe relish (value 5000) at timer 9.5 s versus 0.5 s produced
pixel-identical frames (0 differing px) at 1100x760 and at the
492x296 minimum, so the desktop HUD row showed the value only and
the 9.5 s expiry was invisible at every desktop size (the board
icon bobs but never fades); ripe versus none differed by 1376 px
(the value row plus the board icon). The browser phone strip has
drained this window since 2026-12-22, but no desktop surface
showed it. Fix, desktop layer only (no engine or wasm change):

- `crates/desktop/src/render.rs`: a `relish_line` helper returns
  `RELISH +1000 9.5S` style text while a relish is ripe: the tier
  value plus seconds left in tenths on the existing RELISH row, so
  the stack height is unchanged. The `+` form matches the terminal
  and browser badges and the desktop event ticker. Seconds left
  clamp to the tuning-table expiry (9.5 s); a non-finite or
  negative timer reads as 0, and no ripe relish returns no line.
- Docs: `docs/desktop.md` (the ripe-relish row) and the extra-modes
  row of `docs/feature-matrix.md`, HTML regenerated (15 docs
  current, 425 internal links verified).

Measured after (same pixel probe): fresh (9.5 s) versus dying
(0.5 s) frames differ by 44 px at both 1100x760 and 492x296, all
inside the HUD panel, and the tallest timed stack still puts its
lowest ink at row 268 at 296 px and row 328 at 365 px (hint bar
unchanged, clearance identical to the clock session's numbers).
The longest realistic line, `RELISH +5000 9.5S`, measures 202 px
at HUD scale 2 inside the 232 px panel. Two new render tests pin
the helper (ripe only, fresh/draining/zero tenths, hostile
NaN/infinite/negative timers reading 0, over-long timers clamping
to 9.5, every tuning tier fitting the panel) and the pixels (timer
paints inside the HUD panel only at full and minimum sizes, an
inactive timer paints nothing). The committed `tester_hud_floor`
suite still passes unchanged. Full check green (655 tests, verify
19/19, wasm byte-identical at 213,544 bytes, sha256
3c7e160a...fdb). One intermediate workspace recount flaked with a
single failure (the known parallel-load class noted above); the
reruns and the final full check are clean.

Ruled out: an extra HUD row for the countdown (the tallest stack
has about 1 px of slack at the 365 px switch, so a new row would
paint through the hint bar; the same row has 30 px of width slack
at the maximum tier instead); a fraction bar in place of seconds
(the desktop HUD speaks in text rows, and tenths match the CLOCK
row and answer how long is left directly). Tradeoff accepted: the
row now changes every 0.1 s while a relish is ripe, repainting only
the HUD digits; a hostile hand-set value wider than any engine
tier overflows the panel exactly as the old value-only row could
(frame text stays clip-safe).

Also considered this session (no change made): the phone relish
value (next step below) still has no text form that fits 320 px at
worst-case digits with margin, and the desktop countdown is a
timed signal with a zero-layout-cost home, so it ranked first.

## Done (2026-12-29 session): relish countdown in the terminal HUD

Probe before (cell counts from the `chrome.rs` formulas, confirmed
against a fresh game in the new test): a fresh game reads 448 dots
left of 449 pickups (the start crumb is already eaten), so the
compact dots prefix is 43 cells (`DOTS ` + 30 bar + ` 448/449`).
The side panel form `RELISH +5000` is 12 of 26 columns, and the
counted form `RELISH +5000 9.5s` is 17, so the panel had slack.
In the compact band at the 62x35 minimum (56 cells, pinned by the
existing compact test) the plain worst-tier badge totals 51 cells
and the counted form `  R+5000 9.5s` totals exactly 56: it fits
with zero slack at the shipped minimum, but the existing code
omits the whole badge when its segment does not fit, so a naive
append would lose the relish signal entirely in any narrower
band. Fix, terminal layer only (no engine or wasm change):

- `crates/terminal/src/chrome.rs`: a `relish_seconds` helper reads
  the engine timer clamped to the tuning-table expiry (9.5 s),
  with a non-finite or negative timer reading as 0, exactly like
  the desktop helper. `relish_line` returns `RELISH +1000 9.5s`
  style text for the side panel (lowercase `s` matches that
  panel's CLOCK row). The compact badge tries the counted form
  first and falls back to the old value-only form when only that
  fits, so the countdown can never push the badge out.
- Docs: `docs/terminal.md` (layout paragraph), the terminal
  sentence in `docs/desktop.md`, and the extra-modes row of
  `docs/feature-matrix.md`, HTML regenerated (15 docs, 3 written).

Measured after: the new
`relish_countdown_shows_in_panel_and_top_bar` test pins ripe-only
panel and badge forms (`RELISH +1000 9.5s`, `R+1000 9.5s`),
draining and zero tenths, hostile NaN/infinite/negative timers
reading 0.0s, over-long timers clamping to 9.5s, every tuning
tier fitting the 26-column panel, the worst tier (5000) fitting
the 56-cell minimum band at exactly 56 cells, the value-only
fallback in a 54-cell band (counted 56 does not fit, plain 51
does), and omission only when neither form fits (50 cells, the
pre-existing behaviour). First attempt caught a wrong probe
premise (fresh dots are 448, not 449); the cell counts are
unchanged because both readings are three digits. Full check
green (656 tests, verify 19/19, wasm byte-identical at 213,544
bytes, sha256 3c7e160a...fdb) and the terminal crate suites all
green.

Ruled out: a counted-only compact append (loses the badge at
54 cells where the plain form fits, measured above); dropping
the `s` to buy a cell (`9.5` next to a value reads as more
points, and the exact fit needs no saving); an extra side-panel
row (the row stack is clipped to the panel rect at paint time,
so a new row could push TUNE/VIDEO/hints off short panels; the
same-row form has 9 columns of slack). Tradeoff accepted: zero
slack in the minimum compact band, so any future widening of
the dots bar or pickup counts degrades that band to value-only
(badge kept, countdown lost) instead of losing the badge; and
the row changes every 0.1 s while a relish is ripe, repainting
only its own cells, as on desktop.

## Done (2026-12-30 session): relish countdown in the browser HUD badge

Probe before (headless Chrome CDP, candidate badge forms forced
synchronously at six sizes): the browser full HUD badge was the
last value-only relish surface (desktop 2026-12-27, terminal
2026-12-29, phone strip drain 2026-12-22; the strip is hidden at
wide widths and in short landscape, so those players had no
countdown at all). The counted form `RELISH +5000 9.5s` measures
165.5 px by 24.4 px one line, fitting the 208 px desktop HUD
content box (240 px aside) and the 212 px boxes at 568x320 and
844x390, and the 256 px-plus stacked-phone boxes. At 480x320 the
HUD aside is 176 px (152 px content), so the same form wrapped
to two lines (44.8 px tall) and pushed the HUD bottom to 322.8
of 320. Fix:

- Rust `mc_relish_seconds_left` (session method
  `relish_seconds_left`): the engine timer clamped to the
  tuning-table expiry (9.5 s), 0 while none waits or the timer
  is not finite, exactly like the desktop/terminal helpers, so
  the expiry constant stays in Rust and the strip fraction and
  badge seconds read the same timer. The wasm rebuilt with
  Rust 1.99.0: 213,829 bytes, sha256
  8aeee184...1a5d (docs updated in web/release/scoreboard/
  feature-matrix and releases.html, HTML regenerated).
- JS `updateHud` appends the seconds in tenths to the badge
  (`RELISH +1000 9.5s`, lowercase `s` matching the browser
  Clock row) behind a `typeof` guard like the mode clock, so a
  stale wasm keeps the value-only badge, with a JS-side
  finite/non-negative re-guard. CSS in the narrowest
  short-landscape breakpoint (max-width 560 px) shrinks
  `#hud-relish` to 0.7rem with `nowrap`: measured 133.8 px one
  line in the 152 px content box, so the counted badge never
  wraps there. The Help panel names the seconds too.
- Tests: a hostile-timer session test (NaN/infinities/negative
  read 0, over-long clamps to 9.5, inactive reads 0) plus route
  assertions beside the fraction (web crate 59 tests), node
  tester-regression wire contract, and browser-e2e ripe/drained
  badge assertions (parsed tenths agree with the export within
  one 4 Hz tick, drains with the window, one line inside the
  HUD) plus a forced worst-tier counted badge at 480x320.

Measured after: node on the shipped wasm: fresh seconds 9.4667
(frac 0.9965), 4.0251 after ten cycle legs (5.5 s, frac 0.4237),
0 while idle. Browser probe with the scoped shrink at 480x320:
badge 133.8x20.8, right edge 30.3 px inside the HUD, HUD bottom
298.8 of 320. Full check green (657 tests, verify 19/19, wasm
byte-identical at 213,829 bytes) and all five browser E2E suites
green (site-e2e 680 assertions), plus the node suites
(wasm-smoke, tester-regression, macos-case-audit 576 targets).

Ruled out by measurement: a nowrap-only badge at 480x320 (the
165.5 px form overflows the 152 px content box by 13.5 px); a
compact `R+5000 9.5s` form only at narrow widths (it fits, but
the shrink keeps the same full text at every width, and the
terminal compact fallback precedent is for cell bands with no
font scaling); deriving seconds in JS from the strip fraction
times 9.5 (duplicates the expiry constant on the wrong side of
the wire, the ruling from the mode-clock session). Tradeoff
accepted: the badge text now updates on the 4 Hz HUD tick
while a relish is ripe (tenths display, as on
desktop/terminal), and a stale wasm pair shows the old
value-only badge until rebuilt.

## Done (2026-12-31 session): mode clock rides the fright row in the compact terminal band

Probe before (temporary terminal test, deleted after measuring;
`top_bar` at the 62x35 minimum band width of 56 cells): a Time
Attack run at elapsed 42.3 s showed `MODE TIME-ATTACK 42.3s / 120s`
(29 cells) with no fright, but the row read `FRIGHT!` (7 cells)
early in a turn and `FRIGHT ` plus the 30-segment bar (37 cells)
in the flashing tail, with no clock anywhere in the band: the
fright badge takes the MODE row for the whole turn (up to 6 s of
the 120 s limit per sunseed at level 1), the tradeoff recorded in
the 2026-12-26 entry. Sprint opens no fright window (duration 0),
so Time Attack is the only engine producer; the side panel always
showed CLOCK and fright together. Fix, terminal layer only (no
engine or wasm change):

- `crates/terminal/src/chrome.rs`: `top_bar` appends the shared
  `mode_clock` elapsed/budget pair to the fright readout when the
  joined form fits `max_width` (`FRIGHT! 42.3s / 120s` early,
  20 cells; flashing bar plus pair 50 cells at 42.3 s elapsed and
  51 at the worst realistic 119.9 s, both inside the 56-cell
  minimum band). When only the fright form fits, the readout
  shows alone exactly as before, mirroring the compact relish
  fallback: the clock never costs the fright signal. Untimed
  modes run no clock and their rows are unchanged.
- Docs: `docs/terminal.md` (layout paragraph) and the extra-modes
  row of `docs/feature-matrix.md`, HTML regenerated (15 docs, 2
  written).

Measured after: the new
`mode_clock_rides_the_fright_row_in_the_compact_band` test pins
the early and flashing forms with their 30 segments intact, the
worst-elapsed flashing fit (51 cells), the reduced-flash flashing
fallback at the minimum band (44 cells alone at 42.3 s, where the
joined 57 cells would overflow), the exact fit at a short elapsed
(9.9 s joins to exactly 56 cells), the pair carried at a 62-cell
band, a forced-fright Sprint reading its par pair, a hostile NaN
elapsed reading `0.0s / 300s` through the shared guard, and
unchanged Classic/Frenzy fright rows. The committed
`tester_fright_badge` suite still passes unchanged (its forced
Sprint reduced-flash case lands in the fallback). Full check
green (658 tests, verify 19/19, wasm byte-identical at 213,829
bytes, sha256 8aeee184...1a5d).

Ruled out by measurement: appending the clock to the DOTS row
instead (the worst-tier counted relish badge already fills the
56-cell minimum band exactly, per the 2026-12-29 entry, so the
clock would trade against the relish signal there; row 3 is the
displaced row); restoring the full `MODE TIME-ATTACK` text beside
the badge (flashing readout 37 cells plus 25 for mode and pair is
62 cells, overflowing the minimum band in the tail); an
elapsed-only fallback for the reduced-flash flashing tail (fits
at 51 cells, but every other clock surface speaks the
elapsed/budget pair, and the tail is the final 1.5 s). Tradeoff
accepted: the MODE word itself still leaves the compact band
during a turn (static for the run, and clock presence signals the
timed mode; the side panel shows both), and in the narrowest
reduced-flash flashing tail the clock waits out that final 1.5 s
at most elapsed values, carried at wider bands and at short
elapsed values.

## Done (2027-01-01 session): fright countdown seconds in desktop HUD

Probe before (temporary desktop pixel probe in a scratch test,
deleted after measuring; same `render_play` path as the render
tests): early turn frames (fright_t 6.0 s vs 3.0 s, both before the
flashing tail) differed by 0 HUD-panel pixels at 1100x760 and at the
492x296 minimum (24 and 6 differing px overall, board animation
only), so the desktop HUD showed a static `FRIGHT!` badge for the
whole early turn and the remaining time became visible only in the
final 1.5 s tail (segment bar diff 420 panel px between 1.2 s and
0.5 s). Candidate lines measure 142 px for `FRIGHT! 6.0S`, 154 px
for the longest genuine window `FRIGHT! 24.0S` (level-1 frenzy:
6.0 s classic times the 4x multiplier, pinned in `modes.rs`), and
214 px for the widest label `THE TURN ENDS 1.5S`, all inside the
232 px panel. The engine sets `fright_t` and `fright_total` together
in `start_fright`, so the started window is the clamp. Fix, desktop
layer only (no engine or wasm change):

- `crates/desktop/src/render.rs`: a `fright_seconds` helper reads
  `fright_t` clamped to `fright_total` (non-finite or negative
  remaining time, or a window length that is not positive and
  finite, reads as 0), and `fright_line` appends the seconds in
  tenths to the existing fright rows: `FRIGHT! 6.0S` early and in
  the flashing flash-on phase, `THE TURN ENDS 1.5S` in the other
  flashing phases. The segment bar under the flashing label is
  unchanged, so the stack height and hint-bar clearances are
  unchanged.
- Docs: `docs/desktop.md` (Launch paragraph) and the extra-modes
  row of `docs/feature-matrix.md`, HTML regenerated (15 docs,
  2 written, 425 internal links verified).

Measured after (same pixel probe): early 6.0 s vs 3.0 s frames now
differ by 44 HUD-panel px at both sizes (board diffs unchanged at
24/6 px outside the panel), and flashing 1.2 s vs 0.5 s by 560 panel
px (was 420: segments plus digits). Two new render tests pin the
helper (fresh/draining/zero tenths, hostile NaN/infinite/negative
timers reading 0, over-long timers clamping to the started window,
hostile window lengths reading 0, longest genuine lines fitting
the panel) and the pixels (blank-HUD diffs only, inside the panel,
early and flashing at full and minimum sizes). The committed
`tester_hud_floor` suite and the tallest-stack clearance tests
pass unchanged (same rows, same stack height). Full check green
(660 tests, verify 19/19, wasm byte-identical at 213,829 bytes,
sha256 8aeee184...1a5d).

Ruled out: extending the segment bar over the whole turn (it would
need a second row in the early turn, and the tallest stack has
about 1 px of slack at the 365 px switch per the clock session;
the bar also encodes only the 1.5 s tail by design); clamping to a
new tuning-table maximum constant (the genuine window varies by
level and mode from 0 to 24 s, and `fright_total` is the
engine-owned length of the window actually running, so no new
constant and no engine change is needed). Tradeoff accepted: the
fright row now changes every 0.1 s while a turn runs (the flashing
tail already repaints its segments), and hostile hand-set state
with no valid started window reads `0.0S` on the badge row (the
badge itself still shows, since activation checks `fright_t`);
production always sets both fields together in `start_fright`.

## Done (2027-01-02 session): fright countdown seconds in terminal HUD

Probe before (temporary terminal test, deleted after measuring;
`fright_readout`/`top_bar`/`side_panel` at the 26-column panel and
56-cell compact band): early readouts at 6.0 s, 3.0 s, and the
level-1 frenzy 24.0 s were all identical `FRIGHT!` (7 cells) in both
surfaces, so the remaining turn was invisible until the final 1.5 s
segment meter joined. Candidate counted forms measure 13 cells for
the longest genuine early line (`FRIGHT! 24.0s`, inside the panel),
42 for the flashing readout with seconds between label and meter
(`FRIGHT 1.2s ` plus 30 segments), and 49 for the reduced-flash
banner (`THE TURN ENDS 1.2s ` plus 30), all inside the 56-cell band;
the flashing normal readout plus the worst realistic Time Attack
pair (` 119.9s / 120s` at a 1.5 s tail second) measures exactly 56.
The engine sets `fright_t` and `fright_total` together in
`start_fright`, so the started window is the clamp, exactly as the
desktop helper landed yesterday. Fix, terminal layer only (no
engine or wasm change):

- `crates/terminal/src/chrome.rs`: a `fright_seconds` helper reads
  `fright_t` clamped to `fright_total` (non-finite or negative
  remaining time, or a window length that is not positive and
  finite, reads as 0), mirroring the desktop helper, and
  `fright_readout` appends the seconds in tenths after the label
  with the panel's lowercase `s`: `FRIGHT! 6.0s` early,
  `FRIGHT 1.2s` plus the meter in the tail, and
  `THE TURN ENDS 1.2s` for reduced flash. Putting the seconds
  between label and meter keeps them on the label line when
  `fright_lines` wraps the panel meter beneath it (11 and 18 cells,
  meter still two 15-segment lines, so flashing stays three panel
  lines and early stays one). The compact clock ride-along keeps its
  fit-or-fallback rule on the joined counted readout.
- Docs: `docs/terminal.md` (layout paragraph), the extra-modes row
  of `docs/feature-matrix.md`, HTML regenerated (15 docs, 2 written).

Measured after: the new
`fright_countdown_shows_in_panel_and_top_bar` test pins fresh and
draining tenths in both surfaces, the frenzy 24.0 s line fitting
panel and band, the flashing panel wrap (label line carries the
seconds, 15+15 segments, line counts unchanged), hostile window
lengths reading 0.0s, over-long timers clamping to the started
window, a hostile timer painting no badge (an infinite timer is
active but reads 0.0s through the guard), and every line fitting
26/56. The updated `mode_clock_rides_the_fright_row` test pins the
early attack form `FRIGHT! 6.0s 42.3s / 120s` (25 cells), the worst
flashing form exactly filling the minimum band (56), the reduced
fallback at 56 at every elapsed (61 cells even at 9.9 s), and a
62-cell band carrying the pair at 9.9 s (61) and 42.3 s (exactly
62) with the fallback back at 119.9 s. The committed
`tester_fright_badge` suite is strengthened to the counted forms
for the early badge, both flashing labels, and the panel wrap. Full
check green (661 tests, verify 19/19, wasm byte-identical at 213,829
bytes, sha256 8aeee184243f5fc43d84e99c0d063e812bea0de20affc5e597dd103f53a11a5d).

Ruled out by measurement: seconds after the meter (the panel wrap
splits at the first segment glyph, so trailing seconds would be
chunked as meter characters on the last bar line instead of riding
the label); keeping the old short-elapsed reduced-tail fit by
dropping the tail seconds there (the tail second is always a
4-character form and the normal flashing worst case still fits
exactly, so only the reduced banner plus clock pair overflows);
an elapsed-only clock fallback in the reduced tail (every other
clock surface speaks the pair, and the counted readout alone now
carries the more urgent deadline there). Tradeoff accepted: the
fright row changes every 0.1 s while a turn runs (the tail already
repaints its segments), and in the narrowest reduced-flash tail the
clock pair no longer fits at any elapsed (before this session it
fit at short elapsed), so the countdown takes precedence over the
ride-along clock there while wider bands still carry both.

Also probed this session (no change made): the browser HUD badge
is still static (`FRIGHT!` / `THE TURN ENDS` text in
`web/maze-chase.js`) and the shipped wasm exports no fright
seconds-left, so the browser remains the last static-badge surface.

## Next steps

1. The same fright countdown seconds in the browser HUD badge.
   Measure first: it needs an exported seconds-left like the relish
   one (`mc_relish_seconds_left` precedent, clamped to the started
   window in Rust) and a width check at the narrowest landscape HUD
   (the 480x320 aside measured in the relish-badge session), plus a
   decision on whether the phone strip groove should drain over
   the whole turn instead of only the tail.
2. The relish value still lives only in the full HUD below the
   fold on short stacked phones (the countdown now drains in the
   strip). Measured text forms still do not fit 320 px at
   worst-case digits with margin (about 29 px of slack against
   46.0 px for "+5000" plus its gap; see above): revisit only
   with a form that fits beside Score/Wicks/Level with margin, a
   zero-layout encoding of the tier, or a strip spacing/label
   redesign that frees over 22 px without shrinking text.
3. Best, Mode and Tune also remain full-HUD only on short stacked
   phones, but they are static during a run, so they rank below
   the timed signals above.
4. Add levels with distinct layouts once the core loop feels right.
