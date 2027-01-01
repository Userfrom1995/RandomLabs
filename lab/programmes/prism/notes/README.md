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
- 2026-12-14 (residual wavelet mux): `frame_wavelet_encode_residual` no
  longer runs the 8-way X6c scale search (always code 0, factor 1.0; the
  ledger measured that search neutral, X6c 3.21784 vs X6b 3.21751), and
  the effort>=3 mux now trial-encodes the residual frame instead of the
  direct frame (still never-expand vs flat). Standalone sample (kodim01/
  03/07/23, `bench-subband` net bytes): residual beat direct by
  0.70-1.13% per image, -0.90% total. Full harness bench: 3.2068 bpp vs
  3.23223 accepted direct mux (-0.79%), check.sh 264/264 + fuzz 300 PASS.
  Encode sampled 20.4-24.0 s/image on the session runner (limit 30 s);
  do not trial both direct and residual until encode is faster.

- 2026-12-15 (per-subband direct rule in residual frame): first probed the
  X5a luma-magnitude reference for residual chroma planes (direct frame has
  it, residual did not): quad sample measured +0.06% WORSE on every image
  (plane 0 unchanged, so symmetry was clean); reverted. That isolates the
  coefficient predictor, not luma, as the cause of the historical oracle's
  chroma coarse-band gap. Implemented instead a fixed rule in
  `frame_wavelet_encode_residual` (flag `MIX_DIRECT_FLAG` 0x1000, v2 header):
  chroma HL/LH subbands at the coarsest level are coded directly (r = c),
  everything else keeps r = c - c_hat; decode mirrors via the shared
  `mix_direct_coded()` helper, and pre-change residual streams (flag clear)
  still decode pixel-exact (verified on a baseline-binary stream).
  Historical oracle fixed-rule net was +28310 B/24 img; quad measured
  kodim01 -1685 B, kodim05 -2350 B, kodim13 -2777 B, kodim19 +838 B.
  Full harness bench: 3.19938 bpp vs 3.2068 accepted (-0.23%), check.sh
  264/264 + fuzz 300 PASS, encode ~15-17 s/image on the session runner.
  Six images regress slightly vs pure residual (oracle predicted the same
  set); a per-image pure-vs-mixed trial would recover those but needs a
  second wavelet encode inside the 30 s budget.
- 2026-12-16 (extended direct rule v2): `frame_wavelet_encode_residual` now
  sets `MIX_DIRECT2_FLAG` (0x2000) and codes two more cells directly
  (`mix_direct_coded_v2`): chroma LH at level 1 (coarsest detail band;
  oracle wins 24/24 plane 1, 23/24 plane 2, net +1855 B) and the luma LL
  band at level 0 (wins 24/24, net +785 B). Weak oracle cells (13-19/24
  wins, +38..+193 B each: luma HL/LH level 1 and 4, chroma HL/HH level 1)
  deliberately excluded. Quad in-frame probe (kodim01/05/13/19, effort 3):
  LH1 saved 72/36/50/110 B, luma LL a further 31/54/61/33 B (oracle quad
  sums 250 B and 171 B, so nets transfer with negligible interaction).
  Streams with only the v1 flag still decode pixel-exact (verified on
  v1-encoded quad streams with the new binary). Full harness bench:
  3.19867 bpp vs 3.19938 accepted (-0.00071, about -2510 B total),
  check.sh 264/264 + fuzz 300 PASS, encode unchanged at 21-24 s/image on
  the session runner (limit 30 s). Per-image/per-plane pure-vs-mixed
  trial still not attempted: at 21-24 s baseline it would risk the 30 s
  budget, so speed up bitplane encode first.
- 2026-12-17 (per-image colour trial in wavelet mux): the residual wavelet
  frame hardcodes YCoCgR while the flat path already trials the D4c rotation
  family per image. Plumbed a colour choice through the residual frame at
  zero transmitted cost: the choice rides the envelope ct byte
  (`WaveletHeader.color_id`, default 1 = YCoCgR, so all pre-existing streams
  decode unchanged; verified byte-identical default stream and pixel-exact
  decode of a pre-change stream), `frame_wavelet_decode` now inverts via the
  generic `invert_color` (formula-identical for YCoCgR), and the effort>=3
  mux trial-encodes ROT_GBR (9) beside YCoCgR, emitting the smallest of
  {flat, YCoCgR wavelet, ROT_GBR wavelet} (never-expand per image).
  Quad probe (`bench-subband --color`, kodim01/05/13/19): ROT_GBR won 3/4
  (-89/-808/-3172 B, +301 B on kodim19 where YCoCgR is kept); other
  rotations: ROT_RBG sum -2813 B, ROT_LOCO -134 B, ROT_GRB/ROT_BRG worse;
  SubtractGreen and None far worse. Ruled out on quad: levels 4 (+0.14%)
  and 6 (+1.22%), Reversible97 filter (+8.2%), blend 0.25/0.5/1.0
  (+0.06/+0.75/+3.6%), pseudo 16 (+0.19%) and 256 (+0.02%, mixed).
  Full harness bench: 3.19026 bpp vs 3.19867 accepted (-0.26%); kodim03 now
  muxes to wavelet (403218 B vs flat-kept 405274 B before). Encode kodim01
  17.0 s (was 11.9 s single-candidate; limit 30 s). check.sh 265/265
  (new `ResidualRoundtripRotGbr` test) + fuzz 300 PASS. A byte-identical
  bitplane speedup (skip the R6D raw snapshot when the R9 EMA is off) was
  measured at ~0% (MLP forward dominates; hash-identical, reverted).
- 2026-12-17 (finest chroma LH proxy choice): recomputed the standalone
  full-24 oracle CSV against the v2 fixed rule: per-cell oracle gain
  10770 B, per-plane 3973 B, per-image 3776 B over Kodak-24, of which the
  two finest-level (level == levels) chroma LH cells contribute 6505 B
  (direct won only 18/24 standalone there; the other direct cells are
  23-24/24). Those cells are also late in bitplane coding order (only HH
  at the same level follows), so a per-plane flip has minimal downstream
  interaction. Implemented `MIX_LH5_PROXY_FLAG` (0x4000) plus a
  `mix_lh5_mask` byte in the wavelet header: for each chroma plane the
  encoder forms the predictor residual of that cell and codes residual
  iff its order-0 marginal entropy is below the direct cell's, else keeps
  direct (mask bit clear; flag clear and stream byte-identical when no
  plane flips). Decode mirrors via the shared `lh5_candidate()` helper;
  pre-existing streams (flag clear) decode unchanged. Probe modes
  (bench-subband `--lh5-mode 0/1/2` = proxy/forced-direct/forced-residual):
  on the quad (kodim01/05/13/19 x YCoCgR/ROT_GBR) the proxy matched the
  exact forced-choice winner 8/8 (direct on 01/05/13, residual on 19:
  -1126 B / -1220 B). Full-24 parallel encodes with baseline and new
  binaries: baseline reproduced the accepted 3.19026 exactly, new
  3.18838 (-0.00188); exactly 6 images changed, all gains and all with
  mask 0x6 (kodim04 -1266, kodim09 -979, kodim10 -918, kodim17 -694,
  kodim18 -1649, kodim19 -1126 B; total -6632 B); unchanged 18 images are
  byte-identical (sha256 spot-checked). Encode time sequential on this
  runner: kodim01 27.28 s vs 27.27 s baseline (proxy is two sorts of
  98k-int arrays per chroma plane; baseline itself is near the 30 s
  budget here, unchanged). check.sh 266/266 (new
  `ResidualRoundtripLh5Proxy`) + fuzz 300 PASS; a baseline-encoded
  kodim04 stream decodes pixel-exact with the new binary.
- 2026-12-18 (per-cell proxy for legacy-residual detail cells): generalised
  the LH5 marginal-entropy choice to other cells behind `MIX_PROXY_ALL_FLAG`
  (0x8000) plus a ceil(nsub/8)-byte `mix_all_mask` (one bit per
  (plane, subband) in forward order, set = predictor residual; flag clear
  keeps legacy/LH5 decode, verified on a legacy kodim04 stream). Probe
  parameter `mix_mode` (bench-subband `--mix-mode`): 1 all cells, 2 HH only,
  3 two finest levels, 4 legacy-residual only, 5 legacy-direct only,
  6 legacy-residual detail cells (mode 4 minus LL). In-frame quad
  (kodim01/05/13/19 x YCoCgR/ROT_GBR, per-subband CSVs): mode 6 mux -829 B/4
  img (per-colour -863/-633 B; kodim01 +8 B), mode 3 -614 B, mode 1 -488 B,
  mode 4 -599 B, mode 2 -152 B, mode 5 +136 B. Per-cell deltas for mode 6
  concentrate in luma HL/LH levels 4-5 (-546/-361 B over 8 encodes) with
  small gains at levels 1-3; flipping LL bands (modes 1/4) or legacy-direct
  cells (modes 1/5) regressed kodim01 and are excluded; HH-only proxy
  (mode 2) flipped almost nothing despite large standalone-oracle HH nets,
  so those nets do not transfer in-frame. Mode 6 is now the production
  default in `frame_wavelet_encode_residual` (LH5 legacy path still applies
  to the legacy-direct LH5 cells). Full-24 parallel encodes (4 workers,
  bench.py-style rounding; baseline binary reproduced 3.18838 exactly):
  new 3.18744 (-0.00094, -3353 B total); 21 images gain (kodim18 -886,
  kodim05 -401, kodim03 -301, kodim14 -278, kodim13 -252 B largest), kodim01
  +8 B and kodim08 +2 B regress, kodim20 unchanged (flat stream wins there,
  byte-identical sha256). Sequential kodim01 encode 17.3 s vs 17.0 s legacy
  (proxy cells already evaluated the predictor; added cost is the marginal
  sorts). check.sh 267/267 (new `ResidualRoundtripProxyAll`) + fuzz 300
  PASS; deterministic re-encode (identical sha256), CRC rejects a corrupted
  stream. `bench.sh` run locally afterwards measured exactly 3.18744.
