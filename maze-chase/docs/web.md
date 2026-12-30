# Maze Chase: browser install and launch guide

Play the same engine in a browser tab: `maze-chase/index.html` drives the
`maze-chase-web` Rust crate compiled to WebAssembly, with keyboard plus
touch controls, DPR-aware canvas sizing, and WebAudio sound. No gameplay
logic lives in the page or the harness: the `.wasm` owns the session,
the scores table, settings state, and every board pixel; JavaScript maps
input, paints DOM, and synthesizes audio from the crate's data tables.

![Live browser gameplay: board mid-hunt with HUD](web-gameplay.png)

## Launch

The page must be served over http: browsers refuse `fetch()` of the
`.wasm` over `file://`, and the harness shows a styled error card (never
a blank page) when the engine cannot load.

```
# Inside maze-chase/ (serves the game at /index.html):
python3 -m http.server 8000   # Windows: python -m http.server 8000
# Open http://localhost:8000/index.html
```

On GitHub Pages the game opens directly at the project URL:
`maze-chase/index.html` is the playable page, and the site subpages carry
installation, downloads, compatibility, releases, and documentation. The
shipped artifact is
`maze-chase/web/maze-chase.wasm` (about 208 KiB / 213,829 bytes, zero
imports, fully
self-contained), built reproducibly (see below); `web/maze-chase.js` is
the harness (plain script, no bundler, no external resources, works
offline once served).

## Controls

Keyboard (remappable in Settings; arrows move DOM focus in menus,
Enter/Space activates the focused button):

| Key | Play | Menus |
|---|---|---|
| Arrows / WASD | Steer Rill | Move button focus |
| P or Esc | Pause | Back |
| M | Mute toggle | Mute toggle |
| Enter / Space | - | Activate focused button |

Menu shortcuts take precedence over remapped play actions: while a menu is
open, P/Esc always Back out and M always toggles mute, whatever those keys
are bound to in play. Leaving Settings cancels an armed key capture.

Touch: swipe on the board to steer (24 px deadzone, dominant axis
wins, so taps never turn Rill). Steering fires as soon as a drag crosses
the deadzone while the finger is still down, and each fired segment
re-anchors the drag, so one held drag can turn through a corner without
lifting; a final segment that itself crosses the deadzone still counts
when the finger lifts. An on-screen direction pad appears on
coarse pointers (or via "Toggle touch pad"); tapping a panel's primary
button activates it. In short landscape (viewport height at most
420 px and wider than tall) the pad stays hidden below the board and
swipe on the board is the steering control, unless the pad is toggled
on explicitly. There is no gamepad API on the web layer by design:
keyboard plus touch is the full control scheme (see the matrix).

## Screens

Title (Start, Help, Scores, Settings), Help, Scores (machine top-10
with rank/name/score/level), Settings (volumes, reduced flash, reduced motion, high contrast, theme,
difficulty, mute, key remap), Pause (Resume, Restart, Quit to title),
Game over (score/level/best, name entry when the run qualifies, Play
again). The canvas behind the panels shows the game board: the fresh
board on title, the frozen hunt on pause, the final board on game over.

## Audio

Sound starts on the first click, keypress, or touch (browser autoplay
policy; the harness unlocks the AudioContext on the first gesture). A
visible "Sound is asleep - tap to wake" chip sits at the top of the
title card until the context is running and retires after that first
gesture, so a blocked context is never silent without an affordance.
Every cue the engine emits is synthesized from the audio crate's own
data: layered
SFX recipes (voice, start/end frequency, length, delay, gain, and crumb
variation) with pitch doubling per warden chain, and the five original
multi-track tunes (title and fright loops plus death/clear/game-over
stings) at the shared 108 BPM tempo with swung eighths. Track lanes
schedule the lead, counterline, and accents independently. Music
defaults to 60 percent and SFX to 80 percent; gain changes fade over
120 ms. Master/music/SFX sliders and mute persist; if WebAudio is absent
the game plays silent with a note in the HUD.

## Settings and scores

Both persist in `localStorage` (`maze-chase-settings` holds the exact
config blob the native layers write to disk; `maze-chase-scores` holds
the table rows). Corrupt blobs are ignored with Rust defaults kept, and
private browsing simply does not persist. The name entry caps at 12
characters and falls back to "Rill" when blank.

Key remap policy differs from desktop in one documented way: the shared
config rejects duplicate bindings, and every hardware key is bound by
default, so the web layer *moves* a taken key from its previous owner
(which keeps its remaining twins) instead of rejecting the bind. The
move is refused only when the previous owner would be left keyless. The
settings panel always shows the live Rust-side bindings.

