// Wavelet container: rides the v1 envelope with WAVELET_FLAG set.
//
// The v1 production path (container.cpp model section) is NOT modified; this
// module is a parallel, format-frozen-at-X4-friendly writer/reader for the
// beyond-predictive frame. Byte-exact round-trip and CRC32 are preserved.

#include "prism/codec/wavelet_container.h"
#include "prism/codec/bitplane.h"
#include "prism/codec/color.h"
#include "prism/codec/predict.h"
#include "prism/codec/predictor.h"
#include "prism/codec/spatial_predictor.h"
#include "prism/codec/bitplane_rans.h"
#include "prism/codec/route5.h"
#include "prism/codec/route10_mlp.h"
#include "prism/crc32.h"
#include "prism/bitstream.h"
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>

namespace prism::codec {

namespace {

// X6c hyperprior: per-subband probability-calibration codebook. Code 0 is the
// neutral factor (1.0, no change); the rest are sharpen (super-1) / flatten
// (sub-1) factors that recalibrate the learned model's predicted P(0). The
// factor is transmitted as a tiny side code per subband (invariant I29: no full
// model is sent, only a scalar multiplier), so it costs a handful of bytes.
static const float kX6cScaleTab[] = {1.0f, 1.25f, 1.6f, 2.0f, 0.8f, 0.625f, 0.5f, 0.4f};
static const uint8_t kX6cScaleN = (uint8_t)(sizeof(kX6cScaleTab) / sizeof(float));

static inline float pred_scale_from_code(uint8_t c) {
    if (c >= kX6cScaleN) return 1.0f;
    return kX6cScaleTab[c];
}
static inline uint8_t pred_scale_to_code(float s) {
    uint8_t best = 0; float bd = 1e9f;
    for (uint8_t c = 0; c < kX6cScaleN; ++c) {
        float d = std::fabs(kX6cScaleTab[c] - s);
        if (d < bd) { bd = d; best = c; }
    }
    return best;
}

// Coefficient-predictor scale probe (2026-12-26): the residual frame codes
// r = c - c_hat (scale 1) or r = c (scale 0, the per-cell direct choice).
// This global (q8, 256 = identity) lets bench-subband sweep intermediate /
// overshooting scales a != 1 symmetrically at encode and decode. Default
// 256 is bit-identical to the historical behaviour.
static thread_local int g_pred_scale_q8 = 256;
static inline int32_t scaled_hat(int32_t h) {
    const int q = g_pred_scale_q8;
    if (q == 256) return h;
    const int64_t n = (int64_t)h * (int64_t)q;
    return (int32_t)(n >= 0 ? (n + 128) / 256 : -((-n + 128) / 256));
}

// Slim container v4 layout (merged-rANS frames only): the per-subband
// orient/level/w/h table is a pure function of (image w/h, effective levels,
// num_planes) - the same recursion WaveletLift::forward uses to split the
// plane - and in merged mode each sub_bytes entry is determined by
// plane_symbols (merged stream at the plane's LL slot, 0 elsewhere); the
// X6c scale codes are all neutral in the only merged producer
// (frame_wavelet_encode_residual pins code 0). Container v4 therefore stores
// only the data-dependent per-subband maxbits plus the existing
// plane_symbols and reconstructs the rest on decode, saving
// 10*nsub + nsub bytes per frame. v1/v2/v3 streams are untouched.
// wavelet_v4_slim_eligible gates emission: any header whose layout, scale
// codes or sub_bytes do not match the reconstruction falls back to v3.
struct DerivedLayout {
    uint16_t spp = 0;
    std::vector<uint8_t> orient, level;
    std::vector<uint16_t> w, h;
};
static DerivedLayout derive_subband_layout(uint32_t W, uint32_t H, int levels,
                                           int num_planes) {
    int maxlv = 0;
    uint32_t tw = W, th = H;
    while (tw >= 2 && th >= 2) { ++maxlv; tw /= 2; th /= 2; }
    int eff = levels < maxlv ? levels : maxlv;
    if (eff < 0) eff = 0;
    DerivedLayout one;
    uint32_t cw = W, ch = H;
    for (int step = 1; step <= eff; ++step) {
        int lvl = eff - step + 1;
        uint32_t lw = (cw + 1) / 2, lh = (ch + 1) / 2;
        uint32_t hw = cw - lw, hh = ch - lh;
        one.orient.push_back((uint8_t)Subband::Orient::HL);
        one.level.push_back((uint8_t)lvl);
        one.w.push_back((uint16_t)hw); one.h.push_back((uint16_t)lh);
        one.orient.push_back((uint8_t)Subband::Orient::LH);
        one.level.push_back((uint8_t)lvl);
        one.w.push_back((uint16_t)lw); one.h.push_back((uint16_t)hh);
        one.orient.push_back((uint8_t)Subband::Orient::HH);
        one.level.push_back((uint8_t)lvl);
        one.w.push_back((uint16_t)hw); one.h.push_back((uint16_t)hh);
        cw = lw; ch = lh;
    }
    one.orient.push_back((uint8_t)Subband::Orient::LL);
    one.level.push_back(0);
    one.w.push_back((uint16_t)cw); one.h.push_back((uint16_t)ch);
    one.spp = (uint16_t)one.orient.size();
    DerivedLayout all;
    all.spp = one.spp;
    for (int pi = 0; pi < num_planes; ++pi) {
        all.orient.insert(all.orient.end(), one.orient.begin(), one.orient.end());
        all.level.insert(all.level.end(), one.level.begin(), one.level.end());
        all.w.insert(all.w.end(), one.w.begin(), one.w.end());
        all.h.insert(all.h.end(), one.h.begin(), one.h.end());
    }
    return all;
}
static bool wavelet_v4_slim_eligible(const Raster& raster, const WaveletHeader& hdr) {
    if (!hdr.merged_rans || hdr.num_planes == 0) return false;
    if (hdr.residual_mode & (R6B_FLAG | R6C_FLAG | R6D_FLAG | R7A_FLAG | R7B_FLAG))
        return false;
    for (uint8_t c : hdr.sub_scale_code) if (c != 0) return false;
    DerivedLayout lay = derive_subband_layout(raster.w, raster.h, hdr.levels,
                                              hdr.num_planes);
    size_t nsub = lay.orient.size();
    if (hdr.subbands_per_plane != lay.spp) return false;
    if (hdr.orient.size() != nsub || hdr.level.size() != nsub ||
        hdr.w.size() != nsub || hdr.h.size() != nsub ||
        hdr.sub_maxbits.size() != nsub || hdr.sub_bytes.size() != nsub)
        return false;
    if (hdr.orient != lay.orient || hdr.level != lay.level ||
        hdr.w != lay.w || hdr.h != lay.h)
        return false;
    if (hdr.plane_symbols.size() != hdr.num_planes) return false;
    for (uint8_t pi = 0; pi < hdr.num_planes; ++pi) {
        size_t base = (size_t)pi * lay.spp;
        for (uint16_t k = 0; k < lay.spp; ++k) {
            uint32_t expect = (k + 1 == lay.spp) ? hdr.plane_symbols[pi] : 0;
            if (hdr.sub_bytes[base + k] != expect) return false;
        }
    }
    return true;
}

// RAII LearnedModel learned-code override (LEARNED_EMA_FLAG): installs the
// signalled (EMA rate, pseudocount, blend, integer coarse mix) for one
// encode/decode and restores
// the caller's settings on scope exit (including exceptions), so trial
// encodes and single-frame decodes never leak state into other paths sharing
// the process globals. code == 0 means legacy (leave the caller's settings
// untouched, the historical defaults in production). Codes < 32 are the
// legacy EMA shift (clamped to [0, 15] so a corrupt-but-CRC-valid header
// cannot invoke UB shifts) with the historical pseudocount 64 and blend 0;
// codes >= 32 encode 32 + 16*pseudo_idx + rate_num (see LEARNED_CODE_* in
// the header for the pseudo_idx table, which also selects blend 0.02 for
// pseudo_idx 3 and 4).
struct LearnedCodeGuard {
    int prev_shift_;
    int prev_num_;
    float prev_pseudo_;
    float prev_blend_;
    int prev_coarse_wq_;
    int prev_coarse_num_;
    int prev_coarse_key_;
    int prev_coarse_wq_sym_[3];
    int prev_coarse_num_sym_[3];
    int prev_coarse_gate_;
    int prev_ema_num_sym_[3];
    float prev_pseudo_sym_[3];
    float prev_blend_sym_[3];
    int prev_mlp_set_;
    int prev_fine_pmag_;
    int prev_lc_mlp_;
    bool active_;
    explicit LearnedCodeGuard(uint8_t code)
        : prev_shift_(learned_ema_shift()), prev_num_(learned_ema_num()),
          prev_pseudo_(learned_pseudo()), prev_blend_(learned_blend()),
          prev_coarse_wq_(learned_coarse_wq()),
          prev_coarse_num_(learned_coarse_num()),
          prev_coarse_key_(learned_coarse_key()),
          prev_coarse_wq_sym_{learned_coarse_wq_sym(0), learned_coarse_wq_sym(1),
                              learned_coarse_wq_sym(2)},
          prev_coarse_num_sym_{learned_coarse_num_sym(0), learned_coarse_num_sym(1),
                               learned_coarse_num_sym(2)},
          prev_coarse_gate_(learned_coarse_gate()),
          prev_ema_num_sym_{learned_ema_num_sym(0), learned_ema_num_sym(1),
                            learned_ema_num_sym(2)},
          prev_pseudo_sym_{learned_pseudo_sym(0), learned_pseudo_sym(1),
                           learned_pseudo_sym(2)},
          prev_blend_sym_{learned_blend_sym(0), learned_blend_sym(1),
                          learned_blend_sym(2)},
          prev_mlp_set_(learned_mlp_set()),
          prev_fine_pmag_(learned_fine_pmag()),
          prev_lc_mlp_(learned_lc_mlp()),
          active_(code != 0) {
        if (!active_) return;
        // Coarse-mix defaults for every code (explicit reset so a trial
        // never inherits coarse settings leaked by the caller).
        learned_set_coarse_wq(0);
        learned_set_coarse_num(0);
        learned_set_coarse_key(0);
        learned_set_coarse_wq_sym(0, -1);
        learned_set_coarse_wq_sym(1, -1);
        learned_set_coarse_wq_sym(2, -1);
        learned_set_coarse_num_sym(0, -1);
        learned_set_coarse_num_sym(1, -1);
        learned_set_coarse_num_sym(2, -1);
        learned_set_coarse_gate(0);
        learned_set_ema_num_sym(0, -1);
        learned_set_ema_num_sym(1, -1);
        learned_set_ema_num_sym(2, -1);
        learned_set_pseudo_sym(0, -1.0f);
        learned_set_pseudo_sym(1, -1.0f);
        learned_set_pseudo_sym(2, -1.0f);
        learned_set_blend_sym(0, -999.0f);
        learned_set_blend_sym(1, -999.0f);
        learned_set_blend_sym(2, -999.0f);
        learned_set_mlp_set(0);
        learned_set_fine_pmag(0);
        learned_set_lc_mlp(1);
        if (code < 32) {
            int sh = (int)code;
            if (sh > 15) sh = 15;
            learned_set_ema_shift(sh);
            learned_set_pseudo(LearnedModel::K_PSEUDO);
            learned_set_blend(0.0f);
        } else {
            const int rest = (int)code - 32;
            const int pseudo_idx = rest / 16;
            int rate_num = rest % 16;
            if (rate_num == 0) rate_num = 4; // shift-5 rate; encoder never emits 0
            learned_set_ema_num(rate_num);
            switch (pseudo_idx) {
                case 1: learned_set_pseudo(96.0f); learned_set_blend(0.0f); break;
                case 2: learned_set_pseudo(44.0f); learned_set_blend(0.0f); break;
                case 3: learned_set_pseudo(LearnedModel::K_PSEUDO); learned_set_blend(0.02f); break;
                case 4: learned_set_pseudo(96.0f); learned_set_blend(0.02f); break;
                case 7: // integer coarse mix wq 57/256 at coarse rate 12/128
                    learned_set_pseudo(LearnedModel::K_PSEUDO); learned_set_blend(0.0f);
                    learned_set_coarse_wq(57); learned_set_coarse_num(12);
                    learned_set_coarse_key(0);
                    break;
                case 8: // integer coarse mix wq 51/256 at coarse rate 16/128
                    learned_set_pseudo(96.0f); learned_set_blend(0.0f);
                    learned_set_coarse_wq(51); learned_set_coarse_num(16);
                    learned_set_coarse_key(0);
                    break;
                case 9: // coarse wq 57/256 at rate 10/128, sign bits wq 90/256
                    learned_set_pseudo(96.0f); learned_set_blend(0.0f);
                    learned_set_coarse_wq(57); learned_set_coarse_num(10);
                    learned_set_coarse_key(0);
                    learned_set_coarse_wq_sym(1, 90);
                    break;
                case 10: // coarse wq 51/256 (sign 208/256), per-symtype coarse
                         // rates over 128: sig 12, sign 1, refinement 3
                    learned_set_pseudo(160.0f); learned_set_blend(0.0f);
                    learned_set_coarse_wq(51); learned_set_coarse_num(6);
                    learned_set_coarse_key(0);
                    learned_set_coarse_wq_sym(1, 208);
                    learned_set_coarse_num_sym(0, 12);
                    learned_set_coarse_num_sym(1, 1);
                    learned_set_coarse_num_sym(2, 3);
                    break;
                case 11: // per-symtype fine pseudocounts on the case-10 coarse
                         // base: sig follows the global 160, sign 8, refinement
                         // 384; coarse wq 51/256 (sign 160/256), per-symtype
                         // coarse rates over 128: sig 16, sign 1, refinement 3
                    learned_set_pseudo(160.0f); learned_set_blend(0.0f);
                    learned_set_coarse_wq(51); learned_set_coarse_num(6);
                    learned_set_coarse_key(0);
                    learned_set_coarse_wq_sym(1, 160);
                    learned_set_coarse_num_sym(0, 16);
                    learned_set_coarse_num_sym(1, 1);
                    learned_set_coarse_num_sym(2, 3);
                    learned_set_pseudo_sym(1, 8.0f);
                    learned_set_pseudo_sym(2, 384.0f);
                    break;
                case 12: // case 11 with sign pseudo 1 and refinement fine
                         // EMA rate 3/128 (probed full-24 at the winning
                         // colours on top of code 210: -508 B never-expand
                         // oracle; sign pseudo 0.5 was within 11 B of this)
                    learned_set_pseudo(160.0f); learned_set_blend(0.0f);
                    learned_set_coarse_wq(51); learned_set_coarse_num(6);
                    learned_set_coarse_key(0);
                    learned_set_coarse_wq_sym(1, 160);
                    learned_set_coarse_num_sym(0, 16);
                    learned_set_coarse_num_sym(1, 1);
                    learned_set_coarse_num_sym(2, 3);
                    learned_set_pseudo_sym(1, 1.0f);
                    learned_set_pseudo_sym(2, 384.0f);
                    learned_set_ema_num_sym(2, 3);
                    break;
                case 13: { // code-226 base with coarse gate 8; the rate
                         // digit selects the variant (242/243/244/245/246/
                         // 247, see the header): 243 lowers the coarse
                         // significance rate to 8/128, 244 raises the
                         // significance pseudo to 256, 245 splits the coarse
                         // context on parent magnitude (key 13) at coarse
                         // weight 80 with coarse rates 3/1/2, 246 is 245
                         // with the second baked MLP weight set selected,
                         // and 247 retunes 246 for that set's wider clamp
                         // (significance pseudo 384, coarse weight 64,
                         // coarse significance rate 6/128, gate 32,
                         // significance blend 0.02).
                         // Probed full-24 at the winning colours: 242/243/244
                         // oracles -494/-1054/-716 B on top of code 226; 245
                         // oracle -12539 B against the then-production
                         // stream; 247 oracle -7062 B against the
                         // code-246 production stream. 248 (rate digit 8)
                         // is 247 with the fine parent-magnitude split
                         // (mode 2), coarse key 19, significance blend
                         // 0.08 and coarse significance rate 10/128;
                         // probed full-24 at the winning colours, a
                         // never-expand oracle of -9366 B against the
                         // code-247 production stream. 249 (rate digit 9)
                         // is 248 with the fine sibling-magnitude split
                         // (mode 12: pmag >= 4 plus sib_mag >= 2) and coarse
                         // weight 57; probed full-24 at the winning colours,
                         // a never-expand oracle of -3419 B against the
                         // code-248 production stream. 250 (rate digit
                         // 10) is 249 with the coarsened fine key
                         // (mode 63) retuned (sig pseudo 512, ref pseudo
                         // 512, ref fine rate 2, coarse wq 51, sig blend
                         // 0.18); probed full-24 at the winning colours,
                         // -6423 B against the code-249 production
                         // stream, wins 24/24. 251/252 add the mode-83
                         // fine lc split; 253/254 additionally split the
                         // coarse context on lc_mag (key 26), probed
                         // full-24 pair oracle -3924 B against the
                         // code-251/252 production stream. See
                         // wavelet_container.h.
                    const bool cs8 = (rate_num == 3);
                    const bool fpm2 = (rate_num == 8);
                    const bool sib2 = (rate_num == 9);
                    const bool fpm63 = (rate_num == 10);
                    // Codes 251/252 (rate digits 11/12) are the code-250
                    // settings with the mode-83 fine lc split (lc zeroed
                    // in the MLP prior); 252 differs only in the
                    // significance blend (0.12 vs 0.18). Codes 253/254
                    // (rate digits 13/14) additionally split the coarse
                    // context on lc_mag (key 26: key-19 pmag buckets x
                    // lc_mag 3 buckets); 253 is the 251 point (blend
                    // 0.18, coarse wq 51) at key 26, 254 is blend 0.08
                    // with coarse wq 57 at key 26. See the header.
                    const bool lc83 = (rate_num == 11);
                    const bool lc83b12 = (rate_num == 12);
                    const bool ck26 = (rate_num == 13);
                    const bool ck26b08 = (rate_num == 14);
                    const bool lc83like = lc83 || lc83b12 || ck26 || ck26b08;
                    const bool fpm63like = fpm63 || lc83like;
                    const bool pm13 = (rate_num == 5 || rate_num == 6 ||
                                       rate_num == 7 || rate_num == 8 ||
                                       rate_num == 9 || fpm63like);
                    const bool retuned = (rate_num == 7 || rate_num == 8 ||
                                          rate_num == 9 || fpm63like);
                    learned_set_pseudo(fpm63like ? 512.0f
                                       : (retuned ? 384.0f
                                       : (rate_num == 4 ? 256.0f : 192.0f)));
                    learned_set_blend(0.0f);
                    learned_set_coarse_wq(ck26b08 ? 57
                                      : (fpm63like ? 51
                                      : (sib2 ? 57
                                      : (retuned ? 64 : (pm13 ? 80 : 51)))));
                    learned_set_coarse_num(6);
                    learned_set_coarse_key((ck26 || ck26b08) ? 26
                                       : ((fpm2 || sib2 || fpm63like) ? 19
                                       : (pm13 ? 13 : 0)));
                    learned_set_coarse_wq_sym(1, 160);
                    learned_set_coarse_num_sym(
                        0, (fpm2 || sib2 || fpm63like) ? 10
                           : (pm13 ? (retuned ? 6 : 3) : (cs8 ? 8 : 16)));
                    learned_set_coarse_num_sym(1, 1);
                    learned_set_coarse_num_sym(2, pm13 ? 2 : 3);
                    learned_set_pseudo_sym(1, 1.0f);
                    learned_set_pseudo_sym(2, fpm63like ? 512.0f : 384.0f);
                    learned_set_ema_num_sym(2, fpm63like ? 2 : 3);
                    if (rate_num != 2) { // pin fine rates 2/2/3 (see header)
                        learned_set_ema_num_sym(0, 2);
                        learned_set_ema_num_sym(1, 2);
                    }
                    if (ck26b08)
                        learned_set_blend_sym(0, 0.08f);
                    else if (lc83b12)
                        learned_set_blend_sym(0, 0.12f);
                    else if (fpm63like)
                        learned_set_blend_sym(0, 0.18f);
                    else if (retuned)
                        learned_set_blend_sym(0, (fpm2 || sib2) ? 0.08f : 0.02f);
                    if (fpm2) learned_set_fine_pmag(2);
                    if (sib2) learned_set_fine_pmag(12);
                    if (fpm63) learned_set_fine_pmag(63);
                    if (lc83like) {
                        learned_set_fine_pmag(83);
                        learned_set_lc_mlp(0);
                    }
                    learned_set_coarse_gate(retuned ? 32 : 8);
                    if (rate_num == 6 || retuned) learned_set_mlp_set(1);
                    break;
                }
                default: learned_set_pseudo(LearnedModel::K_PSEUDO); learned_set_blend(0.0f); break;
            }
        }
    }
    ~LearnedCodeGuard() {
        if (!active_) return;
        learned_set_ema_shift(prev_shift_);
        learned_set_ema_num(prev_num_);
        learned_set_pseudo(prev_pseudo_);
        learned_set_blend(prev_blend_);
        learned_set_coarse_wq(prev_coarse_wq_);
        learned_set_coarse_num(prev_coarse_num_);
        learned_set_coarse_key(prev_coarse_key_);
        learned_set_coarse_wq_sym(0, prev_coarse_wq_sym_[0]);
        learned_set_coarse_wq_sym(1, prev_coarse_wq_sym_[1]);
        learned_set_coarse_wq_sym(2, prev_coarse_wq_sym_[2]);
        learned_set_coarse_num_sym(0, prev_coarse_num_sym_[0]);
        learned_set_coarse_num_sym(1, prev_coarse_num_sym_[1]);
        learned_set_coarse_num_sym(2, prev_coarse_num_sym_[2]);
        learned_set_coarse_gate(prev_coarse_gate_);
        learned_set_ema_num_sym(0, prev_ema_num_sym_[0]);
        learned_set_ema_num_sym(1, prev_ema_num_sym_[1]);
        learned_set_ema_num_sym(2, prev_ema_num_sym_[2]);
        learned_set_pseudo_sym(0, prev_pseudo_sym_[0]);
        learned_set_pseudo_sym(1, prev_pseudo_sym_[1]);
        learned_set_pseudo_sym(2, prev_pseudo_sym_[2]);
        learned_set_blend_sym(0, prev_blend_sym_[0]);
        learned_set_blend_sym(1, prev_blend_sym_[1]);
        learned_set_blend_sym(2, prev_blend_sym_[2]);
        learned_set_mlp_set(prev_mlp_set_);
        learned_set_fine_pmag(prev_fine_pmag_);
        learned_set_lc_mlp(prev_lc_mlp_);
    }
    LearnedCodeGuard(const LearnedCodeGuard&) = delete;
    LearnedCodeGuard& operator=(const LearnedCodeGuard&) = delete;
};

// MIX_DIRECT_FLAG rule, v1 (shared by frame_wavelet_encode_residual and the
// frame_wavelet_decode post-pass so the two can never drift apart): in a
// mixed residual frame, chroma-plane HL/LH subbands at level == levels are
// coded DIRECTLY (r = c) instead of through the coefficient predictor
// (r = c - c_hat); every other subband keeps the predictor residual. Basis:
// in the 2026-09-03 per-subband oracle
// (2026-09-03-subband-oracle-full24.csv, separate direct/residual encodes),
// direct beat residual on both chroma level==levels HL/LH cells in 24/24
// (HL) and 18/24 (LH) images, a fixed-rule net of +28310 B over Kodak-24,
// while the luma plane at the same level was a near tie. A probe adding the
// X5a luma reference to the residual chroma planes measured slightly worse
// (+0.06%), which rules out luma conditioning as the cause and points at
// the predictor hurting those bands. The rule is a pure function of
// (plane, orient, level, levels), all carried in the header, so it costs
// zero transmitted bytes beyond MIX_DIRECT_FLAG itself. Streams carrying
// only MIX_DIRECT_FLAG (no MIX_DIRECT2_FLAG) keep decoding with this v1
// rule, so pre-extension streams still round-trip.
inline bool mix_direct_coded(int pi, Subband::Orient orient, int level, int levels) {
    return pi > 0 && levels > 0 && level == levels &&
           (orient == Subband::Orient::HL || orient == Subband::Orient::LH);
}

// MIX_DIRECT2_FLAG rule, v2: the v1 rule plus the two remaining
// near-unanimous cells of the same full-24 oracle: chroma LH at level 1
// (the coarsest detail band; direct won 24/24 on plane 1 and 23/24 on
// plane 2, oracle net +1855 B) and the luma LL band at level 0 (direct won
// 24/24, oracle net +785 B). Cells with a positive but weak oracle net
// (13-19 wins out of 24, under +200 B each) are deliberately excluded.
// Quad-sample in-frame measurement before adopting (kodim01/05/13/19,
// effort 3, vs the v1 rule): level-1 chroma LH saved 72/36/50/110 B and
// luma LL a further 31/54/61/33 B, close to the oracle quad sums (250 B
// and 171 B), so the standalone-oracle nets transfer to the mixed frame
// with negligible interaction. Like v1 this is a pure function of
// (plane, orient, level, levels) carried in the header: zero extra
// transmitted bytes beyond MIX_DIRECT2_FLAG itself.
inline bool mix_direct_coded_v2(int pi, Subband::Orient orient, int level, int levels) {
    if (mix_direct_coded(pi, orient, level, levels)) return true;
    if (levels <= 0) return false;
    if (pi == 0 && orient == Subband::Orient::LL && level == 0) return true;
    if (pi > 0 && orient == Subband::Orient::LH && level == 1) return true;
    return false;
}

// Finest-level chroma LH cell: the one v2-direct cell where the full-24
// standalone oracle was NOT unanimous (direct won only 18/24 per chroma
// plane; oracle gain of choosing per image was 6505 B over Kodak-24, the
// largest remaining per-cell gap). It is also late in bitplane coding order
// (only HH at the same level follows it within a plane), so flipping its
// coding choice has minimal downstream context interaction. The encoder
// picks direct vs residual per plane by the marginal-entropy proxy below
// (no extra bitplane encode, so encode time is unchanged to first order)
// and signals the choice in mix_lh5_mask under MIX_LH5_PROXY_FLAG.
inline bool lh5_candidate(int pi, Subband::Orient orient, int level, int levels) {
    return pi > 0 && pi < 8 && levels > 0 && level == levels &&
           orient == Subband::Orient::LH;
}

// Per-cell marginal-entropy proxy candidates for MIX_PROXY_ALL_FLAG, selected
// by the mix_mode parameter of frame_wavelet_encode_residual (default 6):
//   0 = legacy v2 rule + LH5 proxy only (probe baseline)
//   1 = every cell chooses direct vs residual by marginal entropy
//   2 = HH cells only (legacy codes every HH cell as residual; the standalone
//       oracle preferred direct there by large nets that need an in-frame check)
//   3 = detail cells at the two finest levels (level >= levels-1), which are
//       late in bitplane coding order so downstream interaction is smallest
//   4 = legacy-residual cells only (proxy may flip residual -> direct)
//   5 = legacy-direct cells only (proxy may flip direct -> residual; this
//       generalises the LH5 exception to every v2-direct cell)
//   6 = legacy-residual detail cells only (mode 4 minus the LL band, which
//       is coded first and whose flips measured as losses on the quad).
//       Production default: on the quad (kodim01/05/13/19, both mux colours)
//       mode 6 beat legacy by 863/633 B summed and the two-colour mux by
//       829 B/4 images, with per-cell in-frame gains concentrated in luma
//       HL/LH at levels 4-5 and small gains spread over levels 1-3; modes
//       1/5 (flipping legacy-direct cells or LL bands) regressed kodim01.
// Cells not selected keep their legacy choice; the chosen residual/direct
// outcome for every cell is signalled in mix_all_mask under the flag.
inline bool mix_proxy_cell(int mix_mode, Subband::Orient orient, int level,
                           int levels, bool legacy_direct) {
    switch (mix_mode) {
        case 1: return true;
        case 2: return orient == Subband::Orient::HH;
        case 3: return orient != Subband::Orient::LL && levels >= 2 &&
                       level >= levels - 1;
        case 4: return !legacy_direct;
        case 5: return legacy_direct;
        case 6: return !legacy_direct && orient != Subband::Orient::LL;
        default: return false;
    }
}

// Total marginal-entropy bits (order-0, signed values) of a coefficient
// array: -sum_v count(v) * log2(count(v)/n). Sorting a copy is O(n log n)
// on at most two subbands per plane, negligible next to a bitplane encode.
inline double marginal_entropy_bits(const std::vector<int32_t>& v) {
    if (v.empty()) return 0.0;
    std::vector<int32_t> s(v.begin(), v.end());
    std::sort(s.begin(), s.end());
    const double n = (double)s.size();
    double bits = 0.0;
    size_t i = 0;
    while (i < s.size()) {
        size_t j = i + 1;
        while (j < s.size() && s[j] == s[i]) ++j;
        double c = (double)(j - i);
        bits -= c * std::log2(c / n);
        i = j;
    }
    return bits;
}

uint8_t filter_to_id(WaveletFilter f) {
    switch (f) {
        case WaveletFilter::Haar: return X_FILTER_ID_HAAR;
        case WaveletFilter::LeGall53: return X_FILTER_ID_53;
        case WaveletFilter::Reversible97: return X_FILTER_ID_97;
        case WaveletFilter::Learned: return X_FILTER_ID_LEARNED;
        case WaveletFilter::LearnedMLP: return X_FILTER_ID_LEARNED_MLP;
    }
    return X_FILTER_ID_53;
}
WaveletFilter id_to_filter(uint8_t id) {
    switch (id) {
        case X_FILTER_ID_HAAR: return WaveletFilter::Haar;
        case X_FILTER_ID_97: return WaveletFilter::Reversible97;
        case X_FILTER_ID_LEARNED: return WaveletFilter::Learned;
        case X_FILTER_ID_LEARNED_MLP: return WaveletFilter::LearnedMLP;
        default: return WaveletFilter::LeGall53;
    }
}
} // namespace

void wavelet_set_pred_scale_q8(int q8) { g_pred_scale_q8 = q8; }
int wavelet_pred_scale_q8() { return g_pred_scale_q8; }

std::vector<uint8_t> wavelet_container_encode(const Raster& raster,
                                               const WaveletHeader& hdr,
                                               const std::vector<uint8_t>& payload) {
    std::vector<uint8_t> out;
    out.push_back('P'); out.push_back('R'); out.push_back('S'); out.push_back('M');
    // Version: v2 when residual_mode uses high-byte flags (Next-Gen spatial predictor);
    // v3 when the payload is one merged rANS stream per plane (see merged_rans);
    // v4 slim merged form (see wavelet_v4_slim_eligible) when derivable.
    const bool slim_v4 = wavelet_v4_slim_eligible(raster, hdr);
    uint8_t version;
    if (hdr.pred_v2) {
        // v5 = slim layout with predictor weight set 1. A non-slim header
        // cannot carry the set-1 signal; fail loudly instead of silently
        // writing a stream the decoder would reconstruct with set 0.
        if (!slim_v4)
            throw std::runtime_error("wavelet container: pred_v2 header not slim-eligible");
        version = 5;
    } else {
        version = slim_v4 ? 4
                : hdr.merged_rans ? 3 : ((hdr.residual_mode > 255) ? 2 : 1);
    }
    out.push_back(version);
    write_u32_le_vec(out, raster.w);
    write_u32_le_vec(out, raster.h);
    out.push_back((uint8_t)raster.bd);
    out.push_back((uint8_t)raster.num_channels());
    out.push_back(hdr.filter_id);            // color_transform_id slot carries filter id? no:
    // NOTE: we keep color_transform_id = the transform applied to the data
    // domain (YCoCgR for BD8, None for BD16 because YCoCgR overflows u16), and
    // stash the wavelet filter id in the wavelet header below.
    out.back() = (uint8_t)((raster.bd == BitDepth::BD8) ? (ColorTransform)hdr.color_id
                                                        : ColorTransform::None);
    out.push_back(WAVELET_FLAG);             // flags
    out.push_back(0);                        // effort
    // Wavelet header.
    out.push_back(hdr.filter_id);
    out.push_back(hdr.levels);
    out.push_back(hdr.maxbits);
    // residual_mode: uint16_t for v2 (Next-Gen), uint8_t for v1 (legacy)
    if (version >= 2) {
        write_u16_le_vec(out, hdr.residual_mode);
    } else {
        out.push_back((uint8_t)hdr.residual_mode);
    }
    write_u32_le_vec(out, hdr.total_symbols);
    write_u16_le_vec(out, hdr.subbands_per_plane);
    out.push_back(hdr.num_planes);
    for (uint8_t pi = 0; pi < hdr.num_planes; ++pi)
        write_u32_le_vec(out, hdr.plane_symbols[pi]);
    uint16_t nsub = (uint16_t)hdr.orient.size();
    write_u16_le_vec(out, nsub);
    for (uint16_t i = 0; i < nsub; ++i) {
        if (slim_v4) {
            // v4: only the data-dependent maxbits is stored; orient/level/
            // w/h/sub_bytes are reconstructed on decode (see above).
            out.push_back(hdr.sub_maxbits[i]);
            continue;
        }
        out.push_back(hdr.orient[i]);
        out.push_back(hdr.level[i]);
        write_u16_le_vec(out, hdr.w[i]);
        write_u16_le_vec(out, hdr.h[i]);
        out.push_back(hdr.sub_maxbits[i]);
        write_u32_le_vec(out, hdr.sub_bytes[i]);
    }
    // X6c hyperprior: per-subband probability-calibration code. Omitted in
    // v4, where eligibility guarantees every code is the neutral 0.
    if (!slim_v4) {
        for (uint16_t i = 0; i < nsub; ++i)
            out.push_back(i < hdr.sub_scale_code.size() ? hdr.sub_scale_code[i] : 0);
    }
    // R6-B transmitted per-subband histogram (symmetric with decode: present
    // whenever the R6B flag is set, not merely when the vector is non-empty).
    if (hdr.residual_mode & R6B_FLAG) {
        for (uint16_t i = 0; i < nsub; ++i) {
            size_t base = (size_t)i * R6B_CLASSES * 2;
            for (int k = 0; k < R6B_CLASSES * 2; ++k) {
                uint16_t v = (base + k < hdr.sub_hist.size()) ? hdr.sub_hist[base + k] : 0;
                write_u16_le_vec(out, v);
            }
        }
    }
    // R6-C transmitted GLOBAL cluster histogram (present whenever R6C_FLAG set).
    // The histogram is written ONCE PER PLANE (all subbands of a plane share one
    // NB-context cluster space), so the total on the wire is nplanes * NB * 2,
    // matching what the decoder's nexp (= NB*2*nplanes) reads back.
    if (hdr.residual_mode & R6C_FLAG) {
        write_u16_le_vec(out, hdr.r6c_kb);
        uint32_t nexp = (uint32_t)(3u * (uint32_t)hdr.r6c_kb) * 2u *
                        (uint32_t)hdr.num_planes;
        for (uint32_t k = 0; k < nexp; ++k) {
            uint32_t v = (k < hdr.cluster_hist.size()) ? hdr.cluster_hist[k] : 0;
            write_u32_le_vec(out, v);
        }
    }
    // R6-D transmitted per-leaf histogram (present whenever R6D_FLAG set). The
    // K*3 P(0)*M values are delta-coded across (leaf*3+symtype) then written as
    // varints. r6d_k (uint16) and r6d_w (uint8, W*200) accompany them. The tree
    // itself is a baked constant (route6d_tree.inc) and is NOT transmitted.
    if (hdr.residual_mode & R6D_FLAG) {
        write_u16_le_vec(out, hdr.r6d_k);
        out.push_back(hdr.r6d_w);
        int K3 = 3 * (int)hdr.r6d_k;
        // The per-leaf histogram is GLOBAL per plane: all planes' P(0) vectors are
        // concatenated in hdr.r6d_p0 ([plane0..planeN-1], each K3 entries), so the
        // total on the wire is K3 * num_planes. Delta/varint across the whole run.
        int N = (int)hdr.r6d_p0.size();
        (void)K3;
        int16_t prev = 0;
        std::vector<uint8_t> hdrbuf;
        for (int i = 0; i < N; ++i) {
            int16_t v = (i < N) ? (int16_t)hdr.r6d_p0[i] : (int16_t)(1u << 15);
            int16_t d = (int16_t)(v - prev); prev = v;
            uint16_t ud = (uint16_t)(d + 0x8000); // zig-zag to unsigned
            // varint (7 bits/byte), little-endian groups
            do {
                uint8_t byte = (uint8_t)(ud & 0x7F); ud >>= 7;
                if (ud) byte |= 0x80;
                hdrbuf.push_back(byte);
            } while (ud);
        }
        write_u32_le_vec(out, (uint32_t)hdrbuf.size());
        out.insert(out.end(), hdrbuf.begin(), hdrbuf.end());
    }
    // R7-A in-subband predictor kind tag (present whenever R7A_FLAG set).
    if (hdr.residual_mode & R7A_FLAG) {
        out.push_back(hdr.r7a_pred);
    }
    // R7-B per-subband filter ids (present whenever R7B_FLAG set). One uint8 per
    // subband in forward() order; the decoder maps each subband's level to a
    // filter for the inverse lift (tiny overhead, <= 0.001 bpp).
    if (hdr.residual_mode & R7B_FLAG) {
        for (uint16_t i = 0; i < nsub; ++i)
            out.push_back(i < hdr.sub_filter.size() ? hdr.sub_filter[i] : hdr.filter_id);
    }
    // MIX_LH5_PROXY_FLAG: one mask byte (bit pi = plane pi finest chroma LH
    // cell coded as predictor residual instead of direct).
    if (hdr.residual_mode & MIX_LH5_PROXY_FLAG) {
        out.push_back(hdr.mix_lh5_mask);
    }
    // MIX_PROXY_ALL_FLAG: ceil(nsub/8) mask bytes (bit gi set = global
    // subband gi coded as predictor residual). Zero-padded if hdr short.
    if (hdr.residual_mode & MIX_PROXY_ALL_FLAG) {
        size_t nbytes = ((size_t)nsub + 7) / 8;
        for (size_t i = 0; i < nbytes; ++i)
            out.push_back(i < hdr.mix_all_mask.size() ? hdr.mix_all_mask[i] : (uint8_t)0);
    }
    // LEARNED_EMA_FLAG: one LearnedModel EMA-shift byte.
    if (hdr.residual_mode & LEARNED_EMA_FLAG) {
        out.push_back(hdr.learned_ema_shift_code);
    }
    // Payload.
    out.insert(out.end(), payload.begin(), payload.end());
    // CRC32 over everything above.
    uint32_t crc = crc32(out.data(), out.size());
    write_u32_le_vec(out, crc);
    return out;
}

WaveletFrame wavelet_container_decode(const std::vector<uint8_t>& bytes) {
    if (bytes.size() < 18) throw std::runtime_error("wavelet container: too short");
    if (bytes[0] != 'P' || bytes[1] != 'R' || bytes[2] != 'S' || bytes[3] != 'M')
        throw std::runtime_error("wavelet container: bad magic");
    uint8_t version = bytes[4];
    if (version != 1 && version != 2 && version != 3 && version != 4 && version != 5)
        throw std::runtime_error("wavelet container: unsupported version");
    size_t pos = 5;
    uint32_t w = read_u32_le_bytes(bytes.data() + pos); pos += 4;
    uint32_t h = read_u32_le_bytes(bytes.data() + pos); pos += 4;
    uint8_t bd = bytes[pos++];
    uint8_t nc = bytes[pos++];
    uint8_t ct = bytes[pos++];
    uint8_t flags = bytes[pos++];
    if (!(flags & WAVELET_FLAG)) throw std::runtime_error("wavelet container: flag not set");
    pos += 1; // effort
    WaveletHeader hdr;
    hdr.merged_rans = (version == 3 || version == 4 || version == 5);
    hdr.pred_v2 = (version == 5);
    const bool slim_v4 = (version == 4 || version == 5);
    hdr.color_id = ct;
    hdr.filter_id = bytes[pos++];
    hdr.levels = bytes[pos++];
    hdr.maxbits = bytes[pos++];
    // residual_mode: uint16_t for v2 (Next-Gen), uint8_t for v1 (legacy)
    if (version >= 2) {
        hdr.residual_mode = read_u16_le_bytes(bytes.data() + pos); pos += 2;
    } else {
        hdr.residual_mode = bytes[pos++];
    }
    hdr.total_symbols = read_u32_le_bytes(bytes.data() + pos); pos += 4;
    hdr.subbands_per_plane = read_u16_le_bytes(bytes.data() + pos); pos += 2;
    hdr.num_planes = bytes[pos++];
    hdr.plane_symbols.resize(hdr.num_planes);
    for (uint8_t pi = 0; pi < hdr.num_planes; ++pi) {
        hdr.plane_symbols[pi] = read_u32_le_bytes(bytes.data() + pos); pos += 4;
    }
    uint16_t nsub = read_u16_le_bytes(bytes.data() + pos); pos += 2;
    hdr.orient.resize(nsub);
    hdr.level.resize(nsub);
    hdr.w.resize(nsub);
    hdr.h.resize(nsub);
    hdr.sub_maxbits.resize(nsub);
    hdr.sub_bytes.resize(nsub);
    for (uint16_t i = 0; i < nsub; ++i) {
        if (slim_v4) {
            hdr.sub_maxbits[i] = bytes[pos++];
            continue;
        }
        hdr.orient[i] = bytes[pos++];
        hdr.level[i] = bytes[pos++];
        hdr.w[i] = read_u16_le_bytes(bytes.data() + pos); pos += 2;
        hdr.h[i] = read_u16_le_bytes(bytes.data() + pos); pos += 2;
        hdr.sub_maxbits[i] = bytes[pos++];
        hdr.sub_bytes[i] = read_u32_le_bytes(bytes.data() + pos); pos += 4;
    }
    if (slim_v4) {
        // Reconstruct the derivable table (see wavelet_v4_slim_eligible):
        // layout from (w, h, levels, num_planes), sub_bytes from
        // plane_symbols (merged stream at each plane's LL slot), and the
        // omitted X6c codes are all neutral 0.
        DerivedLayout lay = derive_subband_layout(w, h, hdr.levels, hdr.num_planes);
        if (hdr.subbands_per_plane != lay.spp || lay.orient.size() != nsub ||
            hdr.plane_symbols.size() != hdr.num_planes)
            throw std::runtime_error("wavelet container: v4 layout mismatch");
        hdr.orient = std::move(lay.orient);
        hdr.level = std::move(lay.level);
        hdr.w = std::move(lay.w);
        hdr.h = std::move(lay.h);
        hdr.sub_bytes.assign(nsub, 0);
        for (uint8_t pi = 0; pi < hdr.num_planes; ++pi)
            hdr.sub_bytes[(size_t)pi * lay.spp + (lay.spp - 1)] =
                hdr.plane_symbols[pi];
        hdr.sub_scale_code.assign(nsub, 0);
    } else {
        // X6c hyperprior: per-subband probability-calibration code.
        hdr.sub_scale_code.resize(nsub);
        for (uint16_t i = 0; i < nsub; ++i) hdr.sub_scale_code[i] = bytes[pos++];
    }
    // R6-B transmitted per-subband histogram (only when the R6B flag is set).
    if (hdr.residual_mode & R6B_FLAG) {
        hdr.sub_hist.resize((size_t)nsub * R6B_CLASSES * 2, 0);
        for (uint16_t i = 0; i < nsub; ++i) {
            size_t base = (size_t)i * R6B_CLASSES * 2;
            for (int k = 0; k < R6B_CLASSES * 2; ++k) {
                hdr.sub_hist[base + k] = read_u16_le_bytes(bytes.data() + pos);
                pos += 2;
            }
        }
    }
    // R6-C transmitted GLOBAL cluster histogram (only when the R6C flag is set).
    // The histogram is written ONCE PER PLANE (all subbands of a plane share one
    // NB-context cluster space), so the total on the wire is nplanes * NB * 2.
    if (hdr.residual_mode & R6C_FLAG) {
        hdr.r6c_kb = read_u16_le_bytes(bytes.data() + pos); pos += 2;
        uint32_t nexp = (uint32_t)(3u * (uint32_t)hdr.r6c_kb) * 2u * (uint32_t)hdr.num_planes;
        hdr.cluster_hist.assign(nexp, 0);
        for (uint32_t k = 0; k < nexp; ++k) {
            hdr.cluster_hist[k] = read_u32_le_bytes(bytes.data() + pos);
            pos += 4;
        }
    }
    // R6-D transmitted per-leaf histogram (only when the R6D flag is set). Mirrors
    // the write side: r6d_k, r6d_w, then K*3 delta/varint P(0) values.
    if (hdr.residual_mode & R6D_FLAG) {
        hdr.r6d_k = read_u16_le_bytes(bytes.data() + pos); pos += 2;
        hdr.r6d_w = bytes[pos++];
        uint32_t buflen = read_u32_le_bytes(bytes.data() + pos); pos += 4;
        std::vector<uint8_t> hdrbuf(bytes.begin() + pos, bytes.begin() + pos + buflen);
        pos += buflen;
        int K3 = 3 * (int)hdr.r6d_k;
        int N = K3 * (int)hdr.num_planes;
        hdr.r6d_p0.assign((size_t)N, (uint16_t)(1u << 15));
        int16_t prev = 0;
        size_t bi = 0;
        for (int i = 0; i < N && bi < hdrbuf.size(); ++i) {
            uint16_t ud = 0; uint32_t shift = 0;
            while (bi < hdrbuf.size()) {
                uint8_t byte = hdrbuf[bi++];
                ud |= (uint16_t)(byte & 0x7F) << shift;
                shift += 7;
                if (!(byte & 0x80)) break;
            }
            int16_t d = (int16_t)ud - 0x8000; // zig-zag decode
            int16_t v = (int16_t)(prev + d); prev = v;
            if (v < 1) v = 1;
            if (v > (int16_t)((1u << 16) - 1)) v = (int16_t)((1u << 16) - 1);
            hdr.r6d_p0[i] = (uint16_t)v;
        }
    }
    // R7-A predictor kind tag (only when the R7A flag is set).
    if (hdr.residual_mode & R7A_FLAG) {
        hdr.r7a_pred = bytes[pos++];
    }
    // R7-B per-subband filter ids (only when the R7B flag is set).
    if (hdr.residual_mode & R7B_FLAG) {
        hdr.sub_filter.resize(nsub);
        for (uint16_t i = 0; i < nsub; ++i) hdr.sub_filter[i] = bytes[pos++];
    }
    // MIX_LH5_PROXY_FLAG mask byte (only when the flag is set).
    if (hdr.residual_mode & MIX_LH5_PROXY_FLAG) {
        hdr.mix_lh5_mask = bytes[pos++];
    }
    // MIX_PROXY_ALL_FLAG mask bytes (only when the flag is set): ceil(nsub/8).
    if (hdr.residual_mode & MIX_PROXY_ALL_FLAG) {
        size_t nbytes = ((size_t)nsub + 7) / 8;
        hdr.mix_all_mask.assign(nbytes, 0);
        for (size_t i = 0; i < nbytes; ++i) hdr.mix_all_mask[i] = bytes[pos++];
    }
    // LEARNED_EMA_FLAG mask byte (only when the flag is set).
    if (hdr.residual_mode & LEARNED_EMA_FLAG) {
        hdr.learned_ema_shift_code = bytes[pos++];
    }
    // Payload until the trailing crc32 (4 bytes).
    if (bytes.size() < pos + 4) throw std::runtime_error("wavelet container: truncated payload");
    size_t payload_len = bytes.size() - pos - 4;
    std::vector<uint8_t> payload(bytes.begin() + pos, bytes.begin() + pos + payload_len);
    // CRC check over everything except the trailing 4 bytes.
    uint32_t crc_stored = read_u32_le_bytes(bytes.data() + bytes.size() - 4);
    uint32_t crc_calc = crc32(bytes.data(), bytes.size() - 4);
    if (crc_stored != crc_calc) throw std::runtime_error("wavelet container: crc32 mismatch");
    WaveletFrame frame;
    frame.hdr = hdr;
    frame.payload = std::move(payload);
    (void)w; (void)h; (void)bd; (void)nc;
    return frame;
}

std::vector<uint8_t> frame_wavelet_encode(const Raster& raster, WaveletFilter filter,
                                            int levels, size_t& net_out) {
    // YCoCg-R is lossless for BD8 (biased components fit in u16), but for BD16
    // its components span +-65535 which overflows the u16 plane storage after
    // the bias/mask step, so the round-trip is irrecoverably lossy. For BD16 we
    // skip the color transform and lift each channel independently (the lift
    // works in i32, so the full range is preserved exactly).
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    BitplaneCoder coder;

    std::vector<std::vector<Subband>> per_plane_subs;
    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;

    // Forward transform per plane.
    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();
        per_plane_subs.push_back(subs);
    }

