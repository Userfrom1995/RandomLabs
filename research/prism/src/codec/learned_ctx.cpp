// Learned neural context model - forward pass (Route 4 / X3a).
//
// The MLP weights (LW1/Lb1/LW2/Lb2) are baked constants produced by
// `prism train-learned` on real Kodak imagery, stored in
// prism/src/codec/learned_ctx_data.inc. Until training runs, that file holds
// zeros and LBlend = 0, so the network outputs P(bit==1)=0.5 (a neutral prior
// that keeps the codec correct and rate-neutral versus the pre-X3a baseline).

#include "prism/codec/learned_ctx.h"
#include "prism/codec/bitplane.h"   // R6DRaw full definition (R9 tree mode)
#include "route6d_tree.inc"          // baked R6D property tree (R9 context quantizer)
#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace prism::codec {

namespace {
// R9: local copy of the R6D tree walk operating on R6DRaw, so LearnedModel can
// key its online EMA by the baked property-tree leaf without exposing the tree
// in the public header. Mirrors bitplane.cpp's r6d_leaf_id exactly.
inline int r9_raw_feat(const R6DRaw& r, int feat) {
    switch (feat) {
        case R6D_FEAT_W:   return r.mW;
        case R6D_FEAT_N:   return r.mN;
        case R6D_FEAT_E:   return r.mE;
        case R6D_FEAT_S:   return r.mS;
        case R6D_FEAT_NW:  return r.mNW;
        case R6D_FEAT_NE:  return r.mNE;
        case R6D_FEAT_SW:  return r.mSW;
        case R6D_FEAT_SE:  return r.mSE;
        case R6D_FEAT_PARENT: return r.mParent;
        case R6D_FEAT_LUMA:   return r.mLuma;
        case R6D_FEAT_OWN:    return r.mOwn;
        case R6D_FEAT_PPOS:   return r.ppos;
        case R6D_FEAT_SYMTYPE: return (int)r.symtype;
        case R6D_FEAT_ORIENT:  return (int)r.orient;
        case R6D_FEAT_LEVEL:   return (int)r.level;
        case R6D_FEAT_PARENT_SIG: return (int)r.parent_sig;
        default: return 0;
    }
}
inline int r9_leaf(const R6DRaw& r) {
    int node = 0;
    while (R6D_TREE[node].split != 0) {
        const R6DNode& nd = R6D_TREE[node];
        bool go_rhs;
        if (nd.split == 1) go_rhs = (r9_raw_feat(r, nd.feat) >= (int)nd.thr);
        else go_rhs = ((int)r.symtype == (int)nd.thr);
        node = go_rhs ? nd.rhs : nd.lhs;
    }
    return R6D_TREE[node].leaf;
}
inline int r9_leaf_id(const R6DRaw& r, int K) {
    int l = r9_leaf(r);
    if (l >= K) l = K - 1;
    return l;
}
} // namespace

bool g_r9_tree_ema = false;
void learned_set_r9_tree_ema(bool v) { g_r9_tree_ema = v; }

// Sample sink (probe tooling, default off; see learned_ctx.h).
namespace {
bool g_sink_on = false;
int g_sink_stride = 1;
uint64_t g_sink_counter = 0;
std::vector<std::array<uint8_t, 16>>* g_sink_buf = nullptr;
} // namespace
void learned_sample_sink_begin(int stride) {
    g_sink_buf = new std::vector<std::array<uint8_t, 16>>();
    g_sink_stride = stride > 0 ? stride : 1;
    g_sink_counter = 0;
    g_sink_on = true;
}
void learned_sample_sink_end(std::vector<std::array<uint8_t, 16>>& out) {
    g_sink_on = false;
    out = std::move(*g_sink_buf);
    delete g_sink_buf;
    g_sink_buf = nullptr;
}
bool learned_sample_sink_active() { return g_sink_on; }
void learned_sample_sink_record(const LCFeat& f, uint8_t bit) {
    if ((g_sink_counter++ % (uint64_t)g_sink_stride) != 0) return;
    std::array<uint8_t, 16> rec = {f.symtype, f.orient, f.parent_sig, f.fc,
                                  f.dg, f.nbsig, f.nmag, f.pmag, f.ownmag,
                                  f.ppos, f.lc_mag, f.lc_sig, f.level,
                                  f.sib_mag, f.pplag, bit};
    g_sink_buf->push_back(rec);
}


