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

## Open ideas worth a session

1. JPEG XL style self-correcting weighted predictor (four sub-predictors,
   error-weighted blend) as one MA-tree property and as a predictor choice.
2. Logistic mixing of two or three context models per bit (PAQ-style), with
   a small learning rate; measure the decode-time cost.
3. Per-image search over colour transforms at effort 3 (try several
   reversible transforms, keep the smallest).

Update this list as sessions resolve ideas.