    // Encode each plane: every subband (code-block) independently with its OWN
    // maxbits (EBCOT-style), so small AC bands are not forced to emit the global
    // LL bit-depth as wasted all-zero significance bits. Per-subband stream
    // lengths are recorded so the decoder can slice the concatenated payload.
    std::vector<uint8_t> all_sub_maxbits;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint8_t> all_orient, all_level;
    std::vector<uint16_t> all_w, all_h;
    for (size_t pi = 0; pi < per_plane_subs.size(); ++pi) {
        auto& subs = per_plane_subs[pi];
        // Encode the whole plane's subbands TOGETHER (one rANS context walk over
        // the coding order) so child subbands can condition on already-coded
        // PARENT subband magnitudes. Each subband still keeps its OWN stream for
        // sliceable decoding (X3b core fix).
        // X5a: chroma (Co/Cg) subbands are conditioned on the co-located LUMA
        // (Y) subband magnitude via the learned context (no residual subtraction:
        // chroma is already far smaller than luma after YCoCg-R, so subtractive
        // prediction would inflate the residual). Luma itself gets no luma ref.
        const std::vector<std::vector<int32_t>>* luma_mag = nullptr;
        std::vector<std::vector<int32_t>> lmag_buf;
        if (pi > 0) {
            lmag_buf.resize(subs.size());
            const auto& lum_subs = per_plane_subs[0];
            for (size_t oi = 0; oi < subs.size(); ++oi) {
                lmag_buf[oi].resize(subs[oi].coeffs.size());
                const auto& lum = lum_subs[oi].coeffs;
                for (size_t ci = 0; ci < subs[oi].coeffs.size(); ++ci)
                    lmag_buf[oi][ci] = std::abs(lum[ci]);
            }
            luma_mag = &lmag_buf;
        }
        auto res = coder.encode(subs, 0, luma_mag);
        for (size_t oi = 0; oi < subs.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)subs[oi].orient);
            all_level.push_back((uint8_t)subs[oi].level);
            all_w.push_back((uint16_t)subs[oi].w);
            all_h.push_back((uint16_t)subs[oi].h);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back(res.total_symbols);
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits; // informational only (per-subband used on decode)
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_residual(const Raster& raster, WaveletFilter filter,
                                                   int levels, size_t& net_out,
                                                   ColorTransform color, int lh5_mode,
                                                   int mix_mode, uint8_t ema_shift_code,
                                                   int pred_set) {
    // LEARNED_EMA_FLAG trial: when ema_shift_code != 0 the bitplane coding
    // below runs with the LearnedModel settings that code selects (legacy
    // shift < 32, or fractional rate + pseudocount >= 32; see header) and
    // the choice is signalled in the header (+1 byte); 0 is the legacy stream.
    LearnedCodeGuard ema_guard(ema_shift_code);
    // FRAME-WAVELET-RESIDUAL (X6a / L1): code r = c - c_hat (the residual of a
    // baked learned coefficient predictor) through the existing byte-exact
    // bitplane coder, instead of c. The predictor reads only already-reconstructed
    // coefficients, so no state is transmitted (I29) and the round trip is exact.
    // Colour: BD8 RGB applies the caller's reversible transform (default
    // YCoCgR, the historical choice); anything else keeps None because the
    // biased-plane transforms overflow u16 storage at BD16. The choice is
    // signalled in the envelope ct byte (WaveletHeader.color_id).
    ColorTransform ct = (raster.bd == BitDepth::BD8 && raster.num_channels() == 3)
                            ? color
                            : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    BitplaneCoder coder;
    CoefficientPredictor pred(pred_set);

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
        std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
        std::vector<uint32_t> all_sub_bytes;
        std::vector<uint16_t> all_w, all_h;
        std::vector<uint8_t> all_scale_code; // X6c hyperprior per-subband code
    uint8_t mix_lh5_mask = 0; // MIX_LH5_PROXY_FLAG accumulator (bit pi per plane)
    std::vector<uint8_t> mix_all_mask; // MIX_PROXY_ALL_FLAG bits (sized on plane 0)
    // Cross-plane lc probe (fine_pmag modes 73-86): when active, chroma
    // planes are coded with the co-located plane-0 residual magnitudes
    // as the luma_mag reference (frame_wavelet_encode does the same for
    // direct coefficients), so lc_mag/lc_sig are real features instead
    // of 0. Inactive (every shipped code today) passes nullptr exactly
    // as before, so all existing streams are byte-identical.
    const bool use_lc = (learned_fine_pmag() >= 73 && learned_fine_pmag() <= 86);
    std::vector<std::vector<int32_t>> lc_plane0; // |R| of plane 0, per subband

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) {
            subbands_per_plane = (uint16_t)subs.size();
            size_t ncell = t.planes.size() * subs.size();
            mix_all_mask.assign((ncell + 7) / 8, 0);
        }
        // Record one cell's outcome in mix_all_mask (bit set = residual).
        auto record_cell = [&](size_t si_, bool is_residual) {
            if (mix_mode != 0 && is_residual) {
                size_t gi = pi * (size_t)subbands_per_plane + (size_t)si_;
                if (gi / 8 < mix_all_mask.size())
                    mix_all_mask[gi / 8] |= (uint8_t)(1u << (gi % 8));
            }
        };

        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        // recon holds the TRUE coefficients (predictor reads true c of earlier
        // coefficients; identical to what decode reconstructs), so it is never
        // modified during the pre-pass - neighbours stay at their true value.
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) recon[si] = subs[si].coeffs;

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.assign((size_t)subs[si].w * subs[si].h, 0);
        }
        for (int si : order) {
            const Subband& s = subs[si];
            // MIX_DIRECT2 rule (v2): the v1 chroma HL/LH bands plus chroma
            // LH at level 1 and the luma LL band are coded directly (r = c,
            // no predictor); all other bands keep r = c - c_hat.
            bool direct = mix_direct_coded_v2((int)pi, s.orient, s.level, levels);
            // Marginal-entropy proxy cells (mix_mode 1..6, see
            // mix_proxy_cell): form both candidates and code the one with
            // lower order-0 marginal entropy, no extra bitplane encode.
            if (mix_proxy_cell(mix_mode, s.orient, s.level, levels, direct)) {
                std::vector<int32_t> res(s.coeffs.size());
                for (int y = 0; y < s.h; ++y)
                    for (int x = 0; x < s.w; ++x) {
                        size_t idx = (size_t)y * s.w + x;
                        res[idx] = s.coeffs[idx] -
                                   scaled_hat(pred.predict(recon, subs, parent, sib1, sib2, si, x, y));
                    }
                bool choose_residual = marginal_entropy_bits(res) <
                                       marginal_entropy_bits(s.coeffs);
                record_cell((size_t)si, choose_residual);
                R[si].coeffs = choose_residual ? std::move(res) : s.coeffs;
                continue;
            }
            // Per-plane exception for the finest-level chroma LH cell (see
            // lh5_candidate): lh5_mode 0 = marginal-entropy proxy choice,
            // 1 = legacy forced direct, 2 = forced residual (probe).
            if (direct && lh5_mode != 1 &&
                lh5_candidate((int)pi, s.orient, s.level, levels)) {
                std::vector<int32_t> res(s.coeffs.size());
                for (int y = 0; y < s.h; ++y)
                    for (int x = 0; x < s.w; ++x) {
                        size_t idx = (size_t)y * s.w + x;
                        res[idx] = s.coeffs[idx] -
                                   scaled_hat(pred.predict(recon, subs, parent, sib1, sib2, si, x, y));
                    }
                bool choose_residual = (lh5_mode == 2) ||
                                       (marginal_entropy_bits(res) <
                                        marginal_entropy_bits(s.coeffs));
                record_cell((size_t)si, choose_residual);
                if (choose_residual) {
                    R[si].coeffs = std::move(res);
                    mix_lh5_mask |= (uint8_t)(1u << pi);
                    continue;
                }
                R[si].coeffs = s.coeffs;
                continue;
            }
            record_cell((size_t)si, !direct);
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c = s.coeffs[(size_t)y * s.w + x];
                    int32_t c_hat = direct ? 0 : scaled_hat(pred.predict(recon, subs, parent, sib1, sib2, si, x, y));
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                }
        }

        size_t plane_start = payload.size();
        // X6c hyperprior scale search removed: the per-plane code search cost
        // 8 trial rANS encodes per plane but measured neutral on Kodak-24
        // (X6c 3.21784 vs X6b 3.21751 per-sample in the negative ledger).
        // Code 0 (factor 1.0) is therefore always used; the code is still
        // stored per subband in the header and re-applied at decode
        // (symmetric), so the round trip stays byte-exact. No full model is
        // transmitted (invariant I29): only a scalar multiplier per subband.
        uint8_t best_code = 0;
        std::vector<float> best_scale(R.size(), kX6cScaleTab[best_code]);
        if (use_lc && pi == 0) {
            lc_plane0.resize(R.size());
            for (size_t oi = 0; oi < R.size(); ++oi) {
                lc_plane0[oi].resize(R[oi].coeffs.size());
                for (size_t ci = 0; ci < R[oi].coeffs.size(); ++ci)
                    lc_plane0[oi][ci] = std::abs(R[oi].coeffs[ci]);
            }
        }
        // Merged rANS (container v3): one stream per plane instead of one per
        // subband; identical per-symbol probabilities, saves 15 flushes/plane.
        auto res = coder.encode(R, 0, (use_lc && pi > 0) ? &lc_plane0 : nullptr,
                                &best_scale, true);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(best_code);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.merged_rans = true; // merged rANS per plane (v3, or slim v4 when eligible)
    hdr.pred_v2 = (pred_set == 1); // v5 slim form when eligible (checked below)
    hdr.color_id = (uint8_t)ct;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = (uint16_t)(1u | MIX_DIRECT_FLAG | MIX_DIRECT2_FLAG); // residual + v2 per-subband direct rule
    if (mix_lh5_mask != 0) hdr.residual_mode |= MIX_LH5_PROXY_FLAG;
    hdr.mix_lh5_mask = mix_lh5_mask;
    if (mix_mode != 0) {
        hdr.residual_mode |= MIX_PROXY_ALL_FLAG;
        hdr.mix_all_mask = std::move(mix_all_mask);
    }
    if (ema_shift_code != 0) {
        hdr.residual_mode |= LEARNED_EMA_FLAG;
        hdr.learned_ema_shift_code = ema_shift_code;
    }
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);

    if (hdr.pred_v2 && !wavelet_v4_slim_eligible(t, hdr)) {
        // The v5 signal requires the slim layout; redo this frame with the
        // historical predictor set (v4) instead of emitting an undecodable
        // header. Not expected on production geometries (the residual
        // frame is slim by construction), but cheap insurance.
        return frame_wavelet_encode_residual(raster, filter, levels, net_out,
                                             color, lh5_mode, mix_mode,
                                             ema_shift_code, 0);
    }
    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_route5(const Raster& raster, WaveletFilter filter,
                                                   int levels, size_t& net_out) {
    // FRAME-WAVELET-ROUTE5 (issue #130): the autoregressive learned rANS frontend.
    // Codes the predictor residual r = c - c_hat through the Route5Coder (hybrid-uint
    // token categorical rANS with a baked neural net) instead of the bitplane coder.
    // The predictor reads only already-reconstructed coefficients, so no state is
    // transmitted (I29) and the round trip is exact.
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    Route5Coder coder;
    CoefficientPredictor pred;

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code; // X6c hyperprior slot (unused by Route5, neutral)

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) recon[si] = subs[si].coeffs;

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.assign((size_t)subs[si].w * subs[si].h, 0);
        }
        for (int si : order) {
            const Subband& s = subs[si];
            for (int yy = 0; yy < s.h; ++yy)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c = s.coeffs[(size_t)yy * s.w + x];
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, yy);
                    R[si].coeffs[(size_t)yy * s.w + x] = c - c_hat;
                }
        }

        size_t plane_start = payload.size();
        auto res = coder.encode(R);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, (uint8_t)0); // subbands carry own range
            all_sub_maxbits.push_back(0);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(0);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = (uint8_t)(1u | ROUTE5_FLAG); // residual + route5
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_r6b(const Raster& raster, WaveletFilter filter,
                                              int levels, size_t& net_out) {
    // FRAME-WAVELET-R6B (issue #130, Route 6 lever B): the two-pass
    // transmitted-histogram backbone. Codes the learned-coefficient residual
    // r = c - c_hat (X6a L1) through BitplaneCoder::encode_static instead of the
    // adaptive-only bitplane coder. The per-subband (symtype x bitplane-bucket)
    // histograms are transmitted in the header (R6B_FLAG set) so the decoder can
    // rebuild the static backbone; the adaptive EMA still refines rich contexts.
    // No full model is transmitted (invariant I29).
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    BitplaneCoder coder;
    CoefficientPredictor pred;

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code; // X6c slot unused by R6B (neutral)
    std::vector<uint16_t> all_hist;      // flattened R6B per-subband histogram

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) recon[si] = subs[si].coeffs;

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.assign((size_t)subs[si].w * subs[si].h, 0);
        }
        for (int si : order) {
            const Subband& s = subs[si];
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c = s.coeffs[(size_t)y * s.w + x];
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, y);
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                }
        }

        size_t plane_start = payload.size();
        auto res = coder.encode_static(R);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(0);
            for (int k = 0; k < R6B_CLASSES * 2; ++k) {
                uint32_t cnt = res.hist.cnt[oi][k];
                if (cnt > 0xFFFF) cnt = 0xFFFF; // clamp: 16-bit on-wire format (see wavelet_container.h)
                all_hist.push_back((uint16_t)cnt);
            }
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = (uint8_t)(1u | R6B_FLAG); // residual + R6B
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);
    hdr.sub_hist = std::move(all_hist);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_r6c(const Raster& raster, WaveletFilter filter,
                                               int levels, int kb, size_t& net_out) {
    // FRAME-WAVELET-R6C (issue #130, Route 6 lever C): the per-fine-context
    // CLUSTER transmitted-histogram backbone. Codes the learned-coefficient
    // residual r = c - c_hat (X6a L1) through BitplaneCoder::encode_static_cluster
    // instead of the coarse per-subband-class R6-B backbone. The cluster histogram
    // (NB = 3*kb contexts, keyed on the learned MLP prior) is transmitted in the
    // header (R6C_FLAG set) so decode can rebuild the static backbone; the adaptive
    // EMA still refines rich clusters. No full model is transmitted (invariant I29).
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    BitplaneCoder coder;
    CoefficientPredictor pred;

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code; // X6c slot unused by R6C (neutral)
    std::vector<uint32_t> all_chist;     // flattened R6C cluster histogram (uint32 on wire)
    int NB = 3 * kb;

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) recon[si] = subs[si].coeffs;

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.assign((size_t)subs[si].w * subs[si].h, 0);
        }
        for (int si : order) {
            const Subband& s = subs[si];
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c = s.coeffs[(size_t)y * s.w + x];
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, y);
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                }
        }

        size_t plane_start = payload.size();
        auto res = coder.encode_static_cluster(R, kb);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(0);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        // The cluster histogram is GLOBAL across the whole plane (all subbands
        // share one cluster space keyed on the learned prior), so it is appended
        // ONCE per plane, not per subband.
        for (int c = 0; c < NB * 2; ++c) {
            uint32_t cnt = (c < (int)res.hist.cnt.size() * 2)
                               ? res.hist.cnt[c / 2][c % 2] : 0;
            all_chist.push_back(cnt);
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = (uint8_t)(1u | R6C_FLAG); // residual + R6C
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);
    hdr.r6c_kb = (uint16_t)kb;
    hdr.cluster_hist = std::move(all_chist);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_r6d(const Raster& raster, WaveletFilter filter,
                                               int levels, int k, float W, size_t& net_out) {
    // FRAME-WAVELET-R6D (issue #130, Route 6 lever D): the true JXL-Modular
    // property tree with transmitted per-leaf histograms. Codes the
    // learned-coefficient residual r = c - c_hat through
    // BitplaneCoder::encode_static_tree (a baked property-tree leaf over RAW
    // neighbour magnitudes keyed to a transmitted per-leaf P(0), blended with the
    // adaptive EMA) instead of the MLP-cluster R6-C backbone. R6D_FLAG set so
    // decode parses the transmitted per-leaf histogram. Zero full-model bytes
    // transmitted (invariant I29); only the tiny per-leaf histogram header is sent.
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    BitplaneCoder coder;
    CoefficientPredictor pred;

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code; // X6c slot unused by R6D (neutral)
    std::vector<uint16_t> all_p0;        // flattened R6D per-leaf histogram (K*3, uint16)

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) recon[si] = subs[si].coeffs;

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.assign((size_t)subs[si].w * subs[si].h, 0);
        }
        for (int si : order) {
            const Subband& s = subs[si];
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c = s.coeffs[(size_t)y * s.w + x];
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, y);
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                }
        }

        size_t plane_start = payload.size();
        auto res = coder.encode_static_tree(R, k, W);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(0);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        // The per-leaf histogram is GLOBAL across the whole plane (all subbands
        // share one property-tree leaf space), so it is appended ONCE per plane.
        for (size_t c = 0; c < res.hist.sp0.size(); ++c)
            all_p0.push_back(res.hist.sp0[c]);
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = (uint8_t)(1u | R6D_FLAG); // residual + R6D
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);
    hdr.r6d_k = (uint16_t)k;
    int wr = (int)std::lround(W * 200.0f);
    if (wr < 0) wr = 0; if (wr > 255) wr = 255;
    hdr.r6d_w = (uint8_t)wr;
    hdr.r6d_p0 = std::move(all_p0);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_r7(const Raster& raster, WaveletFilter filter,
                                              int levels, size_t& net_out,
                                              bool use_gradient, bool adaptive_filter) {
    // FRAME-WAVELET-R7 (issue #130, Route 7): in-subband value prediction + adaptive
    // transform. R7-A codes the residual r = c - InSubbandPredictor(c) (a JXL-style
    // predictor transform over same-subband raster neighbours: W,N,NW,NE) through the
    // existing byte-exact bitplane coder instead of c. The predictor is recomputed
    // from reconstructed neighbours at both ends, so NO predictor state is transmitted
    // (invariant I29) and the round trip is byte-exact. R7-B optionally selects the
    // wavelet filter per decomposition level by REAL rANS bytes (C3 trial hook) and
    // transmits only the tiny per-level tag.
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    BitplaneCoder coder;
    InSubbandPredictor::Kind kind = use_gradient ? InSubbandPredictor::Kind::GRADIENT
                                                 : InSubbandPredictor::Kind::MED;

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code;
    std::vector<uint8_t> all_sub_filter;

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        // R7-B: per-level filter selection by REAL rANS payload bytes (greedy).
        WaveletParams p{filter, levels};
        if (adaptive_filter) {
            std::vector<WaveletFilter> best((size_t)levels + 1, filter);
            auto trial_bytes = [&](const std::vector<WaveletFilter>& plf) -> size_t {
                WaveletParams tp{filter, levels};
                tp.per_level_filter = plf;
                auto subs = lift.forward(plane, t.w, t.h, tp);
                std::vector<Subband> R(subs.size());
                for (size_t si = 0; si < subs.size(); ++si) {
                    R[si].orient = subs[si].orient; R[si].level = subs[si].level;
                    R[si].w = subs[si].w; R[si].h = subs[si].h;
                    InSubbandPredictor::residual(subs[si].coeffs, subs[si].w, subs[si].h,
                                                 kind, R[si].coeffs);
                }
                uint8_t bc = 0; size_t bestb = std::numeric_limits<size_t>::max();
                for (uint8_t code = 0; code < kX6cScaleN; ++code) {
                    std::vector<float> sc(R.size(), kX6cScaleTab[code]);
                    auto rt = coder.encode(R, 0, nullptr, &sc);
                    size_t nb = 0; for (auto& st : rt.streams) nb += st.size();
                    if (nb < bestb) { bestb = nb; bc = code; }
                }
                (void)bc;
                return bestb;
            };
            for (int L = 1; L <= levels; ++L) {
                size_t bestb = std::numeric_limits<size_t>::max();
                WaveletFilter bestf = filter;
                for (WaveletFilter cand : {WaveletFilter::Haar, WaveletFilter::LeGall53,
                                           WaveletFilter::Reversible97}) {
                    std::vector<WaveletFilter> plf = best;
                    plf[L] = cand;
                    size_t nb = trial_bytes(plf);
                    if (nb < bestb) { bestb = nb; bestf = cand; }
                }
                best[L] = bestf;
            }
            p.per_level_filter = best;
        }
        auto subs = lift.forward(plane, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            InSubbandPredictor::residual(subs[si].coeffs, subs[si].w, subs[si].h,
                                         kind, R[si].coeffs);
        }

        size_t plane_start = payload.size();
        uint8_t best_code = 0;
        {
            size_t best_bytes = std::numeric_limits<size_t>::max();
            std::vector<float> trial(R.size(), 1.0f);
            for (uint8_t code = 0; code < kX6cScaleN; ++code) {
                std::fill(trial.begin(), trial.end(), kX6cScaleTab[code]);
                auto rt = coder.encode(R, 0, nullptr, &trial);
                size_t nb = 0; for (auto& st : rt.streams) nb += st.size();
                if (nb < best_bytes) { best_bytes = nb; best_code = code; }
            }
        }
        std::vector<float> best_scale(R.size(), kX6cScaleTab[best_code]);
        auto res = coder.encode(R, 0, nullptr, &best_scale);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(best_code);
            if (adaptive_filter)
                all_sub_filter.push_back((uint8_t)filter_to_id(
                    p.per_level_filter.empty() ? filter : p.per_level_filter[R[oi].level]));
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = (uint8_t)(1u | R7A_FLAG | (adaptive_filter ? R7B_FLAG : 0u));
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);
    hdr.r7a_pred = use_gradient ? 1 : 0;
    if (adaptive_filter) hdr.sub_filter = std::move(all_sub_filter);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_nextgen(const Raster& raster,
                                                   WaveletFilter filter,
                                                   int levels, size_t& net_out) {
    // FRAME-WAVELET-NEXTGEN (issue #199, Option A): spatial predictor (P1) ->
    // wavelet -> coefficient predictor (X6b) -> bitplane coder.
    //
    // Pipeline:
    // 1. Color transform (YCoCg-R for BD8)
    // 2. Spatial predictor P1 on each color plane -> residual R_spatial
    // 3. Wavelet lift on R_spatial -> subbands
    // 4. Coefficient predictor (X6b) on subbands -> R_final
    // 5. Bitplane coder on R_final -> payload
    // 6. Container v2 with SPATIAL_P1_FLAG

    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                       : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    BitplaneCoder coder;
    CoefficientPredictor pred;

    // bd_max: upper bound for spatial predictor clamping. After YCoCg-R on BD8,
    // Y is 0..1023 and Co/Cg are biased to ~0..1023. For BD16 (no color
    // transform), the full u16 range applies.
    uint16_t bd_max = (raster.bd == BitDepth::BD8) ? 1023 : 65535;

    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code;

    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        // Step 2: Spatial predictor P1 on color-transformed plane.
        // R_spatial = pixel - spatial_hat (causal, adaptive bank).
        auto spatial_res = compute_spatial_residuals(t.planes[pi], t.w, t.h, bd_max);

        // Step 3: Forward wavelet lift on spatial residuals.
        WaveletParams p{filter, levels};
        auto subs = lift.forward(spatial_res, t.w, t.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        // Step 4: Coefficient predictor residual (X6b).
        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.resize(subs[si].coeffs.size());
        }
        // Build topology and compute coefficient predictor residuals.
        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si)
            recon[si].assign(subs[si].coeffs.size(), 0);
        for (int si : order) {
            const Subband& s = subs[si];
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, y);
                    int32_t c = subs[si].coeffs[(size_t)y * s.w + x];
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                    recon[si][(size_t)y * s.w + x] = c;
                }
        }

        // Step 5: Bitplane code the residuals.
        size_t plane_start = payload.size();
        uint8_t best_code = 0;
        {
            size_t best_bytes = std::numeric_limits<size_t>::max();
            std::vector<float> trial(R.size(), 1.0f);
            for (uint8_t code = 0; code < kX6cScaleN; ++code) {
                std::fill(trial.begin(), trial.end(), kX6cScaleTab[code]);
                auto rt = coder.encode(R, 0, nullptr, &trial);
                size_t nb = 0; for (auto& st : rt.streams) nb += st.size();
                if (nb < best_bytes) { best_bytes = nb; best_code = code; }
            }
        }
        std::vector<float> best_scale(R.size(), kX6cScaleTab[best_code]);
        auto res = coder.encode(R, 0, nullptr, &best_scale);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(best_code);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    // v2: residual_mode has SPATIAL_P1_FLAG (bit 8) + RESIDUAL (bit 0)
    hdr.residual_mode = (uint16_t)(1u | SPATIAL_P1_FLAG);
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)t.planes.size();
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);

    auto out = wavelet_container_encode(t, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_route10(const Raster& raster,
                                                   WaveletFilter filter,
                                                   int levels, size_t& net_out) {
    // FRAME-WAVELET-ROUTE10 (issue #198, Route 10 D2): corrected pipeline.
    // 1. Spatial predictor P1 on RAW RGB -> residuals R_spatial
    // 2. YCoCg-R on R_spatial (signed int32) -> decorrelated residuals
    // 3. Wavelet lift on decorrelated residuals -> subbands
    // 4. Coefficient predictor (X6b) on subbands -> R_final
    // 5. Bitplane coder on R_final -> payload
    // 6. Container v2 with SPATIAL_RGB_FLAG
    //
    // Key difference from nextgen: spatial predictor operates on raw RGB
    // (bd_max=255, 0..255 range) BEFORE color transform, not AFTER.

    WaveletLift lift;
    BitplaneCoder coder;
    CoefficientPredictor pred;

    // bd_max for spatial predictor on raw RGB: 255 (BD8) or 65535 (BD16).
    uint16_t bd_max = (raster.bd == BitDepth::BD8) ? 255 : 65535;

    // Number of color planes (RGB = 3).
    size_t nch = raster.num_channels();
    if (nch > 3) nch = 3; // ignore alpha for spatial predictor

    // Determine spatial predictor type (P1 adaptive bank or P2 MLP).
    // R10-3 hardcodes P2 for BD8 3ch; P1 path retained for BD16/decode compat.
    uint16_t residual_mode = (uint16_t)(1u | SPATIAL_RGB_FLAG | SPATIAL_P2_FLAG);

    // Step 1: Compute spatial residuals on each raw RGB plane.
    // P1 (adaptive bank) or P2 (learned MLP) selected by residual_mode flags.
    std::vector<std::vector<int32_t>> spatial_res(nch);
    bool use_p2 = (residual_mode & SPATIAL_P2_FLAG) != 0;
    if (use_p2 && raster.bd == BitDepth::BD8 && nch >= 3) {
        // P2: MLP spatial predictor on raw RGB - all 3 channels in one pass.
        compute_spatial_residuals_p2_all(
            raster.planes[0].data(), raster.planes[1].data(),
            raster.planes[2].data(), raster.w, raster.h,
            spatial_res[0], spatial_res[1], spatial_res[2]);
    } else {
        // P1: adaptive bank spatial predictor on each plane independently.
        for (size_t ci = 0; ci < nch; ++ci) {
            spatial_res[ci] = compute_spatial_residuals(raster.planes[ci],
                                                         raster.w, raster.h, bd_max);
        }
    }

    // Step 2: Apply YCoCg-R on signed int32 spatial residuals (if BD8 and >= 3ch).
    if (raster.bd == BitDepth::BD8 && nch >= 3) {
        uint32_t n = raster.w * raster.h;
        apply_color_residual_signed(spatial_res[0].data(),
                                     spatial_res[1].data(),
                                     spatial_res[2].data(), n);
    }

    // Step 3-5: Wavelet + coefficient predictor + bitplane coder per plane.
    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code;

    for (size_t pi = 0; pi < nch; ++pi) {
        // Step 3: Forward wavelet lift on spatial residuals (signed int32).
        WaveletParams p{filter, levels};
        auto subs = lift.forward(spatial_res[pi], raster.w, raster.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        // Step 4: Coefficient predictor residual (X6b).
        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.resize(subs[si].coeffs.size());
        }
        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si)
            recon[si].assign(subs[si].coeffs.size(), 0);
        for (int si : order) {
            const Subband& s = subs[si];
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, y);
                    int32_t c = subs[si].coeffs[(size_t)y * s.w + x];
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                    recon[si][(size_t)y * s.w + x] = c;
                }
        }

        // Step 5: Bitplane code the residuals.
        size_t plane_start = payload.size();
        uint8_t best_code = 0;
        {
            size_t best_bytes = std::numeric_limits<size_t>::max();
            std::vector<float> trial(R.size(), 1.0f);
            for (uint8_t code = 0; code < kX6cScaleN; ++code) {
                std::fill(trial.begin(), trial.end(), kX6cScaleTab[code]);
                auto rt = coder.encode(R, 0, nullptr, &trial);
                size_t nb = 0; for (auto& st : rt.streams) nb += st.size();
                if (nb < best_bytes) { best_bytes = nb; best_code = code; }
            }
        }
        std::vector<float> best_scale(R.size(), kX6cScaleTab[best_code]);
        auto res = coder.encode(R, 0, nullptr, &best_scale);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(best_code);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    // Build container: Raster for the container header uses the original raster
    // (not color-transformed), since the spatial residuals are the coded data.
    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = residual_mode;
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)nch;
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);

    auto out = wavelet_container_encode(raster, hdr, payload);
    net_out = out.size();
    return out;
}