namespace {
constexpr int LF = 15;  // R6-A: 13 base + sib_mag (F13) + pplag (F14)
constexpr int LH1 = 64; // R6-A: wider first hidden layer
constexpr int LH2 = 32; // R6-A: wider second hidden layer

// Baked by `prism train-learned`. Default (pre-training) values are neutral.
#include "learned_ctx_data.inc"
// Second baked weight set (fine-tuned on production-walk samples, see
// learned_ctx_data2.inc header); selected by learned_set_mlp_set(1).
#include "learned_ctx_data2.inc"
// Third baked weight set (fine-tuned from set 1 on lc-populated
// production-walk samples, see learned_ctx_data3.inc header); selected by
// learned_set_mlp_set(2).
#include "learned_ctx_data3.inc"

inline float sigmoidf(float x) { return 1.0f / (1.0f + std::exp(-x)); }
} // namespace

const float kLearnedBlend = LBlend;

namespace {
float g_blend = LBlend; // runtime-overridable mirror of LBlend
// Runtime-overridable MLP-prior pseudocount. Default kept consistent with
// LearnedModel::K_PSEUDO (X3b cleanup of the 32-vs-64 inconsistency).
float g_pseudo = LearnedModel::K_PSEUDO;
// Runtime-overridable EMA adaptation shift. Default is the historical
// LearnedModel::EMA_SHIFT (5), so streams are byte-identical to before.
int g_ema_shift = LearnedModel::EMA_SHIFT;
int g_ema_num = 0; // 0 = derive rate numerator from g_ema_shift (legacy)
int g_coarse_wq = 0;   // coarse-mix weight numerator over 256 (0 = off)
int g_coarse_num = 0;  // 0 = follow the fine EMA rate
int g_coarse_key = 0;  // coarse context variant (0/1/2)
int g_coarse_wq_sym[3] = {-1, -1, -1}; // per-symtype override, -1 = follow base
int g_coarse_num_sym[3] = {-1, -1, -1}; // per-symtype rate override, -1 = follow base
int g_coarse_gate = 0; // count-gate pseudocount K (0 = off)
int g_ema_num_sym[3] = {-1, -1, -1}; // per-symtype fine EMA rate override
float g_pseudo_sym[3] = {-1.0f, -1.0f, -1.0f}; // per-symtype pseudocount override
float g_blend_sym[3] = {-999.0f, -999.0f, -999.0f}; // per-symtype blend override (-999 = follow global; negative values are real probes)
int g_mlp_set = 0; // 0 = historical baked weights; 1 = second baked set
int g_stretch_q8 = 256; // global probability stretch around 0.5 (256 = neutral)
int g_fine_pmag = 0; // fine-context parent-magnitude split mode (0 = off; see header)
int g_lc_mlp = 1;    // 1 = lc_mag/lc_sig feed the MLP prior (historical); 0 = zeroed in the MLP forward only
}

float learned_blend() { return g_blend; }
void learned_set_blend(float v) { g_blend = v; }
float learned_pseudo() { return g_pseudo; }
void learned_set_pseudo(float v) { g_pseudo = v; }
int learned_ema_shift() { return g_ema_shift; }
void learned_set_ema_shift(int v) { g_ema_shift = v; g_ema_num = 0; }
int learned_ema_num() { return g_ema_num; }
void learned_set_ema_num(int v) { g_ema_num = v; }
int learned_coarse_wq() { return g_coarse_wq; }
void learned_set_coarse_wq(int v) { g_coarse_wq = v; }
int learned_coarse_num() { return g_coarse_num; }
void learned_set_coarse_num(int v) { g_coarse_num = v; }
int learned_coarse_key() { return g_coarse_key; }
void learned_set_coarse_key(int v) { g_coarse_key = v; }
int learned_coarse_wq_sym(int sym) {
    return (sym >= 0 && sym < 3) ? g_coarse_wq_sym[sym] : -1;
}
void learned_set_coarse_wq_sym(int sym, int v) {
    if (sym >= 0 && sym < 3) g_coarse_wq_sym[sym] = v;
}
int learned_coarse_wq_for_sym(int sym) {
    int s = learned_coarse_wq_sym(sym);
    return s >= 0 ? s : g_coarse_wq;
}
int learned_coarse_num_sym(int sym) {
    return (sym >= 0 && sym < 3) ? g_coarse_num_sym[sym] : -1;
}
void learned_set_coarse_num_sym(int sym, int v) {
    if (sym >= 0 && sym < 3) g_coarse_num_sym[sym] = v;
}
int learned_coarse_num_for_sym(int sym) {
    int s = learned_coarse_num_sym(sym);
    return s >= 0 ? s : -1;
}
bool learned_coarse_active() {
    if (g_coarse_wq > 0) return true;
    return g_coarse_wq_sym[0] > 0 || g_coarse_wq_sym[1] > 0 ||
           g_coarse_wq_sym[2] > 0;
}
int learned_coarse_gate() { return g_coarse_gate; }
void learned_set_coarse_gate(int v) { g_coarse_gate = v; }
int learned_ema_num_sym(int sym) {
    return (sym >= 0 && sym < 3) ? g_ema_num_sym[sym] : -1;
}
void learned_set_ema_num_sym(int sym, int v) {
    if (sym >= 0 && sym < 3) g_ema_num_sym[sym] = v;
}
int learned_ema_num_for_sym(int sym) {
    return learned_ema_num_sym(sym);
}
float learned_pseudo_sym(int sym) {
    return (sym >= 0 && sym < 3) ? g_pseudo_sym[sym] : -1.0f;
}
void learned_set_pseudo_sym(int sym, float v) {
    if (sym >= 0 && sym < 3) g_pseudo_sym[sym] = v;
}
float learned_pseudo_for_sym(int sym) {
    float s = learned_pseudo_sym(sym);
    return s >= 0.0f ? s : learned_pseudo();
}
float learned_blend_sym(int sym) {
    return (sym >= 0 && sym < 3) ? g_blend_sym[sym] : -999.0f;
}
void learned_set_blend_sym(int sym, float v) {
    if (sym >= 0 && sym < 3) g_blend_sym[sym] = v;
}
float learned_blend_for_sym(int sym) {
    float s = learned_blend_sym(sym);
    return s > -100.0f ? s : learned_blend();
}
int learned_mlp_set() { return g_mlp_set; }
void learned_set_mlp_set(int v) { g_mlp_set = (v >= 0 && v <= 2) ? v : 0; }
int learned_stretch_q8() { return g_stretch_q8; }
void learned_set_stretch_q8(int v) { g_stretch_q8 = v; }
int learned_fine_pmag() { return g_fine_pmag; }
void learned_set_fine_pmag(int v) { g_fine_pmag = v; }
int learned_lc_mlp() { return g_lc_mlp; }
void learned_set_lc_mlp(int v) { g_lc_mlp = (v == 0) ? 0 : 1; }

