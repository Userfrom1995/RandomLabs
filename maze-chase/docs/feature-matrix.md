# Feature-Completeness Matrix

Shared binding tracker for every mechanic across the one engine and the
three publication layers. One row per mechanic; columns name the engine
module, each layer's status, and the test proof. Kept current with every
change.

Status words: `done` (implemented, tested, verified), `planned` (scoped,
no code yet), `degraded` (documented capability fallback, never silent),
`n/a` (genuinely not applicable to that layer). By the zero-stub rule no UI
layout ever pretends a `planned` row works.

## Engine simulation (`crates/engine`, done)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Fixed 120 Hz timestep, accumulator, spiral clamp | `game.rs` | done | done | done | `verify: determinism-replay` + `game::determinism_same_seed_same_hash` |
| Maze load, walkability, tunnel wrap, reachability | `maze.rs` | done | done | done | `verify: maze-geometry, maze-reachability` + `maze::*` + `levels/ember-warren.maze` proof |
| Tile-center movement, buffered turns, cornering | `actors.rs` | done | done | done | `verify: movement-cornering, movement-tunnel-wrap` + `actors::*` |
| Dot/sunseed pickup, scoring, lives, level flow | `game.rs`, `tuning.rs` | done | done | done | `verify: scoring-lives, lives-death-defeat, level-clear-flow, fright-chain` + `game::*` |
| Seeded RNG streams, replay log, state hash | `rng.rs`, `replay.rs` | done | done | done | `rng::*` (bit-exact vectors), `replay::record_replay_converges`, `tests/golden.rs` |
| Headless verify harness | `verify.rs` + `maze-chase-verify` | done | done | done | CI: `cargo run --bin maze-chase-verify` 19/19 green |

## Ghosts and progression (`crates/engine`, done)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Four personalities + scatter corners | `personalities.rs`, `ghosts.rs` | done | done | done | `verify: personalities-targets` + `personalities::*` + `ghosts::scatter_and_chase_steer_differently` |
| Scatter/chase wave clock with reversals | `modes.rs` | done | done | done | `verify: wave-clock, fright-reversal` + `modes::*` (12-switch table walk, shave, chase-hold, pin) |
| Fright with flash, chains, eyes return | `ghosts.rs`, `game.rs` | done | done | done | `verify: fright-chain, fright-reversal, eyes-return` + `ghosts::eyes_drift_home_and_revive, fright_start_reverses_the_pack` |
| House exits, tunnel clamp, pursuer stages | `ghosts.rs`, `tuning.rs` | done | done | done | `verify: house-exits, pursuer-stages` + `ghosts::pursuer_stages_enrage_bram_only` |
| Bonus items, difficulty ramp, extra modes | `relish.rs`, `game.rs`, `modes.rs`, `tuning.rs` | done | done | done | `verify: relish-cycle, mode-rules` + `relish::*` + `game::sprint_*, time_attack_*, frenzy_*` + `desktop::render::mode_clock_*` (timed-only CLOCK row from `mode_t` against the tuning budgets, guarded, clears the hint bar at the minimum and 365 px switch heights) + `terminal::chrome::mode_clock_shows_the_budget_in_panel_and_top_bar` (timed-only elapsed/budget clock in the side panel and compact MODE line from the tuning budgets, guarded, fits the 26-column panel and 56-column band) + `terminal::chrome::mode_clock_rides_the_fright_row_in_the_compact_band` (the compact fright badge carries the elapsed/budget pair appended after it when the band fits, early and flashing, with the badge alone as the fallback in the narrowest reduced-flash flashing tail, untimed fright rows run no clock) + `desktop::render::relish_*` (ripe-only RELISH value plus tenths countdown on the existing row, clamped to the tuning expiry window and guarded, every tier fits the panel, timer paints inside the HUD panel only, tallest-stack hint-bar clearance unchanged) + `terminal::chrome::relish_countdown_shows_in_panel_and_top_bar` (ripe-only RELISH/R+ value plus tenths countdown in the side panel and compact badge, clamped to the tuning expiry window and guarded, every tier fits the 26-column panel, worst tier exactly fits the 56-cell minimum band, value-only fallback when both do not fit) + `web::session::relish_seconds_left_*` / `mc_relish_seconds_left` (ripe-only seconds left clamped to the tuning expiry window and guarded against hostile timers, shown in tenths on the browser full HUD badge beside the value with a value-only fallback on a stale wasm, one line inside the HUD at desktop and narrow-landscape widths) + `desktop::render::fright_countdown_*` (fright badge plus tenths seconds left on the existing FRIGHT!/THE TURN ENDS row, early and in the flashing tail, clamped to the fright window that started the turn and guarded against hostile timers, longest genuine lines fit the 232 px panel, seconds paint inside the panel only on blank-HUD diffs, stack height unchanged) + `terminal::chrome::fright_countdown_shows_in_panel_and_top_bar` (fright badge plus tenths seconds left in the side panel and compact row, early and in the flashing tail, clamped to the fright window that started the turn and guarded against hostile timers and window lengths, longest genuine lines fit the 26-column panel and 56-column band, the panel meter still wraps under the labelled line, and the mode clock rides only when the joined form fits) |