- 2026-12-19 (MLP-cache speedup + all-rotation colour mux): memoised
  `learned_predict_p0` by packed quantised LCFeat (thread-local cache in
  `learned_ctx.cpp`, out-of-range features bypass). Byte-identical: quad
  bench-subband nets unchanged, kodim01/19 effort-3 streams sha256-identical
  to the pre-change binary, but sequential kodim01 effort-3 encode fell
  27.5 s to 9.2 s (quad bench-subband 86.5 s to 9.3 s). That funded the
  previously unaffordable colour trials: the effort>=3 mux now trial-encodes
  all six colours {YCoCgR, ROT_GBR, ROT_GRB, ROT_RBG, ROT_BRG, ROT_LOCO}
  (loop in `src/cli/main.cpp`, per-candidate try/catch, smallest wins,
  ct byte signals the choice). Quad all-six oracle vs {1,9} was only
  542 B/4 img (ROT_GRB on kodim01), but full-24 gains were much larger:
  13 images improved, none regressed (never-expand), total -60694 B,
  harness bench 3.17029 vs 3.18744 accepted. Winners beyond {1,9}: ROT_GRB
  (kodim01/02/04/08/11/22/23), ROT_LOCO (kodim06/12/15/20/21; kodim20
  -29109 B, wavelet now beats the flat stream there), ROT_RBG (kodim07
  -295 B); ROT_BRG never won. Sequential effort-3 encode 13.1-15.4 s/image
  sampled (limit 30 s; bench.sh total 355.5 s for 24 enc+dec). check.sh
  268/268 (new `ResidualRoundtripRotations` test) + fuzz 300 PASS;
  deterministic re-encode (identical sha256), CRC rejects a corrupted
  stream, pre-change kodim01 stream decodes pixel-exact with the new
  binary. Ruled out on the quad this session (all worse on all 4 images
  vs production residual): direct frame, R6B, R6C, R7, Route5 frames,
  Haar and Reversible97 filters, levels 4 and 6, blend 0.3/0.6, R9-tree EMA.
- 2026-12-19 (EMA-shift 6 trial at winning colour): swept the never-swept
  LearnedModel knobs (bench-subband gained --pseudo/--ema-shift; the EMA
  shift became a runtime global defaulting to legacy 5, byte-identical
  when unset). Full-24 at YCoCgR/mix6 vs base 11347502 B: EMA shift 6
  won -28969 B (all 24 images), blend 0.1 won -12789 B, pseudo 128 won
  -2430 B; levels 4/6, Haar, colour 3 (YCoCgR_SubGreen) and colour 6
  (Lift53) were all worse. Combinations do not stack: blend 0.1 at EMA 6
  regressed +6670 B vs EMA 6 alone, and pseudo 128 (better by 1705 B at
  YCoCgR) regressed +642 B on a 6-image production-winner-colour sample,
  so both were dropped. Shipped form: LEARNED_EMA_FLAG (residual_mode
  bit 7, the former R7_FREE_BIT) plus one learned_ema_shift_code byte;
  frame_wavelet_encode_residual takes ema_shift_code (0 = legacy stream,
  flag clear) under an RAII guard that installs/restores the global
  shift, and frame_wavelet_decode mirrors it, so pre-change streams
  decode pixel-exact (verified: parent-binary kodim01 stream, 503932 B,
  decodes exact with the new binary). The effort>=3 mux keeps the
  six-colour loop at legacy shift 5, then trials shift 6 only at the
  winning colour, keeping it only if smaller including the flag byte
  (never-expand). Full-24 vs parent binary (fec65df4b): 23/24 improve
  (-667 to -2096 B each), kodim20 unchanged and byte-identical (the
  shift-6 trial regressed +110 B there in probe and is correctly
  rejected); total -27549 B. Harness bench: 3.1625 vs 3.17029 accepted
  (bench.sh 384.2 s total; sampled encode 13-15 s/image). check.sh
  269/269 (new ResidualRoundtripLearnedEma) + fuzz 300 PASS;
  deterministic re-encode (identical sha256), CRC rejects corruption.
- 2026-12-20 (fractional EMA rate + pseudo-96 trials at winning colour):
  swept the remaining LearnedModel trial dimensions at production winning
  colours (6-image sample: kodim01 GRB, 03 GBR, 06/20 LOCO, 07 RBG, 19
  YCoCgR). Quad YCoCgR: EMA shift 6 stays optimal (7 between 5 and 6 on
  all 4, 4 far worse). At winners: pseudo 128@shift6 won -132 B/6 img,
  pseudo 96@shift6 -179 B/6 (01 -67, 03 -112), blend 0.1 and blend 0.05
  variants lost on all 6, EMA6-at-every-colour oracle captured 0 (s6
  winner colour equals s5 winner on all 6, so that idea is closed; the
  prior -2.2 KB note did not reproduce as a colour-flip oracle).
  Implemented fractional EMA rates (step = diff*num/128; num 4/2/1 are
  bit-identical to shifts 5/6/7, verified sha256 on kodim01 production):
  rate num 3 (3/128, between shifts 5 and 6) won kodim20 -246 B, the
  image where shift 6 alone is rejected (+110 B). Shipped form: the
  LEARNED_EMA_FLAG byte now also carries codes >= 32
  (32 + 16*pseudo_idx + rate_num; 35 = num3/pseudo64, 50 = shift6-rate/
  pseudo96; codes < 32 keep the legacy shift meaning so code-6 streams
  decode unchanged, verified on parent-binary kodim01/20 streams).
  Wavelet encode/decode install (rate, pseudo) via an RAII guard
  restoring shift, num, and pseudo. The effort>=3 mux trials codes 35
  and 50 at the winning colour after the shift-6 trial, keeping each
  only if the total stream (incl. the 1 signalling byte) is smaller
  (never-expand). Full-24 parent-vs-new parallel encodes: -1282 B
  total (11191917 to 11190635), 13 images improve (-31 to -246 B;
  kodim20 -246, kodim11 -130, kodim24 -128 largest), 0 regressions.
  Harness bench: 3.16214 vs 3.1625 accepted (bench.sh 327.9 s sampled
  total; sequential kodim01 effort-3 encode 12.6 s vs 30 s limit).
  check.sh 270/270 (new ResidualRoundtripLearnedCode) + fuzz 300 PASS;
  deterministic re-encode (identical sha256 on kodim20), CRC rejects a
  corrupted stream. bench-subband gained --ema-num for probing.
- 2026-12-20 (blend 0.02 + pseudo-44 trials at winning colour): swept the
  remaining LearnedModel trial dimensions at production winning colours.
  Sample-8 (kodim01/03/06/07/18/19/20/24) finer grid: pseudo 72-120 at
  rate 2 and 36-56 at rate 3 each won only tens of bytes on single images;
  blend 0.02 (flat optimum over 0.01-0.03) at rate 2 won kodim07/18 at
  pseudo 64 and kodim03/24 at pseudo 96; mix_mode 0/1/2/3/4/5 all lost to
  mode 6 at fixed Learned settings on the sample (closed). Full-24 probes
  (bench-subband at winning colours, +1 signalling byte): blend 0.02@
  rate2/pseudo64 oracle -300 B (6 images), blend 0.02@rate2/pseudo96
  -426 B (8 images), rate3/pseudo44 -103 B (kodim20 only); pseudo 80 and
  112 at rate 2 added only -52/-36 B (dominated, not shipped). Shipped
  form: pseudo_idx 2 -> pseudo 44 blend 0, 3 -> pseudo 64 blend 0.02,
  4 -> pseudo 96 blend 0.02 (codes 67/82/98; codes 6/35/50 keep their
  meaning, verified pixel-exact on parent-binary kodim01/06/20 streams).
  LearnedCodeGuard now installs/restores blend too. The effort>=3 mux
  trials the three new codes at the winning colour after the existing
  ones, keeping each only if the total stream is smaller (never-expand).
  Full-24 parent-vs-new parallel encodes: -656 B total (11190635 to
  11189979), 12 images improve (kodim08 -175, kodim20 -103, kodim15 -80
  largest), 0 regressions, exactly the probed oracle. Sequential
  kodim01 effort-3 encode 15.0 s (30 s limit). check.sh 270/270
  (ResidualRoundtripLearnedCode extended to the new codes + blend
  restore) + fuzz 300 PASS; deterministic re-encode (identical sha256
  on kodim07), CRC rejects corruption.
- 2026-12-22 (integer coarse-EMA mix codes at winning colour): the fine
  context pool (1.84M entries) sees only a handful of symbols per plane, so
  its EMA stays near the MLP prior. Added a second, fast EMA keyed by
  (symtype, orient, level) (72 contexts, coarse rate 12-16/128) blended
  linearly into the LearnedModel prediction with integer weight wq/256
  (predict and predict_with; update mirrors in update(f, bit), so every
  existing encode/decode adapter pair stays symmetric). This differs from
  the critic-rejected e0014 attempt (logit-space mixing via logf/expf plus
  an MLP-prior clamp change that touched the memoisation cache key): the
  shipped form is integer-only (portable, cheap per bit) and leaves the
  MLP clamp and cache untouched. Probes (bench-subband gained
  --coarse-wq/--coarse-num/--coarse-key; sample-8 at winning colours, then
  full-24 at winning colours, +1 signalling byte): coarse key 0 beat key 1
  (+parent_sig, 12711 vs 14498 B sample-8 oracle at wq51/cnum8) and key 2
  (+neighbour-present, 6218 B at wq64/cnum16); weight/rate plateau is flat
  (wq 51-64, cnum 10-16 within ~600 B on sample-8), cnum 24/32 and wq 90
  fall off (10529/5298/8083 B), blend 0 vs 0.02 within ~200 B, rate 3 with
  coarse worse (13780 B). Shipped: pseudo_idx 7/8 in the learned-code byte
  (codes 146: rate2 pseudo64 blend0 wq57 cnum12; 162: rate2 pseudo96 blend0
  wq51 cnum16; LearnedCodeGuard installs/restores coarse wq/num/key and
  resets them to 0 for every other code, so pre-change streams decode
  unchanged: verified all 24 baseline streams pixel-exact with the new
  binary, and a coarse-off encode is sha256-identical to the baseline
  binary). The effort>=3 mux trials both codes at the winning colour after
  the existing codes, keeping each only if the total stream (incl. the
  flag byte) is smaller (never-expand). Full-24 parent-vs-new parallel
  encodes: -44785 B total (11189979 to 11145194, mean 3.16195 to 3.1493),
  exactly the probed pair oracle (code 146 alone -44071 B, code 162 alone
  -42424 B, both 24/24 wins; smallest gain kodim05 -864 B, largest kodim06
  -2616 B), 0 regressions, every stream decodes pixel-exact (cmp).
  Sequential kodim01 effort-3 encode 22.4 s vs 20.1 s baseline binary on
  this runner (30 s limit), decode 1.3 s. check.sh 270/270
  (ResidualRoundtripLearnedCode extended to the new codes + coarse
  restore + interleave decode) + fuzz 300 PASS; deterministic re-encode
  (identical sha256 on kodim07), CRC rejects corruption.
