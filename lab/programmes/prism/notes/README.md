# Prism research notes

Working memory for Prism sessions. Keep this file short and current; put
long analyses in separate files in this folder and link them here.

## Where the code stands

- Build: `cmake -S research/prism -B research/prism/build -DCMAKE_BUILD_TYPE=Release && cmake --build research/prism/build -j`
- Encode and decode: `prism enc in.ppm out.prism --effort 3`, `prism dec out.prism out.ppm`
- `src/cli/main.cpp` (about 7,000 lines) carries many historical probe
  subcommands (`bench-ideal`, `bench-sandbox`, route probes). They are
  measurement tools from earlier rounds, not part of the codec.
- Previous lab rounds measured 3.3737 per-sample bpp at effort 1 (v1 final).
  The harness now measures at effort 3 with its own round-trip-checked
  benchmark (`lab/programmes/prism/bench.py`).

## What earlier rounds already tried (see `research/prism/docs/`)

The best summaries are `research-complete-negative-ledger.md` and
`negative-ledger-v2-prism-routes-r3-r9.md`. In short:

- Collected about 8 percent over the v0 baseline (3.675 to 3.3737).
- Predictor-headroom, tokenization, and source-decorrelation (transform
  domain) routes measured worse or neutral under the old zero-flag-first
  binarization; some were re-opened when the backend changed. Read the
  ledger before retrying any of them.
- Per-image conditioning measured a real but small gain (1.3 to 3 percent)
  that the old table costs ate.
- Many rounds produced projections rather than measurements. Only harness
  measurements count now.

## Sessions

- 2026-12-13 (wavelet mux): CLI `enc` at effort >= 3 (BD8 RGB, >=32 px/side)
  now trial-encodes the direct wavelet frame (LeGall 5/3, 5 levels) next to
  the flat stream and emits the smaller bytes (never-expand; `dec` already
  routed `WAVELET_FLAG`). Harness-format bench (`bench.sh`): 3.23223 bpp vs
  3.37742 flat baseline on Kodak-24 (-4.30%); wavelet wins 21/24 images.
  Encode ~11 s/image locally (limit 30 s). New direct-frame odd-size
  round-trip test in `test_x0_wavelet.cpp`. Also fixed pre-existing missing
  `<algorithm>` includes in test_acoder/test_analyze/test_blend (check.sh
  did not compile on this toolchain without them).

## Open ideas worth a session

1. Residual wavelet frame (`frame_wavelet_encode_residual`) in the mux
   instead of / in addition to the direct frame: historically ~1% better
   than direct, but its 8-way X6c scale search makes encode ~48 s/image.
   Dropping the scale search (always code 0) should cost little size and
   bring it near direct-frame time; measure both size and time.
2. JPEG XL style self-correcting weighted predictor (four sub-predictors,
   error-weighted blend) as one MA-tree property and as a predictor choice.
   Note S1/D1 measured W/NLMS variants worse under ZFF; needs a concrete
   structural delta before retrying.
3. Logistic mixing of two or three context models per bit (PAQ-style), with
   a small learning rate; measure the decode-time cost.

Resolved: joint colour x predictor exhaustive search measured ~0.00% gain
over production choices on kodim01/kodim03 (probe, full-res trial bytes);
per-plane predictor also tied the global pick there. Do not re-run without
new evidence. Per-image colour search already exists (legacy set + D4c
rotations in analyze()).

Update this list as sessions resolve ideas.