## Assets, audio, identity, config (done)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Pondwake character and environment art, three themes, effects vocabulary | `crates/assets` | done | done | done | Shipped scope: `assets::sprites::*` (Rill 11x11/21x21, four hunter silhouettes plus shared eyes and fright masks, crumb/sunseed/bonus/Golden Lily, runtime two-tone wall bevels and accent gate, glyph validation, accent diffs) + `assets::anim::*` (hop/gulp/death-sink, fright masks, level-clear sweep, sunseed halo) + `themes::*` (contrast, fright/wall, eyes/wall, hunter separation, legacy id migration, `tokens_mirror_theme_palettes`). Hunter sheets, firefly swarm, bubble-up revive, caustic dither, and the tall environment set are deferred design targets listed under accepted simplifications in `docs/design.md` |
| Original SFX/music, Audio trait impls | `crates/audio` (`cue`, `score`, `sink`) | done | done | done | `audio::cue::*` (every engine event maps) + `audio::score::*` (seven voice families, layered SFX, five multi-track tunes, one 108 BPM source, swing helpers) + `audio::sink::*` (Record/Null) + `crates/audio/tests/tester_phase4_hostile.rs` |
| Documented default mix and 120 ms live fades (static-screen commits settle immediately) | shared `crates/audio` constants | done | done | done | `docs/audio.md` + `config::settings::tests::defaults_are_valid_and_standard` + `desktop::sound::tests::offline_pcm_levels_are_bounded_and_the_default_mix_keeps_headroom` + `desktop::sound::tests::fade_math_reaches_target_within_the_fade_window` + browser E2E audio defaults/slider persistence |
| Settings, keymap, persistence | `crates/config` | done | done | done | `config::{settings,keymap,persist}::*` (presets, rebind, round-trip) |
| Design pass (design.md + tokens) | docs | done | done | done | Builder design pass signed (`design.md` + `design-tokens.json`); formal Design Council review may refine |

