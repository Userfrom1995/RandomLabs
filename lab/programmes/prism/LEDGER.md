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

## e0004 · 2026-12-15 09:20 UTC · accepted

**Code chroma coarse HL/LH direct in residual wavelet frame**

- Hypothesis: The coefficient predictor hurts chroma HL/LH subbands at the coarsest wavelet level: in the historical per-subband oracle direct beat residual there in 24/24 (HL) and 18/24 (LH) images, a fixed-rule net of +28310 B over Kodak-24, while the luma plane at the same level was a near tie. Coding those four subbands per image directly (r=c) inside the residual frame should cut bpp by about 0.008 at effo
- Change: frame_wavelet_encode_residual now codes chroma-plane HL/LH subbands at level==levels directly (no coefficient predictor) and sets MIX_DIRECT_FLAG (0x1000, v2 header); frame_wavelet_decode mirrors the rule through the shared mix_direct_coded() helper, and older residual streams without the flag decode unchanged. README mux paragraph updated to the current behaviour.
- Next: Speed up the bitplane encode, then trial pure-residual vs mixed-direct frames per image (fixed rule loses 422-1209 B on 6/24 images; oracle value about 0.003 bpp), and measure extending the direct rule to chroma LH level 1 (oracle net +1855 B over 24 images).
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.19938 (best before: 3.2068)
- Critic: Independently rebuilt new and baseline (parent caa65fa38) binaries and reproduced the harness numbers exactly: kodim01 intermediate 504658 B / 3.42243 bpp vs baseline residual 506343 B, kodim19 484059 B (the honestly reported regression case), kodim03 flat kept 405274 B / 2.74844 bpp, all matching b
- Commit: bcceaf056
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/49499816778

## e0005 · 2026-12-16 06:02 UTC · accepted

**Extend direct coding to luma LL and chroma LH level 1**