- 2026-12-23 (per-symtype sign-weight coarse code 178): probed per-symtype
  coarse weights and a coarse count-gate (bench-subband gained
  --coarse-wq0/1/2 and --coarse-gate; sample-8 at winning colours, then
  full-24). Down-weighting any symtype hurts (sign off +4357 B, sign half
  +1652 B, refinement off +668 B, significance off +11673 B on sample-8 vs
  code 146), gate K=8 was neutral (+2 B) and K=32 worse (+109 B), and
  up-weighting significance (76) or refinement (90) also hurt. The one
  consistent direction was sign UP: wq1=90 at base wq57/cnum12 won -471 B
  sample-8 (7/8), and the refined point pseudo96, base wq57, cnum10,
  sign wq90 (rate 2) was best. Full-24 probe at winning colours (+1
  signalling byte): that setting alone is a never-expand oracle of
  -3817 B (21/24 images gain, -13 to -271 B; kodim03/15/24 keep code 162),
  its pseudo-64 sibling -2545 B with combined oracle -3918 B, so only the
  pseudo-96 form shipped as pseudo_idx 9 (code 178:
  LEARNED_CODE_R2_P96_C57_10_S90; LearnedCodeGuard installs/restores the
  per-symtype weights and gate, defaulting them off for every other code).
  The effort>=3 mux trials code 178 at the winning colour after the
  existing codes, keeping it only if the total stream is smaller
  (never-expand). Pre-change streams decode pixel-exact with the new
  binary (all 24 baseline streams cmp-verified). Full-24 production
  encodes with the new binary: -3817 B exactly as probed (11145194 to
  11141377 B; kodim01 -217 B, largest kodim02 -271 B; kodim03/15/24
  byte-identical, code 162 kept), all 24 new streams decode pixel-exact
  (cmp), deterministic re-encode (identical sha256 on kodim07), CRC
  rejects corruption. Sequential kodim01 encode on the session runner
  51.6 s vs 48.5 s for a baseline-equivalent binary (+1 trial encode;
  this runner is about 2x slower single-core than the runner quoted in
  the 2026-12-22 entry). check.sh 270/270 (ResidualRoundtripLearnedCode
  extended to code 178 + per-symtype/gate leak checks) + fuzz 300 PASS.
- 2026-12-23 (per-symtype coarse EMA rates, code 194): the single coarse
  rate forces one adaptation speed on three very different symbol kinds.
  Added per-symtype coarse rate overrides (learned_coarse_num_sym, -1 =
  follow base; bench-subband gained --coarse-num0/1/2) and probed at the
  production winning colours on all 24 images (baseline binary reproduced
  the accepted 11141377 B / 3.14822 exactly). Direction found by
  coordinate sweeps (~130 configs): significance wants a FAST coarse EMA
  (12/128), sign bits a very SLOW one (1/128: the per-subband sign bias is
  a persistent long-run average, and it tolerates a huge weight 208/256),
  refinement 3/128, with pseudo 160 and base weight 51. Sign rate 0 (frozen
  0.5 coarse prior at high weight) was catastrophic (+71556 B). Extra
  coarse key variants probed and not shipped: key +ppos (bitplane position)
  was worse than key 0 at every base tried, key +ownmag was within noise
  of key 0 at the winning point (13200 vs 13168 B gain), so neither was
  kept. Shipped: pseudo_idx 10 (code 194: rate 2/128, pseudo 160, blend 0,
  coarse wq 51, sign wq 208, coarse rates sig 12 / sign 1 / ref 3 over 128,
  key 0; LearnedCodeGuard installs/restores the per-symtype rates and
  resets them to -1 for every other code). The effort>=3 mux trials code
  194 at the winning colour, keeping it only if smaller (never-expand).
  Full-24 production encodes: -16360 B exactly as probed (11141377 to
  11125017 B; kodim01 -492 B, largest kodim18 -1121 B; all 24 images win,
  smallest kodim01), all 24 streams decode pixel-exact (cmp), all 24
  pre-change baseline streams also decode pixel-exact with the new binary,
  deterministic re-encode (identical sha256 on kodim07), CRC rejects a
  corrupted stream. Sequential kodim01 encode 19.4 s vs 18.1 s baseline
  on this runner (30 s limit). check.sh 270/270
  (ResidualRoundtripLearnedCode extended to code 194 + per-symtype-rate
  leak checks) + fuzz 300 PASS. Expected harness metric 3.1436.
- 2026-12-24 (per-symtype fine pseudocounts, code 210): added per-symtype
  FINE overrides (learned_ema_num_sym, learned_pseudo_sym; -1 = follow the
  base setting, so existing paths are unchanged) and probed them at the
  production winning colours on top of code 194 (baseline binary settings
  reproduced via bench-subband flags: 11124993 B + 24 flag bytes =
  11125017 B). Per-symtype FINE EMA rates were flat (best single step
  refinement num 3 at -121 B on sample-8; every significance change worse),
  and the coarse count-gate re-probed at code-194 settings was neutral
  (best -7 B). Trial-encoding code 194 at every mux colour was also probed
  full-24: oracle only -799 B for five extra encodes per image, not
  shipped. The one consistent direction was per-symtype pseudocounts:
  sign bits want a much lower pseudo (their fine EMA should take weight
  after a handful of samples instead of leaning on the MLP prior) and
  refinement a higher one. Coordinate descent on sample-8, then validated
  full-24: pseudo sig 160 (global) / sign 8 / refinement 384, with the
  induced coarse retune (sign wq 208 to 160, coarse sig rate 12 to 16/128;
  at the new point coarse sig num 20 and sign wq 144/176/192 all lost).
  Shipped as pseudo_idx 11 (code 210:
  LEARNED_CODE_R2_P160_C51_SYMPSEUDO; LearnedCodeGuard installs/restores
  the per-symtype fine overrides and resets them to -1 for every other
  code). The effort>=3 mux trials code 210 at the winning colour, keeping
  it only if smaller (never-expand). Full-24 production encodes with the
  new binary matched the probe on all 24 images: -3449 B exactly
  (11125017 to 11121568 B; largest kodim24 -426 B, smallest kodim02
  -10 B; all 24 win), all 24 new streams decode pixel-exact (cmp),
  parent-binary kodim01/02/20/24 streams decode pixel-exact with the new
  binary, deterministic re-encode (identical sha256 on kodim01), CRC
  rejects corruption. Sequential kodim01 encode 34.4 s vs 32.5 s for the
  parent binary on this loaded runner (one extra trial encode of 17;
  this runner is well below the speed quoted in the 2026-12-23 entry).
  check.sh 270/270 (ResidualRoundtripLearnedCode extended to code 210 +
  per-symtype fine leak checks + interleave decode) + fuzz 300 PASS.
  Expected harness metric 3.14262.
- 2026-12-25 (per-symtype blend probed dead; sign pseudo 1 + refinement
  fine rate 3, code 226): added per-symtype blend overrides
  (learned_blend_sym, -999 = follow global so negative probes are
  expressible; LearnedCodeGuard saves/restores/resets them, bench-subband
  gained --blend0/1/2) and probed on top of code 210 at the production
  winning colours (probe base reproduced the accepted stream exactly:
  11121544 B bench + 24 flag bytes = 11121568 B). Per-symtype blend is
  dead in both directions: positive blend hurts significance
  monotonically (+306/+1298/+3653 B sample-8 at 0.02/0.05/0.1) and sign
  (+41/+138/+381 B), refinement is neutral (best -11 B at 0.05); negative
  blend hurts significance (+518 B at -0.02) and is neutral for
  refinement (sign -45 B at -0.05 alone, +7 B at the refined point, not
  shipped; the override stays as probe tooling only, no code uses it).
  The one consistent direction was finer sign pseudocounts: pseudo1
  8->4/3/2/1/0.5 scored -82/-100/-124/-137/-142 B on sample-8 (exactly 0
  is catastrophic, +1958 B: alpha = 0/0 on the first symbol), and at
  pseudo1=1 a refinement fine EMA rate of 3/128 added -61 B sample-8
  (significance/sign fine rates and all coarse-rate tweaks lost).
  Full-24 at winning colours: pseudo1=1 alone -347 B (23/24 win, never
  worse); pseudo1=1 + refinement rate 3 -483 B raw, -508 B as a
  never-expand oracle (kodim01 +6 B and kodim13 +19 B keep code 210);
  pseudo1=0.5 variant within 11 B of that, not shipped. Shipped as
  pseudo_idx 12 (code 226: code-210 settings with sign pseudo 1 and
  learned_ema_num_sym(2)=3; LearnedCodeGuard already saves/restores the
  fine-rate overrides). The effort>=3 mux trials code 226 at the winning
  colour, keeping it only if smaller (never-expand). Full-24 production
  encodes with the new binary matched the probe on all 24 images:
  11121568 to 11121060 B (-508 B), all 24 streams decode pixel-exact,
  deterministic re-encode (identical sha256 on kodim01), CRC rejects a
  corrupted stream. Sequential kodim01 encode 48.0 s on this slow
  session runner (one extra trial encode; earlier entries measured the
  accepted stream at 32-52 s here depending on load, so the 30 s budget
  is a CI-runner statement, not this runner). check.sh 270/270
  (ResidualRoundtripLearnedCode extended to code 226 + blend-sym leak
  checks) + fuzz 300 PASS. Expected harness metric 3.14248.
- 2026-12-25 (trial audit + gated significance-pseudo codes 242/243/244):
  audited all 24 production streams (total 11121060 B, exactly the accepted
  record): only codes 210 (kodim01/13) and 226 (22 images) ever win, so the
  shift-6 trial and codes 35/50/67/82/98/146/162/178/194 are dropped from the
  mux trial list (decoder still accepts them; guard unchanged for old codes).
  A coordinate sweep on top of code 226 (sample-8 at winning colours, 34
  configs: significance pseudo, per-symtype fine rates, coarse weights/rates,
  gate, pseudo1/2, global fine rate) found no broad winner except two mild
  directions: significance pseudo 192 with coarse gate 8, and coarse
  significance rate 8/128. Probed full-24 at winning colours: pseudo192+gate8
  oracle -494 B (19/24 wins), coarse-sig-rate-8 variant -1054 B (13/24),
  pseudo256+gate8 -716 B (16/24); their combined never-expand oracle is
  -1522 B. A coarse-sig-weight-38 variant (-360 B) and the plain coarse-rate-8
  code without gate/pseudo changes were dropped as marginal over the shipped
  set (-45 B and -11 B). Shipped as pseudo_idx 13 distinguished by the rate
  digit (codes 242/243/244; the byte cannot hold pseudo_idx 14 at rate 2, and
  the first attempt at 258/274 silently wrapped to 2/18 in uint8_t, caught by
  a production-encode check before shipping): for 243/244 the guard pins
  per-symtype fine rates to 2/2/3 so only the variant selection rides the
  rate digit. Mux trials are now {210, 226, 242, 243, 244} (was 11 codes plus
  the shift-6 trial), so encode does fewer candidate encodes than before
  despite the new codes. Full-24 production encodes with the new binary:
  11121060 to 11119538 B (-1522 B exactly as probed; codes 243x12, 244x8,
  242x2, 226x2, 210x0), 0 regressions, all 24 new streams decode pixel-exact,
  all 24 pre-change streams also decode pixel-exact with the new binary,
  deterministic re-encode (identical sha256 on kodim07/15), CRC rejects a
  corrupted stream. Sequential kodim01 encode 43.9 s vs 48.0 s pre-change on
  this slow runner (fewer trials). check.sh 270/270
  (ResidualRoundtripLearnedCode extended to codes 242/243/244) + fuzz 300
  PASS. Expected harness metric 3.14205.