// R9 predict overload. INTENTIONAL: returns a PURE EMA with no MLP prior (see
// the documentation note on LearnedModel::predict(f, r) in learned_ctx.h). R9
// isolates the context-granularity effect (coarse 1024-leaf tree cluster vs the
// fine 1.84M-entry MLP-blended EMA), so the overload deliberately drops the MLP
// blend that the fine-context path uses. The diagnosis below is read against
// that known design choice, not as blended-vs-blended.
uint16_t LearnedModel::predict(const LCFeat& f, const R6DRaw& r) const {
    if (g_r9_tree_ema) {
        int leaf = r9_leaf_id(r, (int)R6D_K);
        uint32_t c = (uint32_t)leaf * 3u + (uint32_t)(f.symtype % 3);
        uint16_t p = ema_[c];
        if (p < 1) p = 1;
        if (p > M - 1) p = (uint16_t)(M - 1);
        return p;
    }
    return predict(f);
}

void LearnedModel::update(const LCFeat& f, const R6DRaw& r, uint8_t bit) {
    if (g_r9_tree_ema) {
        int leaf = r9_leaf_id(r, (int)R6D_K);
        uint32_t c = (uint32_t)leaf * 3u + (uint32_t)(f.symtype % 3);
        uint16_t& p0 = ema_[c];
        const int num = learned_ema_rate_num();
        if (bit == 0)
            p0 += (uint16_t)(((uint32_t)(M - p0) * (uint32_t)num) >> 7);
        else
            p0 -= (uint16_t)(((uint32_t)p0 * (uint32_t)num) >> 7);
        if (p0 < 1) p0 = 1;
        if (p0 > M - 1) p0 = (uint16_t)(M - 1);
        if (count_[c] < 0xFFFFu) ++count_[c];
        return;
    }
    update(f, bit);
}

void learned_norm(const LCFeat& f, float out[LF]) {
    out[0] = f.symtype / 2.0f;
    out[1] = f.orient / 3.0f;
    out[2] = f.parent_sig ? 1.0f : 0.0f;
    out[3] = f.fc / 4.0f;
    out[4] = f.dg / 4.0f;
    out[5] = f.nbsig / 8.0f;
    out[6] = f.nmag / 7.0f;
    out[7] = f.pmag / 7.0f;
    out[8] = f.ownmag / 7.0f;
    out[9] = f.ppos / 7.0f;
    out[10] = f.lc_mag / 7.0f;
    out[11] = f.lc_sig ? 1.0f : 0.0f;
    out[12] = f.level / 5.0f;
    // R6-A F7: sibling-orientation magnitude (HL<->LH correlation).
    out[13] = f.sib_mag / 7.0f;
    // R6-A F8: parent-child bitplane lag (autocorrelation).
    out[14] = f.pplag / 7.0f;
}