## Terminal layer (`crates/terminal`, done)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Fullscreen layout + scale engine | n/a (adapter) | done | n/a | n/a | `terminal::layout::*` (2..8 x 1..4 tile-scale grid at the 2x1 compact floor, coverage-first picks, fitted chrome, centered raster footprint mapped through real window pixels, too-small card, golden plans + coverage sweep) + `tests/tester_dynamic_layout_hostile.rs::pixel_reports_shape_footprint_and_raster` + `tests/plan_contract.rs::kitty_resize_clears_stale_placements_and_repaints` |
| Kitty/Sixel/Unicode backends, detect, watchdog | n/a (adapter) | done | n/a | n/a | `terminal::{kitty,sixel,backend}::*` (PNG CRC walk, probe parse, tier ladder, override) + `tests/headless.rs::tier_override_selects_every_backend` |
| Dynamic resize with re-layout | n/a (adapter) | done | n/a | n/a | `tests/headless.rs::resize_sweep_never_breaks_layout` (0..200 x 0..70 sweep) + `tests/resize_race.rs` + `tests/tester_resize_race_hostile.rs` (same-batch races, last-size convergence) |
| Menus, help, scores, settings screens | n/a (adapter) | done | n/a | n/a | `terminal::{screens,chrome,scores,chime}::*` + `tests/headless.rs::full_session_boots_plays_pauses_and_quits` + `settings_persist_across_sessions` + `game_over_lands_on_the_scores_table` |
| Installable package + launch docs | n/a (adapter) | done | n/a | n/a | `packaging/terminal/{build-deb,build-rpm,linux-tarball,install-linux,uninstall-linux}.sh` and `windows-zip.ps1`; Linux deb/rpm/tarball staged and smoke-tested (payload `--version`/`--help`, install plus uninstall round trip from the archive), a second stage byte-identical; the Windows zip was built and smoked by the native Windows release job in release run 41080938033 and is published in the `maze-chase-v0.1.0-rc.2` prerelease; `docs/terminal.md` plus `docs/release.md` |

## Desktop layer (`crates/desktop`, done)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Windowed/fullscreen shared-renderer core | n/a (adapter) | n/a | done | n/a | `desktop::render::*` (layout, play determinism, small card, menu cursor) + `desktop::frame::*` + `desktop/tests/headless.rs` + `desktop/tests/tester_hostile.rs::tiny_and_zero_windows_never_panic` + Xvfb `--probe` PPM (`docs/desktop-probe.ppm`) |
| Keyboard + gamepad input with remap | n/a (adapter) | n/a | done | n/a | `desktop::{input,gamepad,screens}::*` (winit map, stick deadzone, padmap, capture) + `desktop/tests/headless.rs` + `desktop/tests/tester_hostile.rs::corrupt_padmap_falls_back_and_stick_deadzone_holds` |
| Menus, settings, scores, audio controls | n/a (adapter) | n/a | done | n/a | `desktop::{screens,app,sound}::*` (flows, session, synth) + `desktop/tests/headless.rs` + `desktop/tests/tester_hostile.rs::corrupt_config_files_never_kill_boot` + `::accumulator_surplus_is_dropped_not_replayed` + `::out_of_range_menu_cursors_never_panic` |
| Per-OS packaging with reproducible steps | n/a (adapter) | n/a | done | n/a | `packaging/desktop/{build-deb,build-rpm,linux-tarball,install-linux,uninstall-linux}.sh`, `windows-zip.ps1`, `windows-installer.ps1` plus `.iss`, `macos-app.sh`, `macos-tarball.sh`, `macos-dmg.sh`; Linux deb/rpm/tarball staged and smoke-tested with a byte-identical second stage; the Windows installer/zip and macOS app/dmg/tarball were built and smoked by the native release jobs in release run 41080938033 and are published in the `maze-chase-v0.1.0-rc.2` prerelease; `docs/desktop.md` plus `docs/release.md` |

## WASM layer and hub (`crates/web`, done)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Shared-art mirror browser build | n/a (adapter) | n/a | n/a | done | `web::video::*` (board composition mirrors the shared 8-ppt reference raster, determinism, sunseed/relish/fright/Rill animation cadence, fright entry morph, death cadence, level-clear sweep, crumb bead) + `web::bridge::*` (hostile probes) + node `web/e2e/wasm-smoke.js` (zero-import instantiate, scoring, bit-identical frames) + committed `web/maze-chase.wasm` |
| Keyboard + touch (swipe + d-pad) | n/a (adapter) | n/a | n/a | done | `web::input::*` (key table round-trip, defaults, rebind lookup, swipe deadzone/axis) + `web::session::*` (steering reaches the engine, menus, steal rebinds) + `web/e2e/browser-e2e.js` (real ArrowUp scores, P pause/resume, touch swipe, 390x844 board visible, zero console errors) |
| DPR resize + web-audio unlock | n/a (adapter) | n/a | n/a | done | `web::video::*` (fractional fit math incl. shrink-to-fit case, blit round-trip/letterbox) + `web::audio_map::*` (every engine event reaches layered SFX, loop, or sting; shared 108 BPM and track meta) + harness gesture unlock chip + default 60/80 mix and volume/mute persistence (E2E boot clean; headless has no audio device, documented in `docs/web.md`) |
| Pages hub with play + per-layer docs | docs/hub | n/a | n/a | done | `maze-chase/index.html` (game-first page, all six screens, favicon, offline-safe) plus `install.html`, `downloads.html`, `compatibility.html`, `releases.html`, rendered `docs/`, and `site.css`; `docs/web.md` + CDP DOM proof (title visible, panels sync from `mc_screen`) |