- 2026-12-26 (predictor scale sweep, negative; then merged rANS retry):
  first probed the e0021-next idea (scale trials r = c - a*c_hat, a != 1)
  with a probe-only q8 global (`wavelet_set_pred_scale_q8`, bench-subband
  `--pred-scale-q8`, default 256 = identity, applied symmetrically in the
  residual encode pre-pass and the decode post-pass). At YCoCgR/mix6 with
  code-243-equivalent Learned flags: kodim01 q8 192/224/240/272/288/320 all
  lost to 256 except 272 (-10 B, noise); sample-8 q8 272 totalled +279 B
  and q8 240 +581 B vs 256. Per-cell CSVs show why: the chroma LL cells
  (orient 0, level 0) want exactly scale 1 (+346 B at 272, +275 B at 240
  over sample-8; luma LL is direct-coded so scale-invariant, a clean
  consistency check), and every detail cell class is within noise
  (detail-only delta at 272 is -67 B over 8 images). Global predictor
  scale is closed; the probe global stays as tooling only.
  Then re-shipped merged rANS (container v3), the e0021 attempt the critic
  rejected with an empty critic text and no recorded blocking issue.
  Concrete reason to retry: the ledger records no objection, and a fresh
  inspection of the attempt diff found no flaw (all container writers
  slice payloads generically by sub_bytes, no other PRSM-version consumer
  exists in src/, decode entry points route by filter id so v3 residual
  streams only reach the merged-aware decoder, and the harness bench
  itself had measured the improvement with pixel-exact round trips on
  all 24). This retry adds the coverage the attempt lacked: odd-size
  (37x29) and BD16 merged round-trips in the new test. Form (unchanged
  from e0021): `BitplaneCoder::encode/decode` gained a `merged` mode (one
  rANS stream per plane in coding order, stored at the first coding-order
  subband's sub_bytes slot, 0 elsewhere); only
  `frame_wavelet_encode_residual` emits it, signalled by container
  version 3; v1/v2 streams decode unchanged. Parent binary (built from
  git archive of fa8394299 in /tmp) reproduced the accepted 11119538 B
  exactly; new binary full-24 effort-3 encodes (4 workers): 11115746 B,
  -3792 B vs parent, every image gains (kodim13 -153 B smallest, kodim16
  -163 B largest), mean 3.14098 vs 3.14205. All 24 new streams decode
  pixel-exact with the new binary (cmp-equal PPMs vs parent-binary
  decodes of the parent streams); parent-encoded kodim01/07/20 streams
  decode pixel-exact with the new binary; deterministic re-encode
  (identical sha256 on kodim07); CRC rejects a corrupted stream.
  Sequential kodim01 effort-3 encode 19.5 s vs 20.0 s for the parent
  binary back-to-back on this runner (30 s limit; trial count unchanged).
  check.sh 271/271 (new `MergedRansRoundtripAndSaving`) + fuzz 300 PASS.
  Local sequential `bench.sh` afterwards: 3.14098, all round trips
  pixel-exact (503 s on this runner).
- 2026-12-27 (slim container v4 for merged residual frames): hypothesis was
  that most of the wavelet header is derivable and worthless to transmit.
  In merged mode (the only production residual form, all 24 images) the
  per-subband orient/level/w/h are a pure function of (w, h, effective
  levels, num_planes) via the same split recursion WaveletLift::forward
  uses; sub_bytes is determined by plane_symbols (merged stream at each
  plane's LL slot, 0 elsewhere); and the X6c scale codes are all neutral 0
  because the residual producer pins code 0 (its scale search was removed
  as neutral in an earlier round). Container v4 stores only the
  data-dependent per-subband maxbits; decode reconstructs the rest.
  Emission is gated by wavelet_v4_slim_eligible in wavelet_container.cpp:
  any header whose layout, scale codes or sub_bytes do not match the
  reconstruction exactly (or that carries R6B/R6C/R6D/R7A/R7B blocks) falls
  back to v3, and v1/v2/v3 streams decode unchanged. Saving is
  11 bytes/subband (10 table bytes + 1 scale code) = 528 B on every
  768x512 wavelet image. Parent binary (saved before the change)
  reproduced the accepted 11115746 B exactly with all 24 streams at v3;
  new binary full-24 effort-3 encodes (4 workers): 11103074 B, exactly
  -528 B on every image, all at v4, mean 3.1374 vs 3.14098. All 24 new
  streams and all 24 parent v3 streams decode pixel-exact with the new
  binary; deterministic re-encode (identical sha256 on kodim07); CRC
  rejects a corrupted stream. Sequential kodim01 effort-3 encode 19.4 s
  vs 19.1 s for the parent binary back-to-back on this runner (trial
  count unchanged, 30 s limit). check.sh 271/271 (MergedRans test updated
  to v4 plus reconstructed-scale assertions; odd-size and BD16 merged
  round-trips cover the derivation) + fuzz 300 PASS. Expected harness
  metric 3.1374. Remaining header fat is now small (total_symbols,
  subbands_per_plane/nsub redundancy, global maxbits: single-digit bytes
  per image); the larger next candidates from the 2026-12-26 entry below
  (code-243 trials at every colour, predictor retraining on the rotation
  colours) were not attempted this session and stay open.
- 2026-12-27 (runner-up colour code-243 trial): probed candidate (a) from
  the 2026-12-26 entry with bench-subband (`--mix-mode 6`) at all six mux
  colours on all 24 images, legacy settings vs the code-243-equivalent
  flag set (guard case 13 replicated via --pseudo/--ema-num*/--pseudo*/
  --coarse-* flags; validated on kodim01 colour ROT_GRB: probe net
  499430 B = production 499431 B minus the signalling byte). Code 243 at
  every colour is a never-expand oracle of only -945 B over production,
  and in every gaining image (6/24) the winning code-243 colour ranks
  exactly second in legacy size (rank 1 in 18/24, rank 2 in the 6 gaining
  images, never lower). Shipped: the effort>=3 mux now tracks the legacy
  colour ranking and, when a wavelet stream wins, trial-encodes code 243
  at the legacy runner-up colour before the existing winner-colour code
  trials, keeping it only if the total stream is smaller. Every previous
  candidate is retained, so the new candidate set is a superset of the
  old (never-expands per image by construction); decode is unchanged.
  Gains: kodim05 -277, kodim11 -222, kodim14 -191, kodim01 -104,
  kodim23 -76, kodim13 -75 B; total 11103074 to 11102129 B, expected
  harness metric 3.13713 (vs 3.1374). Ruled out: trialling code 243 at
  all six colours costs five extra encodes for the same -945 B, and
  replacing the legacy colour search with a code-243 colour search at
  equal encode count regresses by at least +1367 B net (min code-243
  size alone beats production on only 14/24 images; other codes at the
  legacy winner beat every code-243 stream on 10 images). Cost is one
  extra wavelet encode per wavelet-muxed image: sequential kodim01
  33.6 to 36.2 s and kodim13 35.7 to 38.5 s on this session runner
  (about 1.7x slower single-core than the CI-class runner quoted in
  the 2026-12-27 slim-container entry, so roughly 21 s/image expected
  there, under the 30 s budget). Full-24 production encodes matched
  the probe exactly on all 24 images, all 24 new streams decode
  pixel-exact (cmp), parent-binary kodim01/07/20 streams decode
  pixel-exact with the new binary, deterministic re-encode (identical
  sha256 on kodim01), CRC rejects a corrupted stream, check.sh
  271/271 + fuzz 300 PASS, and a local sequential `bench.sh` measured
  exactly 3.13713. Corpus note: the canonical Kodak host
  returned 401 in this session, so the local corpus came from a mirror
  converted to PPM and verified against the pinned kodak.sha256 list
  (all 24 hashes match). Remaining from the 2026-12-26 list: (b)
  retraining the baked coefficient predictor on the six rotation
  colours.
- 2026-12-28 (predictor weight set 1 retrained on pooled mux colours,
  container v5): the baked coefficient predictor was trained on YCoCgR
  planes only (train-predictor hardcoded colour 1), but 22/24 production
  winners use rotation colours (baseline binary reproduced the accepted
  11102129 B exactly; final ct bytes: YCoCgR x2, GBR x6, GRB x4, BRG x3,
  RBG x4, LOCO x5). New `pred-diag` probe (stride-16 subsample, integer
  c_hat exactly as the codec): set-0 detail-orient (HL/LH/HH) mean|r|/|c|
  is 0.9240 on YCoCgR vs 0.9256-0.9312 on the rotations, and only ~0.83
  in MSE anywhere, so the predictor is weak on detail bands and mildly
  colour-mismatched. `train-predictor` gained `--colors all|ids`,
  `--stride`, `--init-baked`, `--color-map`, `--seed`, `--prefix`.
  Shipped set 1: fine-tune from the baked weights on pooled six-colour
  samples (stride 6, 28311552 samples, 6 epochs, lr 0.005; trainer
  final mean|r| HL/LH/HH/LL 3.069/3.447/2.698/25.10). Winner-weighted
  diag detail ratio 0.92257 (set 0: 0.92835), LL 0.09444 (0.09516).
  Ruled out by the same diag: winning-colour-only fine-tune (stride 2,
  12 epochs: detail 0.92487, HL worse than set 0), 18-epoch pooled
  fine-tune (0.92313; converged), from-scratch pooled training at the
  original recipe (lr 0.02, 20 epochs: detail 0.9351, worse than set 0,
  though LL best at 0.09134). Shipping form: set-1 weights in
  predictor_data2.inc, signalled by container v5 (slim v4 layout plus
  set 1; `WaveletHeader.pred_v2`); v1-v4 streams decode with set 0
  unchanged and the residual encoder falls back to v4 if a header were
  ever not slim-eligible. The effort>=3 mux tracks the winning
  (colour, learned code) and adds ONE set-1 trial there, kept only if
  smaller (never-expand; candidate set is a superset of production).
  Capture probe (bench-subband, sample-8, colours x {legacy, code-243
  flags} x pred-set, code-243 flags validated at 499430 B on kodim01
  GRB): the limited pred-1 oracle beats the limited set-0 oracle by
  1332 B but never beats the shipped single trial on any sample image
  (production codes 242/244 at the winner are outside the probe set),
  so one trial captures the available gain. Full-24 new binary:
  11102129 to 11101485 B (-644 B; kodim06 -272, kodim01 -134, kodim20
  -111, kodim07 -71, kodim13 -48, kodim05 -8; those six streams are v5,
  the rest byte-identical v4), expected harness metric 3.13695 (local
  sequential bench.sh measured exactly 3.13695). All 24 new streams
  decode pixel-exact (cmp), all 24 parent v4 streams decode pixel-exact
  with the new binary, deterministic re-encode (identical sha256 on
  kodim01), CRC rejects corruption. Sequential kodim01 effort-3 encode
  21.3 s vs 19.7 s baseline binary on this runner (one extra trial;
  30 s limit, CI-class runners are faster). check.sh 272/272 (new
  ResidualRoundtripPredV2: v5 round-trip, v4 interleave, odd size,
  BD16) + fuzz 300 PASS. Remaining in this family: predictor
  capacity/features are the ceiling (detail MSE ratio ~0.82 after
  retraining); per-plane-position specialization (the pooled model has
  no plane feature, and diag plane ratios vary 0.89-0.96 by colour)
  and cross-plane value features are untested for the value predictor;
  the LL-orient model sees only 27648 pooled samples (648 Adam steps
  in 6 epochs), so LL oversampling is also untested.

- 2026-12-29 (parent-magnitude-split coarse context, code 245): the
  coarse-EMA context (symtype, orient, level) pools symbols whose parent
  coefficients differ by orders of magnitude, yet key variants adding
  parent_sig, neighbour-present, ppos or ownmag had all measured worse.
  New probe keys split the coarse context on the parent magnitude bucket
  (pmag). On the code-243-clean sample-8 (kodim02/09/10/16/17/19/21/22,
  production winners exactly code 243 at the probed colour; probe base
  reproduced every production stream exactly): binary strong-parent
  pmag>=4 won -2809 B (8/8), 3-bucket pmag -2924 B, and coordinate tuning
  around the split (coarse weight up, coarse sig rate down) reached
  -5890 B at key 13 (4 buckets pmag <2/2-3/4-5/>=6) with wq 80, coarse
  sig rate 3/128, coarse ref rate 2/128. Ruled out on the same sample:
  key +lc_sig (identical bytes: lc_sig is 0 on the residual path),
  +sibling-present (+221 B), +nmag>=4 (+744 B), sig-only and no-sign
  strong-parent splits (worse than the full split), pmag thresholds
  2/3/5/6 and strong+parent_sig (all behind the 4-bucket key), and a
  global probability stretch around 0.5 in both directions (q8 224-320
  all catastrophic, +69k B or more on sample-8; the blended prediction
  is already calibrated, stretch probe global kept as tooling only).
  Shipped: pseudo_idx 13 rate digit 5 (code 245: code-243 base with
  coarse key 13, wq 80 sign 160, coarse rates sig 3/sign 1/ref 2, gate 8,
  fine rates pinned 2/2/3; LearnedCodeGuard installs/restores the key
  like every other coarse setting). The effort>=3 mux trials code 245
  at best_stream_ct (the colour of the stream winning so far, which
  captures the runner-up-colour images a legacy-colour trial misses;
  probed on kodim01/05/11/13/14/23) after the existing code trials and
  before the pred-set-1 trial, which then follows code 245 when it wins
  (never-expand). The code-210 trial is dropped to fund it at unchanged
  encode count (audit of the 24 baseline streams: winners 243x14, 244x6,
  242x2, 226x2, 210 never; decoder still accepts 210). Full-24 probe at
  the production winning colours (code-243 base + key13 settings):
  never-expand oracle -12539 B (20/24 gain; kodim06/15/20/24 keep their
  streams byte-identical). Full-24 production encodes with the new
  binary matched the probe exactly on all 24 images: 11101485 to
  11088946 B, expected harness metric 3.1334 (vs 3.13695). All 24 new
  streams decode pixel-exact (cmp vs baseline-binary decodes and vs the
  source PPMs), all 24 pre-change streams decode pixel-exact with the
  new binary, deterministic re-encode (identical sha256 on kodim01/07),
  CRC rejects corruption. Sequential kodim01 effort-3 encode 52 s on
  this loaded session runner (load average ~3-5; trial count unchanged
  by the 210-for-245 swap, so the CI-runner budget statement is
  unchanged from the accepted stream). check.sh 272/272 (code 245 added
  to ResidualRoundtripLearnedCode) + fuzz 300 PASS. Left in this family:
  code 245 at a second colour (the runner-up lesson suggests little),
  finer pmag bucket edges (the plateau between the top configs was
  <50 B on sample-8), and combining the pmag split with a second split
  bit (pool grows past 288 contexts; key12 strong+parent_sig was worse).
- 2026-12-29 (second MLP weight set fine-tuned on the production walk,
  code 246): the baked learned-context MLP (set 0) was trained by
  `train-learned` on DIRECT YCoCgR coefficients, but production codes
  predictor residuals under six rotation colours, and the fine EMA leans
  on this prior (significance/refinement pseudocounts 192/384). New probe
  tooling (`dump-mlp-samples` plus a sink in LearnedModel::update, inactive
  by default and byte-identical when off, verified sha256 on kodim01)
  dumped (feature, bit) samples of the exact residual encode walk at
  code-245 settings pooled over all six mux colours (stride 64, 19.39M
  samples, 278860 distinct feature vectors after aggregation). Set 0
  measures BCE 0.3176 nats on that walk (all-24 aggregate), and its sign
  prior is worse than a coin flip there (0.723 vs ln2 0.693 on held-out
  images). Fine-tuning set 0 in Python (Adam, lr 0.003, 30 epochs,
  count-weighted BCE) on 18 images and evaluating on 6 held-out images
  (kodim01/05/06/13/20/24): 0.3221 vs 0.3266 nats at the production clamp
  (sign bits 0.685 vs 0.723, significance 0.2290 vs 0.2299, refinement
  0.6422 vs 0.6437); from-scratch training landed at the same place
  (0.3228), so fine-tuning was shipped. Widening the second set's output
  clamp from [0.02, 0.98] to [0.001, 0.999] is worth a further ~0.005 nats
  on held-out data for both weight sets, but set 0 cannot change clamp
  without breaking old streams, so only the new set uses it. Shipped:
  set-1 weights in learned_ctx_data2.inc (fine-tuned on all 24 pooled,
  BCE 0.3070 at the wide clamp vs 0.3176 production), selected by
  learned code 246 (pseudo_idx 13 rate digit 6: code-245 settings plus
  mlp set 1; LearnedCodeGuard installs/restores learned_mlp_set and the
  memoisation cache key includes the set, so set-0 streams decode
  byte-identically). The effort>=3 mux trials code 246 at best_stream_ct
  after code 245, keeping it only if smaller (never-expand; pred-set-1
  trial then follows 246 when it wins). Probe (bench-subband --mlp-set,
  code-245 flags, winning colours): set1-set0 = -452/-547/-572/-484/-578/
  -641 B on kodim01/06/13/20/03/24, and the set-0 probe reproduces
  production exactly on kodim03 (397721 B + 1 flag byte). Full-24
  production encodes with the new binary: 11088946 to 11077440 B
  (-11506 B; code 246 wins 23/24, six with pred-set 1, kodim15 keeps 242;
  largest kodim14 -648 B, smallest nonzero kodim06 -204 B), harness
  metric 3.13015 measured locally by sequential bench.sh (vs 3.1334;
  per-image sizes byte-identical to the parallel encodes). All 24 new
  streams and all 24
  pre-change streams decode pixel-exact with the new binary (cmp vs
  sources), deterministic re-encode (identical sha256 on kodim01), CRC
  rejects corruption. Sequential kodim01 effort-3 encode 28.4 s new vs
  29.2 s baseline back-to-back on this slow session runner (one extra
  warm-cache trial; CI-class statement unchanged from prior entries).
  check.sh 272/272 (ResidualRoundtripLearnedCode extended to code 246 +
  mlp-set leak/interleave checks) + fuzz 300 PASS. Left in this family:
  retraining at pred-set-1 residuals as well (samples here are set-0
  residuals pooled over colours; six production streams now code set-1
  residuals through a set-1 prior trained on set-0 residuals), a wider
  clamp retune of the fine pseudocounts around code 246, and from-scratch
  larger MLP capacity (scratch training at the same 64/32 shape matched
  fine-tuning, so capacity is untested, not the data).

- 2026-12-30 (wider-clamp retune of code 246, code 247): hypothesis was
  that the code-246 neighbourhood was tuned for the old MLP clamp, so
  the wide-clamp second set (the e0027 "wider clamp retune" leftover)
  wants different fine pseudocounts and coarse settings. Baseline
  binary reproduced the accepted 11077440 B exactly (audit: code 246
  wins 23/24, code 242 wins kodim15, pred-set 1 on kodim01/05/06/07/13/
  20). Coordinate sweeps on top of code 246 (bench-subband at the
  production winning colours and predictor sets; probe base reproduced
  every production stream exactly except kodim15, where 242 is the
  winner and the 246 probe is +172 B): 53 single-step configs on
  sample-8 (kodim01/02/03/06/07/13/20/24) were a flat plateau (best
  single steps: coarse sig rate 6/128 -880 B, coarse wq 64 -665 B,
  sig pseudo 384 -549 B, gate 32 -322 B winning 8/8; keys 11/5, most
  fine-rate and blend changes lost), but the top directions stack:
  sig pseudo 384 + coarse wq 64 + coarse sig rate 6/128 + gate 32 +
  sig blend 0.02 measured -2833 B on sample-8 (wins 8/8) and a
  never-expand oracle of -7062 B full-24 (22/24 gain; kodim09/19 keep
  code 246). Shipped as pseudo_idx 13 rate digit 7 (code 247:
  LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM13_CS6_CN2_MLP2; guard
  case 13 installs the retuned point and restores everything else, so
  pre-change streams decode unchanged). The mux trials code 247 at
  best_stream_ct in place of the code-245 trial at unchanged encode
  count (audit: code 245 is the final winner on 0/24 baseline streams
  and code 246 is trialled at the same colour right after, so no
  baseline stream can change; decoder still accepts 245); the
  pred-set-1 trial then follows code 247 when it wins. Full-24
  production encodes with the new binary matched the probe exactly
  on all 24 images: 11077440 to 11070378 B (-7062 B; largest kodim15
  -814 B, kodim24 -794 B; kodim09/19 byte-identical at code 246),
  harness metric 3.12816 measured locally by sequential bench.sh (vs 3.13015). All 24 new streams
  and all 24 pre-change streams decode pixel-exact with the new
  binary (cmp vs sources), deterministic re-encode (identical sha256
  on kodim01), CRC rejects corruption. Sequential kodim01 effort-3
  encode 30.9 s new vs 30.6 s baseline binary back-to-back on this
  runner (trial count unchanged; CI-class statement unchanged).
  check.sh 272/272 (ResidualRoundtripLearnedCode extended to code
  247) + fuzz 300 PASS. Ruled out this session by held-out BCE
  (dump-mlp-samples stride 64, 19.39M samples, train on 18 images,
  held out kodim01/05/06/13/20/24, aggregated counts, numpy Adam):
  baked set 1 measures 0.31592 nats wide-clamp on the held-out split;
  from-scratch larger MLPs at 60 epochs measure worse (64x32 0.31786,
  128x32 0.31742, 128x64 0.31675, 96x48 0.31735), and further
  fine-tuning set 1 (lr 0.001-0.003, 60-200 epochs) also measures
  worse (0.31615-0.31634), so capacity/more-training at this recipe
  is closed (the 128x64 200-epoch scratch run was cut by timeout
  before reporting; no capacity number above beats set 1 anyway).
  Still open from e0027: retraining at pred-set-1 residuals (only
  six streams code those residuals, and the pred-1 deltas themselves
  are -8..-272 B/image, so the expected MLP gain there is small).

- 2026-12-30 (fine-context parent-magnitude split, code 248): the fine
  EMA context (symtype, orient, parent_sig, fc, dg, nmag, ownmag, ppos,
  level) ignores pmag entirely; only the coarse EMA splits on it (code
  245+). Hypothesis: splitting the fine context on a binary pmag>=4 bit
  (new probe global learned_fine_pmag mode 2, default off) sharpens the
  fine calibration for strong-parent symbols at zero transmitted cost.
  Baseline binary reproduced the accepted 11070378 B exactly (audit:
  code 247 wins 22/24, code 246 wins kodim09/19 by 10-13 B, pred-set 1
  on kodim01/05/06/07/13/20). Coordinate sweeps on top of code 247
  (bench-subband at the production winning colours and predictor sets;
  probe base reproduced every production stream exactly, 65 configs on
  sample-8 then stacking rounds): finepm>=4 alone -1122 B (wins 8/8),
  finepm>=3 -2165 B (8/8), finepm>=5 -1635 B; the 4-bucket fine split
  (-676 B, mixed), sign-only splits (+49/+277 B) and pmag>=2 (+950 B vs
  fm>=4) all lost, and a 65-config single-step sweep of every other
  247 knob (pseudocounts, fine/coarse rates and weights, gate, blends,
  coarse keys 17/18/20/21) was a flat plateau (best other single step
  blend0 0.05 at -380 B). Stacking around the fine split: coarse key 19
  (pmag buckets <3, 3-4, 5-6, >=7) at finepm>=4 -1294 B further, then
  significance blend 0.08 and coarse sig rate 10/128 reached the shipped
  point (finepm>=3 + key19 conflicts, +1040 B, so the combination is
  threshold-specific). Also probed and not shipped: code 247 at the
  legacy runner-up colour (sample-8 oracle only -90 B, kodim24), and a
  second 248-family trial (finepm>=3 config as a separate never-expand
  trial adds only -332 B full-24 over the shipped point). Shipped as
  pseudo_idx 13 rate digit 8 (code 248:
  LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM2;
  the guard installs/restores learned_fine_pmag mode 2 and resets it to
  0 for every other code, so pre-change streams decode unchanged; the
  fine pool doubles only under mode 2/4-style splits). The mux trials
  code 248 at best_stream_ct in place of the code-246 trial at
  unchanged encode count (audit: 248 beats the production stream on
  kodim09/19 too, -102/-246 B, where 246 was the winner; decoder still
  accepts 246); the pred-set-1 trial then follows code 248 when it
  wins. Full-24 probe at the winning colours/pred-sets: -9366 B
  (wins 24/24, smallest kodim09 -102 B, largest kodim24 -873 B).
  Full-24 production encodes with the new binary matched the probe
  exactly on all 24 images: 11070378 to 11061012 B, expected harness
  metric 3.12551 (vs 3.12816). All 24 new streams (all code 248;
  pred-set 1 on kodim01/05/06/07/13/20 as before) and all 24
  pre-change streams decode pixel-exact with the new binary (cmp vs
  sources), deterministic re-encode (identical sha256 on kodim01),
  CRC rejects corruption. Sequential kodim01 effort-3 encode 41.1 s
  new vs 40.8 s baseline binary back-to-back on this slow session
  runner (trial count unchanged; CI-class statement unchanged).
  check.sh 272/272 (ResidualRoundtripLearnedCode extended to code 248
  + fine-pmag leak/interleave checks) + fuzz 300 PASS. Left in this
  family: the fine-context dimensions themselves (fc/dg/ppos buckets
  were never re-swept since X3b; a coarser or finer fine key at the
  248 point is untested), per-symtype fine-pmag thresholds (sign/ref
  splits lost standalone, but at the 248 point untested), and the
  second-trial fm>=3 config above (-332 B full-24, rejected only on
  encode-time grounds).

- 2026-12-31 (fine sibling-magnitude split, code 249): the fine EMA
  context still ignored sib_mag (already-coded sibling-orientation
  magnitude, HL<->LH), which the MLP prior sees but the EMA pools over,
  the same structural gap the pmag split (code 248) exploited. New
  probe-only fine_pmag modes 10-25 (bench-subband --fine-pmag; mode 12
  shipped, the rest kept as tooling). Baseline binary reproduced the
  accepted 11061012 B exactly (audit: code 248 wins 24/24, pred-set 1
  on kodim01/05/06/07/13/20). Coordinate sweeps on top of code 248
  (bench-subband at the production winning colours and predictor sets;
  probe base reproduced every production stream exactly, sample-8
  kodim01/02/03/06/07/13/20/24): pmag>=4 plus sib_mag>=2 (mode 12) won
  -1045 B (8/8); sib_mag > 0 / >= 3 / >= 4 / 3-bucket measured -537 /
  -704 / -333 / -841 B, sibling-bit-for-significance-only -1001 B and
  sibling-bit-except-sign -1030 B (all behind mode 12), pplag splits
  -164 B mixed and +66 B,
  per-symtype pmag thresholds worse (+1016/+1150 B), pmag>=4 except
  sign -15 B (noise), except refinement +106 B, and fm>=3 at the 248
  point +1186 B (the threshold-specific conflict from the 248 entry).
  Single-step knob sweep at mode 12 was flat except coarse weight:
  wq 57 (-1198 B sample-8) stacked, wq 51 similar with more regressions;
  coarse keys 13/17/21, coarse sig rates 6/14, gate 8/64, sig pseudo
  256/512, blends and per-symtype rate/pseudo steps all lost to the
  plain mode-12 point, and stacking steps on (mode 12, wq 57) gained at
  most a further 24 B (sig blend 0.05, not shipped). Full-24 probe at
  the (mode 12, wq 57) point: raw -3252 B, never-expand oracle
  -3419 B (22/24 raw wins; kodim09 +41 B and kodim20 +126 B at their
  winning predictor sets, and kodim20's candidate also loses at
  predictor set 0 by +127 B, so the set-1 follow-on trial there still
  runs on code 248). Shipped as pseudo_idx 13 rate digit 9 (code 249:
  LEARNED_CODE_R2_P384_C57_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM12;
  the guard installs/restores learned_fine_pmag mode 12, fine pool x4,
  and resets it to 0 for every other code, so pre-change streams decode
  unchanged). The mux trials code 249 at best_stream_ct in place of the
  code-247 trial at unchanged encode count (audit: code 248 is the
  final winner on 24/24 baseline streams and code 249 is trialled at
  the same colour right before it, so no baseline stream can change;
  decoder still accepts 247); the pred-set-1 trial then follows code
  249 when it wins. Full-24 production encodes with the new binary
  matched the probe exactly on all 24 images: 11061012 to 11057593 B
  (-3419 B; largest kodim24 -448 B, kodim09/20 byte-identical at code
  248), 0 regressions. All 24 new streams and all 24 pre-change streams
  decode pixel-exact with the new binary (cmp vs sources),
  deterministic re-encode (identical sha256 on kodim01), CRC rejects
  corruption. Sequential kodim01 effort-3 encode 18.5 s on this runner
  (trial count unchanged; CI-class statement unchanged). check.sh
  272/272 (ResidualRoundtripLearnedCode extended to code 249 + sib
  interleave checks) + fuzz 300 PASS. Local sequential bench.sh
  measured 3.12454 (vs 3.12551). Left in this family: a combined
  pmag+sib+pplag split (pool x8; pplag alone was mixed), the
  fine-context dimensions themselves (fc/dg/ppos buckets never re-swept
  since X3b; a coarser key merging dg or using nbsig is untested at the
  249 point), a second never-expand trial at (mode 12, wq 64) (combined
  full-24 oracle -3554 B vs the shipped -3419 B, rejected on
  encode-time grounds), and lc_mag as a fine feature (the residual
  path passes no luma magnitudes, so that needs new plumbing, not a
  probe flag).

- 2026-12-31 (coarsened fine key: sig drops ppos, code 250): the fine
  EMA key (fc, dg, nmag, ownmag, ppos buckets) was never re-swept since
  X3b, and codes 248/249 only ever ADDED splits (pmag, sib_mag) on top of
  it. Hypothesis: some fine-key dimensions now fragment the EMA more
  than they inform, because the MLP prior already sees the full
  features; coarsening one per symtype should sharpen the fine
  calibration at zero transmitted cost. New probe-only fine_pmag modes
  26-28 (mode 12 + pplag bit) and 30-72 (coarsenings on the mode-12
  base, kept as tooling; mode 63 shipped). Baseline binary reproduced
  the accepted 11057593 B exactly (audit: code 249 wins 22/24, code 248
  wins kodim09/20, pred-set 1 on kodim01/05/06/07/13/20). Sample-8 at
  code-249 settings (probe base reproduced every production stream
  exactly): pplag stacks dead (modes 26-28: +51/+196/+368 B vs
  production); global coarsenings mostly lost (drop fc +1826,
  merge fc+dg +1421, ownmag-binary +399, nmag-4 +303, drop parent_sig
  +510, fc/dg-3-bucket +1008, drop dg +191 vs production) except ppos:
  drop ppos -2133 B, ppos-4-bucket -655 B. Per-symtype ppos drops
  isolated the effect: sig-only -2253 B, sign-only byte-identical to
  mode 12 (ownmag == ppos for sign bits, so the digit is redundant
  there; dropping ownmag for sign is likewise identical), ref-only
  +121 B vs mode 12. Binary/3-bucket ppos (modes 45-50: -777..-1782 B)
  all sat behind the sig-only drop. Stacking on the sig drop: ref dg
  drop (mode 61) -2455 B, sig nmag-to-4-buckets (mode 56) -2367 B,
  both stacked = mode 63, -2567 B sample-8. Ruled out on the same
  sample: sig fc drop (+1330 B as mode 55), sig level drop (-1444 B
  total, behind mode 39), sig parent_sig drop, sig dg drop stacks,
  ref ppos bucketing on top of 61, sign-type coarsenings (modes
  69-71, all behind their bases). Single-step knob sweep at mode 63
  (38 configs): best steps sig pseudo 512 (-2711 B), ref fine rate 2
  (-2682 B), sig blend 0.12 (-2651 B), coarse wq 51 (-2647 B), ref
  pseudo 512 (-2617 B); coarse keys 13/17/20/21, gate 8/64/0, coarse
  sig rates 3/6/14, most fine-rate steps lost. Stacked point probed
  full-24 at the winning colours/pred-sets: sig pseudo 512, ref pseudo
  512, ref fine rate 2/128, coarse wq 51, sig blend 0.18 gives raw
  -6423 B vs production, wins 24/24 (smallest kodim22 -57 B, largest
  kodim24 -609 B; blend 0.20 -6427 B and 0.16 -6324 B full-24, a flat
  plateau; pseudo 384 base -3443 B raw). Shipped as pseudo_idx 13 rate
  digit 10 (code 250:
  LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM63_BL18;
  guard installs mode 63, fine pool x4 same as 249, resets to 0 for
  every other code, so pre-change streams decode unchanged). The mux
  trials code 250 at best_stream_ct before the 249 trial, in place of
  the code-244 trial (audit: 244 is final winner on 0/24 baseline
  streams; decoder still accepts it), so encode count is unchanged and
  every baseline stream can still be produced; the pred-set-1 trial
  then follows code 250 when it wins. Full-24 production encodes with
  the new binary matched the probe exactly on all 24 images:
  11057593 to 11051170 B (-6423 B; code 250 wins 24/24), expected
  harness metric 3.12273 (vs 3.12454; computed with the bench.py
  formula from the parallel encodes, not a sequential bench.sh run).
  All 24 new streams and all 24 pre-change streams decode pixel-exact
  with the new binary (cmp vs sources), deterministic re-encode
  (identical sha256 on kodim01), CRC rejects corruption. Sequential
  kodim01 effort-3 encode 55.9 s vs 55.0 s baseline binary on this
  runner (trial count unchanged; CI-class statement unchanged).
  check.sh 272/272 (ResidualRoundtripLearnedCode extended to code 250
  + mode-63 interleave checks) + fuzz 300 PASS. Left in this family:
  a code-250 trial at the legacy runner-up colour (the code-243
  runner-up lesson; untested for 250), per-symtype fc coarsening for
  sign/refinement (sig fc drop was bad, mode 55), ownmag bucketing
  per symtype (global binary was +399 B), and lc_mag as a fine feature
  (still needs residual-path plumbing, not a probe flag).

- 2027-01-01 (fine lc_mag split, codes 251/252): the fine EMA key
  ignored lc_mag/lc_sig entirely on the residual path (the residual
  frame passed no luma magnitudes, so both MLP features were 0
  there) - the last MLP feature left unpooled, the same structural
  gap codes 248 (pmag) and 249 (sib_mag) exploited. Hypothesis:
  splitting the fine context on the co-located plane-0 residual
  magnitude serves chroma calibration the same way. New probe
  plumbing: the residual frame passes plane-0 |R| as the existing
  luma_mag reference for planes > 0 (decode mirrors from the
  decoded plane-0 residuals, which decoded_all already holds
  pre-post-pass), gated on fine_pmag modes 73-86; a learned_lc_mlp
  gate (default on = historical) zeroes lc inside the MLP forward
  only, so split-only probes keep the exact code-250 prior.
  Baseline binary reproduced the accepted 11051170 B exactly
  (probe base at the winning colours/pred-sets matched production
  -1 flag byte on all 24; pred-set 1 on kodim01/05/06/07/13/20).
  Sample-8 at the winners: every split-only lc variant won
  (m77 3-bucket -3544 B, m76 >=4 -2996, m78 sig-only>=3 -2660,
  m73 >=3 -2429, m75 >=2 -2178, m80 +lc_sig -2366), while feeding
  lc to the MLP lost everywhere (+3206..+5421 B; both baked sets
  were trained with lc == 0 on this walk, so their lc weights are
  out-of-distribution here). Edge sweep on m77: sig-only 3-bucket
  (mode 83) a further -426 B (8/8), sig+ref 3-bucket (85) -202 B,
  4-bucket (82) -171 B mixed, shifted edges (81/86) lost on
  kodim20 (+505/+509 B). Single-step knob sweep at mode 83
  (32 configs) was flat except blend0: 0.12 won -588 B sample-8
  (kodim20 -627 of it). Full-24 probe at the winners: mode 83
  raw -8910 B, wins 24/24 (smallest kodim21 -36 B, largest
  kodim24 -862 B); blend0.12 variant raw -9108 B, combined
  never-expand oracle -9663 B. Shipped as pseudo_idx 13 rate
  digits 11/12 (codes 251/252: code-250 settings + mode 83 +
  lc_mlp off, blend0 0.18 / 0.12; guard installs/restores mode
  83 and the lc gate, resets both for every other code, so
  pre-change streams decode unchanged). The mux trials 251 then
  252 at best_stream_ct in place of the code-249 and code-248
  trials at unchanged encode count (audit: code 250 is the final
  winner on 24/24 baseline streams, so neither dropped trial
  ever produced the final stream; decoder still accepts both);
  the pred-set-1 trial then follows the winning code.
  Full-24 production encodes with the new binary matched the
  probe exactly on all 24 images: 11051170 to 11041507 B
  (-9663 B), harness metric 3.12000 measured locally by
  sequential bench.sh (vs 3.12273; per-image sizes identical to
  the parallel encodes).
  All 24 new streams decode pixel-exact (cmp vs sources), all
  24 pre-change streams decode pixel-exact with the new binary,
  deterministic re-encode (identical sha256 on kodim07), CRC
  rejects corruption. Sequential kodim01 effort-3 encode 33.3 s
  vs 33.1 s baseline binary back-to-back on this runner (trial
  count unchanged; CI-class statement unchanged). check.sh
  272/272 (ResidualRoundtripLearnedCode extended to codes
  251/252 + lc-mlp leak/interleave checks) + fuzz 300 PASS.
  Left in this family: a code-251 trial at the legacy runner-up
  colour (kodim24's oracle colour c11 is 70 B better than its
  production c9 at code-250 settings, untested at 251), a coarse
  lc split (key-19 pmag buckets x lc bit fits the 576-entry
  coarse pool), a blend0.08 third variant (sample-8 -803 B at
  the m83 point, kodim20-driven, untested full-24), and an MLP
  retrain with lc populated on the residual walk (would make
  the full variant viable in principle; the dump tooling now
  records real lc values under modes 73-86).

- 2027-01-01 (coarse lc_mag split, codes 253/254): the coarse EMA
  context (key 19: parent-magnitude buckets) pooled over lc_mag
  entirely, while the fine key has split on it for significance bits
  since code 251 (mode 83). Hypothesis: crossing the coarse key with
  an lc_mag digit sharpens the sign/refinement coarse calibration
  (sign coarse weight 160/256) at zero transmitted cost, the same
  structural gap codes 248/249/251 exploited in the fine key. New
  probe-only coarse keys 22-29 (key 19 crossed with lc binary/threshold/
  lc_sig/3-bucket digits, all-symtype and per-symtype forms; the
  3-bucket keys need an 864-entry coarse pool, up from 576, with every
  pre-existing key still indexing only the low 576 entries; keys
  22-25/27-29 kept as tooling, key 26 shipped). Baseline binary
  reproduced the accepted 11041507 B exactly (audit: code 251 wins
  17/24, code 252 wins kodim06/11/15/19/20/21/22, pred-set 1 on
  kodim01/05/06/07/13/20). Sample-8 at code-251 settings (probe base
  reproduced every production stream exactly): every lc coarse variant
  except lc_sig and the sign/ref-only form won against the 251 point
  (key 26 3-bucket -1050 B raw, key 23 binary >=4 -800 B, key 24
  >=3 -735 B, key 27 sig-only 3-bucket -801 B, key 28 lc_sig +290 B,
  key 29 sign/ref-only +514 B). Two coordinate rounds on sample-8
  (38 configs: coarse wq 44/57/64, gate 8/64, coarse sig rates 6/14/16,
  sign wq 128/192, coarse sign/ref rates, blends 0.04-0.18) were a flat
  plateau; the sample-8 leaders (blend 0.08 at key 26, wq 57 step)
  did not survive full-24. Full-24 probe at the winning colours and
  predictor sets: key 26/blend 0.18/wq 51 raw -2656 B (23/24 wins,
  kodim20 +153 B), key 26/blend 0.12/wq 57 oracle -2811 B (raw -2714,
  22/24), key 23/blend 0.08 oracle -2676 B, key 26/blend 0.08/wq 57
  raw -2049 B (18/24 wins but kodim20 -960 B); the shipped pair
  (blend 0.18/wq 51 + blend 0.08/wq 57 at key 26) is a never-expand
  oracle of -3924 B and improves all 24 images (smallest kodim21
  -30 B). Ruled out full-24: blend 0.08 at the old key 19 (oracle
  only -426 B, raw +956 B: the e0032 sample-8 third-variant signal
  was kodim20-driven, closed), key 26/blend 0.08 plain (oracle
  -2183 B), and a third code (best triple oracle -4036 B, only
  +112 B over the pair, not worth an encode slot). Shipped as
  pseudo_idx 13 rate digits 13/14 (codes 253/254; the guard installs
  coarse key 26 and resets it to 0 for every other code, so
  pre-change streams decode unchanged). The mux trials 253 then 254
  at best_stream_ct in place of the code-251 and code-252 trials at
  unchanged encode count (the probed pair improves every baseline
  stream, so no baseline stream can regress on Kodak-24; decoder
  still accepts 251/252); the pred-set-1 trial then follows the
  winning code. Full-24 production encodes with the new binary
  matched the probe exactly on all 24 images: 11041507 to
  11037583 B (-3924 B; code 253 wins 21/24, code 254 wins
  kodim06/20/21; largest kodim20 -960 B, smallest kodim21 -30 B),
  harness metric 3.11889 measured locally by sequential bench.sh
  (vs 3.12000; per-image sizes identical to the parallel encodes). All 24 new streams and all 24
  pre-change streams decode pixel-exact with the new binary (cmp vs
  sources), deterministic re-encode (identical sha256 on kodim01),
  CRC rejects corruption. Sequential kodim01 effort-3 encode 41.6 s
  vs 41.7 s baseline binary on this runner (trial count unchanged;
  CI-class statement unchanged). check.sh 272/272
  (ResidualRoundtripLearnedCode extended to codes 253/254 + coarse
  key-26 interleave checks) + fuzz 300 PASS. Left in this family:
  a coarse sib_mag split at the 253 point (key 19 x sib_mag >= 2 fits
  the 576-entry pool; untested), an MLP retrain with lc populated on
  the residual walk (both contexts now split on lc while the prior
  still zeroes it), and a code-253 trial at the legacy runner-up
  colour (kodim24's c11 oracle at code-250 settings was 70 B;
  untested at 253, where kodim24 already gains -388 B at its
  production colour).

## Open ideas worth a session

1. JPEG XL style self-correcting weighted predictor (four sub-predictors,
   error-weighted blend) as one MA-tree property and as a predictor choice.
   Note S1/D1 measured W/NLMS variants worse under ZFF; needs a concrete
   structural delta before retrying.
2. Logistic mixing of two or three context models per bit (PAQ-style), with
   a small learning rate; measure the decode-time cost.
3. More per-image trials inside the 30 s budget, now funded by the
   byte-identical MLP memoisation (2026-12-19): sequential effort-3 encode
   is 13-15 s/image with six colour candidates (each extra warm-cache
   candidate costs roughly 1-1.5 s). Remaining trial dimensions against
   the current production stream, in expected-value order: (a) LearnedModel
   K/EMA/blend are now swept (2026-12-19 entry): EMA shift 6 shipped as a
   winning-colour trial; blend>0 and pseudo 128 do not stack with it.
   Left in this family: EMA 6 at every mux colour measured 0 oracle
   capture on a 6-image winner sample (2026-12-20), so closed; fractional
   EMA rate 3/128 shipped as a winning-colour trial (2026-12-20) along
   with pseudo-96@shift6; other numerators measured worse on the quad
   (num 5) or between shifts 5/6 (num 1 = shift 7). Small blend (0.02) at
   shift 6 and pseudo 44 at rate 3 shipped as winning-colour trials
   (2026-12-20, -656 B full-24); pseudo 80/112 at rate 2 measured only
   -52/-36 B full-24 oracle (dominated, not shipped). Remaining: finer
   blend values per image (0.015-0.03 were flat on the sample), and
   EMA-rate-by-subband signalling. Update 2026-12-22: the integer coarse
   per-subband EMA mix (72 contexts, key (symtype, orient, level), weights
   51-57/256 at coarse rates 12-16/128) shipped as learned codes 146/162
   (-44785 B full-24). Coarse-key variants +parent_sig and
   +neighbour-present measured worse on sample-8; coarse rates 24-32/128
   and weight 90/256 fall off the plateau. Left in this family:
   coarse mix trialled at every mux colour
   (measured 2026-12-24 at code-194 settings: full-24 oracle -799 B,
   not shipped on encode-time grounds), and finer per-image
   weight/rate picks (the plateau is flat to a few hundred bytes).
   Update 2026-12-23: per-symtype weights probed: down-weighting any
   symtype hurts, count-gate is neutral-to-worse; sign weight 90 (base
   57, cnum10, pseudo96) shipped as code 178 (-3817 B full-24 oracle).
   Update 2026-12-23 (later): per-symtype coarse RATES shipped as code
   194 (sig 12/128, sign 1/128 at wq 208, ref 3/128, pseudo 160, base wq
   51; -16360 B, wins 24/24 including the old code-162 images kodim03/15/
   24, so the sign-tuned-for-162 idea is superseded). Coarse keys +ppos
   and +ownmag probed: ppos worse everywhere, ownmag within noise; not
   shipped. Left here: finer per-symtype rate/weight picks around code
   194 (coordinate plateau is flat to a few hundred bytes per step; the
   full ~130-config oracle top was only ~700 B above the shipped single
   config), and per-symtype FINE EMA rates;
   Update 2026-12-24: per-symtype FINE EMA rates probed flat (best
   -121 B sample-8) and are closed; per-symtype fine PSEUDOCONTS shipped
   as code 210 (sig 160, sign 8, ref 384, coarse sign wq 160, coarse sig
   rate 16; -3449 B full-24, wins 24/24). Count-gate re-probed at code-194
   settings: neutral (best -7 B sample-8). Code-194 (and by extension
   code-210) trialled at every mux colour: full-24 oracle only -799 B for
   five extra encodes per image, not worth the encode-time risk.
   Update 2026-12-25: per-symtype blend probed dead both directions
   (positive hurts significance/sign monotonically, refinement neutral;
   negative hurts significance) - closed, override kept as probe tooling
   only. Finer sign pseudocounts shipped as code 226 (sign pseudo 1 on
   the 0.5-1 plateau, refinement fine EMA rate 3/128; -508 B full-24
   never-expand). Per-symtype fine EMA rates re-probed at that point:
   only refinement num 3 won (shipped); significance/sign rates, coarse
   keys 1/2, and coarse weight 38/64 all lost. Left in this family: the
   self-correcting weighted predictor (item 1). (Resolved 2026-12-25
   later: the trial audit shipped, codes 242/243/244 added and the nine
   never-winning codes plus the shift-6 trial dropped from the mux, see
   the session entry above; code 210 now wins nowhere on Kodak-24 but is
   kept as a trial. The code-226 coordinate neighbourhood is swept: no
   broad winner beyond the shipped gate/pseudo points.)
   (b) per-image legacy mix_mode 0/1/3 trial beside mode 6 measured worse
   than mode 6 at fixed Learned settings on an 8-image sample (2026-12-20),
   so closed.
   The proxy-choice technique (marginal entropy, no re-encode) now
   covers the LH5 cell and, since 2026-12-18, every legacy-residual detail
   cell (mix_mode 6). Measured dead ends on the quad in that session:
   flipping legacy-direct cells by proxy (mode 5, +136 B mux), flipping LL
   bands (part of modes 1/4 losses), HH-only proxy (mode 2, -152 B mux,
   almost no flips despite large standalone HH oracle nets).
4. Remaining direct/residual cells after mix_mode 6: the measured full-24
   gain was -3353 B against a standalone-oracle remaining gap of about
   4265 B, so little standalone headroom is left in this dimension. Weak
   cells not flipped by the proxy on a given image are per-image choices,
   not fixed-rule candidates. Ruled out: X5a luma reference for residual
   chroma (+0.06% quad).

Resolved: joint colour x predictor exhaustive search measured ~0.00% gain
over production choices on kodim01/kodim03 (probe, full-res trial bytes);
per-plane predictor also tied the global pick there. Do not re-run without
new evidence. Per-image colour search already exists (legacy set + D4c
rotations in analyze()).

Resolved 2026-12-26: merged per-plane rANS streams shipped (container
v3, -3792 B full-24; see session entry). Merging the three plane streams
into one global stream would save only two more flushes per image
(~8 B) and is not worth another container change. Coefficient-predictor
scale (r = c - a*c_hat, a != 1) probed dead as a global lever the same
session (chroma LL wants a = 1 exactly; detail cells within noise);
per-cell scale beside the direct/residual proxy would chase at most
~10 B/image and is not recommended. Next candidates in order: (a) trial
the winning learned code (243) at every mux colour instead of only the
legacy-winning colour (full-24 oracle was -799 B at code-194 settings,
rejected then on encode-time grounds; the 2026-12-25 dead-trial audit
freed seven encodes per image, but adding five colour trials still needs
a sequential encode-time check at or under the 30 s budget on a CI-class
runner); (b) retraining the baked coefficient predictor on the six mux
rotation colours (train-predictor still collects YCoCgR planes only,
from before the rotations entered the mux).

Resolved 2026-12-27: slim container v4 shipped for merged residual frames
(derivable layout/sub_bytes/neutral scale codes omitted, -528 B per wavelet
image, -12672 B full-24, expected 3.1374; see session entry). Header
overhead is now about 100 B/image, so further container slimming (the
remaining total_symbols/num_planes redundancies) is single-digit bytes and
not worth a session on its own. (a) resolved later on 2026-12-27: a
code-243 trial at the legacy runner-up colour captures the full
every-colour oracle (-945 B full-24 probed) for one extra encode (see
the session entry above). (b) resolved 2026-12-28: retrained
pooled-colour predictor weights shipped as weight set 1 under
container v5 with a never-expand winning-config trial (-644 B
full-24, expected 3.13695; see the session entry above). Predictor
capacity/features are now the ceiling in this family.

Resolved 2027-01-01: the fine-context lc_mag split shipped as codes
251/252 (mode 83, lc zeroed in the MLP prior; -9663 B full-24, see
the session entry). The lc plumbing it needed (plane-0 residual
magnitudes on the residual path) is now in place behind the
learned_lc_mlp gate, so an MLP retrain with lc populated, or a
coarse-context lc split, are probe-flag experiments now rather
than plumbing projects.

Resolved 2027-01-01 (later): the coarse-context lc_mag split shipped
as codes 253/254 (coarse key 26, 864-entry pool; pair oracle
-3924 B full-24, expected 3.11889; see the session entry). The
blend-0.08-at-key-19 third variant from the e0032 leftovers is
closed (full-24 oracle only -426 B). Both contexts now split on
lc_mag while the MLP prior still zeroes it, so an lc-populated MLP
retrain is the remaining lc-family experiment.

Update this list as sessions resolve ideas.