## Canvas and resize

The board renders at the terminal bitmap density (224 by 248 logical
pixels, identical composition: walls, crumbs, sunseed pulse, relish
bob, fright masks with flash staging, eye pairs, chomp and death
clips), scaled fractionally (nearest neighbor) to fill the canvas
backing store while preserving the board aspect, letterboxed only
when the canvas aspect itself differs. The backing store tracks CSS
size times DPR (capped at 2), and the CSS size follows the portrait
board aspect: width-driven from the stage, then capped by the
viewport height left below the sticky header once the touch-pad
block (when shown) is reserved, and on stacked narrow layouts by the
HUD block too while the board would stay at least 340 px tall. On
viewports too short for that budget the page scrolls instead of
shrinking the board below readability, and very small canvases
shrink the whole board rather than clipping it. Short landscape
(height at most 420 px, wider than tall) is the exception: the
header compresses to one row and the stage lays the board beside
the HUD, with the board height capped to the viewport below the
header (no pad or HUD reserve, no minimum-height floor), so the
whole maze and the score stay on screen at the cost of a smaller
board. On stacked narrow layouts (width at most 760 px, except short
landscape) a compact score strip above the board shows the score,
wicks, and level, because the full HUD below the board can fall
below the fold on short phones; canvas sizing reserves the strip
height in the same cap, so the board stays wholly visible where the
budget allows and never below the 240 px floor (on the shortest
viewports the page scrolls past the board bottom as before, but the
strip and score stay at the top). Under the score line the strip
carries a fixed groove row (always laid out, so the board never
resizes in play) with two tracks side by side: the left track is
pickups progress, filling in the full HUD completion bar colour as
crumbs and sunseeds are cleared, and the right track is the fright
groove. While a sunseed turn runs the strip tints to the fright
badge colours, both fills turn dark, the fright fill sits full, and
it drains across the final 1.5 s tail with the same countdown as the
full HUD segment meter, so level progress, the turn, and its ending
stay visible on short phones without scrolling. While a bonus relish
is ripe the strip also carries a teal inset ring around its edge (the
relish badge colour), set on the same HUD tick from the same engine
flag as the full HUD relish badge: a shadow takes no layout space, so
the ring never resizes the strip or the board, it stays readable on
the fright tint when both run at once, and the ripe value itself stays
in the full HUD badge below the board, which also shows the seconds
left in tenths beside the value (`RELISH +1000 9.5s` form, from the
bridge export `mc_relish_seconds_left`, clamped to the 9.5 s engine
window so the expiry constant stays in the tuning table and a stale
wasm keeps the value-only badge): that badge is the countdown a
wide-screen or short-landscape player sees, where the strip is
hidden, and in the narrowest short-landscape HUD it shrinks to stay
on one line. While a relish is ripe and no
turn is running, the right groove track drains in the relish teal by
the fraction of the ripe window left, exported by the bridge
(`mc_relish_window_left`, so the 9.5 s expiry constant stays in the
engine tuning table): the track is always laid out, so the drain
never resizes the strip or the board either, and while a turn runs
the track keeps its fright duty (dark fill on the tint) with the ring
still marking the relish. In the timed modes the full HUD also gains
a Clock row: elapsed seconds in tenths against the exported budget
(`mc_mode_elapsed` / `mc_mode_limit`, so the 120 s time-up limit and
the 300 s sprint par stay in the engine tuning table), hidden in
untimed modes. On the strip the same right track then rises in pale
ink by elapsed/budget while no turn or ripe relish owns it (fright
first, then the relish countdown, then the clock), so the budget
stays visible above the board on short phones with the strip and
board sizes unchanged; the exact seconds ride in the full HUD row
below the board. The strip is visual only
(`aria-hidden`): the full HUD carries the same values for assistive
technology. HUD text (score,
best, wicks, level, mode, clock in timed modes, pickups with a completion bar, tune,
fright/relish badges) is DOM, updated at 4 Hz; frame diagnostics
stay hidden until enabled in Settings.

Two honest display notes, both engine-faithful, not harness bugs: a
fresh board reads Pickups 448/449 with Score 10 because Rill's spawn crumb is
eaten at construction (the engine banks the 10 silently, event-free);
and the fresh board behind the title panel is a real engine game, so
the HUD previews that state until you press Start.

## Verification

- `cargo test -p maze-chase-web`: 59 tests (board composition and
  determinism, canvas fit/blit math, keyboard/touch mapping, rebind
  steal rules, score table, cue/SFX/tune routing, session flow,
  hostile bridge probes, engine-clock sampling, reduced-motion floater
  stripping).
