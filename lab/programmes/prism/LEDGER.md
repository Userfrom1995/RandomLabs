# Prism ledger

One entry per experiment, newest last. Written by the lab harness; do not edit by hand.

## e0001 · 2026-12-12 09:21 UTC · error

**Untitled experiment**

- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/48948871812

## e0002 · 2026-12-13 03:43 UTC · accepted

**Mux wavelet frame into enc at effort 3, emit smaller stream**

- Hypothesis: Trial-encoding the existing direct wavelet frame (LeGall 5/3, 5 levels) beside the flat predictive stream at effort>=3 and emitting the smaller bytes will cut Kodak-24 bpp by about 4 percent, because the wavelet plus bitplane learned-context backend decorrelates where single-pass MED with resdiff-343 contexts cannot; the mux is never-expand per image.
- Change: CLI enc (src/cli/main.cpp): at effort>=3 for BD8 RGB with both sides >=32 px, after the flat encode, trial-encode frame_wavelet_encode and keep it only if strictly smaller (exceptions fall back to flat). Added direct-frame odd-size round-trip test; fixed missing <algorithm> includes in three test files so check.sh compiles; documented the mux in README.
- Next: Trial the residual wavelet frame in the mux after removing its 8-way X6c scale search (historically about 1 percent better than direct but roughly 48 s/image to encode); measure size and encode time against direct wavelet.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.23223 (best before: 3.37742)
- Critic: Independently rebuilt and reproduced the harness numbers exactly (kodim01 wavelet-mux 512124 B / 3.47306 bpp, kodim03 flat kept 405274 B / 2.74844 bpp, matching bench.json mean 3.23223 vs flat 3.37742), with encode 11-12 s/image (under the 30 s budget), deterministic re-encode, CRC rejection of a co
- Commit: 26ad78de3
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/49058965032