- Hypothesis: Coding the luma LL band and the chroma LH level-1 band directly (no coefficient predictor) inside the residual wavelet frame will cut Kodak-24 bpp, because the full-24 oracle shows direct beating residual there in 24/24, 24/24 and 23/24 images (nets +785 B and +1855 B), while the predictor helps the remaining bands.
- Change: Add MIX_DIRECT2_FLAG (0x2000) and mix_direct_coded_v2 in the residual wavelet frame: v1 chroma HL/LH at level==levels, plus luma LL at level 0 and chroma LH at level 1 coded direct (r=c); decode mirrors by flag, and v1-flag streams still decode with the v1 rule.
- Next: Speed up the wavelet bitplane encode, then trial pure-residual vs mixed per chroma plane to recover the fixed-rule regressions (oracle worth about 4507 B over Kodak-24); weak positive oracle cells (+490 B total) are not worth a session alone.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.19867 (best before: 3.19938)
- Critic: Independently rebuilt new and parent (4fdd4d72a) binaries and reproduced the harness numbers exactly: kodim01 new 504555 B / 3.42173 bpp vs parent v1 504658 B, kodim19 483916 B / 3.28177 bpp, kodim03 flat kept 405274 B / 2.74844 bpp, bench.json mean recomputed from per-image values as 3.198674 (clai
- Commit: 3ebd86fac
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/49723156862

## e0006 · 2026-12-17 10:45 UTC · accepted

**Trial ROT_GBR colour beside YCoCgR in wavelet mux**

- Hypothesis: Trial-encoding the residual wavelet frame under the ROT_GBR reversible colour transform beside the hardcoded YCoCgR at effort>=3 and emitting the smallest stream will cut Kodak-24 bpp, because the flat path already measures per-image rotation wins over YCoCgR (D4c, -1.65% spatial) while the wavelet mux never trials any other colour; per-image choice is never-expand by construction.
- Change: Plumbed a colour choice through frame_wavelet_encode_residual (new defaulted ColorTransform parameter, BD8 RGB only) signalled at zero cost in the existing envelope ct byte (WaveletHeader.color_id, default YCoCgR so pre-existing streams decode unchanged); frame_wavelet_decode now inverts via generic invert_color (formula-identical for YCoCgR). The effort>=3 mux in enc now also trial-encodes ROT_GB
- Next: Fund a third per-image trial candidate (ROT_RBG as colour, or pure-residual vs mixed-direct frames, oracle ~0.003 bpp) by speeding up the bitplane learned-context MLP forward, which profiled as the dominant encode cost: skipping the R6D raw snapshot when R9 is off was byte-identical but saved ~0%, so the MLP evaluation itself (or a cheap pre-selection proxy) is the target.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.19026 (best before: 3.19867)
- Critic: Independently rebuilt new and parent (96ce7c085) binaries and reproduced the harness numbers exactly: kodim01 new 504466 B / 3.42113 bpp (envelope ct byte 9 = ROT_GBR) vs parent 504555 B sha256 46e87e29a8fe, kodim05 526377 B, kodim13 574915 B, kodim03 now wavelet-mux 403218 B (ct 9) vs parent flat-k
- Commit: cf07db941
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50025436517

## e0007 · 2026-12-17 23:52 UTC · accepted

**Choose finest chroma LH coding per plane by entropy proxy**

- Hypothesis: The finest-level chroma LH subbands are the one v2-direct cell where the full-24 oracle was not unanimous (direct won 18/24, oracle gap 6505 B); choosing direct vs predictor-residual per plane by a cheap order-0 marginal-entropy comparison, with no extra bitplane encode, will recover most of that gap in-frame at negligible encode-time cost.
- Change: In frame_wavelet_encode_residual, for each chroma plane's finest-level LH cell, form the predictor residual and code residual instead of direct when its marginal entropy is lower; signal per-plane choices in a new mix_lh5_mask byte under MIX_LH5_PROXY_FLAG (0x4000), mirrored in decode via lh5_candidate(). Streams where no plane flips are byte-identical to before. Added bench-subband --lh5-mode pro
- Next: Probe the weak level-4 direct cells with exact forced-choice in-frame encodes before any production change (oracle ceiling only about 1536 B and coding-order interaction is larger there); the bigger lever remains a byte-identical bitplane-encode speedup, since baseline encode on this runner is already 27-28 s/image.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.18838 (best before: 3.19026)
- Critic: Independently rebuilt new and parent (a3f5f0911) binaries and reproduced the harness numbers exactly: kodim04 new 465149 B / 3.15449 bpp vs parent 466415 B (-1266 B, residual_mode 0x7001, mix_lh5_mask 0x6, ct 9), kodim19 new 482790 B / 3.27413 bpp vs parent 483916 B (-1126 B, mask 0x6, ct 1), and ko
- Commit: ba0018fa3
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50176777251

## e0008 · 2026-12-18 10:23 UTC · accepted

**Proxy-choice coding for legacy-residual detail cells**

- Hypothesis: Extending the marginal-entropy direct-vs-residual proxy (proven on finest chroma LH) to legacy-residual detail cells will cut bpp, because the standalone oracle leaves about 4265 B of per-cell gap over Kodak-24 in those cells and the proxy needs no extra bitplane encode.
- Change: Added MIX_PROXY_ALL_FLAG (0x8000) with a per-(plane,subband) direct/residual mask (ceil(nsub/8) bytes) to the residual wavelet frame; encoder picks per cell by order-0 marginal entropy for legacy-residual detail cells (mix_mode 6, new production default; modes 0-5 kept as bench-subband probes), decoder mirrors via the mask, legacy streams decode unchanged.
- Next: Use the same marginal-entropy proxy to pre-select the top two colour rotations out of six for full wavelet encodes (full-24 evidence first), or a byte-identical bitplane MLP speedup to fund a third full colour trial inside the 30 s budget.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.18744 (best before: 3.18838)
- Critic: Independently rebuilt new (HEAD c50eab8f8) and parent (349132fb3, via git archive) binaries and reproduced the claimed deltas exactly at --effort 3: kodim18 542472 B vs 543358 B (-886), kodim05 525976 B vs 526377 B (-401), kodim01 504474 B vs 504466 B (+8, mask overhead), kodim20 403866 B byte-ident
- Commit: c50eab8f8
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50268119955

## e0009 · 2026-12-18 23:40 UTC · rejected-check

**Add adaptive bias to LearnedModel context**

- Hypothesis: Adding a per-context adaptive bias term to the LearnedModel will capture systematic under/over-estimation from the MLP prior, improving context modeling without breaking round-trip properties
- Change: Added float bias_ field to LearnedModel struct; predict() and predict_with() shift blended probability by bias_; update() adapts bias online with error-weighted learning clipped to [-1, 1]
- Next: evaluate bias term with different learning rates or alternative feature spaces for larger gains
- Attempt kept on branch `lab/attempts/prism/20261218-2249`
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50404846510

## e0010 · 2026-12-19 10:00 UTC · accepted

**Trial all rotation colours in wavelet mux, MLP-cache funded**

- Hypothesis: Memoising the LearnedModel MLP prior by packed quantised features is byte-identical but about 3x faster, which funds trial-encoding the remaining D4c rotation colours beside YCoCgR/ROT_GBR in the effort>=3 wavelet mux; per-image smallest-stream selection is never-expand, and the quad all-six oracle saved 542 B over kodim01/05/13/19.
- Change: learned_ctx.cpp: thread-local unordered_map cache of learned_predict_p0 keyed by the 15 in-range LCFeat fields (out-of-range bypass). main.cpp: effort>=3 mux loops over six colours {YCoCgR, ROT_GBR, ROT_GRB, ROT_RBG, ROT_BRG, ROT_LOCO} with per-candidate try/catch. New ResidualRoundtripRotations test.
- Next: Sweep LearnedModel pseudocount K and EMA adaptation rate (blend 0.3/0.6 and R9-tree measured worse on the quad); any default change there must be signalled in the stream so pre-change streams still decode.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.17029 (best before: 3.18744)
- Critic: Independently rebuilt new, parent (25173672b) and a cache-only parent variant in /tmp and reproduced the claims at --effort 3: kodim01 new 503932 B/3.41751 bpp vs parent 504474 B (-542, ROT_GRB), kodim20 374757 B vs parent flat-stream 403866 B (-29109, ROT_LOCO), kodim07 421242 B vs 421537 B (-295),
- Commit: 841cdcb61
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50469600344

## e0011 · 2026-12-19 22:55 UTC · accepted

**Trial EMA shift 6 at winning wavelet colour**

- Hypothesis: Slower LearnedModel EMA adaptation (shift 6, step 1/64 instead of the historical 1/32) will cut Kodak-24 bpp, because fine contexts see few symbols each so the shift-5 EMA overreacts to single samples; trialling it per image at the winning mux colour with a 1-byte signalled code makes the change never-expand.
- Change: Made the LearnedModel EMA shift a runtime global (default legacy 5, byte-identical when unset) and added bench-subband --pseudo/--ema-shift probes. Signalled the shift in the wavelet header under new LEARNED_EMA_FLAG (residual_mode bit 7) plus one learned_ema_shift_code byte, with RAII install/restore guards in frame_wavelet_encode_residual and frame_wavelet_decode so legacy streams decode unchang
- Next: Trial EMA shift 6 at every mux colour instead of only the winning colour, and consider fractional EMA rates or retraining the MLP prior in the shift-6 regime; the remaining oracle over fixed shift 6 was only about -2.2 KB at YCoCgR, so logit-space (logistic) mixing of the MLP prior with the EMA is the larger unexplored lever.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.1625 (best before: 3.17029)
- Critic: Independently rebuilt new and parent (fec65df4b) binaries in /tmp and reproduced the harness numbers exactly at --effort 3: kodim01 new 502608 B / 3.40853 bpp (residual_mode 0xb081, LEARNED_EMA_FLAG set) vs parent 503932 B (-1324 B), kodim03 402105 B / 2.72695 bpp (flag set), kodim13 572886 B / 3.88
- Commit: a84270804
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50546214011

## e0012 · 2026-12-20 09:56 UTC · accepted

**Trial fractional EMA rate and pseudo-96 at winning colour**

- Hypothesis: Per-image trial-encoded LearnedModel settings capture detail that fixed settings miss: a fractional EMA rate 3/128 (between shifts 5 and 6) should win where shift 6 overshoots (kodim20 rejects shift 6 at +110 B), and pseudocount 96 at shift 6 should win on images whose fine contexts benefit from a slightly stronger MLP prior (probed -67/-112 B on kodim01/03 at their winning colours). Trial selecti
- Change: LearnedModel EMA now supports fractional rates (step = diff*num/128; num 4/2/1 reproduce shifts 5/6/7 bit-exactly, verified by identical kodim01 stream sha256). The LEARNED_EMA_FLAG header byte gains codes >= 32 (32 + 16*pseudo_idx + rate_num): code 35 = rate 3/128 with pseudo 64, code 50 = shift-6 rate with pseudo 96; legacy codes < 32 unchanged. The effort>=3 wavelet mux trial-encodes both codes
- Next: Probe per-subband or per-symtype EMA rates, and pseudocounts between 96 and 128 at winning colours; pseudo 128 captured only -132 B over the 6-image winner sample, so gains there are likely small. A larger step would be a concrete JXL-style self-correcting coefficient predictor trialled at the winning colour, which needs a free signalling path in the wavelet header.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.16214 (best before: 3.1625)
- Critic: Independently rebuilt parent (HEAD~1, 5ffdf9d01) and new binaries in /tmp and reproduced the claims at --effort 3: kodim01 502608 B to 502541 B (-67, header code 50), kodim20 374757 B to 374511 B (-246, code 35), kodim03 -112 B, kodim11 -130 B, kodim24 -128 B, kodim05 -109 B (all code 50), kodim19 u
- Commit: 81cd24caa
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50607340722

## e0013 · 2026-12-20 23:11 UTC · accepted

**Trial blend 0.02 and pseudo-44 LearnedModel codes at winning colour**

- Hypothesis: Per-image trial-encoded LearnedModel settings beyond the shipped codes capture detail fixed settings miss: blend 0.02 at shift 6 (pseudo 64 and 96) and pseudo 44 at rate 3/128 beat the production stream on specific images, because the shipped trials never swept blend at small values or pseudo below 64 at rate 3.
- Change: Extended the LEARNED_EMA_FLAG code space (pseudo_idx 2 = pseudo 44 blend 0, 3 = pseudo 64 blend 0.02, 4 = pseudo 96 blend 0.02; codes 67/82/98) with LearnedCodeGuard installing/restoring blend, added the three codes to the effort>=3 winning-colour trial loop in the mux (keep only if smaller, never-expand), and extended ResidualRoundtripLearnedCode to cover them.
- Next: Finer per-image blend values (0.015-0.03 were flat on the sample) or EMA-rate-by-subband signalling; pseudo 80/112 at rate 2 measured only -52/-36 B full-24 oracle and were not shipped.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.16195 (best before: 3.16214)
- Critic: Independently rebuilt new and parent (278cfa7ff) binaries in /tmp and reproduced the harness exactly at effort 3 over all Kodak-24: parent total 11190635 B (3.16214 bpp) to new 11189979 B (3.16195 bpp), -656 B, matching every claimed per-image delta (kodim08 -175, kodim20 -103, kodim15 -80, kodim05 
- Commit: 0010225d9
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50688322534

## e0014 · 2026-12-21 12:03 UTC · rejected-critic

**Trial coarse per-subband EMA mix codes at winning colour**

- Hypothesis: Blending a fast-converging EMA keyed by (symtype, orient, level) (72 contexts, rate 8/128) into the LearnedModel prediction will cut bpp, because the 1.84M-entry fine context pool sees only a handful of symbols per plane so its EMA stays near the MLP prior, while the coarse EMA converges within the first subband and calibrates the prediction per subband online, symmetrically at decode and at zero 
- Change: LearnedModel gains a coarse EMA table (72 entries) mixed into predict/predict_with (linear or logit space, own rate numerator, off by default so legacy streams stay byte-identical), plus a runtime MLP-prior clamp. Two new learned codes (114: blend 0.02, logit coarse w0.25 cnum8; 130: linear coarse w0.2 cnum8, clamp 0.002) are trialled at the winning wavelet colour in the effort>=3 mux and kept onl
- Next: Coarse-key variants (parent_sig, or the R6D tree leaf via the existing raw snapshot), per-symtype coarse weights, and coarse mix trialled at every mux colour instead of only the winning colour.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14779 (best before: 3.16195)
- Attempt kept on branch `lab/attempts/prism/20261221-1037`
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/50782035381

## e0015 · 2026-12-22 10:57 UTC · accepted

**Trial integer coarse-EMA mix codes at winning colour**

- Hypothesis: Blending a fast integer EMA keyed by (symtype, orient, level) into the LearnedModel prediction will cut bpp because the 1.84M-entry fine context pool starves per plane while 72 coarse contexts converge within the first subband; integer-only mixing avoids e0014's float logit mixing and MLP clamp/cache change.
- Change: LearnedModel gains a 72-entry coarse EMA blended linearly (integer wq/256) in predict/predict_with and updated in update(), off by default so legacy streams are byte-identical; codes 146 (wq57, coarse rate 12/128, pseudo 64) and 162 (wq51, coarse rate 16/128, pseudo 96) are trialled never-expand at the winning wavelet colour, with LearnedCodeGuard installing/restoring the coarse settings and bench
- Next: Per-symtype coarse weights or coarse mix trialled at every mux colour; both untested and the weight/rate plateau is flat, so expect at most a few hundred bytes per image.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.1493 (best before: 3.16195)
- Critic: Independently rebuilt HEAD (321653467) and parent (c475c7772) binaries in /tmp and reproduced the claims at --effort 3: kodim01 500931 B vs parent 502541 B (-1610), kodim03 -2208 B, kodim05 -864 B and kodim06 -2616 B (exactly the claimed smallest/largest gains), kodim20 -2417 B, plus kodim13 571017 
- Commit: 321653467
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51031818875

## e0016 · 2026-12-23 00:56 UTC · accepted

**Trial sign-weight coarse-EMA code 178 at winning colour**

- Hypothesis: Sign bits benefit from a stronger coarse-EMA mix than significance/refinement bits, because sign bias per subband is a persistent per-image calibration the fine starved contexts miss; a per-symtype sign weight (90/256 vs base 57/256) should therefore beat the single-weight coarse codes 146/162.
- Change: Added optional per-symtype coarse weights and a count-gate to LearnedModel (default off, byte-identical when unused), probed them with bench-subband flags, and shipped the winning point (rate 2, pseudo 96, base coarse wq57 at rate 10/128, sign wq90) as learned code 178 (pseudo_idx 9), trial-encoded at the winning colour in the effort>=3 mux under LEARNED_EMA_FLAG with never-expand selection. Learn
- Next: Probe per-symtype coarse rates (sign rate separately from significance/refinement) and a sign-tuned variant for the code-162 images kodim03/15/24, which reject code 178; also coarse-mix trialled at every mux colour remains untested.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14822 (best before: 3.1493)
- Critic: Independently rebuilt HEAD (f92440e00) and the parent prism tree (34920139b) in /tmp and reproduced bench.json exactly on 8 sampled images at --effort 3, all pixel-exact: kodim01 500714 B vs 500931 B (-217, code 178 vs 146), kodim02 447202 vs 447473 (-271, largest claimed gain), kodim20 371978 vs 37
- Commit: f92440e00
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51201782552

## e0017 · 2026-12-23 19:16 UTC · accepted

**Trial per-symtype coarse-rate code 194 at winning colour**

- Hypothesis: Significance, sign and refinement bits want very different coarse-EMA adaptation speeds (fast for significance calibration, very slow for the persistent per-subband sign bias), so per-symtype coarse rates will beat the single-rate coarse codes 146/162/178 on every image.
- Change: Added per-symtype coarse EMA rate overrides (learned_coarse_num_sym, -1 = follow base) to LearnedModel, saved/restored/reset by LearnedCodeGuard, probed via bench-subband --coarse-num0/1/2, and shipped the winning point as learned code 194 (pseudo 160, base coarse wq 51, sign wq 208, coarse rates sig 12 / sign 1 / ref 3 over 128) trialled at the winning colour in the effort>=3 mux (never-expand).
- Next: Per-symtype fine EMA rates, or a second coarse EMA at a different granularity mixed in alongside code 194's rates; the coarse weight/rate grid around code 194 is a flat plateau (all-config oracle only ~700 B above the shipped config).
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.1436 (best before: 3.14822)
- Critic: Independently rebuilt HEAD and the parent prism tree in /tmp and reproduced everything at --effort 3 on all Kodak-24: totals 11,141,377 B to 11,125,017 B (-16,360 B), every per-image size matching bench.json (mean 3.1436), all 24 new streams pixel-exact, all 24 parent streams also decode pixel-exact
- Commit: 2b674fa8d
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51399962037

## e0018 · 2026-12-24 11:26 UTC · accepted

**Trial per-symtype fine pseudocount code 210 at winning colour**

- Hypothesis: Significance, sign and refinement bits differ in fine-context sample counts and MLP reliability, so per-symtype fine pseudocounts on the code-194 coarse mix (sign 8, refinement 384, significance 160) will beat the single global pseudocount 160, mirroring why per-symtype coarse rates won in e0017.
- Change: Added per-symtype fine pseudocount (and fine EMA rate) overrides to LearnedModel, shipped as learned code 210 (pseudo sig160/sign8/ref384, coarse wq51 sign160, coarse rates sig16/sign1/ref3) trialled at the winning colour in the effort>=3 mux, never-expand, with LearnedCodeGuard install/restore and bench-subband probe flags.
- Next: Probe per-symtype blend and finer sign-pseudocount picks around code 210 on the winner-colour sample, then validate any point full-24 before shipping; structurally, the remaining listed lever is the self-correcting weighted predictor.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14262 (best before: 3.1436)
- Critic: Independently rebuilt HEAD and parent (e0466a326) in /tmp and reproduced the claims at --effort 3 on kodim01/02/03/06/20/24: head sizes and bpp match bench.json exactly (e.g. kodim01 500222 to 500155 B, kodim02 446607 to 446597 B smallest, kodim24 497148 to 496722 B largest), all new streams pixel-e
- Commit: 8400ded9b
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51565269149

## e0019 · 2026-12-25 00:37 UTC · accepted

**Trial sign pseudo 1 + refinement rate 3 code 226**

- Hypothesis: On top of code 210, sign bits want the fine EMA to dominate after about one sample (pseudocount 1 instead of 8, since the MLP sign prior is weak), and refinement bits want a slightly faster fine EMA (3/128 instead of 2/128); per-symtype blend was also expected to help but measured dead in both directions.
- Change: Added per-symtype blend overrides to LearnedModel (probe tooling, default-off), probed them plus finer pseudocounts/rates at the winning colours on top of code 210, and shipped the winning point as learned code 226 (code-210 settings with sign pseudocount 1 and refinement fine EMA rate 3/128), trial-encoded never-expand at the winning colour in the effort>=3 mux.
- Next: Audit which of the eleven trialled learned codes ever win in production; dropping never-winning pre-coarse trials would fund encode time at zero size cost, then try the self-correcting weighted predictor.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14248 (best before: 3.14262)
- Critic: Independently rebuilt HEAD (1f11e9769) and parent (d2cd8bf64) in /tmp and reproduced bench.json exactly at --effort 3 on kodim01/02/03/06/13/20/24, all pixel-exact: header learned_code is 226 on the improved images (kodim02 446574 B vs parent 446597, kodim03 398888 vs 398916, kodim06 462653 vs 46268
- Commit: 1f11e9769
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51686319858

## e0020 · 2026-12-25 19:26 UTC · accepted

**Add gated pseudo codes 242-244, drop dead learned trials**

- Hypothesis: On top of code 226, significance bits want a higher pseudocount (192-256) plus a coarse count-gate of 8 so the coarse EMA ramps in per subband instead of applying at full strength from the first symbol, and some images want a slower coarse significance rate (8/128); also, most older learned trial codes no longer ever win in production, so dropping them funds the new trials at negative encode-time 
- Change: Added learned codes 242 (pseudo 192 + gate 8), 243 (242 with coarse significance rate 8/128) and 244 (pseudo 256 + gate 8) on the code-226 base, encoded as pseudo_idx 13 distinguished by the rate digit with per-symtype fine rates pinned 2/2/3 in LearnedCodeGuard. Dropped the shift-6 trial and codes 35/50/67/82/98/146/162/178/194 from the effort>=3 mux trial list (decoder unchanged, older streams s
- Next: Trial the winning learned code (243) at every mux colour instead of only the legacy-winning colour: at code-194 settings that oracle was -799 B for five extra encodes and was rejected on encode-time grounds, but the dead-trial audit just freed seven encodes per image.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14205 (best before: 3.14248)
- Critic: Independently rebuilt HEAD and parent (0daad8c75 prism tree) in /tmp and reproduced the claims at --effort 3 on kodim01/02/03/06/07/13/15/18/20/24: all pixel-exact, header codes parsed as 243 (kodim01 -36 B, kodim02 -195 B, kodim13 -91 B), 244 (kodim03 -55 B, kodim07 -101 B, kodim24 -56 B), 242 (kod
- Commit: 62d998487
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51824358391

## e0021 · 2026-12-26 11:11 UTC · rejected-critic

**Merge per-plane rANS streams into one flush per plane**

- Hypothesis: The residual frame pays a 4-byte rANS flush for each of 48 per-subband streams per image (16 subbands x 3 planes). Concatenating each plane's symbol sequence (identical probabilities, same coding order) into a single rANS stream should save most of those flushes (~180 B/image naive) at zero modelling risk.
- Change: BitplaneCoder gained a merged encode/decode mode (one rANS stream per plane, stored at the first coding-order subband's sub_bytes slot, 0 elsewhere). frame_wavelet_encode_residual emits merged streams, signalled by container version 3 (all 16 residual_mode bits are allocated); version 1/2 streams decode unchanged. New unit test MergedRansRoundtripAndSaving.
- Next: Probe coefficient-predictor scale trials (r = c - a*c_hat for a != 1, per image as a new learned code or per cell beside the direct/residual proxy); the proxy currently only chooses between a=0 and a=1 and no session has swept a on the production stream.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14098 (best before: 3.14205)
- Attempt kept on branch `lab/attempts/prism/20261226-1002`
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/51931900512

## e0022 · 2026-12-26 23:38 UTC · accepted

**Merge per-plane rANS streams into one flush per plane**

- Hypothesis: The residual frame pays a 4-byte rANS flush for each of 48 per-subband streams per image (16 subbands x 3 planes). Concatenating each plane's symbol sequence (identical probabilities, same coding order) into a single rANS stream should save most of those flushes (~180 B/image naive) at zero modelling risk. This is a retry of e0021, rejected-critic with an empty critic text and no recorded blocking
- Change: BitplaneCoder gained a merged encode/decode mode (one rANS stream per plane, stored at the first coding-order subband's sub_bytes slot, 0 elsewhere). frame_wavelet_encode_residual emits merged streams, signalled by container version 3 (all 16 residual_mode bits are allocated); version 1/2 streams decode unchanged. New unit test MergedRansRoundtripAndSaving. Also kept a probe-only coefficient-predi
- Next: Trial the winning learned code (243) at every mux colour instead of only the legacy-winning colour: the full-24 oracle was -799 B at code-194 settings and was rejected then on encode-time grounds; the dead-trial audit freed encodes, but five extra colour trials still need a sequential encode-time check against the 30 s budget.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.14098 (best before: 3.14205)
- Critic: Independently rebuilt HEAD and parent fa8394299 in /tmp and reproduced bench.json at --effort 3 on kodim01/02/03/07/13/16/20/24: head sizes match the harness values within 1 B rounding, parent-to-head deltas are -153 B (kodim13) to -163 B (kodim16) exactly as claimed, all streams pixel-exact both wa
- Commit: 98c26da2f
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52020475251

## e0023 · 2026-12-27 10:47 UTC · accepted

**Ship slim container v4 for merged residual frames**

- Hypothesis: Most of the v3 wavelet header on production streams is derivable (subband layout from image size and levels, sub_bytes from plane_symbols in merged mode, all-neutral scale codes), so omitting it in a new container version will save a fixed 528 B per wavelet image at zero modelling risk.
- Change: Container v4 for merged-rANS frames: store only per-subband maxbits, reconstruct layout/sub_bytes/scale codes on decode, gated by an eligibility check that falls back to v3 for any non-matching header; v1/v2/v3 decode unchanged. Updated the merged-rANS unit test to v4.
- Next: Trial the winning learned code (243) at every mux colour instead of only the legacy-winning colour (prior full-24 oracle about -799 B at older settings), subject to a sequential encode-time check; alternatively retrain the baked coefficient predictor on the six rotation colours.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.1374 (best before: 3.14098)
- Critic: Independently rebuilt HEAD (405bcb846) and parent (ce92c694b) in /tmp and reproduced the claim at --effort 3 on kodim01/03/06/07/13/16/20/24: exactly -528 B per image (e.g. kodim01 499431 vs 499959 B), parent streams version 3 and new streams version 4, all new streams pixel-exact and all parent v3 
- Commit: 405bcb846
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52093924819

## e0024 · 2026-12-27 23:59 UTC · accepted

**Trial code 243 at the runner-up mux colour**

- Hypothesis: Code 243 at every mux colour beats production by a small oracle (probed -945 B full-24 at code-194 settings in earlier notes), and the winning code-243 colour is presumably near the top of the legacy colour ranking, so trialling code 243 at the legacy runner-up colour should capture most or all of that gain for one extra encode instead of five.
- Change: In the effort>=3 mux (research/prism/src/cli/main.cpp), track the legacy-size ranking of the six residual-wavelet colour trials; when a wavelet stream wins, trial-encodes learned code 243 at the runner-up colour before the existing winner-colour code trials and keeps it only if the total stream is smaller. All previous candidates are retained (superset, never-expands per image); the decoder is unc
- Next: Retrain the baked coefficient predictor on the six rotation colours (train-predictor currently collects YCoCgR planes only), the remaining candidate (b) from the notes.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.13713 (best before: 3.1374)
- Critic: Trial code 243 at the runner-up mux colour achieves metric 3.13713 (11102129 B, -945 B vs baseline 3.1374). All 24 new streams decode pixel-exact, 271/271 tests pass, fuzz 300 iterations PASS. Never-expand change: candidate set is a superset of previous production set, decoder unchanged. Encode time
- Commit: 01c50f392
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52184117661

## e0025 · 2026-12-28 12:47 UTC · accepted

**Trial pooled-colour predictor weights as container v5**

- Hypothesis: The baked coefficient predictor was trained only on YCoCgR planes, but 22/24 production winners use rotation colours, so a second weight set fine-tuned on pooled six-colour samples will predict residuals better there and win a never-expand trial at the winning config.
- Change: train-predictor gained --colors/--stride/--init-baked/--color-map/--prefix plus a pred-diag probe; shipped fine-tuned set-1 weights (all six mux colours, stride 6, 28.3M samples, 6 epochs, lr 0.005 from baked) in predictor_data2.inc, signalled by slim container v5 (v4/set-0 decode unchanged); the effort>=3 mux adds one set-1 trial at the winning (colour, learned code), kept only if smaller; bench-
- Next: Predictor capacity/features are the ceiling (detail MSE ratio about 0.82 after retraining): try per-plane-position predictor specialization, cross-plane value features, and LL-orient oversampling in training (only 27648 pooled LL samples).
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.13695 (best before: 3.13713)
- Critic: Independently rebuilt HEAD and parent b52f0d976 in /tmp and reproduced bench.json metric 3.13695 at effort 3 on kodim01/05/06/07/13/20 plus unchanged kodim02/03: deltas -134/-8/-272/-71/-48/-111/0/0 B exactly as claimed, improved streams are container v5 and the rest v4, all head streams and all par
- Commit: c353cedb7
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52286380084

## e0026 · 2026-12-29 04:26 UTC · accepted

**Split coarse context on parent magnitude (code 245)**

- Hypothesis: The coarse-EMA context pools symbols whose parent coefficients differ by orders of magnitude, so splitting it on the already-coded parent magnitude bucket (pmag) sharpens the coarse calibration at zero transmitted cost.
- Change: New learned code 245: code-243 base with coarse key 13 (4 parent-magnitude buckets), coarse weight 80, coarse sig/ref rates 3/2; trialled never-expand at the winning colour in the effort>=3 mux, funded by dropping the never-winning code-210 trial.
- Next: Trial code 245 at a second colour or add a second split bit to the coarse key; top configs form a flat plateau so gains there are likely small.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.1334 (best before: 3.13695)
- Critic: Independently rebuilt HEAD (f2613cf68) and parent (2e7b417f2) from clean archives in /tmp and reproduced bench.json exactly at --effort 3 on kodim01/02/06/07/13/15/20/24: head sizes match the harness bpp values to the byte, parent-to-head deltas are -418/-756/0/-938/-201/0/0/0 B (the four claimed no
- Commit: f2613cf68
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52432870157

## e0027 · 2026-12-29 19:45 UTC · accepted

**Fine-tune MLP prior on production walk as code 246**

- Hypothesis: The baked learned-context MLP was trained on direct YCoCgR coefficients, but production codes predictor residuals under six rotation colours and leans on that prior (pseudocounts 192/384); fine-tuning it on samples of the exact residual encode walk should cut cross-entropy and coded bytes, most visibly on sign bits where the old prior measures worse than a coin flip on the residual walk.
- Change: Added a second baked MLP weight set (learned_ctx_data2.inc) fine-tuned from set 0 on 19.39M production-walk (feature, bit) samples pooled over the six mux colours, with a wider [0.001, 0.999] output clamp; selected by new learned code 246 (code-245 settings plus mlp set 1, guard installs/restores the set and the cache key includes it). The effort>=3 mux trials code 246 at the winning colour after 
- Next: Retrain including predictor-set-1 residuals (samples here are set-0 residuals, while six winning streams code set-1 residuals), and re-sweep fine pseudocounts around code 246 now that the prior is calibrated to the residual walk; a larger MLP capacity is also untested (from-scratch at the same 64/32 shape matched fine-tuning).
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.13015 (best before: 3.1334)
- Critic: Independently rebuilt HEAD (cb012bd7d) and parent from clean archives in /tmp and reproduced bench.json at --effort 3 on kodim01/03/06/14/15/24: head sizes match the harness bpp values to the byte, parent-to-head deltas are -456/-578/-204/-648/0/-283 B exactly as claimed (largest kodim14, smallest n
- Commit: cb012bd7d
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52589899626

## e0028 · 2026-12-30 02:15 UTC · accepted

**Retune code 246 for wide clamp as code 247**

- Hypothesis: Code 246 settings were tuned under the old MLP clamp; retuning fine pseudocounts and coarse mix for the wide-clamp second MLP set should stack several small gains at the winning colour.
- Change: New learned code 247 (sig pseudo 384, coarse wq 64, coarse sig rate 6/128, gate 32, sig blend 0.02, key 13, MLP set 1), trialled at best_stream_ct in place of the dead code-245 trial (0/24 final wins in baseline audit); pred-set-1 trial follows it when it wins. Decoder still accepts all older codes.
- Next: Retrain the MLP prior on pred-set-1 residuals as well (six streams), or probe a second stacking dimension on top of code 247 (the sweep plateau around 246 was flat, so expect diminishing returns).
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.12816 (best before: 3.13015)
- Critic: Independently rebuilt HEAD (93c175c63) and parent (03d360e81) from clean git archives in /tmp and reproduced the claim at --effort 3: all 24 parent Kodak sizes sum to exactly 11077440 B as claimed, head-minus-parent deltas match the report to the byte on kodim01/02/03/06/09/13/15/20/24 (including 0 
- Commit: 93c175c63
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52647735652

## e0029 · 2026-12-30 21:38 UTC · accepted

**Split fine context on parent magnitude as code 248**

- Hypothesis: The fine EMA context ignores parent magnitude entirely (only the coarse EMA splits on it since code 245), so pooling strong-parent and weak-parent symbols in every fine bucket wastes calibration; splitting the fine context on a binary pmag>=4 bit should cut coded bytes at zero transmitted cost.
- Change: Adds an optional fine-context pmag split (learned_fine_pmag mode 2, pool doubled only under the split) and ships it as learned code 248: code 247 with the fine pmag>=4 split, coarse key 19 (pmag <3/3-4/5-6/>=7), significance blend 0.08 and coarse significance rate 10/128. The guard installs/restores the split so older streams decode unchanged; the mux trials 248 at the winning colour in place of t
- Next: Re-sweep the fine-context dimensions themselves (fc/dg/ppos buckets, unchanged since X3b) at the code-248 point, and per-symtype fine-pmag thresholds; a second trial of the finepm>=3 config was measured at only -332 B full-24 over code 248, so it stays rejected on encode-time grounds unless encode gets faster.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.12551 (best before: 3.12816)
- Critic: Independently rebuilt HEAD and parent (HEAD~1) from clean git archives in /tmp/opencode/critic248 and reproduced bench.json at --effort 3 on kodim01/02/09/19/24: head sizes match the harness bpp values exactly (497896/444089/435348/475888/494016 B) and parent-to-head deltas are -254/-257/-102/-246/-
- Commit: 71bbb2223
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52813214538

## e0030 · 2026-12-31 01:09 UTC · accepted

**Split fine context on sibling magnitude as code 249**

- Hypothesis: The fine EMA context ignores sib_mag (the already-coded sibling-orientation magnitude), which the MLP prior sees but the EMA pools over, the same structural gap the parent-magnitude fine split (code 248) exploited, so splitting the fine context on sib_mag >= 2 on top of pmag >= 4 should cut coded bytes at zero transmitted cost.
- Change: Added probe fine-split modes 10-25 in learned_ctx.h; shipped mode 12 (pmag >= 4 plus sib_mag >= 2, fine pool x4) with coarse weight 57 as learned code 249 (pseudo_idx 13, rate digit 9) in the LearnedCodeGuard, and trialled it in the effort>=3 mux in place of the dead code-247 trial at unchanged encode count.
- Next: Re-sweep the fine-context dimensions themselves (fc/dg/ppos buckets) at the code-249 point: a coarser key merging dg or keying on nbsig is untested and the sib split shows missing-feature/context-granularity changes still pay; a combined pmag+sib+pplag split (pool x8) is the cheaper follow-up probe.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.12454 (best before: 3.12551)
- Critic: Independently rebuilt HEAD (0a0d5dbee) and parent (baefc5ad4) from clean git archives in /tmp/opencode/critic249 and reproduced bench.json at --effort 3 on kodim01/02/06/09/20/24: head sizes 497854/443987/460495/435348/370240/493568 B match the harness values to the byte, parent-to-head deltas are -
- Commit: 0a0d5dbee
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/52870621913

## e0031 · 2026-12-31 20:29 UTC · accepted

**Coarsen fine key (sig drops ppos) as code 250**

- Hypothesis: The fine EMA key dimensions (fc/dg/nmag/ownmag/ppos) were never re-swept since X3b; because the MLP prior already sees the full features, dropping or bucketing a dimension per symtype should sharpen fine calibration at zero transmitted cost, the mirror image of the pmag/sib splits (codes 248/249).
- Change: New fine-key mode 63 (significance bits drop ppos and bucket nmag to 4, refinement bits drop dg, on the mode-12 pmag/sib splits) shipped as learned code 250 with sig pseudo 512, ref pseudo 512, ref fine rate 2/128, coarse wq 51, sig blend 0.18; the mux trials it at the winning colour in place of the dead code-244 trial. Probe modes 26-72 kept as bench-subband tooling.
- Next: Trial code 250 at the legacy runner-up colour (the code-243 runner-up lesson, untested for 250), and per-symtype fc/ownmag coarsening for sign and refinement bits.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.12273 (best before: 3.12454)
- Critic: Independently rebuilt HEAD (e2626dcd0) and parent (0e07d4b3c) from clean git archives in /tmp/opencode/critic250 and reproduced the claim at --effort 3 on kodim01/02/03/06/09/20/22/24: head sizes 497829/443964/395458/460039/435096/369709/483173/492959 B match bench.json (3.12273 vs accepted 3.12454)
- Commit: e2626dcd0
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53019723768

## e0032 · 2027-01-01 02:04 UTC · accepted

**Split fine context on co-located plane-0 magnitude (codes 251/252)**

- Hypothesis: The fine EMA context ignores lc_mag (co-located plane-0 residual magnitude), the last MLP feature it pools over on the residual path, the same structural gap the pmag (248) and sib_mag (249) splits exploited; splitting significance bits on a 3-bucket lc_mag digit should sharpen chroma fine calibration at zero transmitted cost.
- Change: Residual frame now passes plane-0 residual magnitudes as the luma_mag reference for chroma planes (decode mirrors from decoded plane-0 residuals), gated on new fine_pmag modes 73-86. Shipped mode 83 (sig-only lc_mag 0-1/2-3/>=4 buckets) with lc zeroed inside the MLP prior only (new learned_lc_mlp gate, default on), as learned codes 251 (sig blend 0.18) and 252 (blend 0.12) - code-250 settings othe
- Next: A code-251 trial at the legacy runner-up colour (kodim24's oracle colour is 70 B better than its production colour at code-250 settings), a coarse-context lc split, or an MLP retrain with lc populated on the residual walk now that the plumbing records real lc values.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.12 (best before: 3.12273)
- Critic: Independently rebuilt HEAD (c84450fea) and parent (d7a94a4c3) from clean git archives in /tmp/opencode/critic251 and reproduced bench.json (3.12000) at effort 3 on kodim01/02/03/06/07/13/20/21/24 (pinned SHA-256 verified): head sizes 497486/443702/394945/459585/413021/566824/368322/470763/492097 B m
- Commit: c84450fea
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53063507302

## e0033 · 2027-01-01 20:48 UTC · rejected-critic

**Split coarse context on lc_mag as codes 253/254**

- Hypothesis: The coarse EMA (key 19 parent-magnitude buckets) pooled over the co-located plane-0 residual magnitude lc_mag entirely, while the fine key splits on lc_mag for significance bits since code 251; crossing the coarse key with an lc_mag 3-bucket digit should sharpen the sign/refinement coarse calibration at zero transmitted cost.
- Change: Added probe coarse keys 22-29 (key 19 crossed with lc digits) and enlarged the coarse pool 576 to 864; shipped key 26 (key-19 buckets x lc_mag 0-1/2-3/>=4, all symtypes) as learned codes 253 (sig blend 0.18, coarse wq 51) and 254 (sig blend 0.08, coarse wq 57), trialled at the winning colour in place of the 251/252 trials at unchanged encode count. Decoder still accepts 251/252 and all pre-change 
- Next: Probe a coarse sib_mag split at the code-253 point (key 19 x sib_mag>=2 fits the 576-entry pool, untested), and an MLP retrain with lc populated on the residual walk since both contexts now split on lc while the prior still zeroes it.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.11889 (best before: 3.12)
- Attempt kept on branch `lab/attempts/prism/20270101-1852`
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53183561346

## e0034 · 2027-01-02 02:49 UTC · rejected-critic

**Feed lc features to a retrained MLP prior as code 253**

- Hypothesis: Both the fine context (since code 251) and the coarse context pool over or split on lc_mag while the MLP prior still zeroes it on the residual walk, so an MLP set fine-tuned with real lc features should beat the production prior held-out and in coded bytes; a coarse sib_mag second split (the e0033 leftover) was expected to help the same way and was probed first.
- Change: dump-mlp-samples records lc-populated samples (fine mode 83); fine-tuned set 1 on that walk (Adam lr 0.003, 60 epochs, weighted BCE on aggregated counts, all 24 images shipped recipe) as baked MLP set index 2 (learned_ctx_data3.inc, wide clamp, cache key widened for the set index); shipped as learned code 253 (code-251 settings with set 2 and lc fed to the prior), trialled never-expand at the winn
- Next: Fine-tune the lc-fed prior also on predictor-set-1 residuals (the dump pooled set-0 residuals only, while six production streams code set-1 residuals), and probe a from-scratch lc-fed MLP; a blend-0.12 second set-2 code is worth at most tens of bytes by the winner-blend pair point measured here.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.11438 (best before: 3.12)
- Attempt kept on branch `lab/attempts/prism/20270102-0044`
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53224787218

## e0035 · 2027-01-02 18:15 UTC · accepted

**Retry lc-fed third MLP set as code 253**

- Hypothesis: Retry of critic-rejected e0034 (empty critic text, no blocking issue recorded, the e0021 pattern whose retry shipped): the fine context splits on lc_mag since code 251 but the MLP prior still saw lc == 0 on the residual walk, and set 1 fed lc measures worse held-out, so a prior fine-tuned with real lc features should beat the production prior held-out and in coded bytes.
- Change: Baked third MLP weight set (learned_ctx_data3.inc, fine-tuned from set 1 on lc-populated production-walk samples, wide clamp) selected by learned code 253 (code-251 settings with lc fed to the prior), trialled never-expand at the winning colour in place of the code-250 trial at unchanged encode count; dump-mlp-samples records lc-populated samples; code-253 BD16 and odd-size round-trip coverage add
- Next: Stack the coarse-context lc split (e0033, -3924 B pair oracle at the code-251 point) on top of code 253, and fine-tune the lc-fed prior on predictor-set-1 residuals as well.
- Measured mean per-sample bpp on Kodak-24 at --effort 3: 3.11438 (best before: 3.12)
- Critic: Independently rebuilt HEAD (fced83d6a) and parent from clean git archives in /tmp/opencode/critic253 (Kodak sha256 verified against the pinned file) and reproduced bench.json (3.11438) at --effort 3 on kodim01/06/14/20/23/24: head sizes 496511/458506/489055/367507/409953/490998 B match the harness b
- Commit: fced83d6a
- Run: https://github.com/Userfrom1995/RandomLabs/actions/runs/53331684355
