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

## e0003 · 2026-12-14 09:25 UTC · accepted

**Mux residual wavelet frame instead of direct at effort 3**

- Hypothesis: The residual wavelet frame (learned coefficient predictor) without its 8-way X6c scale search will beat the direct-frame mux: residual standalone was historically 3.2175 vs direct 3.2477 per-sample, and the scale search itself measured neutral (X6c 3.21784 vs X6b 3.21751), so dropping it should cost near 0% size while removing 8 trial encodes per plane.
- Change: frame_wavelet_encode_residual now always uses scale code 0 (no search), and the effort>=3 enc mux trial-encodes that residual frame instead of the direct frame, still emitting the smaller of flat vs wavelet bytes (never-expand).
- Next: Speed up the wavelet bitplane encode/decode so a second wavelet candidate can be trialed within the 30 s encode budget, then sample other existing wavelet variants standalone against the residual frame.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.2068 (best before: 3.23223)
- Critic: Independently rebuilt and reproduced the harness numbers: kodim01 residual-mux 506343 B / 3.43386 bpp (bench.json 3.2068 mean, n=24, recomputed 3.206795) and kodim03 flat kept 405274 B / 2.74844 bpp, both pixel-exact round trips, deterministic re-encode (identical sha256), and CRC rejection of a fli
- Commit: 041ce34c7
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/49245787306
