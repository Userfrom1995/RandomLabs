#pragma once
#include <cstdint>
#include <algorithm>
#include <array>
#include <vector>

namespace prism::codec {

struct R6DRaw; // defined in prism/codec/bitplane.h (raw already-coded magnitude snapshot)

// Learned neural context model (Route 4 / X3a, "beyond-predictive" paradigm).
//
// The fixed-context EMA (I28) is a strong online model, but it can only use a
// coarse summary of the already-coded neighbourhood (significance counts). The
// magnitude of the already-coded neighbours carries far more information about a
// coefficient's own magnitude than a binary significance count does. A tiny
// multilayer perceptron, trained offline on real Kodak imagery and baked into
// the binary as constants, turns a window of neighbour-magnitude / own-magnitude
// features into a per-symbol probability estimate. That estimate is blended with
// the per-context EMA so the coder keeps online adaptation while gaining the
// richer, data-driven prior.
//
// All features are computable from ALREADY-CODED information at both encode and
// decode time (mirror symmetry is what makes the rANS stream round-trip), so no
// model table is ever transmitted: the NET stays equal to payload + header
// (invariant I29).

// Per-symbol feature vector fed to the MLP. Every field is an integer in a small
// range; the MLP normalises internally.
struct LCFeat {
    uint8_t symtype = 0;     // 0 = significance, 1 = sign, 2 = refinement
    uint8_t orient = 0;      // subband orientation 0..3
    uint8_t parent_sig = 0;  // parent coefficient already significant (0/1)
    uint8_t fc = 0;          // significant 4-connected neighbour count 0..4
    uint8_t dg = 0;          // significant diagonal neighbour count 0..4
    uint8_t nbsig = 0;       // fc + dg 0..8 (cheap aggregate)
    uint8_t nmag = 0;        // max already-coded same-subband neighbour magnitude, log2-quantised 0..7
    uint8_t pmag = 0;        // parent coefficient magnitude, log2-quantised 0..7
    uint8_t ownmag = 0;       // this coefficient's reconstructed magnitude so far, log2-quantised 0..7
                             //   (0 while still insignificant; for sign it is the msb position)
    uint8_t ppos = 0;        // current bitplane index, clamped 0..7
    uint8_t level = 0;       // wavelet decomposition level (0 = LL, 1..maxlevel); see X3b context fix
    // X5a cross-component context: the co-located LUMA subband coefficient at the
    // same (orient, level, x, y). Chroma (Co/Cg) subbands are highly correlated
    // with luma (Y) at the same location; feeding the luma magnitude/significance
    // as a CONTEXT FEATURE (NOT a residual to subtract - chroma is already much
    // smaller than luma after YCoCg-R, so subtractive prediction would inflate the
    // residual) lets the MLP seed the chroma bitplane prior from luma structure
    // without fragmenting the per-context EMA. Luma subbands set both to 0.
    uint8_t lc_mag = 0;      // |luma coeff| at co-located position, log2-quantised 0..7
    uint8_t lc_sig = 0;      // luma coefficient already significant (0/1)
    // R6-A: sibling-orientation magnitude (HL<->LH correlation).
    // For orient 1 (LH): max log2-magnitude of co-positioned HL neighbour at the
    // same bitplane position. For orient 2 (HL): same but LH. For 0/3: 0.
    uint8_t sib_mag = 0;
    // R6-A: parent-child bitplane lag (autocorrelation).
    // ppos delta from the parent's last-significant bitplane to the current ppos.
    // 0 = parent just became significant at this bitplane; higher = parent was
    // significant earlier. Clamped 0..7.
    uint8_t pplag = 0;
};

// Build the feature vector from the scalar walk state. This is the single source
// of truth for feature computation, shared by the encoder, decoder, the offline
// trainer, and sample collection so encode/decode stay perfectly symmetric.
inline LCFeat make_lcfeat(uint8_t symtype, uint8_t orient, uint8_t parent_sig,
                           uint8_t fc, uint8_t dg, uint8_t nmag, uint8_t pmag,
                           uint8_t ownmag, uint8_t ppos, uint8_t level,
                           uint8_t lc_mag = 0, uint8_t lc_sig = 0,
                           uint8_t sib_mag = 0, uint8_t pplag = 0) {
    LCFeat f;
    f.symtype = symtype;
    f.orient = orient;
    f.parent_sig = parent_sig;
    f.fc = fc;
    f.dg = dg;
    f.nbsig = (uint8_t)(fc + dg);
    f.nmag = nmag;
    f.pmag = pmag;
    f.ownmag = ownmag;
    f.ppos = ppos;
    f.level = level;
    f.lc_mag = lc_mag;
    f.lc_sig = lc_sig;
    f.sib_mag = sib_mag;
    f.pplag = pplag;
    return f;
}

// One training / evaluation sample: the feature vector, the true symbol bit, and
// the coarse context key (legacy I28 base + sign/refine pool) used by the EMA.
struct LSample {
    LCFeat feat{};
    uint8_t label = 0;   // actual bit (0/1)
    uint32_t coarse = 0; // coarse context id (0..599)
};

// MLP forward (P(bit==1) in (0,1)) and convenience P(bit==0)*M (rANS safe range).
float learned_predict_p1(const LCFeat& f);
uint16_t learned_predict_p0(const LCFeat& f);

// Probe sink (dump-mlp-samples): records (LCFeat, bit) from LearnedModel::
// update when active; inactive by default so production paths are unchanged.
void learned_sample_sink_begin(int stride);
void learned_sample_sink_record(const LCFeat& f, uint8_t bit);
void learned_sample_sink_end(std::vector<std::array<uint8_t, 16>>& out);
bool learned_sample_sink_active();

// Normalise a feature vector into the MLP input range. Single shared definition
// so the offline trainer (main.cpp) and the baked inference (learned_ctx.cpp)
// can never drift apart and break encode/decode symmetry. The array must hold
// LF floats (currently 15: X3a base 10 + X5a lc_mag/lc_sig + X3b level + F7 sib_mag + F8 pplag).
void learned_norm(const LCFeat& f, float out[15]);

// Runtime blend weight between the learned prior and the online EMA. 0 = pure
// EMA (pre-training safe), 1 = pure learned. Initialised from the baked LBlend
// value but overridable (e.g. by `prism bench-x --blend`) without rebuild.
float learned_blend();
void learned_set_blend(float v);

// Runtime override of the MLP-prior pseudocount K in LearnedModel (X3a). Larger K
// => trust the learned prior more for fine contexts. Overridable without rebuild.
float learned_pseudo();
void learned_set_pseudo(float v);

// Runtime override of the per-context EMA adaptation shift in LearnedModel
// (update step is 1/(1<<shift) of the remaining distance). Default matches
// LearnedModel::EMA_SHIFT (5); overridable for probing without rebuild.
int learned_ema_shift();
void learned_set_ema_shift(int v);

// Fractional EMA adaptation rate numerator (step = diff * num / 128). When
// > 0 this overrides the shift-derived rate (shift 5 = num 4, shift 6 = num
// 2, shift 7 = num 1), so rates between powers of two (e.g. num 3 = 3/128)
// are expressible; 0/unset derives the numerator from the shift above and
// reproduces the historical power-of-two updates bit-exactly.
int learned_ema_num();
void learned_set_ema_num(int v);
inline int learned_ema_rate_num() {
    const int n = learned_ema_num();
    if (n > 0) return n;
    int sh = learned_ema_shift();
    if (sh < 0) sh = 0;
    if (sh > 7) sh = 7;
    return 1 << (7 - sh);
}

// Integer coarse-EMA mix: a second, fast-converging EMA keyed by a coarse
// context (symtype, orient, level [, parent_sig [, any-significant-neighbour]])
// blended linearly into the prediction with integer weight wq/256. The fine
// context pool (1.84M entries) sees only a handful of symbols per plane, so
// its EMA stays near the MLP prior; the coarse EMA (72-288 entries) converges
// within the first subband and calibrates the prediction per subband online.
// wq == 0 (default) reproduces the historical prediction byte-exactly. All
// arithmetic is integer, so encode/decode agree on every platform. Symmetric
// at decode because the coarse context is a pure function of LCFeat.
int learned_coarse_wq();
void learned_set_coarse_wq(int v);
// Coarse EMA adaptation rate numerator (step = diff*num/128); 0 = follow the
// fine EMA rate (learned_ema_rate_num()).
int learned_coarse_num();
void learned_set_coarse_num(int v);
// Coarse context variant: 0 = (symtype, orient, level), 1 = + parent_sig,
// 2 = + parent_sig + (fc+dg > 0), 13 = + parent-magnitude bucket
// (pmag < 2, 2-3, 4-5, >= 6; the shipped code-245 variant), 19 = pmag
// buckets (<3, 3-4, 5-6, >=7; the shipped code-248+ variant). Values 3-12,
// 14-18, 20-21 and 30-43 are probe variants measured against code-243 /
// code-251 bases (see the programme notes); other values fall back to 0.
int learned_coarse_key();
void learned_set_coarse_key(int v);
// Optional per-symtype coarse EMA rates (num over 128). Stored value -1
// (default) means "follow learned_coarse_num"; any value >= 0 overrides the
// base rate for that symtype only.
int learned_coarse_num_sym(int sym);
void learned_set_coarse_num_sym(int sym, int v);
int learned_coarse_num_for_sym(int sym);
// Optional per-symtype coarse weights (symtype 0 = significance, 1 = sign,
// 2 = refinement). Stored value -1 (default) means "follow learned_coarse_wq";
// any value >= 0 overrides the base weight for that symtype only. Sign bits
// are near-balanced, so their coarse calibration may want a much smaller
// weight than significance bits.
int learned_coarse_wq_sym(int sym);
void learned_set_coarse_wq_sym(int sym, int v);
int learned_coarse_wq_for_sym(int sym);
// True when any coarse weight (base or per-symtype) is positive.
bool learned_coarse_active();
// Optional count gate on the coarse weight: when K > 0 the effective weight
// is scaled by n/(n+K) where n is the number of symbols already seen in that
// coarse context, so early symbols in a subband (coarse EMA still near its
// neutral start) are barely pulled toward 0.5. 0 (default) = off.
int learned_coarse_gate();
void learned_set_coarse_gate(int v);
// Optional per-symtype FINE EMA rates (num over 128) and MLP-prior
// pseudocounts. Stored value -1 (the default) means "follow the base fine
// rate / pseudocount", so every existing path is byte-identical unless a
// caller explicitly installs an override. The three symbol kinds differ in
// fine-context sample counts and in how much the MLP prior can be trusted,
// so they may want different fine adaptation than the single global setting.
int learned_ema_num_sym(int sym);
void learned_set_ema_num_sym(int sym, int v);
int learned_ema_num_for_sym(int sym);
float learned_pseudo_sym(int sym);
void learned_set_pseudo_sym(int sym, float v);
float learned_pseudo_for_sym(int sym);
// Optional per-symtype blend overrides (weight toward the MLP prior that
// remains even for rich contexts, where the pseudocount no longer bites).
// Stored value -999 (the default) means "follow learned_blend()", so every
// existing path is byte-identical unless a caller installs an override;
// small negative values are permitted (they sharpen the EMA estimate away
// from the MLP prior instead of tilting toward it).
float learned_blend_sym(int sym);
void learned_set_blend_sym(int sym, float v);
float learned_blend_for_sym(int sym);

// MLP weight-set selection: 0 = the historical baked weights
// (learned_ctx_data.inc, output clamped to [0.02, 0.98]); 1 = the second
// baked set (learned_ctx_data2.inc, fine-tuned on production-walk samples,
// output clamped to [0.001, 0.999]); 2 = the third baked set
// (learned_ctx_data3.inc, fine-tuned from set 1 on lc-populated
// production-walk samples, wide clamp as set 1; it expects lc_mag/lc_sig
// fed to the prior, unlike set 1 on the residual path). Default 0 so every
// existing stream decodes unchanged; production selects set 1 only via
// learned code 246+ and set 2 only via learned codes 253/254.
int learned_mlp_set();
void learned_set_mlp_set(int v);

// Optional global probability stretch around 0.5 (probe lever, default 256 =
// neutral / byte-identical): the blended P(0) is moved away from (q8 > 256)
// or toward (q8 < 256) the midpoint by factor q8/256 before rANS coding, a
// symmetric calibration of the whole prediction rather than a per-context
// change. 256 (the default) leaves every existing path unchanged.
int learned_stretch_q8();
void learned_set_stretch_q8(int v);

// Optional fine-context parent-magnitude split (default 0 = off /
// byte-identical): the fine EMA context, which otherwise ignores pmag,
// additionally splits on the parent magnitude bucket. Modes: 2 = binary
// (pmag >= 4) for every symtype, 4 = the coarse key-13 four buckets for
// every symtype, 5 = binary for sign bits only, 6 = four buckets for sign
// bits only; 7/8/9 are probe binary thresholds (pmag >= 3/5/2). Mode 2 is
// the production form, selected by learned code 248 (see
// wavelet_container.h); LearnedCodeGuard installs/restores it, so streams
// without the split decode exactly as before. Mode 12 (pmag >= 4 plus
// sib_mag >= 2) is the production form selected by learned code 249 (see
// wavelet_container.h). Remaining probe-only modes (no learned code
// selects them): 10/11 = pmag >= 4 plus a sibling-magnitude bit
// (sib_mag > 0 / >= 4), 13/14 = pmag >= 4 plus a parent-lag bit
// (pplag > 0 / >= 3), 15 = pmag >= 4 except for sign bits, 16 = pmag >= 4
// except for refinement bits, 17 = per-symtype pmag thresholds
// (sig >= 3, sign >= 4, ref >= 5), 18 = (sig >= 5, sign >= 4, ref >= 3),
// 19 = sibling-magnitude bit only (sib_mag > 0, no pmag split);
// 20 = pmag >= 4 plus sib_mag >= 3, 21 = pmag >= 4 plus sib_mag in three
// buckets (0, 1-2, >= 3), 22 = pmag >= 3 plus sib_mag >= 2,
// 24 = mode 12 with the sibling bit suppressed for sign bits,
// 25 = mode 12 with the sibling bit only for significance bits.
// Probe modes added after code 249 (see the programme notes for the
// sample-8 sweep that selected at most one of them for shipping):
// 26/27/28 = mode 12 plus a parent-lag bit (pplag > 0 / >= 3 / >= 2, pool
// x8); 30 = mode 12 with dg dropped from the fine key, 31 = fc dropped,
// 32 = (fc, dg) merged into min(fc + dg, 4), 33 = ppos dropped,
// 34 = ppos bucketed to 4 (<2, 2-3, 4-5, >=6), 35 = ownmag bucketed to a
// binary bit (>= 4), 36 = nmag bucketed to 4 (same edges as 34),
// 37 = parent_sig dropped, 38 = fc and dg each bucketed to 3 (0, 1, >=2);
// modes 30-38 keep the mode-12 pmag/sib splits on top of the coarsened
// base key. Follow-up ppos modes probed after 33/34 led the first sweep:
// 39-44 = ppos dropped for one or two symtypes (sig / sign / ref /
// sig+sign / sig+ref / sign+ref), 45-47 = ppos binary (>=2/3/4),
// 48/49 = ppos in 3 buckets, 50 = ppos in 4 buckets with shifted edges,
// 51 = drop ppos + drop dg, 52 = ppos 4 buckets + drop dg,
// 53 = ownmag dropped for sign bits (ownmag == ppos there).
// Mode 63 (sig: ppos dropped + nmag bucketed to 4; refinement: dg
// dropped; sign unchanged; all on the mode-12 splits) is the production
// form selected by learned code 250 (see wavelet_container.h); the
// other 54-72 combos remain probe tooling.
// Probe modes 73-86 (mode 63 plus a co-located plane-0 magnitude digit):
// 73 = lc_mag >= 3, 74 = lc_sig, 75 = lc_mag >= 2, 76 = lc_mag >= 4,
// 77 = lc_mag in three buckets (0-1, 2-3, >= 4), 78 = lc_mag >= 3 for
// significance bits only, 79 = lc_mag >= 3 for sign/refinement bits
// only, 80 = lc_mag >= 3 plus lc_sig, 81 = lc_mag in three buckets
// (<3, 3-4, >= 5), 82 = lc_mag in four buckets (<2, 2-3, 4-5, >= 6),
// 83 = the mode-77 buckets for significance bits only, 84 = lc_mag >= 5,
// 85 = the mode-77 buckets for significance/refinement bits only,
// 86 = lc_mag in four buckets (<3, 3-4, 5-6, >= 7). These modes need the residual
// path to pass co-located plane-0 residual magnitudes (see
// frame_wavelet_encode_residual / frame_wavelet_decode); with no
// luma_mag the lc digit is 0 and the modes reduce to mode 63 with a
// doubled pool stride.
// Any other value falls back to off.
int learned_fine_pmag();
void learned_set_fine_pmag(int v);

// Whether lc_mag/lc_sig feed the MLP prior (default 1 = historical:
// the direct frame passes luma magnitudes and the MLP sees them).
// 0 zeroes both fields inside the MLP forward only (the fine EMA
// context still sees the true values), which isolates a pure
// fine-context lc split from the out-of-distribution prior shift on
// the residual path, where production training walks had lc == 0.
int learned_lc_mlp();
void learned_set_lc_mlp(int v);

// Online model that blends the learned MLP prior with a per-context EMA over a
// FINE, magnitude-aware context. The fine context keys on neighbour/own
// magnitude buckets so it is far more discriminative than the legacy I28 coarse
// context; but a fine context starves of samples under pure EMA (table-economics
// law). The learned MLP supplies a data-driven prior that SEEDS each fine context
// via a pseudocount blend: rare contexts (few samples) lean on the MLP, common
// contexts converge to the exact per-stream EMA. This takes the MLP's
// generalisation where EMA cannot adapt and EMA's precision where data is rich.
struct LearnedModel {
    // Fine context layout (bit-packed). Buckets chosen so the table stays
    // bounded yet discriminative. Max id < FINE_POOL.
    //
    // X3b context fix: FB_LEVEL was the critical missing dimension. Previously
    // the context keyed only on (orient, parent_sig, fc, dg, nmag, ownmag,
    // ppos) and IGNORED the decomposition level, so e.g. HL at level 1 (large
    // coefficients) and HL at level 5 (tiny coefficients) collided in the same
    // EMA bucket despite completely different magnitude distributions. Adding
    // the level separates them and lets the online model track each level's
    // statistics independently.
    static constexpr int FB_SYMTYPE = 3;
    static constexpr int FB_ORIENT = 4;
    static constexpr int FB_PARENT = 2;
    static constexpr int FB_FC = 5;
    static constexpr int FB_DG = 5;
    static constexpr int FB_NMAG = 8;
    static constexpr int FB_OWN = 8;
    static constexpr int FB_PPOS = 8;
    static constexpr int FB_LEVEL = 6; // 0..5 (X_DEFAULT_LEVELS=5)
    static constexpr uint32_t FINE_POOL = 3u * 4 * 2 * 5 * 5 * 8 * 8 * 8 * 6; // 1843200
    // R9: when g_r9_tree_ema=true the model only touches R6D_K*3 = 3072 entries
    // (1024 leaves * 3 symtypes); the remaining ~1.84M fine-context entries are
    // never referenced on that path. The full pool is still allocated for a
    // single shared LearnedModel layout (no conditional sizing), so this is an
    // intentional ~1800x over-allocation on the R9 experiment path only.
    static constexpr int EMA_SHIFT = 5;
    static constexpr uint32_t M = 1u << 16;
    // Default MLP-prior pseudocount (runtime-overridable via --pseudo). Kept in
    // sync with the effective default g_pseudo in learned_ctx.cpp (X3b cleanup:
    // was an inconsistent 32 here vs 64 there).
    static constexpr float K_PSEUDO = 64.0f;

