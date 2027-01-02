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

## e0003 · 2026-12-17 17:33 UTC · accepted

**Show whole board and HUD in short landscape viewports**

- Hypothesis: In short landscape the bottom of the portrait maze is off-screen (only 28% of board height visible at 568x320 in a headless probe), so a landscape cap plus row layout will trade tile size for a fully visible maze and score without scrolling. Compressing the header to one row and placing the HUD beside the board should recover most of the lost height.
- Change: Web layer only: short-landscape CSS in index.html (max-height 420px and landscape: one-row header, board beside HUD, pad hidden behind swipe but still shown when forced), sizeCanvas cap to viewport-minus-header with no pad/HUD reserve or 240px floor in web/maze-chase.js, new browser-e2e landscape surface section, docs/web.md plus regenerated web.html, e2e README, notes. No Rust changed, wasm byte-
- Next: Compact score strip above the board on short stacked portrait layouts (375x667, 320x568), where the HUD still sits below the fold while the board stays large.
- Critic: Accepted: web-layer-only change (short-landscape CSS in index.html, sizeCanvas cap skipping pad/HUD reserves and the 240px floor in web/maze-chase.js, new browser-e2e landscape section, docs and notes updated; no Rust touched, wasm sha256 e7f43405...c9cb at 212,732 bytes matches the harness rebuild 
- Commit: dcf762892
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50110979158

## e0004 · 2026-12-18 17:02 UTC · accepted

**Show score strip above board on stacked phones**

- Hypothesis: On short stacked phones the full HUD falls below the fold, so score and wicks are invisible during play. A compact one-line score strip above the board, reserved in the existing canvas size cap, will keep score, wicks, and level visible with the whole board visible and no gameplay or Rust change.
- Change: Web layer only: added an aria-hidden #mini-hud strip (Score/Wicks/Level) above the canvas in maze-chase/index.html, shown at width at most 760px and hidden on desktop and in short landscape; sizeCanvas in web/maze-chase.js reserves its measured height in the cap, and updateHud mirrors the three values on the same tick as the full HUD. New browser-e2e section asserts visibility, hit-testing, value 
- Next: Surface fright state in the strip with a fixed-height slot so short stacked phones show the fright countdown above the board, then add levels with distinct layouts.
- Critic: Accepted: web-layer-only change (aria-hidden #mini-hud strip in index.html shown at width at most 760px and hidden on desktop and short landscape, sizeCanvas reserve of its measured height plus margin in maze-chase/web/maze-chase.js, updateHud mirroring score/wicks/level on the same tick, new browse
- Commit: 8d0289122
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50341821272

## e0005 · 2026-12-19 16:10 UTC · accepted

**Show fright turn in the phone score strip**

- Hypothesis: On short stacked phones the fright badge and countdown sit in the full HUD below the fold, so a player who grabs a sunseed cannot tell the hunt is turned or ending without scrolling. A fixed-height fright groove in the score strip above the board (tinted strip and full fill early, draining in the tail) will make the turn visible on phones with no board resize when the turn starts and no clipping a
- Change: Web layer only: added an always-laid-out 5px fright groove under the mini-hud score line in maze-chase/index.html; updateHud in maze-chase/web/maze-chase.js mirrors the existing fright state on the same 4Hz tick (badge-colour tint for the whole turn, fill 100% early, segments/30 drain in the tail). Extended browser-e2e.js fright and stacked-strip sections, updated docs/web.md (html regenerated) an
- Next: Bring the relish value (and possibly the pickups bar) into the strip for stacked phones, in a compact form that still fits worst-case digits at 320px beside Score/Wicks/Level and the fright groove.
- Critic: Accepted: web-layer-only change (always-laid-out 5px fright groove plus tint in maze-chase/index.html, updateHud mirroring existing fright segments in maze-chase/web/maze-chase.js, strengthened browser-e2e assertions, docs regenerated; no Rust touched). Independently verified locally: browser-e2e.js
- Commit: 7acf78c15
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50507675275

## e0006 · 2026-12-20 16:29 UTC · accepted

**Show pickups progress in phone score strip**

- Hypothesis: On short stacked phones the pickups count and completion bar sit below the fold, so sharing the existing strip groove row with a pickups track will show level progress during play with no strip or board resize.
- Change: Strip groove row now holds two tracks: pickups progress (left, accent fill matching the full HUD bar) beside the fright groove (right). updateHud writes the same cleared percentage to both fills on one tick. E2E assertions, docs, and notes updated; no Rust changed.
- Next: Put a relish value in the strip once a form fits 320px at worst-case digits with margin (shortest measured forms overflow by 10-22px), or add distinct level layouts.
- Critic: Accepted: web-layer-only change (groove row with pickups track left of fright in maze-chase/index.html, updateHud computing cleared*100/total once from engine dots left/total and writing the identical string to full-HUD and strip fills in web/maze-chase.js, strengthened browser-e2e assertions, docs 
- Commit: 70b5e1273
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50648396028

## e0007 · 2026-12-21 21:47 UTC · accepted

**Ring the phone score strip for a ripe relish**

- Hypothesis: On short stacked phones a ripe relish (9.5 s window) had no signal above the board, because its badge sits in the full HUD below the fold and every text form wraps the strip at 320 px worst-case digits. A teal inset ring in the relish badge colour, toggled from the same engine flag as the full HUD badge, will show the ripe state in peripheral view with zero layout change, alone or under the fright
- Change: Web layer only: #mini-hud.relish inset 2px teal ring in index.html, ring toggled in updateHud from mc_relish_active beside the full HUD relish badge in web/maze-chase.js, Help text names the ring, deterministic ripe-relish drive plus worst-case ring assertions in browser-e2e.js, docs updated and regenerated. No Rust touched.
- Next: Show the relish value or a countdown in the strip only in a form that fits 320 px worst-case digits with margin (measured: 5k fits by 0.1 px, +5k wraps the strip to 62.8 px), for example a bridge-exported countdown in a zero-layout form; after that, Best/Mode/Tune still sit only in the full HUD on short phones.
- Critic: Accepted: web-layer-only change (teal inset ring CSS in maze-chase/index.html, updateHud toggling relish from mc_relish_active on the same tick as the full HUD badge in maze-chase/web/maze-chase.js, strengthened browser-e2e assertions, docs regenerated; no Rust touched). Independently verified local
- Commit: 5a380e72c
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50889484198

## e0008 · 2026-12-22 18:20 UTC · accepted

**Drain ripe-relish countdown in phone strip groove**

- Hypothesis: On short stacked phones a ripe relish (9.5 s window) had only a presence ring in the strip above the board, because its badge sits in the full HUD below the fold and no timer is exported. Draining the always-laid-out right groove track in teal by a bridge-exported remaining fraction will show expiry urgency with zero layout change, and the fright tint keeps priority on that track while a turn runs
- Change: Rust bridge export mc_relish_window_left (session fraction of the ripe window, clamped, 0 when idle) with session route and bridge tests; web/maze-chase.js updateHud settles the right groove duty in one place (fright duty while a turn runs, teal countdown drain when ripe with no turn); index.html relish-count CSS placed before the fright fill rules so fright wins the equal-specificity tie, plus He
- Next: Show the relish value in the strip in a zero-layout form or via a spacing redesign that frees over 22 px at 320 px worst-case digits (measured slack about 29 px against 46.0 px for +5000 plus gap), and consider a bridge-exported mode clock for Sprint/Time Attack, which neither the browser nor desktop HUD shows today.
- Critic: Accepted: mc_relish_window_left is a small clamped, finite-guarded read of the engine relish timer (RELISH_EXPIRE_S stays in tuning), and updateHud settles the right groove track in one place with fright priority and JS-side clamping, backed by CSS order in index.html. Independently verified locally
- Commit: 219d71baa
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51129780331

## e0009 · 2026-12-23 11:36 UTC · accepted

**Show mode clock in browser HUD and phone strip**

- Hypothesis: A timed-mode player in the browser cannot see the budget they play against (Sprint par or Time Attack limit), so an exported elapsed/budget pair shown as a HUD Clock row plus a zero-layout strip groove fill will make the budget visible at every width with no board resize.
- Change: Rust bridge exports mc_mode_elapsed and mc_mode_limit from the engine tuning table (wasm rebuilt, 213544 bytes, sha256 3c7e160aace9a4c4184b1351c28e146922b61d9bcd477cc75191b37af6286fdb); the browser HUD gains a Clock row hidden in untimed modes, and on phones the strip right groove rises in ink by elapsed/budget behind fright and relish-countdown duty; E2E, node regression, docs and notes updated.
- Next: Give the desktop GUI HUD the same elapsed/budget clock (it has none today), mirroring the terminal CLOCK row.
- Critic: Accepted: mc_mode_elapsed/mc_mode_limit read engine mode_t and the tuning-table budgets actually used for time-up (120s) and sprint spare bonus (300s), finite/clamped in Rust and re-guarded in JS, with no JS-side constants, no engine change, and no test weakened (badge and worst-case assertions stre
- Commit: fadcd9257
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51304863145

## e0010 · 2026-12-24 17:55 UTC · rejected-check

**Show mode clock in desktop HUD**

- Hypothesis: A Sprint or Time Attack player on desktop cannot see the budget they play against, because the desktop HUD shows MODE but no clock; adding a CLOCK row under MODE, reading elapsed tenths against the tuning-table budget, will make the par and time-up limit visible at every play size without moving the 365 px full-stack switch or changing untimed frames.
- Change: Desktop render only (crates/desktop/src/render.rs): a guarded mode_clock helper formats CLOCK elapsed/budget from mode_t and the tuning constants (120 s time attack, 300 s sprint par, none untimed, hostile elapsed reads as 0), painted under MODE at compact and full sizes; timed full stacks tighten the row step from 22 px to 19 px so the tallest stack still clears the hint bar at the 365 px switch.
- Next: The terminal CLOCK line shows elapsed only: appending the tuning budget there (as web and desktop now show) would make the terminal the last layer hiding the par/time-up limit, subject to compact bar width and the CLOCK-token tester parsers.
- Attempt kept on branch `lab/attempts/maze-chase/20261224-1746`
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51637311283

## e0011 · 2026-12-25 10:45 UTC · accepted

**Show mode clock in desktop HUD**

- Hypothesis: A Sprint or Time Attack player on desktop cannot see the budget they play against because the desktop HUD shows MODE but no clock; a CLOCK row under MODE reading elapsed tenths against the tuning-table budget will make the par and time-up limit visible at every play size without moving the 365 px full-stack switch or changing untimed frames.
- Change: Desktop render only (crates/desktop/src/render.rs): a guarded mode_clock helper formats CLOCK elapsed/budget from mode_t and the tuning constants (120 s time attack, 300 s sprint par, none untimed, hostile elapsed reads as 0), painted under MODE at compact and full sizes; timed full stacks tighten the row step from 22 px to 19 px so the tallest stack still clears the hint bar at the 365 px switch.
- Next: Append the tuning budget to the terminal CLOCK line (side panel and compact top bar in crates/terminal/src/chrome.rs), which today shows elapsed only, subject to compact bar width and the CLOCK-token tester parsers.
- Critic: Accepted: desktop-layer-only CLOCK row under MODE in render.rs, reading mode_t against tuning::TIME_ATTACK_S (120s, the engine time-up limit in game.rs) and tuning::SPRINT_PAR_S (300s, the spare-bonus par), with non-finite/negative elapsed guarded to 0 and untimed modes unchanged (step 6, classic fr
- Commit: f11c5b17a
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51771579537

## e0012 · 2026-12-26 17:00 UTC · accepted

**Show mode clock budget in terminal HUD**

- Hypothesis: A Sprint or Time Attack player in the terminal cannot see the budget they play against because CLOCK shows elapsed only; showing elapsed tenths against the tuning-table budget in both terminal surfaces will make the par and time-up limit visible at every terminal size with no layout change.
- Change: Terminal layer only: mode_clock in crates/terminal/src/chrome.rs now returns elapsed/budget from the tuning constants (120 s time-attack limit, 300 s sprint par), guarded so non-finite or negative elapsed reads as 0, and feeds both the side-panel CLOCK row and the compact MODE line. The PTY e2e clock parser now requires the full budget token, and terminal/desktop/feature-matrix docs were regenerat
- Next: Surface the ripe relish value on short stacked phones, where it still lives only in the full HUD below the fold: revisit only with a text form that fits beside Score/Wicks/Level at 320 px worst-case digits with margin, a zero-layout tier encoding, or a strip spacing redesign that frees over 22 px without shrinking text.
- Critic: Accepted: terminal-only elapsed/budget clock. mode_clock in chrome.rs reads tuning::TIME_ATTACK_S (120s, the engine time-up limit in game.rs) and tuning::SPRINT_PAR_S (300s, the sprint spare-bonus par), guards non-finite/negative elapsed to 0 exactly like the desktop helper, and leaves untimed modes
- Commit: 832e1b94c
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51978251639

## e0013 · 2026-12-27 17:35 UTC · accepted

**Show relish countdown in desktop HUD**

- Hypothesis: A desktop player with a ripe relish cannot see its 9.5 s expiry approaching because the HUD row shows the value only (browser phones drain the window in the strip groove since 2026-12-22), so appending clamped tenths to the same RELISH row will make the deadline visible at every desktop size with no extra row, no stack-height change, and no engine or wasm change.
- Change: Desktop layer only: added relish_line in crates/desktop/src/render.rs returning 'RELISH +value tenthsS' while a relish is ripe (seconds left clamped to tuning::RELISH_EXPIRE_S, non-finite/negative reads 0, the + form matching the terminal/browser badges and the desktop ticker) and painted it on the existing RELISH row; added two render tests pinning the helper (ripe-only, hostile timers, every tie
- Next: Show the same relish countdown in the terminal side panel, measuring the compact top-bar fit first so the conditional R+value segment is not pushed out at the 62x35 minimum.
- Critic: Accepted: desktop-only relish countdown on the existing RELISH row in render.rs, reading live engine state (relish.timer is seconds until expiry in engine relish.rs) clamped to tuning::RELISH_EXPIRE_S (9.5s) with non-finite/negative guarded to 0 and the + form matching terminal/browser/ticker badges
- Commit: 9932fe944
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52144539415

## e0014 · 2026-12-29 11:09 UTC · accepted

**Show relish countdown in terminal HUD**

- Hypothesis: A terminal player with a ripe relish cannot see its 9.5 s expiry because the side panel shows RELISH +value only and the compact badge R+value only, so appending clamped tenths to the same rows will make the deadline visible at every terminal size with no layout change.
- Change: Terminal layer only in crates/terminal/src/chrome.rs: relish_seconds clamps the engine timer to the tuning expiry (9.5 s) with non-finite or negative values reading 0; the side panel RELISH row and the compact R+ badge append tenths (RELISH +1000 9.5s, R+1000 9.5s); the compact badge falls back to the value-only form when the counted form does not fit, so the countdown can never push the badge out
- Next: Browser full-HUD relish badge at wide widths is the last value-only badge (the phone strip drain is hidden on desktop): measure a tenths form there, likely a Rust seconds export plus a wasm rebuild.
- Critic: Accepted: terminal-only relish countdown in chrome.rs (relish_seconds clamps the live engine timer to tuning::RELISH_EXPIRE_S 9.5s with non-finite/negative guarded to 0, matching the desktop helper; side panel RELISH +value 9.5s form and compact R+ badge with value-only fallback so the countdown can
- Commit: a10a6bd45
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52506187941

## e0015 · 2026-12-30 10:58 UTC · accepted

**Show relish countdown in browser HUD badge**

- Hypothesis: A wide-screen or short-landscape browser player cannot see a ripe relish expiry (the strip drain is phone-only and the full HUD badge showed the value only), so appending the exported seconds left in tenths to the existing badge will make the 9.5 s deadline visible at every browser width with no layout change outside the narrowest landscape HUD.
- Change: New clamped mc_relish_seconds_left bridge export (engine timer clamped to the tuning expiry, hostile values guarded), JS badge form RELISH +value 9.5s behind a typeof fallback, scoped badge shrink in the 176px landscape HUD, wasm rebuilt (213,829 bytes), docs and tests updated.
- Next: Encode the relish tier value above the board on short stacked phones (zero-layout or a strip redesign freeing over 22px at 320px worst-case digits), then distinct level layouts.
- Critic: Accepted: mc_relish_seconds_left is a small read of the live engine timer clamped to tuning::RELISH_EXPIRE_S (9.5s) with inactive/non-finite guarded to 0, matching the desktop and terminal helpers, and production JS contains no 9.5 constant (no matches in web/maze-chase.js) with a typeof fallback pl
- Commit: 345fcd88c
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52733949071

## e0016 · 2026-12-31 11:06 UTC · accepted

**Show mode clock on compact terminal fright row**

- Hypothesis: A Time Attack player in a narrow terminal loses the 120 s budget for the whole sunseed turn because the fright badge takes the MODE row in the three-row compact band; appending the elapsed/budget pair to that fright row when the band fits will keep the budget visible during the turn with no layout change.
- Change: Terminal chrome only: top_bar appends the shared mode_clock pair to the fright readout when the joined form fits max_width, falling back to the fright readout alone when it does not. Added mode_clock_rides_the_fright_row_in_the_compact_band tests and updated docs/terminal.md and docs/feature-matrix.md (HTML regenerated, 15 docs, 2 written). No engine or wasm change.
- Next: The relish value still lives only in the full browser HUD below the fold on short stacked phones; revisit only with a form that fits beside Score/Wicks/Level with margin or a zero-layout tier encoding.
- Critic: Accepted: terminal-only change in chrome.rs top_bar appends the shared mode_clock elapsed/budget pair (tuning budgets 120s/300s, non-finite elapsed guarded to 0) to the fright readout only when the joined char count fits max_width, so the fright signal is never truncated or displaced and untimed mod
- Commit: c58892af7
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52952234428

## e0017 · 2027-01-01 11:15 UTC · accepted

**Show fright countdown seconds in desktop HUD**

- Hypothesis: A desktop player hunting wardens cannot see how much fright turn remains until the final 1.5 s flashing tail, because the early HUD badge is static text. Appending the seconds left in tenths to the existing FRIGHT!/THE TURN ENDS rows will make the deadline visible at every desktop size with no extra row and no stack-height change.
- Change: Desktop layer only (crates/desktop/src/render.rs): new fright_seconds/fright_line helpers append clamped tenths (fright_t clamped to the fright_total window that started the turn, hostile values read 0) to the existing fright badge rows, early and flashing; segment bar unchanged. Two new render tests, docs/desktop.md and feature-matrix updated with HTML regenerated. No engine or wasm change.
- Next: Add the same fright seconds-left to the terminal HUD (side panel and compact badge, measuring combined fit with the Time Attack clock pair on the compact fright row at the 56-cell minimum band) and then the browser HUD badge behind a new exported seconds-left like the relish one.
- Critic: Accepted: desktop-only fright countdown appends clamped tenths (fright_t clamped to fright_total, correctly read from Wardens::start_fright which sets both fields together, with the 24s frenzy maximum pinned in modes.rs) to the existing FRIGHT!/THE TURN ENDS rows, so no new row, stack-height change,
- Commit: 8832d918f
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53129823744

## e0018 · 2027-01-02 10:33 UTC · accepted

**Show fright countdown seconds in terminal HUD**

- Hypothesis: A terminal player hunting wardens cannot see how much fright turn remains until the final 1.5 s flashing tail, because the early HUD badge is static text in both the side panel and the compact band; appending the seconds left in tenths to the existing fright labels will make the deadline visible at every terminal size with no extra row and no layout change, mirroring the desktop countdown landed o
- Change: Terminal layer only (crates/terminal/src/chrome.rs): a fright_seconds helper clamps fright_t to the started window fright_total with hostile values reading 0, and fright_readout now renders FRIGHT! 6.0s early, FRIGHT 1.2s plus the 30-segment meter in the tail, and THE TURN ENDS 1.2s for reduced flash, with seconds between label and meter so the side panel wrap keeps them on the label line; docs up
- Next: Add the same fright countdown seconds to the browser HUD badge, with an exported seconds-left like mc_relish_seconds_left clamped to the started window in Rust, a width check at the narrowest landscape HUD, and a decision on whether the phone strip groove should drain over the whole turn instead of only the tail.
- Critic: Accepted: terminal-only fright countdown in chrome.rs mirrors the desktop fright_seconds helper exactly (fright_t clamped to fright_total, which start_fright sets together with the timer; non-finite or non-positive hostile values read as 0), puts the tenths between label and meter so the side-panel 
- Commit: b88eb7a3a
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53284446890