std::vector<uint8_t> frame_wavelet_encode_p4(const Raster& raster,
                                              WaveletFilter filter,
                                              int levels, size_t& net_out) {
    // FRAME-WAVELET-P4 (issue #130, P4 attention-gated spatial predictor):
    // 1. P4 attention-gated blend of MED + gradient + MLP on RAW RGB
    // 2. YCoCg-R on P4 spatial residuals (signed int32)
    // 3. Wavelet lift on decorrelated residuals -> subbands
    // 4. Coefficient predictor (X6b) on subbands -> R_final
    // 5. Bitplane coder on R_final -> payload
    // 6. Container v2 with SPATIAL_P4_FLAG | SPATIAL_RGB_FLAG

    WaveletLift lift;
    BitplaneCoder coder;
    CoefficientPredictor pred;

    size_t nch = raster.num_channels();
    if (nch > 3) nch = 3;

    uint16_t residual_mode = (uint16_t)(1u | SPATIAL_RGB_FLAG | SPATIAL_P4_FLAG);

    // Step 1: Compute P4 spatial residuals on each raw RGB plane.
    std::vector<std::vector<int32_t>> spatial_res(nch);
    if (raster.bd == BitDepth::BD8 && nch >= 3) {
        compute_spatial_residuals_p4_all(
            raster.planes[0].data(), raster.planes[1].data(),
            raster.planes[2].data(), raster.w, raster.h,
            spatial_res[0], spatial_res[1], spatial_res[2]);
    } else {
        // Fallback: P4 on single plane (no MLP, MED+gradient only)
        for (size_t ci = 0; ci < nch; ++ci) {
            size_t n = (size_t)raster.w * raster.h;
            spatial_res[ci].resize(n);
            for (uint32_t y = 0; y < raster.h; ++y) {
                for (uint32_t x = 0; x < raster.w; ++x) {
                    size_t idx = (size_t)y * raster.w + x;
                    P4Features feat = p4_extract_features(raster.planes[ci].data(),
                                                          raster.w, raster.h, x, y);
                    int32_t pred = p4_predict(raster.planes[ci].data(),
                                              raster.w, raster.h, x, y,
                                              (raster.bd == BitDepth::BD8) ? 255 : 65535,
                                              feat, -1);
                    spatial_res[ci][idx] = (int32_t)raster.planes[ci][idx] - pred;
                }
            }
        }
    }

    // Step 2: Apply YCoCg-R on signed int32 spatial residuals (if BD8 and >= 3ch).
    if (raster.bd == BitDepth::BD8 && nch >= 3) {
        uint32_t n = raster.w * raster.h;
        apply_color_residual_signed(spatial_res[0].data(),
                                     spatial_res[1].data(),
                                     spatial_res[2].data(), n);
    }

    // Steps 3-5: Wavelet + coefficient predictor + bitplane coder per plane.
    std::vector<uint32_t> plane_symbols;
    uint16_t subbands_per_plane = 0;
    std::vector<uint8_t> payload;
    uint8_t global_maxbits = 0;
    std::vector<uint8_t> all_sub_maxbits, all_orient, all_level;
    std::vector<uint32_t> all_sub_bytes;
    std::vector<uint16_t> all_w, all_h;
    std::vector<uint8_t> all_scale_code;

    for (size_t pi = 0; pi < nch; ++pi) {
        WaveletParams p{filter, levels};
        auto subs = lift.forward(spatial_res[pi], raster.w, raster.h, p);
        if (pi == 0) subbands_per_plane = (uint16_t)subs.size();

        std::vector<Subband> R(subs.size());
        for (size_t si = 0; si < subs.size(); ++si) {
            R[si].orient = subs[si].orient; R[si].level = subs[si].level;
            R[si].w = subs[si].w; R[si].h = subs[si].h;
            R[si].coeffs.resize(subs[si].coeffs.size());
        }
        std::vector<int> order, parent, sib1, sib2;
        CoefficientPredictor::build_topology(subs, order, parent, sib1, sib2);
        std::vector<std::vector<int32_t>> recon(subs.size());
        for (size_t si = 0; si < subs.size(); ++si)
            recon[si].assign(subs[si].coeffs.size(), 0);
        for (int si : order) {
            const Subband& s = subs[si];
            for (int y = 0; y < s.h; ++y)
                for (int x = 0; x < s.w; ++x) {
                    int32_t c_hat = pred.predict(recon, subs, parent, sib1, sib2, si, x, y);
                    int32_t c = subs[si].coeffs[(size_t)y * s.w + x];
                    R[si].coeffs[(size_t)y * s.w + x] = c - c_hat;
                    recon[si][(size_t)y * s.w + x] = c;
                }
        }

        size_t plane_start = payload.size();
        uint8_t best_code = 0;
        {
            size_t best_bytes = std::numeric_limits<size_t>::max();
            std::vector<float> trial(R.size(), 1.0f);
            for (uint8_t code = 0; code < kX6cScaleN; ++code) {
                std::fill(trial.begin(), trial.end(), kX6cScaleTab[code]);
                auto rt = coder.encode(R, 0, nullptr, &trial);
                size_t nb = 0; for (auto& st : rt.streams) nb += st.size();
                if (nb < best_bytes) { best_bytes = nb; best_code = code; }
            }
        }
        std::vector<float> best_scale(R.size(), kX6cScaleTab[best_code]);
        auto res = coder.encode(R, 0, nullptr, &best_scale);
        for (size_t oi = 0; oi < R.size(); ++oi) {
            global_maxbits = std::max(global_maxbits, res.sub_maxbits[oi]);
            all_sub_maxbits.push_back(res.sub_maxbits[oi]);
            all_sub_bytes.push_back((uint32_t)res.streams[oi].size());
            all_orient.push_back((uint8_t)R[oi].orient);
            all_level.push_back((uint8_t)R[oi].level);
            all_w.push_back((uint16_t)R[oi].w);
            all_h.push_back((uint16_t)R[oi].h);
            all_scale_code.push_back(best_code);
            payload.insert(payload.end(), res.streams[oi].begin(), res.streams[oi].end());
        }
        plane_symbols.push_back((uint32_t)(payload.size() - plane_start));
    }

    WaveletHeader hdr;
    hdr.filter_id = filter_to_id(filter);
    hdr.levels = (uint8_t)levels;
    hdr.maxbits = global_maxbits;
    hdr.residual_mode = residual_mode;
    hdr.total_symbols = 0;
    hdr.subbands_per_plane = subbands_per_plane;
    hdr.num_planes = (uint8_t)nch;
    hdr.plane_symbols = plane_symbols;
    hdr.orient = std::move(all_orient);
    hdr.level = std::move(all_level);
    hdr.w = std::move(all_w);
    hdr.h = std::move(all_h);
    hdr.sub_maxbits = std::move(all_sub_maxbits);
    hdr.sub_bytes = std::move(all_sub_bytes);
    hdr.sub_scale_code = std::move(all_scale_code);

    auto out = wavelet_container_encode(raster, hdr, payload);
    net_out = out.size();
    return out;
}

