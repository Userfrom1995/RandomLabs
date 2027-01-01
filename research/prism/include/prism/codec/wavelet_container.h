#pragma once
#include "prism/codec/wavelet.h"
#include "prism/codec/color.h"
#include "prism/codec/container.h"
#include "prism/types.h"
#include <vector>
#include <cstdint>

namespace prism::codec {

// WAVELET_FLAG (bit 7 of the container flags) is defined in prism/codec/container.h
// (the flag authority). When set, the standard v1 model section is replaced by a
// compact wavelet header + bitplane rANS payload. The v1 production path is
// otherwise untouched (invariant I26).

// residual_mode (WaveletHeader) bit flags. Widened to uint16_t for Next-Gen
// (v2 container). Low byte (bits 0-7) is legacy v1 territory; high byte
// (bits 8-15) carries Next-Gen spatial predictor flags. Only present on wire
// when container version >= 2; v1 streams serialize residual_mode as uint8_t.
constexpr uint16_t ROUTE5_FLAG = 2;
constexpr uint16_t R6B_FLAG = 4;
constexpr uint16_t R6C_FLAG = 8; // R6-C: per-fine-context CLUSTER transmitted histogram
constexpr uint16_t R6D_FLAG = 16; // R6-D: true JXL-Modular property tree with per-leaf transmitted histogram
constexpr uint16_t R7A_FLAG = 32; // R7-A: in-subband MED/gradient value predictor (residual path)
constexpr uint16_t R7B_FLAG = 64; // R7-B: per-level adaptive wavelet filter selection
constexpr uint16_t R7_FREE_BIT = 128; // bit 7: last free v1 bit
// Next-Gen flags (high byte, v2 only)
constexpr uint16_t SPATIAL_P1_FLAG = 0x100; // bit 8: P1 adaptive spatial predictor active
constexpr uint16_t SPATIAL_RGB_FLAG = 0x200; // bit 9: Route 10 - spatial predictor on raw RGB BEFORE color transform
constexpr uint16_t SPATIAL_P2_FLAG = 0x400; // bit 10: Route 10 D2 R10-3 - P2 MLP spatial predictor on raw RGB
constexpr uint16_t SPATIAL_P4_FLAG = 0x800; // bit 11: P4 attention-gated spatial predictor on raw RGB
constexpr uint16_t SPATIAL_TYPE_MASK = 0xF00; // bits 8-11: spatial predictor type mask
constexpr uint16_t MIX_DIRECT_FLAG = 0x1000; // bit 12: residual frame with per-subband direct coding (see mix_direct_coded)
constexpr uint16_t MIX_DIRECT2_FLAG = 0x2000; // bit 13: extended per-subband direct rule (see mix_direct_coded_v2)
constexpr uint16_t MIX_LH5_PROXY_FLAG = 0x4000; // bit 14: per-plane finest-level chroma LH cell coded as residual per mix_lh5_mask
constexpr uint16_t MIX_PROXY_ALL_FLAG = 0x8000; // bit 15: per-cell direct/residual choice per mix_all_mask (see frame_wavelet_encode_residual mix_mode)
constexpr uint16_t LEARNED_EMA_FLAG = R7_FREE_BIT; // bit 7: LearnedModel EMA adaptation shift signalled in learned_ema_shift_code (see below)
// Assert uniqueness so a reused bit fails to compile.
static_assert((R7A_FLAG & (1u|2u|4u|8u|16u|64u)) == 0, "R7A_FLAG collides");
static_assert((R7B_FLAG & (1u|2u|4u|8u|16u|32u)) == 0, "R7B_FLAG collides");
static_assert((SPATIAL_P1_FLAG & (1u|2u|4u|8u|16u|32u|64u|128u)) == 0, "SPATIAL_P1_FLAG collides");
static_assert(R7A_FLAG <= 128 && R7B_FLAG <= 128, "residual_mode low byte overflow");
static_assert((MIX_DIRECT_FLAG & SPATIAL_TYPE_MASK) == 0, "MIX_DIRECT_FLAG collides with spatial type mask");
static_assert((MIX_DIRECT2_FLAG & SPATIAL_TYPE_MASK) == 0, "MIX_DIRECT2_FLAG collides with spatial type mask");
static_assert((MIX_DIRECT2_FLAG & MIX_DIRECT_FLAG) == 0, "MIX_DIRECT2_FLAG collides with MIX_DIRECT_FLAG");
static_assert(MIX_LH5_PROXY_FLAG == 0x4000 && (MIX_LH5_PROXY_FLAG & (MIX_DIRECT_FLAG | MIX_DIRECT2_FLAG | SPATIAL_TYPE_MASK)) == 0, "MIX_LH5_PROXY_FLAG collides");
static_assert(MIX_PROXY_ALL_FLAG == 0x8000 && (MIX_PROXY_ALL_FLAG & (MIX_DIRECT_FLAG | MIX_DIRECT2_FLAG | MIX_LH5_PROXY_FLAG | SPATIAL_TYPE_MASK)) == 0, "MIX_PROXY_ALL_FLAG collides");
static_assert(LEARNED_EMA_FLAG == 128 && (LEARNED_EMA_FLAG & (ROUTE5_FLAG|R6B_FLAG|R6C_FLAG|R6D_FLAG|R7A_FLAG|R7B_FLAG)) == 0, "LEARNED_EMA_FLAG collides");
// learned_ema_shift_code byte values >= 32 encode (rate, pseudo, blend) for
// the fractional-rate / pseudocount trials: code = 32 + 16*pseudo_idx +
// rate_num, with EMA step rate_num/128 (rate_num 2 == legacy shift 6) and
// pseudo_idx 0 -> pseudo 64 blend 0, 1 -> pseudo 96 blend 0, 2 -> pseudo 44
// blend 0, 3 -> pseudo 64 blend 0.02, 4 -> pseudo 96 blend 0.02 (any other
// pseudo_idx in 5/6 falls back to pseudo 64 blend 0). pseudo_idx 7 and 8 add
// the integer coarse-EMA mix (see LearnedModel::coarse_ctx in learned_ctx.h;
// key variant 0, coarse rate numerator over 128, weight numerator over 256):
// 7 -> pseudo 64 blend 0, coarse wq 57 cnum 12; 8 -> pseudo 96 blend 0, coarse
// wq 51 cnum 16. pseudo_idx 9 is the coarse mix with a per-symtype sign
// weight: pseudo 96 blend 0, coarse wq 57 cnum 10, but wq 90 for sign bits.
// pseudo_idx 10 adds per-symtype coarse EMA rates: pseudo 160 blend 0,
// coarse wq 51 (sign wq 208) with coarse rate numerators over 128 of 12 for
// significance bits, 1 for sign bits and 3 for refinement bits.
// pseudo_idx 11 adds per-symtype FINE pseudocounts on that coarse base:
// pseudo 160 for significance bits, 8 for sign bits (let the fine sign EMA
// take weight after a handful of samples instead of leaning on the MLP
// prior) and 384 for refinement bits, with the coarse sign weight lowered
// to 160 and the coarse significance rate raised to 16/128.
// pseudo_idx 12 is that point with the sign pseudocount lowered further to
// 1 (the fine sign EMA dominates after about one sample; the 0.5-1 plateau
// measured flat) and the refinement FINE EMA rate raised to 3/128.
// pseudo_idx 13 carries four codes distinguished by the rate digit (the
// byte has no room for a pseudo_idx 14 at rate 2): 242 is code 226 with the
// significance pseudocount raised to 192 and a coarse count-gate of 8 (the
// coarse weight ramps in as n/(n+8) per coarse context instead of applying
// at full strength from the first symbol of a subband); 243 additionally
// lowers the coarse significance rate to 8/128; 244 is code 226 with
// significance pseudocount 256 and gate 8. For 243/244 the guard pins the
// per-symtype fine EMA rates to 2/2/3, so the rate digit (3/4) only selects
// the variant and the effective fine rates match code 226 exactly. Rate
// digit 5 (code 245) is the code-243 base with coarse context key 13 (the
// coarse context additionally splits on the parent coefficient magnitude
// in four buckets: pmag < 2, 2-3, 4-5, >= 6), a coarse weight of 80/256
// (sign bits keep 160/256), a coarse significance rate of 3/128 and a
// coarse refinement rate of 2/128; probed full-24 at the winning colours
// on top of the production stream, a never-expand oracle of -12539 B
// (20/24 images gain). Rate digit 6 (code 246) is code 245 with the second
// baked MLP weight set (see learned_ctx_data2.inc). Rate digit 7 (code
// 247) retunes the code-246 neighbourhood for the wider clamp of that
// second set: significance pseudocount 384 (was 192), coarse weight
// 64/256 (was 80; sign keeps 160), coarse significance rate 6/128 (was
// 3), coarse gate 32 (was 8) and a small significance blend of 0.02;
// probed full-24 at the winning colours on top of the production stream,
// a never-expand oracle of -7062 B (22/24 images gain).
// Values < 32 keep the legacy meaning (the byte IS the EMA
// shift, pseudo 64 blend 0), so streams written with code 6 decode unchanged.
constexpr uint8_t LEARNED_CODE_NUM3_P64 = 35; // rate 3/128 (between shifts 5 and 6), pseudo 64
constexpr uint8_t LEARNED_CODE_S6_P96 = 50;   // rate 2/128 (shift 6), pseudo 96
constexpr uint8_t LEARNED_CODE_NUM3_P44 = 67; // rate 3/128, pseudo 44
constexpr uint8_t LEARNED_CODE_S6_P64_B02 = 82; // rate 2/128 (shift 6), pseudo 64, blend 0.02
constexpr uint8_t LEARNED_CODE_S6_P96_B02 = 98; // rate 2/128 (shift 6), pseudo 96, blend 0.02
constexpr uint8_t LEARNED_CODE_R2_P64_C57_12 = 146; // rate 2, pseudo 64, integer coarse wq57 cnum12
constexpr uint8_t LEARNED_CODE_R2_P96_C51_16 = 162; // rate 2, pseudo 96, integer coarse wq51 cnum16
constexpr uint8_t LEARNED_CODE_R2_P96_C57_10_S90 = 178; // rate 2, pseudo 96, coarse wq57 cnum10, sign wq90
constexpr uint8_t LEARNED_CODE_R2_P160_C51_SYMRATES = 194; // rate 2, pseudo 160, coarse wq51 sign wq208, rates sig12/sign1/ref3
constexpr uint8_t LEARNED_CODE_R2_P160_C51_SYMPSEUDO = 210; // rate 2, pseudo sig160/sign8/ref384, coarse wq51 sign wq160, rates sig16/sign1/ref3
constexpr uint8_t LEARNED_CODE_R2_P160_C51_SYMPSEUDO_R3 = 226; // code 210 with sign pseudo 1 and refinement fine EMA rate 3/128
constexpr uint8_t LEARNED_CODE_R2_P192_C51_SYMPSEUDO_R3_G8 = 242; // code 226 with significance pseudo 192 and coarse gate 8
constexpr uint8_t LEARNED_CODE_R2_P192_C51_SYMPSEUDO_R3_G8_CS8 = 243; // code 242 with coarse significance rate 8/128 (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
constexpr uint8_t LEARNED_CODE_R2_P256_C51_SYMPSEUDO_R3_G8 = 244; // code 226 with significance pseudo 256 and coarse gate 8 (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
constexpr uint8_t LEARNED_CODE_R2_P192_C80_SYMPSEUDO_R3_G8_PM13_CS3_CN2 = 245; // code 243 base with coarse key 13 (parent-magnitude 4-bucket split), coarse wq 80, coarse sig rate 3/128, coarse refinement rate 2/128 (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
constexpr uint8_t LEARNED_CODE_R2_P192_C80_SYMPSEUDO_R3_G8_PM13_CS3_CN2_MLP2 = 246; // code 245 with the second baked MLP weight set (learned_ctx_data2.inc, fine-tuned on production-walk samples) and its wider [0.001, 0.999] output clamp (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
constexpr uint8_t LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM13_CS6_CN2_MLP2 = 247; // code 246 retuned for the wider clamp: significance pseudo 384, coarse wq 64, coarse sig rate 6/128, coarse gate 32, significance blend 0.02 (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
// Rate digit 8 (code 248) is code 247 with the fine EMA context split on a
// binary parent-magnitude bit (learned_fine_pmag mode 2: pmag >= 4), the
// coarse context moved to key 19 (pmag buckets <3, 3-4, 5-6, >=7), the
// significance blend raised to 0.08 and the coarse significance rate to
// 10/128. The fine context historically ignores pmag entirely (only the
// coarse EMA split on it, code 245+), so strong-parent symbols pooled with
// weak-parent ones in every fine bucket. Coordinate sweeps on top of code
// 247 (bench-subband at the production winning colours and predictor sets,
// probe base reproduced every production stream exactly): the fine split
// alone won on 8/8 sample images, and the stacked point wins 24/24 full-24
// at the winning colours, a never-expand oracle of -9366 B against the
// code-247 production stream.
constexpr uint8_t LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM2 = 248; // code 247 with fine parent-magnitude split (pmag >= 4), coarse key 19, significance blend 0.08, coarse sig rate 10/128 (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
// Rate digit 9 (code 249) is code 248 with the fine EMA context additionally
// split on a binary sibling-magnitude bit (learned_fine_pmag mode 12:
// sib_mag >= 2, on top of the pmag >= 4 bit) and the coarse weight lowered
// from 64/256 to 57/256. sib_mag (the already-coded magnitude of the
// sibling-orientation coefficient, HL<->LH) was fed to the MLP prior but
// pooled over entirely by the fine EMA, exactly the structural gap the
// pmag split (248) exploited; pplag splits and per-symtype pmag thresholds
// probed alongside it lost. Coordinate sweeps on top of code 248
// (bench-subband at the production winning colours and predictor sets,
// probe base reproduced every production stream exactly): the sibling
// split alone won 8/8 sample images, sib_mag >= 3 / > 0 / 3-bucket variants
// and every other single-step knob (coarse keys 13/17/21, coarse sig rates
// 6/14, gate 8/64, significance pseudo 256/512, blends) lost to it, and the
// coarse-weight-57 step stacked. Full-24 probe at the winning colours:
// raw -3252 B, never-expand oracle -3419 B against the code-248 production
// stream (22/24 raw wins; kodim09/20 keep code 248, and kodim20's
// candidate also loses at predictor set 0, so the set-1 follow-on trial
// there is unaffected).
constexpr uint8_t LEARNED_CODE_R2_P384_C57_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM12 = 249; // code 248 with fine sibling-magnitude split (sib_mag >= 2, mode 12) and coarse wq 57 (rate digit selects variant; fine rates pinned 2/2/3 in the guard)
// Rate digit 10 (code 250) is code 249 with a coarsened fine EMA context
// (learned_fine_pmag mode 63: significance bits drop ppos and bucket nmag
// to 4, refinement bits drop dg; the MLP prior still sees the full
// features) retuned around that key: significance pseudocount 512,
// refinement pseudocount 512, refinement fine EMA rate 2/128 (all fine
// rates 2/128), coarse weight 51/256 and significance blend 0.18.
// ppos was the one fine-key dimension whose removal helped: dropping it
// for significance bits alone won -2379 B on sample-8 at code-249
// settings (sign bits are unaffected because ownmag == ppos there, and
// dropping ppos for refinement is mildly harmful), and the nmag/dg
// coarsenings stacked on top. Probed full-24 at the production winning
// colours and predictor sets (bench-subband, probe base reproduced
// every production stream exactly): raw -6423 B against the code-249
// production stream, wins 24/24 (smallest kodim22 -57 B, largest
// kodim24 -609 B). Plateau note: blend 0.20 measured -6427 B and blend
// 0.16 -6324 B full-24, so 0.18 sits on a flat optimum.
constexpr uint8_t LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM63_BL18 = 250; // code 249 with coarsened fine key (mode 63: sig drops ppos + nmag 4-bucket, ref drops dg), sig pseudo 512, ref pseudo 512, ref fine rate 2, coarse wq 51, sig blend 0.18 (rate digit selects variant; fine rates pinned 2/2/2 in the guard)
// Rate digits 11/12 (codes 251/252) are code 250 with the fine EMA
// context additionally split on the co-located plane-0 residual
// magnitude (learned_fine_pmag mode 83: lc_mag in three buckets
// 0-1/2-3/>=4, significance bits only), with lc_mag/lc_sig zeroed
// inside the MLP forward (learned_lc_mlp off) so the prior is exactly
// the code-250 prior and only the fine calibration changes. The
// residual path passes plane-0 residual magnitudes as the luma_mag
// reference for chroma planes (mirrored at decode from the decoded
// plane-0 residuals); every other code passes nullptr as before.
// lc_mag was the last MLP feature the fine key ignored (pmag/sib_mag
// took codes 248/249); feeding it to the MLP instead measured
// +3206..+5421 B on sample-8 (the baked sets were trained with
// lc == 0 on the residual walk), while the split-only form won
// 8/8 sample images in every bucket variant tried. Probed full-24
// at the production winning colours and predictor sets
// (bench-subband, probe base reproduced every production stream
// exactly): code 251 raw -8910 B against the code-250 production
// stream, wins 24/24 (smallest kodim21 -36 B, largest kodim24
// -862 B); code 252 (significance blend 0.12 instead of 0.18)
// raw -9108 B, combined never-expand oracle -9663 B (the extra
// gain concentrates in kodim20, -627 B further).
constexpr uint8_t LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL18 = 251; // code 250 with fine lc_mag 3-bucket split for significance bits (mode 83, lc zeroed in the MLP prior), sig blend 0.18 (rate digit selects variant; fine rates pinned 2/2/2 in the guard)
constexpr uint8_t LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL12 = 252; // code 251 with significance blend 0.12 (rate digit selects variant; fine rates pinned 2/2/2 in the guard)
// Rate digits 13/14 (codes 253/254) are codes 251/252-family settings
// (mode 83 fine lc split, lc zeroed in the MLP prior) with the COARSE EMA
// context additionally split on the co-located plane-0 magnitude:
// coarse key 26 crosses the key-19 parent-magnitude buckets with lc_mag
// in three buckets (0-1, 2-3, >=4) for every symtype, replacing the
// key-19-only coarse pool (288 entries) with an 864-entry pool. The
// coarse context was the last context still pooling over lc_mag: the
// fine key splits on it for significance bits only (mode 83), so the
// sign/refinement coarse calibration (sign coarse weight 160/256) was
// averaged over lc values the fine context separates. Probed full-24 at
// the production winning colours and predictor sets (bench-subband,
// probe base reproduced every production stream exactly): code 253
// (sig blend 0.18, coarse wq 51) raw -2656 B against the code-251/252
// production stream (23/24 wins, kodim20 +153 B); code 254 (sig blend
// 0.08, coarse wq 57) raw -2049 B (18/24 wins, but kodim20 -960 B);
// the pair as a never-expand oracle is -3924 B and improves every
// image. Sample-8 variants that lost full-24: blend 0.08 at coarse key
// 19 (oracle only -426 B; the sample-8 signal was kodim20-driven) and
// a third blend-0.12/wq57 variant (pair oracle with 253/254 would add
// only a few hundred bytes; recorded in the programme notes).
constexpr uint8_t LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL18_CK26 = 253; // code 251 with coarse key 26 (key-19 pmag buckets x lc_mag 3 buckets), sig blend 0.18 (rate digit selects variant; fine rates pinned 2/2/2 in the guard)
constexpr uint8_t LEARNED_CODE_R2_P512_C57_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL08_CK26 = 254; // code 253 with sig blend 0.08 and coarse wq 57 (rate digit selects variant; fine rates pinned 2/2/2 in the guard)

struct WaveletHeader {
    // Colour transform applied before the wavelet lift (ColorTransform id).
    // Serialized in the envelope ct byte (written 1=YCoCgR for BD8 by all
    // pre-existing writers, 0=None for BD16), so signalling costs zero bytes.
    // frame_wavelet_decode inverts it generically via invert_color; streams
    // written before this field existed carry 1 and decode unchanged.
    uint8_t color_id = 1;
    uint8_t filter_id = X_FILTER_ID_53; // 0 Haar, 1 Le Gall 5/3, 2 Reversible 9/7
    uint8_t levels = X_DEFAULT_LEVELS;
    uint8_t maxbits = 0;
    uint16_t residual_mode = 0;         // X6a (L1): bit0 = residual (code r = c - c_hat)
                                        // v2: widened to uint16_t for spatial predictor flags
    uint32_t total_symbols = 0;
    // Subband table, in forward() order: one entry per subband.
    std::vector<uint8_t> orient; // Subband::Orient as u8
    std::vector<uint8_t> level;
    std::vector<uint16_t> w;
    std::vector<uint16_t> h;
    // Number of subbands per plane (== 3*levels + 1) for split on decode.
    uint16_t subbands_per_plane = 0;
    uint8_t num_planes = 0;
    // Per-plane symbol counts (bitplane codestream is encoded per plane).
    std::vector<uint32_t> plane_symbols;
    // Per-subband maxbits (each subband/code-block carries its own bitplane
    // range, EBCOT-style, so tiny AC bands are not forced to emit the global
    // LL bit-depth as wasted all-zero significance bits).
    std::vector<uint8_t> sub_maxbits;
    // Per-subband rANS stream byte length, in forward() order, so the decoder
    // can slice the per-plane concatenated payload without self-delimiting.
    std::vector<uint32_t> sub_bytes;
    // X6c hyperprior: per-subband probability-calibration code (quantised factor
    // into a small codebook, see pred_scale_from_code). One entry per subband in
    // forward() order. Empty means "all neutral (factor 1.0)". The factor
    // multiplies the learned model's predicted P(0) so a per-subband (or
    // per-plane) calibration gain is transmitted as a tiny side stream; no full
    // model is sent (invariant I29 holds).
    std::vector<uint8_t> sub_scale_code;
    // R6-B (Route 6 lever B): transmitted per-subband histogram for the static
    // backbone. Layout: for each subband (forward() order) R6B_CLASSES * 2
    // uint16 counts [cnt0_0, cnt1_0, cnt0_1, cnt1_1, ...]. Only present when
    // residual_mode carries R6B_FLAG. Overhead is a few KB/image (<< 0.01 bpp,
    // spec R6-B sub-gate L3b), so no full model is transmitted (I29 holds).
    //
    // NOTE: counts are clamped to the 16-bit range [0, 0xFFFF] on serialization;
    // extremely large images with a single subband exceeding 65535 accumulated
    // symbols are saturated rather than truncated, so no count silently wraps.
    std::vector<uint16_t> sub_hist;
    // R6-C (Route 6 lever C): per-fine-context CLUSTER transmitted histogram.
    // kb is the number of probability buckets per symtype (NB = 3*kb clusters);
    // cluster_hist holds NB*2 uint32 counts [c0_0, c1_0, c0_1, c1_1, ...] for a
    // GLOBAL (all-subband) set of clusters. Only present when residual_mode
    // carries R6C_FLAG. Counts are transmitted as uint32 so the decoder rebuilds
    // the EXACT same static backbone the encoder used (a 16-bit on-wire form
    // would clamp counts > 65535 and desync the rANS stream on large planes where
    // a single cluster sees millions of symbols). Overhead = NB*2*4 bytes/image
    // (e.g. kb=256 -> 6KB, << 0.01 bpp), so no full model is transmitted
    // (invariant I29 holds).
    uint16_t r6c_kb = 0;
    std::vector<uint32_t> cluster_hist;
    // R6-D (Route 6 lever D): true JXL-Modular property tree. r6d_k leaves; r6d_p0
    // holds K*3 transmitted P(0)*M values (sign entries neutral), delta-coded then
    // varans-coded in the header. The tree itself is baked (route6d_tree.inc),
    // zero bytes. r6d_w is the transmitted-histogram blend weight (W*200, W in
    // [0,1]) so decode reproduces encode's exact blended probabilities. Overhead
    // = K*3*2 bytes/image (K=2048 -> ~12KB, ~0.01 bpp), so invariant I29 holds.
    uint16_t r6d_k = 0;
    uint8_t r6d_w = 140; // default W = 0.7
    std::vector<uint16_t> r6d_p0; // [K*3], present iff residual_mode & R6D_FLAG
    // R7-A (Route 7 lever A): in-subband value predictor kind. 0 = MED (LOCO-I
    // median edge detector), 1 = GRADIENT (JXL gradient predictor). Present iff
    // residual_mode & R7A_FLAG. Zero transmitted side-info beyond this tag: the
    // predictor is recomputed from reconstructed same-subband neighbours at both
    // ends, so the rANS stream round-trips byte-exact (invariant I29).
    uint8_t r7a_pred = 0;
    // R7-B (Route 7 lever B): per-subband filter id (forward() order), present iff
    // residual_mode & R7B_FLAG. Overhead = nsub * 2 bits (<= 0.001 bpp). When empty
    // (R7B not set), decode uses the single header filter_id for every level.
    std::vector<uint8_t> sub_filter;
    // MIX_LH5_PROXY_FLAG: per-plane exception to the v2 direct rule for the
    // finest-level (level == levels) chroma LH cell. Bit pi set means plane
    // pi's cell is coded through the coefficient predictor (r = c - c_hat)
    // instead of directly (r = c); clear means the v2 rule stands. One byte
    // on the wire, present iff the flag is set; streams without the flag
    // (all pre-existing residual frames) decode exactly as before.
    uint8_t mix_lh5_mask = 0;
    // MIX_PROXY_ALL_FLAG: per-cell direct/residual choice for the residual
    // frame, one bit per (plane, subband) in forward() order (global index
    // pi*subbands_per_plane + si), bit set = coded as predictor residual
    // (r = c - c_hat), clear = coded directly (r = c). ceil(nsub/8) bytes on
    // the wire, present iff the flag is set; when set it overrides the
    // v1/v2 fixed rules and the LH5 exception above. Streams without the
    // flag (all pre-existing residual frames) decode exactly as before.
    std::vector<uint8_t> mix_all_mask;
    // LEARNED_EMA_FLAG: LearnedModel learned-code for this frame's bitplane
    // coding (1 byte on the wire, present iff the flag is set). Values < 32
    // are the EMA adaptation shift (legacy meaning; 6 = shift 6); values
    // >= 32 encode (rate_num, pseudo_idx) per LEARNED_CODE_* above. Absent
    // in legacy streams, which mean the historical defaults (shift 5,
    // pseudo 64) and decode exactly as before. Production effort>=3 streams
    // trial codes 6 / LEARNED_CODE_* at the winning colour and signal the
    // smallest here at a cost of one byte.
    uint8_t learned_ema_shift_code = 0;
    // Merged rANS payload: the bitplane coder emits ONE rANS stream per plane
    // (all subbands concatenated in coding order) instead of one stream per
    // subband, saving the 4-byte rANS flush of every eliminated stream. This
    // is signalled by container version 3 (not a residual_mode bit: all 16
    // bits are allocated), so version-1/2 streams keep their per-subband
    // slicing and decode unchanged. In a version-3 frame the sub_bytes table
    // carries the merged stream size at the plane's first subband in coding
    // order (the LL band) and 0 elsewhere; the concatenation of a plane's
    // slices is the merged stream.
    // Container version 4 is the slim merged form: the layout table
    // (orient/level/w/h), sub_bytes and the all-neutral X6c scale codes are
    // omitted and reconstructed on decode from (w, h, levels, num_planes)
    // and plane_symbols; only per-subband maxbits is stored. Emission is
    // gated on the header matching that reconstruction exactly, otherwise
    // the frame falls back to version 3.
    bool merged_rans = false;
    // Container version 5: slim v4 layout, but the coefficient predictor
    // residuals were coded with baked predictor weight set 1
    // (predictor_data2.inc) instead of the historical set 0. Signalled by
    // version (all residual_mode bits are allocated), so v1-v4 streams keep
    // decoding with set 0 and v5 streams decode with set 1. Emission
    // requires the slim layout (a non-eligible header cannot be written as
    // v5; the residual encoder falls back to set 0 there).
    bool pred_v2 = false;
};

struct WaveletFrame {
    WaveletHeader hdr;
    std::vector<uint8_t> payload; // bitplane rANS stream
};

// Serialize a wavelet frame onto the v1 envelope (magic PRSM, version 1,
// width/height/bd/nc/ct/flags(WAVELET_FLAG)/effort, wavelet header, payload,
// crc32_all). Returns the full byte stream (this IS the NET: no model tables).
std::vector<uint8_t> wavelet_container_encode(const Raster& raster,
                                              const WaveletHeader& hdr,
                                              const std::vector<uint8_t>& payload);

// Parse a wavelet frame from bytes. Throws on bad magic / crc mismatch.
WaveletFrame wavelet_container_decode(const std::vector<uint8_t>& bytes);

// Full FRAME-WAVELET pipeline (per the architect blueprint): raster -> bytes.
// Applies YCoCg-R, lifts every plane, bitplane-codes the subbands. net_out is
// set to the total encoded byte count (payload + header, zero model tables).
std::vector<uint8_t> frame_wavelet_encode(const Raster& raster, WaveletFilter filter,
                                           int levels, size_t& net_out);

// FRAME-WAVELET-RESIDUAL (X6a, lever L1): like frame_wavelet_encode but codes the
// learned-coefficient residual r = c - c_hat instead of c (RESIDUAL_FLAG set in
// the header). Predictor weights are baked constants (zero transmitted bytes,
// invariant I29); the round trip stays byte-exact.
std::vector<uint8_t> frame_wavelet_encode_residual(const Raster& raster,
                                                    WaveletFilter filter, int levels,
                                                    size_t& net_out,
                                                    ColorTransform color = ColorTransform::YCoCgR,
                                                    int lh5_mode = 0, int mix_mode = 6,
                                                    uint8_t ema_shift_code = 0,
                                                    int pred_set = 0);

// Coefficient-predictor scale probe: residual r = c - scaled_hat(c_hat) with
// scaled_hat(h) = round(h * q8 / 256). Default 256 (identity, historical).
// Probe tooling for bench-subband --pred-scale-q8 (symmetric encode/decode).
void wavelet_set_pred_scale_q8(int q8);
int wavelet_pred_scale_q8();

// FRAME-WAVELET-ROUTE5 (issue #130): the autoregressive learned rANS frontend.
// Codes the predictor residual r = c - c_hat through the Route5Coder (hybrid-uint
// token categorical rANS with a baked neural net) instead of the bitplane coder.
// ROUTE5_FLAG (residual_mode bit 1) is set so decode dispatches the same path.
// Zero model bytes transmitted (invariant I29).
std::vector<uint8_t> frame_wavelet_encode_route5(const Raster& raster,
                                                 WaveletFilter filter, int levels,
                                                 size_t& net_out);

// FRAME-WAVELET-R6B (issue #130, Route 6 lever B): the two-pass
// transmitted-histogram backbone. Codes the learned-coefficient residual
// r = c - c_hat through the BitplaneCoder::encode_static (R6-B static histogram
// blended with the adaptive EMA) instead of the adaptive-only bitplane coder.
// R6B_FLAG (residual_mode bit 2) is set so decode dispatches the same path and
// parses the transmitted per-subband histogram. Zero full-model bytes transmitted
// (invariant I29); only the tiny histogram header is sent.
std::vector<uint8_t> frame_wavelet_encode_r6b(const Raster& raster,
                                               WaveletFilter filter, int levels,
                                               size_t& net_out);

// FRAME-WAVELET-R6C (issue #130, Route 6 lever C): the per-fine-context CLUSTER
// transmitted-histogram backbone. Codes the learned-coefficient residual
// r = c - c_hat through BitplaneCoder::encode_static_cluster (a transmitted
// static P(0) per learned context CLUSTER, NB = 3*kb, blended with the adaptive
// EMA) instead of the coarse per-subband-class R6-B backbone. R6C_FLAG set so
// decode parses the transmitted cluster histogram. Zero full-model bytes
// transmitted (invariant I29); only the tiny cluster histogram header is sent.
std::vector<uint8_t> frame_wavelet_encode_r6c(const Raster& raster,
                                                WaveletFilter filter, int levels,
                                                int kb, size_t& net_out);

// FRAME-WAVELET-R6D (issue #130, Route 6 lever D): the TRUE JXL-Modular property
// tree with transmitted per-leaf histograms. Codes the learned-coefficient
// residual r = c - c_hat through BitplaneCoder::encode_static_tree (a baked
// property-tree leaf over RAW neighbour magnitudes keyed to a transmitted per-leaf
// P(0), blended with the adaptive EMA) instead of the MLP-cluster R6-C backbone.
// R6D_FLAG set so decode parses the transmitted per-leaf histogram. Zero full-model
// bytes transmitted (invariant I29); only the tiny per-leaf histogram header is
// sent. W is the transmitted-histogram blend weight (default 0.7, may be swept).
std::vector<uint8_t> frame_wavelet_encode_r6d(const Raster& raster,
                                                WaveletFilter filter, int levels,
                                                int k, float W, size_t& net_out);

// FRAME-WAVELET-R7 (issue #130, Route 7): in-subband value prediction + adaptive
// transform. R7-A codes the residual r = c - InSubbandPredictor(c) (a JXL-style
// predictor transform over same-subband raster neighbours) through the existing
// byte-exact bitplane coder instead of c, removing local coefficient mean for
// free (zero side-info). R7-B optionally selects the wavelet filter per
// decomposition level by REAL rANS bytes and transmits only the tiny per-level
// tag. Zero full-model bytes transmitted (invariant I29). use_gradient selects
// the MED (false) vs GRADIENT (true) predictor; adaptive_filter enables R7-B.
std::vector<uint8_t> frame_wavelet_encode_r7(const Raster& raster,
                                              WaveletFilter filter, int levels,
                                              size_t& net_out,
                                              bool use_gradient = false,
                                              bool adaptive_filter = false);

// FRAME-WAVELET-NEXTGEN (issue #199, Option A): spatial predictor -> wavelet ->
// coefficient predictor -> bitplane coder pipeline. The spatial predictor (P1
// JXL-style adaptive bank) operates on color-transformed planes BEFORE the
// wavelet, removing spatial redundancy where neighbour correlation is ~0.95+.
// The wavelet then operates on lower-dynamic-range residuals, and the existing
// coefficient predictor (X6b) removes inter-scale/inter-orientation redundancy
// from the wavelet coefficients. Container version bumped to v2; residual_mode
// widened to uint16_t carrying SPATIAL_P1_FLAG.
std::vector<uint8_t> frame_wavelet_encode_nextgen(const Raster& raster,
                                                   WaveletFilter filter,
                                                   int levels, size_t& net_out);

// FRAME-WAVELET-ROUTE10 (issue #198, Route 10 D2): corrected pipeline reorder.
// Spatial predictor (P1 adaptive bank) operates on RAW RGB BEFORE color
// transform, then YCoCg-R decorrelates the spatial residuals (which have
// lower dynamic range than raw pixels), then wavelet + coefficient predictor +
// bitplane coder. The key insight: operating spatial prediction on raw RGB
// (0..255 range, ~0.95+ correlation) produces smaller residuals than on
// YCoCg-R planes (0..1023 range). SPATIAL_RGB_FLAG (bit 9) set.
std::vector<uint8_t> frame_wavelet_encode_route10(const Raster& raster,
                                                   WaveletFilter filter,
                                                   int levels, size_t& net_out);

// FRAME-WAVELET-P4 (issue #130, P4 attention-gated spatial predictor):
// Attention-gated blend of MED + gradient + P2 MLP on raw RGB BEFORE color
// transform. The attention network selects the best sub-predictor per-pixel
// based on local content (variance, gradient, edge direction, texture).
// SPATIAL_P4_FLAG (bit 11) + SPATIAL_RGB_FLAG (bit 9) set.
std::vector<uint8_t> frame_wavelet_encode_p4(const Raster& raster,
                                              WaveletFilter filter,
                                              int levels, size_t& net_out);

// bytes -> raster (inverse of the above).
Raster frame_wavelet_decode(const std::vector<uint8_t>& bytes);

// FRAME-WAVELET payload only (bitplane rANS stream, no container header). Used
// by the X1 decorrelation gate so the wavelet domain is compared apples-to-apples
// against the FRAME-SPATIAL control under the IDENTICAL entropy backend.
size_t frame_wavelet_payload(const Raster& raster, WaveletFilter filter, int levels,
                             uint8_t& maxbits_out);

// FRAME-SPATIAL control (X1): YCoCg-R -> MED residual per plane -> SAME bitplane
// rANS coder (each plane wrapped as a single LL subband). This isolates the
// decorrelation gain of the wavelet transform from the entropy backend, which is
// shared with FRAME-WAVELET. Returns total rANS payload bytes.
size_t frame_spatial_payload(const Raster& raster);

} // namespace prism::codec