- Node instantiation of the release `.wasm`: zero imports, scoring
  through the real ABI, bit-identical frames across instances, audio
  tables resolving from crate data.
- Headless-chromium E2E over CDP against the served page: boot with
  zero console errors, title visible with no focus scroll, canvas
  paints varied pixels, real button click starts play, real ArrowUp
  keypresses score, P pauses and Resume returns, touch steering fires
  mid-drag before touchend and re-anchors through a held L-drag, mobile
  viewport (390 by 844) shows the board near the
  top, the unlock chip fully on-screen and hit-testable at
  390x844 and 320x480, and the short-landscape (568x320, 480x320,
  844x390) board and HUD score fully inside the viewport with swipe
  steering and the forced touch pad both working, and the stacked-phone
  score strip (390x844, 375x667, 320x568, 320x480) fully inside the
  viewport, mirroring the full HUD score, wicks, and level above a
  wholly visible board and hidden again on desktop and short
  landscape, and the strip groove row (pickups fill mirroring the
  full HUD completion bar beside the fright groove, tint plus full
  fill in the early turn window, draining fill in the tail, strip
  and board sizes unchanged when the turn starts or progress
  advances, worst-case digits fitting at 320 px, and the teal relish
  ring lit by a deterministic ripe-relish drive that agrees with the
  full HUD relish badge, fitting worst-case digits beside the fright
  tint with strip and board sizes unchanged, and the teal countdown
  drain in the right groove mirroring the exported ripe-window
  fraction and draining over further cycle legs with strip and board
  sizes unchanged, and the full HUD relish badge carrying the exported
  seconds left in tenths beside the value, agreeing with the seconds
  export at the ripe and drained samples, draining as the window
  closes, and staying on one line inside the HUD at 480x320, and the
  mode clock under deterministic sprint and
  time-attack resets (the full HUD Clock row reading elapsed against
  the 300 s par and 120 s limit in agreement with the exports, the
  strip fill rising in ink by elapsed/budget and advancing with play,
  untimed classic hiding both, strip and board sizes unchanged)). A boot-gate E2E
  serves hand-built stale modules
  through a page-level `fetch` override and proves an ABI version skew
  plus a missing export from each first-frame group (fright, HUD flash,
  reduced-motion/high-contrast settings, theme, difficulty) lands on the
  error card instead of Ready. Rerun any time from `maze-chase/` with
  `node web/e2e/wasm-smoke.js` for the instantiation suite and
  `web/e2e/run-browser-e2e.sh` for the five Chrome/CDP suites (a fresh
  browser, profile, and debug port per suite; it starts its own static
  server and prints the server URL plus each suite's CDP port and
  profile, see `web/e2e/README.md`). The
  site harness also runs unchanged against the deployed Pages preview
  base URL, where it crawls every subpage and rendered doc for broken
  links and verifies the game-first boot at 390 by 844.

## Troubleshooting

- Error card "Could not load the game engine": you opened `index.html` from disk. Serve the directory over http (above) and reload.
- "Version mismatch": the page and the `.wasm` disagree. Rebuild the
  crate (below) so `web/maze-chase.wasm` matches `web/maze-chase.js`.
- Silent audio: the browser blocked the context (tap the "Sound is
  asleep - tap to wake" chip in the title card), or volumes are at zero
  in Settings.
- Tiny board on a huge monitor: the canvas follows its container up to
  DPR 2; widen the window and it re-fits.
- Lost scores after clearing browser data: expected; the table lives in
  `localStorage`, cleared with site data.

## Reproducible builds

Stock stable Rust, no `wasm-bindgen`, no extra tooling: the `.wasm`
is byte-reproducible from a clean checkout with the recorded toolchain.

From the repository root:

```sh
cd maze-chase
rustup target add wasm32-unknown-unknown
cargo build --release --locked --target wasm32-unknown-unknown -p maze-chase-web
cp target/wasm32-unknown-unknown/release/maze_chase_web.wasm web/maze-chase.wasm
```

The committed `web/maze-chase.wasm` is that exact artifact: 213,829
bytes, sha256
`8aeee184243f5fc43d84e99c0d063e812bea0de20affc5e597dd103f53a11a5d`,
built with Rust 1.99.0 (rustc commit
`b940084d7eb6a299eb4bfeb8e34901bc051e7ac4`, embedded in the artifact);
a second clean build reproduces the same bytes, while a different
stable release may not. The bridge ABI version (`mc_version() == 3`)
gates the harness: mismatched pairs fail loudly on the error card
instead of misbehaving.