Raster frame_wavelet_decode(const std::vector<uint8_t>& bytes) {
    WaveletFrame frame = wavelet_container_decode(bytes);
    const WaveletHeader& hdr = frame.hdr;
    // LEARNED_EMA_FLAG: install the signalled LearnedModel settings for this
    // decode and restore the caller's on exit. Flag-clear (all pre-existing)
    // streams leave the settings untouched and decode exactly as before.
    LearnedCodeGuard ema_guard((hdr.residual_mode & LEARNED_EMA_FLAG)
                                  ? hdr.learned_ema_shift_code
                                  : (uint8_t)0);
    WaveletFilter filter = id_to_filter(hdr.filter_id);
    int levels = hdr.levels;
    uint16_t spp = hdr.subbands_per_plane;
    uint8_t nplanes = hdr.num_planes;

    Raster t;
    t.bd = (bytes[13] == 16) ? BitDepth::BD16 : BitDepth::BD8;
    t.ch = (Channels)nplanes;
    t.w = read_u32_le_bytes(bytes.data() + 5);
    t.h = read_u32_le_bytes(bytes.data() + 9);
    t.planes.assign(nplanes, std::vector<uint16_t>((size_t)t.w * t.h, 0));

    // Reconstruct subband layout (orient/level/w/h) in original order.
    std::vector<Subband> layout;
    layout.reserve(hdr.orient.size());
    for (size_t i = 0; i < hdr.orient.size(); ++i) {
        Subband s;
        s.orient = (Subband::Orient)hdr.orient[i];
        s.level = hdr.level[i];
        s.w = hdr.w[i];
        s.h = hdr.h[i];
        s.coeffs.assign((size_t)s.w * s.h, 0);
        layout.push_back(s);
    }

    BitplaneCoder coder;
    Route5Coder route5;
    WaveletLift lift;
    WaveletParams p{filter, levels};

    size_t off = 0;
    uint32_t sub_idx = 0; // global subband index (forward() order)
    std::vector<std::vector<Subband>> decoded_all(nplanes); // reconstructed subbands per plane
    for (uint8_t pi = 0; pi < nplanes; ++pi) {
        std::vector<Subband> plane_layout;
        std::vector<std::vector<uint8_t>> plane_streams;
        std::vector<uint8_t> plane_maxbits;
        plane_layout.reserve(spp);
        plane_streams.reserve(spp);
        plane_maxbits.reserve(spp);
        for (uint16_t k = 0; k < spp; ++k) {
            uint32_t n = hdr.sub_bytes[sub_idx];
            std::vector<uint8_t> slice(frame.payload.begin() + off,
                                        frame.payload.begin() + off + n);
            off += n;
            Subband layout_one;
            layout_one.orient = (Subband::Orient)hdr.orient[sub_idx];
            layout_one.level = hdr.level[sub_idx];
            layout_one.w = hdr.w[sub_idx];
            layout_one.h = hdr.h[sub_idx];
            layout_one.coeffs.assign((size_t)layout_one.w * layout_one.h, 0);
            plane_layout.push_back(layout_one);
            plane_streams.push_back(std::move(slice));
            plane_maxbits.push_back(hdr.sub_maxbits[sub_idx]);
            ++sub_idx;
        }
        // Decode the whole plane together so PARENT subband magnitudes are
        // available as context (X3b fix). plane_layout order == forward() order.
        // X5a: pass the reconstructed LUMA subbands as the cross-component
        // reference for chroma (Co/Cg) planes so the MLP chroma prior matches the
        // encoder exactly (decoder sees the same already-decoded luma).
        const std::vector<std::vector<int32_t>>* luma_mag = nullptr;
        std::vector<std::vector<int32_t>> lmag_buf;
        // X5a cross-component luma reference is only used by frame_wavelet_encode()
        // (non-residual). The residual pre-pass (X6a) encodes each subband without a
        // luma reference, so to keep encode/decode context symmetry we disable it
        // here whenever the frame is a residual frame (otherwise roundtrip breaks).
        // Exception: the lc probe modes (learned_fine_pmag 73-86, installed
        // by the LearnedCodeGuard above for the codes that select them)
        // pass the decoded plane-0 RESIDUAL magnitudes, mirroring the
        // encoder exactly (decoded_all[0] holds the pre-post-pass
        // residual subbands). Every other code leaves this untouched.
        const bool use_lc = (learned_fine_pmag() >= 73 && learned_fine_pmag() <= 86);
        if (pi > 0 && !decoded_all.empty() &&
            (!(hdr.residual_mode & 1u) || use_lc)) {
            const auto& lum_subs = decoded_all[0];
            lmag_buf.resize(plane_layout.size());
            for (size_t oi = 0; oi < plane_layout.size(); ++oi) {
                lmag_buf[oi].resize((size_t)plane_layout[oi].w * plane_layout[oi].h);
                const auto& lum = lum_subs[oi].coeffs;
                for (size_t ci = 0; ci < lmag_buf[oi].size(); ++ci)
                    lmag_buf[oi][ci] = std::abs(lum[ci]);
            }
            luma_mag = &lmag_buf;
        }
        // X6c hyperprior: rebuild the per-subband calibration factors for this
        // plane from the transmitted codes and feed them to the decoder so the
        // rANS probabilities match the encoder exactly (byte-exact round trip).
        std::vector<float> plane_scale;
        if (!hdr.sub_scale_code.empty()) {
            uint32_t ps = sub_idx - spp;
            plane_scale.resize(spp);
            for (uint16_t k = 0; k < spp; ++k)
                plane_scale[k] = pred_scale_from_code(hdr.sub_scale_code[ps + k]);
        }
        auto plane_subs = [&]() -> std::vector<Subband> {
            if (hdr.residual_mode & ROUTE5_FLAG)
                return route5.decode(plane_streams, plane_layout);
            if (hdr.residual_mode & R6C_FLAG) {
                // The cluster histogram is GLOBAL per plane (all subbands of a
                // plane share one NB-context cluster space), so slice plane pi.
                StaticClusterHist chist;
                chist.kb = hdr.r6c_kb;
                int NB = 3 * (int)hdr.r6c_kb;
                chist.cnt.assign(NB, std::vector<uint32_t>(2, 0));
                size_t base = (size_t)pi * (size_t)(NB * 2);
                for (int c = 0; c < NB * 2; ++c) {
                    size_t idx = base + (size_t)c;
                    uint32_t v = (idx < hdr.cluster_hist.size()) ? hdr.cluster_hist[idx] : 0;
                    chist.cnt[c / 2][c % 2] = v;
                }
                return coder.decode_static_cluster(plane_streams, plane_layout,
                                                   plane_maxbits, 0, chist);
            }
            if (hdr.residual_mode & R6D_FLAG) {
                // The per-leaf histogram is GLOBAL per plane (all subbands of a
                // plane share one property-tree leaf space), so slice plane pi.
                StaticTreeHist thist;
                thist.k = (int)hdr.r6d_k;
                thist.w = (float)hdr.r6d_w / 200.0f;
                int K3 = 3 * (int)hdr.r6d_k;
                thist.sp0.assign((size_t)K3, (uint16_t)(1u << 15));
                size_t base = (size_t)pi * (size_t)K3;
                for (int c = 0; c < K3; ++c) {
                    size_t idx = base + (size_t)c;
                    thist.sp0[c] = (idx < hdr.r6d_p0.size()) ? hdr.r6d_p0[idx] : (uint16_t)(1u << 15);
                }
                return coder.decode_static_tree(plane_streams, plane_layout,
                                                plane_maxbits, 0, thist);
            }
            if (hdr.residual_mode & R6B_FLAG) {
                StaticHist hist;
                hist.cnt.assign(spp, std::vector<uint32_t>(R6B_CLASSES * 2, 0));
                for (uint16_t k = 0; k < spp; ++k) {
                    size_t base = (size_t)(sub_idx - spp + k) * R6B_CLASSES * 2;
                    for (int c = 0; c < R6B_CLASSES * 2; ++c)
                        hist.cnt[k][c] = (base + c < hdr.sub_hist.size())
                                            ? hdr.sub_hist[base + c] : 0;
                }
                return coder.decode_static(plane_streams, plane_layout, plane_maxbits,
                                           0, hist);
            }
            return coder.decode(plane_streams, plane_layout, plane_maxbits, 0, luma_mag,
                                plane_scale.empty() ? nullptr : &plane_scale,
                                hdr.merged_rans);
        }();
        decoded_all[pi] = plane_subs;
        // X6a (L1) reconstruction post-pass: the decoded subbands are residuals
        // r; rebuild c = c_hat + r using the baked predictor (reads only already
        // reconstructed coefficients, so the result is exactly the encoded c).
        if (hdr.residual_mode & 1u) {
            if (hdr.residual_mode & R7A_FLAG) {
                // R7-A: rebuild c from the decoded residual r via the same in-subband
                // MED/GRADIENT predictor (reads only already-reconstructed c neighbours),
                // so the result is exactly the encoded c. No predictor state transmitted.
                InSubbandPredictor::Kind kind = (hdr.r7a_pred
                                                 ? InSubbandPredictor::Kind::GRADIENT
                                                 : InSubbandPredictor::Kind::MED);
                std::vector<std::vector<int32_t>> recon(plane_subs.size());
                for (size_t si = 0; si < plane_subs.size(); ++si)
                    InSubbandPredictor::reconstruct(plane_subs[si].coeffs,
                                                    plane_subs[si].w, plane_subs[si].h,
                                                    kind, recon[si]);
                for (size_t si = 0; si < plane_subs.size(); ++si)
                    plane_subs[si].coeffs = recon[si];
            } else {
                CoefficientPredictor pred(hdr.pred_v2 ? 1 : 0);
                std::vector<int> order, parent, sib1, sib2;
                CoefficientPredictor::build_topology(plane_subs, order, parent, sib1, sib2);
                std::vector<std::vector<int32_t>> recon(plane_subs.size());
                for (size_t si = 0; si < plane_subs.size(); ++si)
                    recon[si].assign(plane_subs[si].coeffs.size(), 0);
                bool mix_direct2 = (hdr.residual_mode & MIX_DIRECT2_FLAG) != 0;
                bool mix_direct = mix_direct2 || (hdr.residual_mode & MIX_DIRECT_FLAG) != 0;
                bool lh5_proxy = (hdr.residual_mode & MIX_LH5_PROXY_FLAG) != 0;
                bool proxy_all = (hdr.residual_mode & MIX_PROXY_ALL_FLAG) != 0;
                for (int si : order) {
                    const Subband& s = plane_subs[si];
                    // Mix-direct rule (mirrors the encoder; v2 when
                    // MIX_DIRECT2_FLAG is set, v1 for older streams):
                    // direct-coded subbands already hold c, so no predictor
                    // is added. Their recon entries still publish true c
                    // for later subbands. MIX_LH5_PROXY_MASK exception: a
                    // finest-level chroma LH cell whose plane bit is set in
                    // mix_lh5_mask was coded as a predictor residual, so it
                    // takes the predictor path below instead.
                    bool direct_cell = mix_direct && (mix_direct2
                                            ? mix_direct_coded_v2((int)pi, s.orient, s.level, levels)
                                            : mix_direct_coded((int)pi, s.orient, s.level, levels));
                    if (proxy_all) {
                        // Per-cell mask overrides the fixed rules: bit set
                        // means the cell was coded as a predictor residual.
                        size_t gi = (size_t)pi * (size_t)spp + (size_t)si;
                        bool is_res = gi / 8 < hdr.mix_all_mask.size() &&
                                      ((hdr.mix_all_mask[gi / 8] >> (gi % 8)) & 1u) != 0;
                        direct_cell = !is_res;
                    }
                    if (direct_cell && lh5_proxy &&
                        lh5_candidate((int)pi, s.orient, s.level, levels) &&
                        (hdr.mix_lh5_mask & (uint8_t)(1u << pi)) != 0) {
                        direct_cell = false;
                    }
                    if (direct_cell) {
                        recon[si] = plane_subs[si].coeffs;
                        continue;
                    }
                    for (int y = 0; y < s.h; ++y)
                        for (int x = 0; x < s.w; ++x) {
                            int32_t c_hat = scaled_hat(pred.predict(recon, plane_subs, parent, sib1, sib2, si, x, y));
                            int32_t r = plane_subs[si].coeffs[(size_t)y * s.w + x];
                            recon[si][(size_t)y * s.w + x] = c_hat + r;
                        }
                }
                for (size_t si = 0; si < plane_subs.size(); ++si)
                    plane_subs[si].coeffs = recon[si];
            }
        }
        // R7-B: rebuild the per-level filter map from the transmitted per-subband
        // tags so the inverse lift uses the exact filter the encoder used.
        std::vector<int32_t> plane;
        if (hdr.residual_mode & R7B_FLAG) {
            WaveletParams pf = p;
            pf.per_level_filter.assign((size_t)levels + 1, filter);
            for (uint16_t k = 0; k < spp; ++k) {
                size_t gi = (size_t)pi * spp + k;
                int lvl = (gi < hdr.level.size()) ? hdr.level[gi] : 0;
                uint8_t fid = (gi < hdr.sub_filter.size()) ? hdr.sub_filter[gi] : hdr.filter_id;
                pf.per_level_filter[lvl] = id_to_filter(fid);
            }
            plane = lift.inverse(plane_subs, t.w, t.h, pf);
        } else {
            plane = lift.inverse(plane_subs, t.w, t.h, p);
        }
        // Next-Gen spatial predictor reconstruction: after inverse wavelet we
        // have R_spatial (the spatial residuals). Rebuild the color-transformed
        // pixels via the same P1 adaptive bank that was used on the encode side.
        if (hdr.residual_mode & SPATIAL_RGB_FLAG) {
            // Route 10 D2: store the int32 wavelet result as signed u16; color transform
            // + spatial reconstruction happen after all planes are processed (see below).
            for (size_t i = 0; i < plane.size(); ++i)
                t.planes[pi][i] = (uint16_t)((uint32_t)plane[i] & 0xFFFF);
        } else if (hdr.residual_mode & SPATIAL_P1_FLAG) {
            uint16_t bd_max = (t.bd == BitDepth::BD8) ? 1023 : 65535;
            auto reconstructed = reconstruct_spatial(plane, t.w, t.h, bd_max);
            for (size_t i = 0; i < plane.size(); ++i)
                plane[i] = (int32_t)reconstructed[i];
            for (size_t i = 0; i < plane.size(); ++i)
                t.planes[pi][i] = (uint16_t)((int32_t)plane[i] & 0xFFFF);
        } else {
            // Store the color-transformed integer coefficients verbatim (biased/
            // signed); reinterpreted as signed 16-bit by invert_color, so do NOT
            // clamp here (that would corrupt chroma and signed ACs).
            for (size_t i = 0; i < plane.size(); ++i)
                t.planes[pi][i] = (uint16_t)((int32_t)plane[i] & 0xFFFF);
        }
    }
    // Inverse colour transform signalled in the envelope ct byte
    // (WaveletHeader.color_id): YCoCgR for every pre-existing BD8 stream, the
    // caller's chosen transform for residual frames that selected one. The
    // generic invert_color reads the same biased u16 planes the manual
    // YCoCg-R loop did (identical formulas for id 1), so older streams decode
    // pixel-exact. For BD16 the encode path skips the colour transform
    // (None) because the biased transforms overflow u16, so nothing inverts.
    // Route 10 D2: SPATIAL_RGB_FLAG handles inverse YCoCg-R on signed residuals
    // in the post-loop block below, so skip the standard unsigned inversion.
    if (!(hdr.residual_mode & SPATIAL_RGB_FLAG) && t.bd == BitDepth::BD8 && t.num_channels() >= 3) {
        if (hdr.color_id > 11) throw std::runtime_error("wavelet container: bad color_id");
        t = invert_color(t, (ColorTransform)hdr.color_id);
    }
    // Route 10 D2 post-loop: invert YCoCg-R on signed residuals, then spatial
    // reconstruction on raw RGB. This happens after ALL planes are decoded because
    // the color transform operates across all 3 planes simultaneously.
    if (hdr.residual_mode & SPATIAL_RGB_FLAG) {
        uint32_t n = t.w * t.h;
        if (t.bd == BitDepth::BD8 && nplanes >= 3) {
            // Reinterpret stored u16 planes as signed int32 (they hold signed residuals).
            std::vector<int32_t> p0(n), p1(n), p2(n);
            for (size_t i = 0; i < n; ++i) {
                p0[i] = (int32_t)(int16_t)t.planes[0][i];
                p1[i] = (int32_t)(int16_t)t.planes[1][i];
                p2[i] = (int32_t)(int16_t)t.planes[2][i];
            }
            // Inverse YCoCg-R on signed residuals.
            invert_color_residual_signed(p0.data(), p1.data(), p2.data(), n);
            // Spatial reconstruction on raw RGB (bd_max=255).
            // P2 MLP or P1 adaptive bank selected by residual_mode flags.
            if (hdr.residual_mode & SPATIAL_P2_FLAG) {
                // P2 MLP spatial reconstruction - all 3 channels in one pass.
                std::vector<uint16_t> recon_r, recon_g, recon_b;
                reconstruct_spatial_p2_all(p0.data(), p1.data(), p2.data(),
                                            t.w, t.h, recon_r, recon_g, recon_b);
                for (size_t i = 0; i < n; ++i) {
                    t.planes[0][i] = recon_r[i];
                    t.planes[1][i] = recon_g[i];
                    t.planes[2][i] = recon_b[i];
                }
            } else if (hdr.residual_mode & SPATIAL_P4_FLAG) {
                // P4 attention-gated spatial reconstruction - all 3 channels in one pass.
                std::vector<uint16_t> recon_r, recon_g, recon_b;
                reconstruct_spatial_p4_all(p0.data(), p1.data(), p2.data(),
                                            t.w, t.h, recon_r, recon_g, recon_b);
                for (size_t i = 0; i < n; ++i) {
                    t.planes[0][i] = recon_r[i];
                    t.planes[1][i] = recon_g[i];
                    t.planes[2][i] = recon_b[i];
                }
            } else {
                // P1 adaptive bank spatial reconstruction.
                auto recon_r = reconstruct_spatial(p0, t.w, t.h, 255);
                auto recon_g = reconstruct_spatial(p1, t.w, t.h, 255);
                auto recon_b = reconstruct_spatial(p2, t.w, t.h, 255);
                for (size_t i = 0; i < n; ++i) {
                    t.planes[0][i] = recon_r[i];
                    t.planes[1][i] = recon_g[i];
                    t.planes[2][i] = recon_b[i];
                }
            }
        } else {
            // BD16 or grayscale: no color transform, just spatial reconstruction.
            uint16_t bd_max = (t.bd == BitDepth::BD8) ? 255 : 65535;
            for (size_t pi = 0; pi < nplanes; ++pi) {
                // Reinterpret stored u16 as signed int32.
                std::vector<int32_t> signed_plane(n);
                for (size_t i = 0; i < n; ++i)
                    signed_plane[i] = (int32_t)(int16_t)t.planes[pi][i];
                auto reconstructed = reconstruct_spatial(signed_plane, t.w, t.h, bd_max);
                for (size_t i = 0; i < n; ++i)
                    t.planes[pi][i] = reconstructed[i];
            }
        }
    }
    return t;
}

