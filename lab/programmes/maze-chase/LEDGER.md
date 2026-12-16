# Maze Chase ledger

One entry per experiment, newest last. Written by the lab harness; do not edit by hand.

## e0001 · 2026-12-13 18:11 UTC · accepted

**Make the browser board fill the canvas on phones**

- Hypothesis: The worst first-minute problem on a phone is board readability: the canvas aspect (width x 0.72) mismatched the portrait 224x248 board and whole-pixel integer scaling left the board at 224 CSS px wide on a 390 px phone. Giving the canvas the board aspect and scaling fractionally to fill it will make tiles about 1.6x larger linearly with no gameplay change.
- Change: Web layer only: fractional nearest-neighbor fit in crates/web/src/video.rs (fit_canvas/blit_scaled, fixed-point stepping, whole-board shrink on tiny canvases), portrait-aspect viewport-capped canvas sizing in web/maze-chase.js sizeCanvas (stage-width source in stacked layout, touch-pad and conditional HUD reserves, scroll fallback under a 240px budget), removal of the CSS 280px canvas minimums in 
- Next: Steer on touchmove instead of touchend: fire mc_swipe once a canvas drag passes the 24px deadzone and re-anchor, so held swipes steer continuously; prove direction change before touchend in the CDP touch E2E.
- Critic: Accepted: web-layer-only change (fractional fit in crates/web/src/video.rs, portrait viewport-capped sizing in web/maze-chase.js, CSS 280px floors removed, wasm rebuilt). Independently verified locally: web crate 54 tests pass (fit expectations spot-checked: 800x600 now 542x600 at offset 129,0; 100x
- Commit: 9482ddc8f
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/49142681851

## e0002 · 2026-12-16 20:38 UTC · accepted

**Fire swipe steering on touchmove with re-anchoring**

- Hypothesis: Steering only on touchend makes held-drag turns impossible without lifting and adds lift latency to every turn; firing on touchmove past the 24px deadzone and re-anchoring each segment will steer mid-drag and let one held drag turn through corners with no engine or deadzone change.
- Change: web/maze-chase.js: added onTouchMove (fires mc_swipe past 24px, re-anchors, marks drag swiped), touchend only fires a leftover deadzone-crossing segment and never taps or refires a steered drag, touchcancel clears state, taps and slow end-only flicks keep the old path; added capped window.__mcSwipeLog seam. browser-e2e.js asserts the log before touchend (diagonal flick and held L-drag) and no refi
- Next: Landscape-specific canvas cap for short landscape viewports (568x320, 667x375): cap board height to viewport minus header so the whole maze stays visible without mid-play scrolling, measured by canvas bbox and touch-pad visibility in browser-e2e.js at those sizes.
- Critic: Accepted: web-layer-only change (onTouchMove fires mc_swipe past the 24px deadzone and re-anchors, touchend fires only a leftover deadzone segment for an already-steered drag and never taps it, touchcancel clears state, capped __mcSwipeLog seam; E2E and docs updated, no Rust touched). Independently 
- Commit: 592d1cd60
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/49895312623