    // Coarse-mix pool: variant 2 needs 72*4 = 288 entries; variants 0/1 use
    // the low ranges. Sized once so the variant can be switched between
    // encodes without reallocating (each encode constructs fresh models).
    // 576 entries also admit the probe variants splitting on up to 8
    // parent-magnitude/neighbour buckets per base context (72*8); every
    // pre-existing variant indexes only the low 288 entries, unchanged.
    static constexpr uint32_t COARSE_POOL = 576u;
    static uint32_t coarse_ctx(const LCFeat& f) {
        uint32_t base = ((f.symtype % 3u) * 4u + (f.orient % 4u)) * 6u +
                        (f.level % 6u);
        switch (learned_coarse_key()) {
            case 1:
                return base * 2u + (f.parent_sig ? 1u : 0u);
            case 2:
                return base * 4u + (f.parent_sig ? 2u : 0u) +
                       ((f.fc + f.dg) > 0 ? 1u : 0u);
            case 3: // probe: + co-located luma significance (lc_sig)
                return base * 2u + (f.lc_sig ? 1u : 0u);
            case 4: // probe: + sibling present (sib_mag > 0)
                return base * 2u + (f.sib_mag > 0 ? 1u : 0u);
            case 5: // probe: + strong parent (pmag >= 4)
                return base * 2u + (f.pmag >= 4 ? 1u : 0u);
            case 6: // probe: + lc_sig and sibling present
                return base * 4u + (f.lc_sig ? 2u : 0u) +
                       (f.sib_mag > 0 ? 1u : 0u);
            case 7: // probe: + parent magnitude >= 3
                return base * 2u + (f.pmag >= 3 ? 1u : 0u);
            case 8: // probe: + parent magnitude >= 5
                return base * 2u + (f.pmag >= 5 ? 1u : 0u);
            case 9: // probe: + parent magnitude >= 2
                return base * 2u + (f.pmag >= 2 ? 1u : 0u);
            case 10: // probe: + parent magnitude >= 6
                return base * 2u + (f.pmag >= 6 ? 1u : 0u);
            case 11: // probe: parent magnitude in 3 buckets (<2, 2-3, >=4)
                return base * 3u + (f.pmag >= 4 ? 2u : (f.pmag >= 2 ? 1u : 0u));
            case 12: // probe: strong-parent bit plus parent_sig bit
                return base * 4u + (f.pmag >= 4 ? 2u : 0u) +
                       (f.parent_sig ? 1u : 0u);
            case 13: // probe: parent magnitude in 4 buckets (<2, 2-3, 4-5, >=6)
                return base * 4u + (f.pmag >= 6 ? 3u : (f.pmag >= 4 ? 2u :
                       (f.pmag >= 2 ? 1u : 0u)));
            case 14: // probe: strong-parent bit for significance bits only
                return base * 2u + ((f.symtype == 0 && f.pmag >= 4) ? 1u : 0u);
            case 15: // probe: strong-neighbour bit (nmag >= 4)
                return base * 2u + (f.nmag >= 4 ? 1u : 0u);
            case 16: // probe: strong-parent bit except for sign bits
                return base * 2u + ((f.symtype != 1 && f.pmag >= 4) ? 1u : 0u);
            case 17: // probe: pmag in 4 buckets (0, 1-2, 3-4, >=5)
                return base * 4u + (f.pmag >= 5 ? 3u : (f.pmag >= 3 ? 2u :
                       (f.pmag >= 1 ? 1u : 0u)));
            case 18: // probe: pmag in 4 buckets (<2, 2-4, 5-6, >=7)
                return base * 4u + (f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                       (f.pmag >= 2 ? 1u : 0u)));
            case 19: // probe: pmag in 4 buckets (<3, 3-4, 5-6, >=7)
                return base * 4u + (f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                       (f.pmag >= 3 ? 1u : 0u)));
            case 20: // probe: pmag in 5 buckets (<2, 2-3, 4-5, 6, >=7)
                return base * 5u + (f.pmag >= 7 ? 4u : (f.pmag >= 6 ? 3u :
                       (f.pmag >= 4 ? 2u : (f.pmag >= 2 ? 1u : 0u))));
            case 21: // probe: key-13 pmag buckets x strong-neighbour bit
                return base * 8u + ((f.pmag >= 6 ? 3u : (f.pmag >= 4 ? 2u :
                       (f.pmag >= 2 ? 1u : 0u))) * 2u +
                       (f.nmag >= 4 ? 1u : 0u));
            // Probe keys 30-43: key-19 pmag buckets (<3, 3-4, 5-6, >=7)
            // crossed with one binary digit (pool 72*4*2 = 576, unchanged).
            // 30-37 split on sib_mag (the already-coded sibling-orientation
            // magnitude the coarse key pools over while the fine key has
            // split on sib_mag >= 2 since code 249); 38-40 on pplag;
            // 41-43 are control digits (neighbour-present, parent_sig,
            // strong neighbour) crossed with the same pmag buckets.
            case 30: // probe: key19 x sib_mag >= 2 (all symtypes)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.sib_mag >= 2 ? 1u : 0u));
            case 31: // probe: key19 x sib_mag > 0
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.sib_mag > 0 ? 1u : 0u));
            case 32: // probe: key19 x sib_mag >= 3
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.sib_mag >= 3 ? 1u : 0u));
            case 33: // probe: key19 x sib_mag >= 4
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.sib_mag >= 4 ? 1u : 0u));
            case 34: // probe: key19 x (sib_mag >= 2 for significance bits only)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        ((f.symtype == 0 && f.sib_mag >= 2) ? 1u : 0u));
            case 35: // probe: key19 x (sib_mag >= 2 for sign/ref bits only)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        ((f.symtype != 0 && f.sib_mag >= 2) ? 1u : 0u));
            case 36: // probe: key19 x (sib_mag >= 2 for sign bits only)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        ((f.symtype == 1 && f.sib_mag >= 2) ? 1u : 0u));
            case 37: // probe: key19 x (sib_mag >= 2 for refinement bits only)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        ((f.symtype == 2 && f.sib_mag >= 2) ? 1u : 0u));
            case 38: // probe: key19 x pplag > 0
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.pplag > 0 ? 1u : 0u));
            case 39: // probe: key19 x pplag >= 2
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.pplag >= 2 ? 1u : 0u));
            case 40: // probe: key19 x pplag >= 3
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.pplag >= 3 ? 1u : 0u));
            case 41: // probe: key19 x neighbour-present (fc + dg > 0)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        ((f.fc + f.dg) > 0 ? 1u : 0u));
            case 42: // probe: key19 x parent_sig
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.parent_sig ? 1u : 0u));
            case 43: // probe: key19 x strong-neighbour bit (nmag >= 4)
                return base * 8u + ((f.pmag >= 7 ? 3u : (f.pmag >= 5 ? 2u :
                        (f.pmag >= 3 ? 1u : 0u))) * 2u +
                        (f.nmag >= 4 ? 1u : 0u));
            default:
                return base;
        }
    }

    // Pool size under the optional fine parent-magnitude split
    // (learned_fine_pmag): mode 0 = FINE_POOL (historical).
    static uint32_t fine_pool_size() {
        const int m = learned_fine_pmag();
        if (m == 2 || m == 5 || m == 7 || m == 8 || m == 9 || m == 15 ||
            m == 16 || m == 17 || m == 18 || m == 19) return FINE_POOL * 2u;
        if (m == 4 || m == 6 || m == 10 || m == 11 || m == 12 || m == 13 ||
            m == 14 || m == 20 || m == 22 || m == 24 || m == 25)
            return FINE_POOL * 4u;
        if (m == 21) return FINE_POOL * 6u;
        if (m == 26 || m == 27 || m == 28) return FINE_POOL * 8u;
        if (m == 30 || m == 31 || m == 32) return FINE_POOL * 4u / 5u;
        if (m == 33 || m == 37) return FINE_POOL * 2u;
        if (m == 34 || m == 36) return FINE_POOL * 2u;
        if (m == 35) return FINE_POOL;
        if (m == 38) return FINE_POOL * 4u * 9u / 25u;
        if (m >= 39 && m <= 44) return FINE_POOL * 4u; // per-symtype ppos drop (sparse ids)
        if (m == 45 || m == 46 || m == 47) return FINE_POOL; // ppos binary
        if (m == 48 || m == 49) return FINE_POOL * 3u / 2u; // ppos 3 buckets
        if (m == 50) return FINE_POOL * 2u; // ppos 4 buckets, shifted edges
        if (m == 51) return FINE_POOL / 10u; // drop ppos + drop dg
        if (m == 52) return FINE_POOL * 2u / 5u; // ppos 4 buckets + drop dg
        if (m == 53) return FINE_POOL * 4u; // drop ownmag for sign bits (sparse ids)
        if (m >= 54 && m <= 72) return FINE_POOL * 4u; // mode-39 combos (sparse ids)
        if (m == 73 || m == 74 || m == 75 || m == 76 || m == 78 || m == 79 ||
            m == 84)
            return FINE_POOL * 8u; // mode 63 plus one lc digit
        if (m == 77 || m == 81 || m == 83 || m == 85)
            return FINE_POOL * 12u; // mode 63 plus 3-bucket lc digit
        if (m == 80) return FINE_POOL * 16u; // mode 63 plus lc_mag + lc_sig digits
        if (m == 82 || m == 86) return FINE_POOL * 16u; // mode 63 plus 4-bucket lc digit
        return FINE_POOL;
    }

    LearnedModel() {
        const uint32_t pool = fine_pool_size();
        ema_.assign(pool, M / 2);
        count_.assign(pool, 0);
        cema_.assign(COARSE_POOL, M / 2);
        ccount_.assign(COARSE_POOL, 0);
    }

    static uint32_t fine_ctx(const LCFeat& f) {
        // Probe modes 26-28 (mode 12 plus a parent-lag bit) and 30-38
        // (mode 12 on a coarsened base key; see learned_fine_pmag above).
        // Kept in a self-contained branch so every pre-existing mode keeps
        // its exact historical id arithmetic below.
        {
            const int fm0 = learned_fine_pmag();
            if ((fm0 >= 26 && fm0 <= 28) || (fm0 >= 30 && fm0 <= 86)) {
                uint32_t fc_b = (uint32_t)(f.fc % FB_FC), r_fc = FB_FC;
                uint32_t dg_b = (uint32_t)(f.dg % FB_DG), r_dg = FB_DG;
                uint32_t nm_b = (uint32_t)(f.nmag % FB_NMAG), r_nm = FB_NMAG;
                uint32_t own_b = (uint32_t)(f.ownmag % FB_OWN), r_own = FB_OWN;
                uint32_t pp_b = (uint32_t)(f.ppos % FB_PPOS), r_pp = FB_PPOS;
                uint32_t pa_b = (f.parent_sig ? 1u : 0u), r_pa = FB_PARENT;
                uint32_t lv_b = (uint32_t)(f.level % FB_LEVEL);
                const auto b4 = [](uint32_t v) {
                    return v >= 6 ? 3u : (v >= 4 ? 2u : (v >= 2 ? 1u : 0u));
                };
                switch (fm0) {
                    case 30: dg_b = 0; r_dg = 1; break; // drop dg
                    case 31: fc_b = 0; r_fc = 1; break; // drop fc
                    case 32: // merge (fc, dg) into min(fc + dg, 4)
                        fc_b = (uint32_t)std::min((int)f.fc + (int)f.dg, 4);
                        dg_b = 0; r_dg = 1; break;
                    case 33: pp_b = 0; r_pp = 1; break; // drop ppos
                    case 34: pp_b = b4(f.ppos); r_pp = 4; break;
                    case 35: own_b = (f.ownmag >= 4 ? 1u : 0u); r_own = 2; break;
                    case 36: nm_b = b4(f.nmag); r_nm = 4; break;
                    case 37: pa_b = 0; r_pa = 1; break; // drop parent_sig
                    case 38: // fc and dg each to 3 buckets (0, 1, >=2)
                        fc_b = (uint32_t)std::min((int)f.fc, 2); r_fc = 3;
                        dg_b = (uint32_t)std::min((int)f.dg, 2); r_dg = 3;
                        break;
                    // Per-symtype ppos drops (39-44): zero the digit for the
                    // dropped symtypes but keep radix 8, so ids stay
                    // injective across symtype slices (sparse pool).
                    case 39: if (f.symtype == 0) pp_b = 0; break;
                    case 40: if (f.symtype == 1) pp_b = 0; break;
                    case 41: if (f.symtype == 2) pp_b = 0; break;
                    case 42: if (f.symtype != 2) pp_b = 0; break;
                    case 43: if (f.symtype != 1) pp_b = 0; break;
                    case 44: if (f.symtype != 0) pp_b = 0; break;
                    case 45: pp_b = (f.ppos >= 2 ? 1u : 0u); r_pp = 2; break;
                    case 46: pp_b = (f.ppos >= 3 ? 1u : 0u); r_pp = 2; break;
                    case 47: pp_b = (f.ppos >= 4 ? 1u : 0u); r_pp = 2; break;
                    case 48: // 3 buckets <2, 2-4, >=5
                        pp_b = (f.ppos >= 5 ? 2u : (f.ppos >= 2 ? 1u : 0u)); r_pp = 3; break;
                    case 49: // 3 buckets <3, 3-5, >=6
                        pp_b = (f.ppos >= 6 ? 2u : (f.ppos >= 3 ? 1u : 0u)); r_pp = 3; break;
                    case 50: // 4 buckets <3, 3-4, 5-6, >=7
                        pp_b = (f.ppos >= 7 ? 3u : (f.ppos >= 5 ? 2u :
                                (f.ppos >= 3 ? 1u : 0u))); r_pp = 4; break;
                    case 51: pp_b = 0; r_pp = 1; dg_b = 0; r_dg = 1; break;
                    case 52: pp_b = b4(f.ppos); r_pp = 4; dg_b = 0; r_dg = 1; break;
                    case 53: if (f.symtype == 1) own_b = 0; break; // ownmag == ppos for sign
                    // Mode-39 combos (54-62): significance drops ppos, plus
                    // one sparse extra coarsening (digit zeroed/bucketed,
                    // radix kept, so ids stay injective).
                    case 54: if (f.symtype == 0) { pp_b = 0; dg_b = 0; } break;
                    case 55: if (f.symtype == 0) { pp_b = 0; fc_b = 0; } break;
                    case 56: if (f.symtype == 0) { pp_b = 0; nm_b = b4(f.nmag); } break;
                    case 57: if (f.symtype == 0) { pp_b = 0; lv_b = 0; } break;
                    case 58: if (f.symtype == 0) { pp_b = 0; pa_b = 0; } break;
                    case 59: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 2) pp_b = b4(f.ppos); break;
                    case 60: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 2) pp_b = (f.ppos >= 4 ? 1u : 0u); break;
                    case 61: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 2) dg_b = 0; break;
                    case 62: if (f.symtype == 0) { pp_b = 0; dg_b = 0; } else if (f.symtype == 2) pp_b = b4(f.ppos); break;
                    // Stacked combos on the mode-61 point (63-72, sparse).
                    case 63: if (f.symtype == 0) { pp_b = 0; nm_b = b4(f.nmag); } else if (f.symtype == 2) dg_b = 0; break;
                    // Modes 73-86: the mode-63 coarsening plus an lc digit
                    // (applied after the mode-12 splits below).
                    case 73: case 74: case 75: case 76: case 77:
                    case 78: case 79: case 80: case 81: case 82:
                    case 83: case 84: case 85: case 86:
                        if (f.symtype == 0) { pp_b = 0; nm_b = b4(f.nmag); }
                        else if (f.symtype == 2) dg_b = 0;
                        break;
                    case 64: if (f.symtype != 1) dg_b = 0; if (f.symtype == 0) pp_b = 0; break;
                    case 65: if (f.symtype == 0) { pp_b = 0; nm_b = b4(f.nmag); } else if (f.symtype == 2) pp_b = b4(f.ppos); break;
                    case 66: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 2) { dg_b = 0; fc_b = 0; } break;
                    case 67: if (f.symtype == 0) pp_b = 0; else dg_b = 0; break;
                    case 68: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 2) { dg_b = 0; nm_b = b4(f.nmag); } break;
                    case 69: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 1) dg_b = 0; break;
                    case 70: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 1) fc_b = 0; break;
                    case 71: if (f.symtype == 0) pp_b = 0; else if (f.symtype == 1) nm_b = b4(f.nmag); break;
                    case 72: if (f.symtype == 0) { pp_b = 0; nm_b = b4(f.nmag); } else dg_b = 0; break;
                    default: break; // 26-28: standard base key
                }
                uint32_t id0 = 0;
                id0 = id0 * FB_SYMTYPE + (f.symtype % FB_SYMTYPE);
                id0 = id0 * FB_ORIENT + (f.orient % FB_ORIENT);
                id0 = id0 * r_pa + pa_b;
                id0 = id0 * r_fc + fc_b;
                id0 = id0 * r_dg + dg_b;
                id0 = id0 * r_nm + nm_b;
                id0 = id0 * r_own + own_b;
                id0 = id0 * r_pp + pp_b;
                id0 = id0 * FB_LEVEL + lv_b;
                // Mode-12 splits: pmag >= 4, then sib_mag >= 2.
                id0 = id0 * 2u + (f.pmag >= 4 ? 1u : 0u);
                id0 = id0 * 2u + (f.sib_mag >= 2 ? 1u : 0u);
                if (fm0 >= 26 && fm0 <= 28) {
                    const uint32_t thr = (fm0 == 26) ? 1u : (fm0 == 27) ? 3u : 2u;
                    id0 = id0 * 2u + (f.pplag >= thr ? 1u : 0u);
                }
                if (fm0 >= 73 && fm0 <= 86) {
                    // Co-located plane-0 magnitude digit(s); 0 whenever the
                    // caller passed no luma magnitudes (plane 0 itself).
                    const uint32_t lc_thr = (fm0 == 75) ? 2u : (fm0 == 76) ? 4u
                                          : (fm0 == 84) ? 5u : 3u;
                    uint32_t lc_b = (f.lc_mag >= lc_thr ? 1u : 0u);
                    uint32_t lc_radix = 2;
                    if (fm0 == 74) lc_b = (f.lc_sig ? 1u : 0u);
                    if (fm0 == 78 && f.symtype != 0) lc_b = 0;
                    if (fm0 == 79 && f.symtype == 0) lc_b = 0;
                    if (fm0 == 77 || fm0 == 81 || fm0 == 83 || fm0 == 85) {
                        if (fm0 == 81)
                            lc_b = (f.lc_mag >= 5 ? 2u : (f.lc_mag >= 3 ? 1u : 0u));
                        else
                            lc_b = (f.lc_mag >= 4 ? 2u : (f.lc_mag >= 2 ? 1u : 0u));
                        if (fm0 == 83 && f.symtype != 0) lc_b = 0;
                        if (fm0 == 85 && f.symtype == 1) lc_b = 0;
                        lc_radix = 3;
                    }
                    if (fm0 == 82 || fm0 == 86) {
                        if (fm0 == 82)
                            lc_b = (f.lc_mag >= 6 ? 3u : (f.lc_mag >= 4 ? 2u :
                                    (f.lc_mag >= 2 ? 1u : 0u)));
                        else
                            lc_b = (f.lc_mag >= 7 ? 3u : (f.lc_mag >= 5 ? 2u :
                                    (f.lc_mag >= 3 ? 1u : 0u)));
                        lc_radix = 4;
                    }
                    id0 = id0 * lc_radix + lc_b;
                    if (fm0 == 80) id0 = id0 * 2u + (f.lc_sig ? 1u : 0u);
                }
                return id0 % fine_pool_size();
            }
        }
        uint32_t id = 0;
        id = id * FB_SYMTYPE + (f.symtype % FB_SYMTYPE);
        id = id * FB_ORIENT + (f.orient % FB_ORIENT);
        id = id * FB_PARENT + (f.parent_sig ? 1u : 0u);
        id = id * FB_FC + (uint32_t)(f.fc % FB_FC);
        id = id * FB_DG + (uint32_t)(f.dg % FB_DG);
        id = id * FB_NMAG + (uint32_t)(f.nmag % FB_NMAG);
        id = id * FB_OWN + (uint32_t)(f.ownmag % FB_OWN);
        id = id * FB_PPOS + (uint32_t)(f.ppos % FB_PPOS);
        id = id * FB_LEVEL + (uint32_t)(f.level % FB_LEVEL);
        // Optional fine parent-magnitude split (see learned_fine_pmag):
        // mode 0 leaves every existing context id byte-identical.
        const int fm = learned_fine_pmag();
        if (fm == 2 || fm == 5 || fm == 7 || fm == 8 || fm == 9) {
            // Probe thresholds: 7 = pmag>=3, 8 = pmag>=5, 9 = pmag>=2 (2/5 use 4).
            const uint32_t thr = (fm == 7) ? 3u : (fm == 8) ? 5u : (fm == 9) ? 2u : 4u;
            const uint32_t b = (fm == 5 && f.symtype != 1)
                                   ? 0u : (f.pmag >= thr ? 1u : 0u);
            id = id * 2u + b;
        } else if (fm == 4 || fm == 6) {
            uint32_t b = 0;
            if (!(fm == 6 && f.symtype != 1))
                b = (f.pmag >= 6 ? 3u : (f.pmag >= 4 ? 2u :
                                         (f.pmag >= 2 ? 1u : 0u)));
            id = id * 4u + b;
        } else if (fm == 10 || fm == 11 || fm == 12) {
            // Probe: pmag >= 4 plus a sibling-magnitude bit (10: > 0,
            // 11: >= 4, 12: >= 2). sib_mag is 0 for LL/HH orientations.
            const uint32_t sthr = (fm == 11) ? 4u : (fm == 12) ? 2u : 1u;
            const uint32_t b = (f.pmag >= 4 ? 1u : 0u);
            const uint32_t s = (f.sib_mag >= sthr ? 1u : 0u);
            id = (id * 2u + b) * 2u + s;
        } else if (fm == 13 || fm == 14) {
            // Probe: pmag >= 4 plus a parent-bitplane-lag bit (13: > 0,
            // 14: >= 3).
            const uint32_t sthr = (fm == 14) ? 3u : 1u;
            const uint32_t b = (f.pmag >= 4 ? 1u : 0u);
            const uint32_t s = (f.pplag >= sthr ? 1u : 0u);
            id = (id * 2u + b) * 2u + s;
        } else if (fm == 15 || fm == 16) {
            // Probe: pmag >= 4 except for sign (15) / refinement (16) bits.
            const uint32_t skip_sym = (fm == 15) ? 1u : 2u;
            const uint32_t b = (f.symtype == skip_sym)
                                   ? 0u : (f.pmag >= 4 ? 1u : 0u);
            id = id * 2u + b;
        } else if (fm == 17 || fm == 18) {
            // Probe: per-symtype pmag thresholds (17: sig >= 3, sign >= 4,
            // ref >= 5; 18: sig >= 5, sign >= 4, ref >= 3).
            uint32_t thr = 4u;
            if (f.symtype == 0) thr = (fm == 17) ? 3u : 5u;
            else if (f.symtype == 2) thr = (fm == 17) ? 5u : 3u;
            id = id * 2u + (f.pmag >= thr ? 1u : 0u);
        } else if (fm == 19) {
            // Probe: sibling-magnitude bit only (sib_mag > 0), no pmag split.
            id = id * 2u + (f.sib_mag > 0 ? 1u : 0u);
        } else if (fm == 20) {
            // Probe: pmag >= 4 plus sib_mag >= 3.
            const uint32_t b = (f.pmag >= 4 ? 1u : 0u);
            const uint32_t s = (f.sib_mag >= 3 ? 1u : 0u);
            id = (id * 2u + b) * 2u + s;
        } else if (fm == 21) {
            // Probe: pmag >= 4 plus sib_mag in three buckets (0, 1-2, >= 3).
            const uint32_t b = (f.pmag >= 4 ? 1u : 0u);
            const uint32_t s = (f.sib_mag >= 3 ? 2u : (f.sib_mag > 0 ? 1u : 0u));
            id = (id * 2u + b) * 3u + s;
        } else if (fm == 22) {
            // Probe: pmag >= 3 plus sib_mag >= 2.
            const uint32_t b = (f.pmag >= 3 ? 1u : 0u);
            const uint32_t s = (f.sib_mag >= 2 ? 1u : 0u);
            id = (id * 2u + b) * 2u + s;
        } else if (fm == 24 || fm == 25) {
            // Probe: mode 12 (pmag >= 4, sib_mag >= 2) with the sibling bit
            // suppressed for sign bits (24) or kept only for significance
            // bits (25).
            const uint32_t b = (f.pmag >= 4 ? 1u : 0u);
            uint32_t s = (f.sib_mag >= 2 ? 1u : 0u);
            if (fm == 24 && f.symtype == 1) s = 0;
            if (fm == 25 && f.symtype != 0) s = 0;
            id = (id * 2u + b) * 2u + s;
        }
        // The mixed-radix product above can reach FINE_POOL + (FB_LEVEL - 1) at the
        // extreme feature combination (every field at its max), so reduce modulo
        // the pool size. Both encoder and decoder compute the identical id, so this
        // stays a perfect, symmetric context map while never indexing out of the
        // ema_/count_ pools.
        return id % fine_pool_size();
    }

    // Probability (P(0)*M) for the next symbol given its learned features. Does
    // NOT advance the state (call update() afterwards).
    //
    // Two-stage blend: (1) the per-context pseudocount `alpha = n/(n+K)`
    // weights the online EMA against the MLP prior (rare contexts lean on the
    // MLP, frequent contexts converge to the exact per-stream EMA); (2) the
    // global `blend` lever (learned_blend(), overridable via --blend) further
    // tilts the whole mixture toward the MLP. blend=0 reproduces the original
    // pure-pseudocount mix; blend=1 forces the MLP prior entirely.
    uint16_t predict(const LCFeat& f) const {
        uint32_t c = fine_ctx(f);
        uint16_t ema = ema_[c];
        uint32_t n = count_[c];
        float alpha = (float)n / (float)(n + learned_pseudo_for_sym((int)f.symtype));
        uint16_t mlp = learned_predict_p0(f);
        float w_ema = alpha * (1.0f - learned_blend_for_sym((int)f.symtype));
        float w_mlp = 1.0f - w_ema;
        int blended = (int)(w_ema * (float)ema + w_mlp * (float)mlp);
        blended = mix_coarse(blended, f);
        blended = apply_stretch(blended);
        if (blended < 1) blended = 1;
        if (blended > (int)M - 1) blended = (int)M - 1;
        return (uint16_t)blended;
    }

    // Global probability stretch around 0.5 (see learned_stretch_q8); integer
    // arithmetic only, neutral at 256.
    static int apply_stretch(int p0) {
        const int q = learned_stretch_q8();
        if (q == 256) return p0;
        int v = 32768 + ((p0 - 32768) * q) / 256;
        if (v < 1) v = 1;
        if (v > (int)M - 1) v = (int)M - 1;
        return v;
    }

    // Like predict(), but the (expensive) MLP prior is supplied by the caller so
    // it can be computed ONCE per symbol instead of once per bit. The online EMA
    // is still evaluated per bit for causality, so the adaptive behaviour is
    // preserved exactly.
    uint16_t predict_with(const LCFeat& f, uint16_t mlp_p0) const {
        uint32_t c = fine_ctx(f);
        uint16_t ema = ema_[c];
        uint32_t n = count_[c];
        float alpha = (float)n / (float)(n + learned_pseudo_for_sym((int)f.symtype));
        float w_ema = alpha * (1.0f - learned_blend_for_sym((int)f.symtype));
        float w_mlp = 1.0f - w_ema;
        int blended = (int)(w_ema * (float)ema + w_mlp * (float)mlp_p0);
        blended = mix_coarse(blended, f);
        blended = apply_stretch(blended);
        if (blended < 1) blended = 1;
        if (blended > (int)M - 1) blended = (int)M - 1;
        return (uint16_t)blended;
    }

    // Integer linear blend with the coarse EMA (see learned_coarse_wq).
    // cw == 0 (the default) returns the fine prediction unchanged.
    int mix_coarse(int fine_p0, const LCFeat& f) const {
        int cw = learned_coarse_wq_for_sym((int)f.symtype);
        if (cw <= 0) return fine_p0;
        if (cw > 256) cw = 256;
        uint32_t ctx = coarse_ctx(f);
        int gate = learned_coarse_gate();
        if (gate > 0) {
            int n = (int)ccount_[ctx];
            cw = cw * n / (n + gate);
            if (cw <= 0) return fine_p0;
        }
        int cp = cema_[ctx];
        return ((256 - cw) * fine_p0 + cw * cp + 128) >> 8;
    }

    // Advance the EMA + sample count with the symbol's actual bit (causal).
    void update(const LCFeat& f, uint8_t bit) {
        if (learned_sample_sink_active()) {
            // Probe sink: defined in learned_ctx.cpp (records into the
            // dump-mlp-samples buffer); production path when inactive.
            learned_sample_sink_record(f, bit);
        }
        uint32_t c = fine_ctx(f);
        uint16_t& p0 = ema_[c];
        const int base_num = learned_ema_rate_num();
        const int sym_num = learned_ema_num_for_sym((int)(f.symtype % 3u));
        const int num = sym_num >= 0 ? sym_num : base_num;
        if (bit == 0)
            p0 += (uint16_t)(((uint32_t)(M - p0) * (uint32_t)num) >> 7);
        else
            p0 -= (uint16_t)(((uint32_t)p0 * (uint32_t)num) >> 7);
        if (p0 < 1) p0 = 1;
        if (p0 > M - 1) p0 = (uint16_t)(M - 1);
        if (count_[c] < 0xFFFFu) ++count_[c];
        if (learned_coarse_active()) {
            uint32_t cctx = coarse_ctx(f);
            uint16_t& cp0 = cema_[cctx];
            const int cnum_sym = learned_coarse_num_for_sym((int)(f.symtype % 3u));
            const int cnum = cnum_sym >= 0 ? cnum_sym
                             : (learned_coarse_num() > 0 ? learned_coarse_num()
                                                         : base_num);
            if (bit == 0)
                cp0 += (uint16_t)(((uint32_t)(M - cp0) * (uint32_t)cnum) >> 7);
            else
                cp0 -= (uint16_t)(((uint32_t)cp0 * (uint32_t)cnum) >> 7);
            if (cp0 < 1) cp0 = 1;
            if (cp0 > M - 1) cp0 = (uint16_t)(M - 1);
            if (ccount_[cctx] < 0xFFFFFFu) ++ccount_[cctx];
        }
    }

    // R9 (issue #130): fixed tree-quantized EMA. When g_r9_tree_ema is set, the
    // online EMA is keyed by the baked R6D property-tree leaf (1024 clusters, 0
    // transmitted bytes) instead of the 1.84M-entry fine context. Each leaf then
    // aggregates ~1800x more symbols than a fine context, so the EMA converges
    // far faster and the cold-start waste on starved fine contexts disappears -
    // without the transmitted-tree overhead that killed R6-A/B/C/D. The raw
    // already-coded magnitude snapshot `r` is the SAME information the decoder
    // reconstructs, so encode and decode compute an identical leaf and the rANS
    // stream stays byte-exact. The tree is a baked constant (route6d_tree.inc),
    // so the NET stays equal to payload + header (invariant I29).
    // Defined in learned_ctx.cpp (references internal R6D-tree helpers).
    //
    // INTENTIONAL DESIGN NOTE (reviewer finding #2): the R9 overload returns a
    // PURE EMA (no MLP prior). This is deliberate: R9 isolates the *granularity*
    // effect (coarse 1024-leaf cluster vs fine 1.84M context) so the comparison
    // is pure-EMA-coarse vs MLP-blended-fine, NOT blended-vs-blended. The honest
    // diagnosis is therefore "coarse clustering is less discriminative than the
    // fine adaptive EMA even when the fine context is starved", which is the
    // lever R9 set out to test. A blended-coarse follow-up is an orthogonal
    // experiment and is NOT claimed in this measurement. If MLP-blended coarse is
    // later desired, replace the body with:
    //   uint16_t mlp = learned_predict_p0(f);
    //   float alpha = (float)count_[c] / (float)(count_[c] + learned_pseudo());
    //   float w_ema = alpha * (1.0f - learned_blend());
    //   float w_mlp = 1.0f - w_ema;
    //   int blended = (int)(w_ema * (float)(ema_[c]) + w_mlp * (float)mlp);
    uint16_t predict(const LCFeat& f, const R6DRaw& r) const;
    void update(const LCFeat& f, const R6DRaw& r, uint8_t bit);

private:
    std::vector<uint16_t> ema_;
    std::vector<uint32_t> count_;
    std::vector<uint16_t> cema_; // coarse-mix EMA (see COARSE_POOL)
    std::vector<uint32_t> ccount_; // coarse-mix sample counts (gate)
};

// R9 global switch + runtime setter (default OFF so existing paths are unchanged).
extern bool g_r9_tree_ema;
void learned_set_r9_tree_ema(bool v);

} // namespace prism::codec