size_t frame_wavelet_payload(const Raster& raster, WaveletFilter filter, int levels,
                             uint8_t& maxbits_out) {
    // Diagnostic only: encodes each subband in ISOLATION (one subband per call),
    // so the parent-map / level / cross-component features are always zero here.
    // This is NOT the production packing - frame_wavelet_encode() instead joint-
    // walks all subbands of a plane with a single shared LearnedModel and emits
    // one rANS stream per subband (sliceable). The two are kept side by side by
    // bench-x purely to report the decorrelation delta (deco_pct); the net bytes
    // it gates on come from frame_wavelet_encode(), not from this helper.
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    WaveletLift lift;
    WaveletParams p{filter, levels};
    BitplaneCoder coder;
    uint8_t maxbits = 0;
    size_t payload = 0;
    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        std::vector<int32_t> plane(t.planes[pi].begin(), t.planes[pi].end());
        auto subs = lift.forward(plane, t.w, t.h, p);
        for (const auto& s : subs) {
            std::vector<Subband> one{s};
            auto res = coder.encode(one);
            maxbits = std::max(maxbits, res.sub_maxbits[0]);
            payload += res.streams[0].size();
        }
    }
    maxbits_out = maxbits;
    return payload;
}

size_t frame_spatial_payload(const Raster& raster) {
    // FRAME-SPATIAL control: identical color domain + entropy backend to
    // FRAME-WAVELET, differing only in the decorrelation step (MED residual
    // instead of wavelet lift). This isolates the transform's contribution.
    ColorTransform ct = (raster.bd == BitDepth::BD8) ? ColorTransform::YCoCgR
                                                      : ColorTransform::None;
    Raster t = apply_color(raster, ct);
    BitplaneCoder coder;
    size_t payload = 0;
    for (size_t pi = 0; pi < t.planes.size(); ++pi) {
        const auto& plane = t.planes[pi];
        size_t n = plane.size();
        std::vector<int32_t> res(n);
        for (size_t i = 0; i < n; ++i) {
            uint32_t x = (uint32_t)(i % t.w), y = (uint32_t)(i / t.w);
            int32_t a = (x > 0) ? (int32_t)plane[i - 1] : 0;
            int32_t b = (y > 0) ? (int32_t)plane[i - t.w] : 0;
            int32_t c = (x > 0 && y > 0) ? (int32_t)plane[i - t.w - 1] : 0;
            int32_t pred = med_predictor(a, b, c);
            res[i] = (int32_t)plane[i] - pred;
        }
        // Wrap the residual plane as a single LL subband and bitplane-code it
        // with the SAME context function (parent is always -1 for one subband).
        Subband sb;
        sb.orient = Subband::Orient::LL;
        sb.level = 0;
        sb.w = (int)t.w;
        sb.h = (int)t.h;
        sb.coeffs = std::move(res);
        std::vector<Subband> one{sb};
        auto r = coder.encode(one);
        payload += r.streams[0].size();
    }
    return payload;
}

} // namespace prism::codec