## Cross-cutting (native per-OS verification recorded; Pondwake rerun tracked for final sign-off)

| Mechanic | Engine module | Terminal | Desktop | WASM | Test proof |
|---|---|---|---|---|---|
| Per-layer E2E green | all | done | done | done | Linux: terminal headless (layout sweep, full session, resize) + desktop headless + Xvfb `--probe` PPM + node `wasm-smoke.js` + `tester-regression.js` + CDP `browser-e2e.js` ALL GREEN; macOS native run 39068848280 (PTY 28/28, `--probe` plus GUI drive, staged `.app`); Windows native run 39068849150 plus the merged fix round (CLI matrix, ConPTY sessions, packaged zip and reference PPM byte-identical). Recorded in `docs/scoreboard.md` |
| Scoreboard (tick cost, suites, budgets) | all | done | done | done | `docs/scoreboard.md`: `perf-headless` 0.8 us/tick in the builder's sound-overhaul run, 0.7-1.0 us/tick across the 2026-10-22 sound-overhaul runs (0.1 in the final release rebuild), 0.2-0.4 us/tick across earlier CI rebuilds, and about 0.1 us/tick on the release machine, all orders of magnitude inside the 60 Hz (16,667 us) frame budget; 627 tests across 64 targets (627 passed, 0 failed in the 2026-10-24 game-first site full-suite rerun; the same-day release-engineering rerun recorded 620/0 across 63 targets, the 2026-10-22 sound-overhaul run 594/0, and the earlier Tester final rerun at `61f96564` recorded 582/0) plus the pre-Pondwake 398/0 (macOS) and 374/0 (Windows) 41-target native runs (fresh per-OS reruns are tracked in the final sign-off phase), node smokes green, budgets with measured anchors |
| Reproducible build/release instructions | docs | done | done | done | `docs/release.md` (single workspace version, tag parity, toolchain, system libraries, artifact matrix, install/upgrade/uninstall, candidate and final tags, clean-checkout checklist) + `packaging/common.{sh,ps1}` + `packaging/release/{check-tag,stage-linux,stage-macos,stage-windows,smoke-*}` + the staged native `maze-chase-release.yml`; the Linux tarballs rebuild byte-identically (deb digests are tied to the dpkg toolchain and the RPM header to the build host); the macOS/Windows rows were built and smoked by their native release jobs in release run 41080938033 and are published in the `maze-chase-v0.1.0-rc.2` prerelease; committed byte-reproducible `web/maze-chase.wasm` (sha256 `8aeee184243f5fc43d84e99c0d063e812bea0de20affc5e597dd103f53a11a5d`, 213,829 bytes, rebuilt with rustc 1.99.0 commit `b940084d7` and re-proved by `packaging/release/check-wasm.sh`; the Windows CRLF drift class is fixed by the root `.gitattributes` pin and guarded by the checkout-bytes contract) |
| #552 retirement only after verified parity | n/a | done | done | done | `docs/parity.md`: every engine rule row signed against `behavior-spec.md` + 19/19 verify, and every native package/E2E row signed from its own OS; `pacman/` is untouched by this migration and was retired in favor of this game by the Maintainer's explicit step after this release merged |

## Rules

- Every row needs test proof; a row without a named test file stays
  `planned`.
- Any gameplay branch inside a layer crate is a blocking review finding;
  layers map input to `TickInput` and render `Game` state plus `GameEvent`s.
- Unavoidable capability gaps become `degraded` with a documented fallback
  path, never silent drops.