namespace {
// Set-aware forward pass. Set 0 is the historical baked weights and clamp
// (byte-identical to the pre-set-selection code); set 1 is the second baked
// set with the wider [0.001, 0.999] clamp its fine-tuning was evaluated at.
float learned_predict_p1_set(const LCFeat& f, int set) {
    float x[LF];
    if (g_lc_mlp == 0) {
        // Zero the lc fields for the MLP forward only (the fine EMA
        // context still keys on the true values); see learned_ctx.h.
        LCFeat fz = f;
        fz.lc_mag = 0;
        fz.lc_sig = 0;
        learned_norm(fz, x);
    } else {
        learned_norm(f, x);
    }
    const float (*W1)[LF] = (set == 2) ? LW1_3 : ((set == 1) ? LW12 : LW1);
    const float* B1 = (set == 2) ? Lb1_3 : ((set == 1) ? Lb1_2 : Lb1);
    const float (*W2)[LH1] = (set == 2) ? LW2_3 : ((set == 1) ? LW22 : LW2);
    const float* B2 = (set == 2) ? Lb2_3 : ((set == 1) ? Lb2_2 : Lb2);
    const float* W3 = (set == 2) ? LW3_3 : ((set == 1) ? LW3_2 : LW3);
    const float B3 = (set == 2) ? Lb3_3 : ((set == 1) ? Lb3_2 : Lb3);
    float h1[LH1];
    for (int j = 0; j < LH1; ++j) {
        float acc = B1[j];
        for (int i = 0; i < LF; ++i) acc += W1[j][i] * x[i];
        h1[j] = acc > 0.0f ? acc : 0.0f;
    }
    float h2[LH2];
    for (int j = 0; j < LH2; ++j) {
        float acc = B2[j];
        for (int i = 0; i < LH1; ++i) acc += W2[j][i] * h1[i];
        h2[j] = acc > 0.0f ? acc : 0.0f;
    }
    float acc = B3;
    for (int j = 0; j < LH2; ++j) acc += W3[j] * h2[j];
    float p = sigmoidf(acc);
    const float lo = (set == 0) ? 0.02f : 0.001f;
    if (p < lo) p = lo;
    if (p > 1.0f - lo) p = 1.0f - lo;
    return p;
}
} // namespace

float learned_predict_p1(const LCFeat& f) {
    return learned_predict_p1_set(f, g_mlp_set);
}

uint16_t learned_predict_p0(const LCFeat& f) {
    // Byte-identical memoisation: the MLP prior is a pure function of the
    // quantised LCFeat (15 small-integer fields), and the same feature
    // vectors recur heavily across symbols, planes and trial encodes in one
    // process. Pack fields in range into a 64-bit key (37 bits used);
    // out-of-range features (direct unit-test calls) bypass the cache.
    bool in_range = f.symtype <= 2 && f.orient <= 3 && f.parent_sig <= 1 &&
                    f.fc <= 4 && f.dg <= 4 && f.nbsig <= 8 && f.nmag <= 7 &&
                    f.pmag <= 7 && f.ownmag <= 7 && f.ppos <= 7 &&
                    f.lc_mag <= 7 && f.lc_sig <= 1 && f.level <= 5 &&
                    f.sib_mag <= 7 && f.pplag <= 7;
    uint64_t key = 0;
    if (in_range) {
        key = (uint64_t)f.symtype;
        key = key * 4 + f.orient;
        key = key * 2 + f.parent_sig;
        key = key * 5 + f.fc;
        key = key * 5 + f.dg;
        key = key * 9 + f.nbsig;
        key = key * 8 + f.nmag;
        key = key * 8 + f.pmag;
        key = key * 8 + f.ownmag;
        key = key * 8 + f.ppos;
        key = key * 8 + f.lc_mag;
        key = key * 2 + f.lc_sig;
        key = key * 6 + f.level;
        key = key * 8 + f.sib_mag;
        key = key * 8 + f.pplag;
        key = key * 4 + (uint64_t)g_mlp_set;
        key = key * 2 + (uint64_t)(g_lc_mlp == 0 ? 1 : 0);
        static thread_local std::unordered_map<uint64_t, uint16_t> cache;
        if (cache.empty()) cache.reserve(1u << 20);
        auto it = cache.find(key);
        if (it != cache.end()) return it->second;
        float p1 = learned_predict_p1(f);
        int p0 = (int)((1.0f - p1) * (float)(1u << 16) + 0.5f);
        if (p0 < 1) p0 = 1;
        if (p0 > (int)(1u << 16) - 1) p0 = (int)(1u << 16) - 1;
        uint16_t out = (uint16_t)p0;
        cache.emplace(key, out);
        return out;
    }
    float p1 = learned_predict_p1(f);
    int p0 = (int)((1.0f - p1) * (float)(1u << 16) + 0.5f);
    if (p0 < 1) p0 = 1;
    if (p0 > (int)(1u << 16) - 1) p0 = (int)(1u << 16) - 1;
    return (uint16_t)p0;
}

} // namespace prism::codec
