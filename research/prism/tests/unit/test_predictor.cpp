// X6a (Route 4 / L1) unit tests: learned coefficient predictor + residual path.
//
// Rails:
//   VB-X-RESIDUAL-ROUNDTRIP    - decode(encode_residual(x)) == x byte-exact (I31)
//   VB-X-PREDICTOR-DETERMINISM - encode (reads true c) and decode (reads recon)
//                                compute the identical c_hat for every coefficient
//   VB-X-NET-AUDIT-RESIDUAL    - residual frame reports NET = payload + header with
//                                RESIDUAL_FLAG set, zero predictor bytes transmitted

#include <gtest/gtest.h>
#include "prism/types.h"
#include "prism/codec/wavelet.h"
#include "prism/codec/wavelet_container.h"
#include "prism/codec/color.h"
#include "prism/codec/predictor.h"
#include "prism/codec/learned_ctx.h"
#include "prism/codec/bitplane.h"
#include <random>
#include <vector>

using namespace prism;
using namespace prism::codec;

namespace {

Raster make_raster(uint32_t w, uint32_t h, uint8_t ch, uint8_t bd, std::mt19937& rng) {
    Raster r(w, h, (Channels)ch, bd == 8 ? BitDepth::BD8 : BitDepth::BD16);
    uint32_t maxv = bd == 8 ? 255u : 65535u;
    for (auto& pl : r.planes)
        for (auto& v : pl) v = (uint16_t)(rng() % (maxv + 1));
    return r;
}

// Build the residual field r = c - c_hat for a lifted subband set, mirroring the
// encode pre-pass exactly.
std::vector<Subband> build_residuals(const std::vector<Subband>& subs, const CoefficientPredictor& pred) {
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
    return R;
}

// Reconstruct c = c_hat + r from the residual field, mirroring the decode
// post-pass exactly (recon starts at zero and is filled causally).
std::vector<Subband> reconstruct_from_residual(const std::vector<Subband>& R, const CoefficientPredictor& pred) {
    std::vector<int> order, parent, sib1, sib2;
    CoefficientPredictor::build_topology(R, order, parent, sib1, sib2);
    std::vector<std::vector<int32_t>> recon(R.size());
    for (size_t si = 0; si < R.size(); ++si) recon[si].assign(R[si].coeffs.size(), 0);
    std::vector<Subband> out(R.size());
    for (size_t si = 0; si < R.size(); ++si) {
        out[si].orient = R[si].orient; out[si].level = R[si].level;
        out[si].w = R[si].w; out[si].h = R[si].h;
        out[si].coeffs.assign(R[si].coeffs.size(), 0);
    }
    for (int si : order) {
        const Subband& s = R[si];
        for (int y = 0; y < s.h; ++y)
            for (int x = 0; x < s.w; ++x) {
                int32_t c_hat = pred.predict(recon, out, parent, sib1, sib2, si, x, y);
                int32_t r = s.coeffs[(size_t)y * s.w + x];
                recon[si][(size_t)y * s.w + x] = c_hat + r;
                out[si].coeffs[(size_t)y * s.w + x] = c_hat + r;
            }
    }
    return out;
}

} // namespace

// VB-X-RESIDUAL-ROUNDTRIP: full FRAME-WAVELET-RESIDUAL pipeline is byte-exact.
TEST(X6Predictor, ResidualRoundtrip) {
    std::mt19937 rng(20260829);
    WaveletFilter filters[] = {WaveletFilter::Haar, WaveletFilter::LeGall53,
                               WaveletFilter::Reversible97};
    for (auto f : filters) {
        for (int levels = 1; levels <= 5; ++levels) {
            Raster r = make_raster(48, 48, 3, 8, rng);
            size_t net = 0;
            auto bytes = frame_wavelet_encode_residual(r, f, levels, net);
            Raster dec = frame_wavelet_decode(bytes);
            EXPECT_EQ(dec, r) << "filter " << (int)f << " levels " << levels;
        }
    }
}

// Colour-selected residual frame (effort>=3 mux candidate): a non-default
// reversible colour transform (ROT_GBR) round-trips pixel-exact through the
// generic invert_color decode, and the choice is signalled in the envelope
// ct byte (hdr.color_id) at zero transmitted cost. The default YCoCgR path
// is covered by ResidualRoundtrip above.
TEST(X6Predictor, ResidualRoundtripRotGbr) {
    std::mt19937 rng(4242);
    for (int levels = 1; levels <= 5; ++levels) {
        Raster r = make_raster(48, 48, 3, 8, rng);
        size_t net = 0;
        auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, levels, net,
                                                   ColorTransform::ROT_GBR);
        EXPECT_EQ(bytes.size(), net);
        WaveletFrame frame = wavelet_container_decode(bytes);
        EXPECT_EQ((int)frame.hdr.color_id, (int)ColorTransform::ROT_GBR);
        Raster dec = frame_wavelet_decode(bytes);
        EXPECT_EQ(dec, r) << "levels " << levels;
    }
    // BD16 ignores the colour argument (biased transforms overflow u16) and
    // still round-trips.
    Raster r16 = make_raster(40, 40, 3, 16, rng);
    size_t net = 0;
    auto bytes = frame_wavelet_encode_residual(r16, WaveletFilter::LeGall53, 4, net,
                                               ColorTransform::ROT_GBR);
    Raster dec = frame_wavelet_decode(bytes);
    EXPECT_EQ(dec, r16);
}

// Remaining D4c rotation candidates in the effort>=3 mux (ROT_GRB, ROT_RBG,
// ROT_BRG, ROT_LOCO): each must round-trip pixel-exact through the generic
// invert_color decode and signal itself in the envelope ct byte, exactly
// like ROT_GBR above.
TEST(X6Predictor, ResidualRoundtripRotations) {
    std::mt19937 rng(20261219);
    const ColorTransform rots[] = {ColorTransform::ROT_GRB,
                                   ColorTransform::ROT_RBG,
                                   ColorTransform::ROT_BRG,
                                   ColorTransform::ROT_LOCO};
    for (ColorTransform ct : rots) {
        Raster r = make_raster(48, 40, 3, 8, rng);
        size_t net = 0;
        auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3,
                                                   net, ct);
        EXPECT_EQ(bytes.size(), net);
        WaveletFrame frame = wavelet_container_decode(bytes);
        EXPECT_EQ(frame.hdr.color_id, (uint8_t)ct);
        Raster dec = frame_wavelet_decode(bytes);
        EXPECT_EQ(dec, r) << "color " << (int)ct;
    }
}

// Finest-level chroma LH per-plane proxy exception: forced-residual mode
// (lh5_mode=2) must signal MIX_LH5_PROXY_FLAG with both chroma plane bits
// set and still round-trip pixel-exact; forced-direct (lh5_mode=1) must
// reproduce the legacy v2 stream shape (flag clear).
TEST(X6Predictor, ResidualRoundtripLh5Proxy) {
    std::mt19937 rng(777);
    Raster r = make_raster(64, 48, 3, 8, rng);
    size_t net = 0;
    auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                               ColorTransform::YCoCgR, 2);
    EXPECT_EQ(bytes.size(), net);
    WaveletFrame frame = wavelet_container_decode(bytes);
    EXPECT_NE(frame.hdr.residual_mode & MIX_LH5_PROXY_FLAG, 0u);
    EXPECT_EQ(frame.hdr.mix_lh5_mask & 0x6u, 0x6u); // planes 1 and 2
    Raster dec = frame_wavelet_decode(bytes);
    EXPECT_EQ(dec, r);
    // Proxy mode (the production default) round-trips regardless of choice.
    auto pbytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net);
    Raster pdec = frame_wavelet_decode(pbytes);
    EXPECT_EQ(pdec, r);
    // Forced direct: legacy stream, flag clear, pixel-exact.
    auto dbytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                                ColorTransform::YCoCgR, 1);
    WaveletFrame dframe = wavelet_container_decode(dbytes);
    EXPECT_EQ(dframe.hdr.residual_mode & MIX_LH5_PROXY_FLAG, 0u);
    Raster ddec = frame_wavelet_decode(dbytes);
    EXPECT_EQ(ddec, r);
}

// Per-cell proxy mask (mix_mode): proxy-all and late-level modes must signal
// MIX_PROXY_ALL_FLAG with a ceil(nsub/8)-byte mask and round-trip
// pixel-exact; explicit legacy mode (mix_mode=0) must keep the flag clear
// so pre-existing streams decode exactly as before. The production default
// (mix_mode=6) also round-trips through the same mask path.
TEST(X6Predictor, ResidualRoundtripProxyAll) {
    std::mt19937 rng(31415);
    Raster r = make_raster(64, 48, 3, 8, rng);
    size_t net = 0;
    for (int mix_mode : {1, 3}) {
        auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                                   ColorTransform::YCoCgR, 0, mix_mode);
        EXPECT_EQ(bytes.size(), net);
        WaveletFrame frame = wavelet_container_decode(bytes);
        EXPECT_NE(frame.hdr.residual_mode & MIX_PROXY_ALL_FLAG, 0u);
        size_t nsub = frame.hdr.orient.size();
        EXPECT_EQ(frame.hdr.mix_all_mask.size(), (nsub + 7) / 8);
        Raster dec = frame_wavelet_decode(bytes);
        EXPECT_EQ(dec, r) << "mix_mode " << mix_mode;
    }
    auto lbytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                                ColorTransform::YCoCgR, 0, 0);
    WaveletFrame lframe = wavelet_container_decode(lbytes);
    EXPECT_EQ(lframe.hdr.residual_mode & MIX_PROXY_ALL_FLAG, 0u);
    Raster ldec = frame_wavelet_decode(lbytes);
    EXPECT_EQ(ldec, r);
    // Production default (mix_mode=6): flag set, still pixel-exact.
    auto pbytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net);
    WaveletFrame pframe = wavelet_container_decode(pbytes);
    EXPECT_NE(pframe.hdr.residual_mode & MIX_PROXY_ALL_FLAG, 0u);
    Raster pdec = frame_wavelet_decode(pbytes);
    EXPECT_EQ(pdec, r);
}

// LEARNED_EMA_FLAG: an explicit EMA-shift trial stream (shift 6) signals
// the shift in one header byte, round-trips pixel-exact, and neither the
// encode nor the decode leaks the trial shift into the process-global
// LearnedModel setting; the legacy code-0 stream keeps the flag clear.
TEST(X6Predictor, ResidualRoundtripLearnedEma) {
    std::mt19937 rng(60606);
    Raster r = make_raster(64, 48, 3, 8, rng);
    const int legacy_shift = learned_ema_shift();
    size_t net = 0;
    auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                               ColorTransform::YCoCgR, 0, 6, (uint8_t)6);
    EXPECT_EQ(bytes.size(), net);
    EXPECT_EQ(learned_ema_shift(), legacy_shift);
    WaveletFrame frame = wavelet_container_decode(bytes);
    EXPECT_NE(frame.hdr.residual_mode & LEARNED_EMA_FLAG, 0u);
    EXPECT_EQ((int)frame.hdr.learned_ema_shift_code, 6);
    Raster dec = frame_wavelet_decode(bytes);
    EXPECT_EQ(dec, r);
    EXPECT_EQ(learned_ema_shift(), legacy_shift);
    // Legacy code-0 stream: flag clear, still pixel-exact.
    auto lbytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net);
    WaveletFrame lframe = wavelet_container_decode(lbytes);
    EXPECT_EQ(lframe.hdr.residual_mode & LEARNED_EMA_FLAG, 0u);
    Raster ldec = frame_wavelet_decode(lbytes);
    EXPECT_EQ(ldec, r);
}

// LEARNED_EMA_FLAG codes >= 32: fractional EMA rate (num 3 = 3/128, pseudo
// 64), shift-6 rate with pseudo 96, rate 3/128 with pseudo 44, the two
// blend-0.02 codes, the two integer coarse-mix codes, the
// per-symtype-sign-weight coarse code, the per-symtype coarse-rate
// code, the per-symtype fine-pseudocount codes, and the gated
// significance-pseudocount codes signal in the same
// header byte, round-trip pixel-exact, and leak no LearnedModel setting
// (shift, rate numerator, pseudocount, blend, coarse mix, or per-symtype
// fine overrides) into the process globals.
TEST(X6Predictor, ResidualRoundtripLearnedCode) {
    std::mt19937 rng(70707);
    Raster r = make_raster(64, 48, 3, 8, rng);
    const int legacy_shift = learned_ema_shift();
    const int legacy_num = learned_ema_num();
    const float legacy_pseudo = learned_pseudo();
    const float legacy_blend = learned_blend();
    const int legacy_coarse_wq = learned_coarse_wq();
    const int legacy_coarse_num = learned_coarse_num();
    const int legacy_coarse_key = learned_coarse_key();
    const int legacy_coarse_wq_sym1 = learned_coarse_wq_sym(1);
    const int legacy_coarse_num_sym0 = learned_coarse_num_sym(0);
    const int legacy_coarse_num_sym1 = learned_coarse_num_sym(1);
    const int legacy_coarse_num_sym2 = learned_coarse_num_sym(2);
    const int legacy_coarse_gate = learned_coarse_gate();
    const int legacy_ema_num_sym1 = learned_ema_num_sym(1);
    const float legacy_pseudo_sym1 = learned_pseudo_sym(1);
    const float legacy_pseudo_sym2 = learned_pseudo_sym(2);
    const float legacy_blend_sym1 = learned_blend_sym(1);
    const int legacy_mlp_set = learned_mlp_set();
    const int legacy_fine_pmag = learned_fine_pmag();
    const int legacy_lc_mlp = learned_lc_mlp();
    size_t net = 0;
    const uint8_t codes[] = {LEARNED_CODE_NUM3_P64, LEARNED_CODE_S6_P96,
                             LEARNED_CODE_NUM3_P44, LEARNED_CODE_S6_P64_B02,
                             LEARNED_CODE_S6_P96_B02,
                             LEARNED_CODE_R2_P64_C57_12,
                             LEARNED_CODE_R2_P96_C51_16,
                             LEARNED_CODE_R2_P96_C57_10_S90,
                             LEARNED_CODE_R2_P160_C51_SYMRATES,
                             LEARNED_CODE_R2_P160_C51_SYMPSEUDO,
                             LEARNED_CODE_R2_P160_C51_SYMPSEUDO_R3,
                             LEARNED_CODE_R2_P192_C51_SYMPSEUDO_R3_G8,
                             LEARNED_CODE_R2_P192_C51_SYMPSEUDO_R3_G8_CS8,
                             LEARNED_CODE_R2_P256_C51_SYMPSEUDO_R3_G8,
                             LEARNED_CODE_R2_P192_C80_SYMPSEUDO_R3_G8_PM13_CS3_CN2,
                             LEARNED_CODE_R2_P192_C80_SYMPSEUDO_R3_G8_PM13_CS3_CN2_MLP2,
                             LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM13_CS6_CN2_MLP2,
                             LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM2,
                             LEARNED_CODE_R2_P384_C57_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM12,
                             LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM63_BL18,
                             LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL18,
                             LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL12,
                             LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP3_FPM83_BL18_LC1};
    for (uint8_t code : codes) {
        auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                                   ColorTransform::YCoCgR, 0, 6, code);
        EXPECT_EQ(bytes.size(), net);
        EXPECT_EQ(learned_ema_shift(), legacy_shift);
        EXPECT_EQ(learned_ema_num(), legacy_num);
        EXPECT_EQ(learned_pseudo(), legacy_pseudo);
        EXPECT_EQ(learned_blend(), legacy_blend);
        EXPECT_EQ(learned_coarse_wq(), legacy_coarse_wq);
        EXPECT_EQ(learned_coarse_num(), legacy_coarse_num);
        EXPECT_EQ(learned_coarse_key(), legacy_coarse_key);
        EXPECT_EQ(learned_coarse_wq_sym(1), legacy_coarse_wq_sym1);
        EXPECT_EQ(learned_coarse_num_sym(0), legacy_coarse_num_sym0);
        EXPECT_EQ(learned_coarse_num_sym(1), legacy_coarse_num_sym1);
        EXPECT_EQ(learned_coarse_num_sym(2), legacy_coarse_num_sym2);
        EXPECT_EQ(learned_coarse_gate(), legacy_coarse_gate);
        EXPECT_EQ(learned_ema_num_sym(1), legacy_ema_num_sym1);
        EXPECT_EQ(learned_pseudo_sym(1), legacy_pseudo_sym1);
        EXPECT_EQ(learned_pseudo_sym(2), legacy_pseudo_sym2);
        EXPECT_EQ(learned_blend_sym(1), legacy_blend_sym1);
        EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
        EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
        EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
        WaveletFrame frame = wavelet_container_decode(bytes);
        EXPECT_NE(frame.hdr.residual_mode & LEARNED_EMA_FLAG, 0u);
        EXPECT_EQ((int)frame.hdr.learned_ema_shift_code, (int)code);
        Raster dec = frame_wavelet_decode(bytes);
        EXPECT_EQ(dec, r);
        EXPECT_EQ(learned_ema_shift(), legacy_shift);
        EXPECT_EQ(learned_ema_num(), legacy_num);
        EXPECT_EQ(learned_pseudo(), legacy_pseudo);
        EXPECT_EQ(learned_blend(), legacy_blend);
        EXPECT_EQ(learned_coarse_wq(), legacy_coarse_wq);
        EXPECT_EQ(learned_coarse_num(), legacy_coarse_num);
        EXPECT_EQ(learned_coarse_key(), legacy_coarse_key);
        EXPECT_EQ(learned_coarse_wq_sym(1), legacy_coarse_wq_sym1);
        EXPECT_EQ(learned_coarse_num_sym(0), legacy_coarse_num_sym0);
        EXPECT_EQ(learned_coarse_num_sym(1), legacy_coarse_num_sym1);
        EXPECT_EQ(learned_coarse_num_sym(2), legacy_coarse_num_sym2);
        EXPECT_EQ(learned_coarse_gate(), legacy_coarse_gate);
        EXPECT_EQ(learned_ema_num_sym(1), legacy_ema_num_sym1);
        EXPECT_EQ(learned_pseudo_sym(1), legacy_pseudo_sym1);
        EXPECT_EQ(learned_pseudo_sym(2), legacy_pseudo_sym2);
        EXPECT_EQ(learned_blend_sym(1), legacy_blend_sym1);
        EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
        EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
        EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
    }
    // Interleave: a coarse-mix stream must still decode pixel-exact after an
    // unrelated code has run in between (the guard must not let coarse
    // settings leak across encodes/decodes in one process).
    auto coarse = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                                ColorTransform::YCoCgR, 0, 6,
                                                LEARNED_CODE_R2_P64_C57_12);
    auto plain = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                               ColorTransform::YCoCgR, 0, 6,
                                               LEARNED_CODE_S6_P64_B02);
    auto sympseudo = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net,
                                                   ColorTransform::YCoCgR, 0, 6,
                                                   LEARNED_CODE_R2_P160_C51_SYMPSEUDO);
    EXPECT_EQ(frame_wavelet_decode(coarse), r);
    EXPECT_EQ(frame_wavelet_decode(plain), r);
    EXPECT_EQ(frame_wavelet_decode(sympseudo), r);
    EXPECT_EQ(frame_wavelet_decode(coarse), r);
    // Interleave: the second-MLP-set stream (code 246) must decode
    // pixel-exact after other codes ran, and vice versa (the guard must
    // restore the MLP weight-set selection on every path).
    auto mlp2 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P192_C80_SYMPSEUDO_R3_G8_PM13_CS3_CN2_MLP2);
    EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
    EXPECT_EQ(frame_wavelet_decode(mlp2), r);
    EXPECT_EQ(frame_wavelet_decode(coarse), r);
    EXPECT_EQ(frame_wavelet_decode(mlp2), r);
    EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
    // Interleave: the fine parent-magnitude split stream (code 248) must
    // decode pixel-exact after other codes ran, and vice versa (the guard
    // must restore the fine-context split selection on every path).
    auto fpm2 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P384_C64_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM2);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    EXPECT_EQ(frame_wavelet_decode(fpm2), r);
    EXPECT_EQ(frame_wavelet_decode(mlp2), r);
    EXPECT_EQ(frame_wavelet_decode(fpm2), r);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    // Interleave: the fine sibling-magnitude split stream (code 249) must
    // decode pixel-exact after other codes ran, and vice versa (the guard
    // must restore the mode-12 fine split selection on every path).
    auto sib2 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P384_C57_SYMPSEUDO_R3_G32_PM19_CS10_CN2_MLP2_FPM12);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    EXPECT_EQ(frame_wavelet_decode(sib2), r);
    EXPECT_EQ(frame_wavelet_decode(fpm2), r);
    EXPECT_EQ(frame_wavelet_decode(sib2), r);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    // Interleave: the coarsened fine-key stream (code 250, mode 63)
    // must decode pixel-exact after other codes ran, and vice versa
    // (the guard must restore the mode-63 fine key selection).
    auto coarse63 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM63_BL18);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    EXPECT_EQ(frame_wavelet_decode(coarse63), r);
    EXPECT_EQ(frame_wavelet_decode(sib2), r);
    EXPECT_EQ(frame_wavelet_decode(coarse63), r);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    // Interleave: the fine lc-split streams (codes 251/252,
    // mode 83 with lc zeroed in the MLP prior) must decode
    // pixel-exact after other codes ran, and vice versa
    // (the guard must restore the mode-83 selection and the
    // lc-mlp gate on every path).
    auto lc83 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL18);
    auto lc83b12 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP2_FPM83_BL12);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
    EXPECT_EQ(frame_wavelet_decode(lc83), r);
    EXPECT_EQ(frame_wavelet_decode(coarse63), r);
    EXPECT_EQ(frame_wavelet_decode(lc83b12), r);
    EXPECT_EQ(frame_wavelet_decode(lc83), r);
    EXPECT_EQ(learned_fine_pmag(), legacy_fine_pmag);
    EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
    // Interleave: the lc-fed third-MLP-set stream (code 253, set 2 with
    // lc features fed to the prior) must decode pixel-exact after the
    // lc-zeroed set-1 streams ran, and vice versa (the guard must
    // restore both the MLP set selection and the lc-mlp gate).
    auto lcset2 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP3_FPM83_BL18_LC1);
    EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
    EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
    EXPECT_EQ(frame_wavelet_decode(lcset2), r);
    EXPECT_EQ(frame_wavelet_decode(lc83), r);
    EXPECT_EQ(frame_wavelet_decode(lcset2), r);
    EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
    EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
}

TEST(X6Predictor, ResidualRoundtripBd16) {
    std::mt19937 rng(13);
    Raster r = make_raster(40, 40, 3, 16, rng);
    size_t net = 0;
    auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 4, net);
    Raster dec = frame_wavelet_decode(bytes);
    EXPECT_EQ(dec, r);
    // The lc-fed third-MLP-set code (253) must also round-trip at BD16
    // and on an odd-size BD8 raster (37x29), interleaved with a
    // lc-zeroed set-1 stream in the same process.
    const int legacy_mlp_set = learned_mlp_set();
    const int legacy_lc_mlp = learned_lc_mlp();
    auto bytes16 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 4, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP3_FPM83_BL18_LC1);
    EXPECT_EQ(learned_mlp_set(), legacy_mlp_set);
    EXPECT_EQ(learned_lc_mlp(), legacy_lc_mlp);
    EXPECT_EQ(frame_wavelet_decode(bytes16), r);
    Raster odd = make_raster(37, 29, 3, 8, rng);
    auto odd_bytes = frame_wavelet_encode_residual(
        odd, WaveletFilter::LeGall53, 3, net, ColorTransform::YCoCgR, 0, 6,
        LEARNED_CODE_R2_P512_C51_SYMPSEUDO_G32_PM19_CS10_CN2_MLP3_FPM83_BL18_LC1);
    EXPECT_EQ(frame_wavelet_decode(odd_bytes), odd);
    EXPECT_EQ(frame_wavelet_decode(bytes), r);
    EXPECT_EQ(frame_wavelet_decode(bytes16), r);
}

// VB-X-PREDICTOR-DETERMINISM: the encode pre-pass and decode post-pass agree on
// every coefficient, so the reconstructed c matches the original exactly even
// when exercised as two independent walks (I31).
TEST(X6Predictor, PredictorDeterminism) {
    std::mt19937 rng(8675309);
    CoefficientPredictor pred;
    WaveletLift lift;
    for (int trial = 0; trial < 8; ++trial) {
        Raster r = make_raster(33, 41, 3, 8, rng);
        Raster t = apply_color(r, ColorTransform::YCoCgR);
        WaveletParams p{WaveletFilter::LeGall53, 5};
        for (auto& pl : t.planes) {
            std::vector<int32_t> plane(pl.begin(), pl.end());
            auto subs = lift.forward(plane, t.w, t.h, p);
            auto R = build_residuals(subs, pred);
            auto rec = reconstruct_from_residual(R, pred);
            ASSERT_EQ(rec.size(), subs.size());
            for (size_t si = 0; si < subs.size(); ++si) {
                ASSERT_EQ(rec[si].coeffs.size(), subs[si].coeffs.size());
                for (size_t i = 0; i < subs[si].coeffs.size(); ++i)
                    EXPECT_EQ(rec[si].coeffs[i], subs[si].coeffs[i])
                        << "trial " << trial << " sub " << si << " i " << i;
            }
        }
    }
}

// Merged rANS (slim container v4): the residual frame emits one rANS stream
// per plane (all subbands concatenated in coding order) instead of one stream
// per subband, and the derivable header table (layout/sub_bytes/neutral scale
// codes) is omitted and reconstructed on decode. The per-symbol probabilities
// are identical, so merged coding must decode to the same coefficients while
// never exceeding the summed per-subband stream sizes (each eliminated stream
// saves its 4-byte flush). Pre-change (v3 and per-subband) streams keep
// decoding through the flag-clear path.
TEST(X6Predictor, MergedRansRoundtripAndSaving) {
    std::mt19937 rng(20261226);
    Raster r = make_raster(64, 48, 3, 8, rng);
    size_t net = 0;
    auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 3, net);
    EXPECT_EQ(bytes.size(), net);
    EXPECT_EQ((int)bytes[4], 4); // slim container v4 = merged rANS, derivable header
    WaveletFrame frame = wavelet_container_decode(bytes);
    EXPECT_TRUE(frame.hdr.merged_rans);
    // The omitted X6c scale codes reconstruct as all-neutral, and the layout
    // table is rebuilt (3 levels on 64x48: 3*3+1 subbands per plane).
    EXPECT_EQ(frame.hdr.subbands_per_plane, 10);
    ASSERT_EQ(frame.hdr.sub_scale_code.size(), frame.hdr.orient.size());
    for (uint8_t c : frame.hdr.sub_scale_code) EXPECT_EQ((int)c, 0);
    // Exactly one nonzero sub_bytes entry per plane (the merged stream).
    const size_t spp = frame.hdr.subbands_per_plane;
    for (uint8_t pi = 0; pi < frame.hdr.num_planes; ++pi) {
        int nonzero = 0;
        for (size_t k = 0; k < spp; ++k)
            if (frame.hdr.sub_bytes[(size_t)pi * spp + k] != 0) ++nonzero;
        EXPECT_EQ(nonzero, 1) << "plane " << (int)pi;
    }
    EXPECT_EQ(frame_wavelet_decode(bytes), r);

    // Odd dimensions and BD16 also round-trip through the merged path.
    Raster odd = make_raster(37, 29, 3, 8, rng);
    auto obytes = frame_wavelet_encode_residual(odd, WaveletFilter::LeGall53, 3, net);
    EXPECT_EQ((int)obytes[4], 4);
    EXPECT_EQ(frame_wavelet_decode(obytes), odd);
    Raster r16 = make_raster(40, 40, 3, 16, rng);
    auto b16 = frame_wavelet_encode_residual(r16, WaveletFilter::LeGall53, 4, net);
    EXPECT_EQ((int)b16[4], 4);
    EXPECT_EQ(frame_wavelet_decode(b16), r16);

    // Coder level: merged vs per-subband on the same subbands.
    WaveletLift lift;
    WaveletParams p{WaveletFilter::LeGall53, 3};
    Raster t = apply_color(r, ColorTransform::YCoCgR);
    std::vector<int32_t> plane(t.planes[0].begin(), t.planes[0].end());
    auto subs = lift.forward(plane, t.w, t.h, p);
    BitplaneCoder coder;
    auto unmerged = coder.encode(subs, 0, nullptr, nullptr, false);
    auto merged = coder.encode(subs, 0, nullptr, nullptr, true);
    size_t unmerged_total = 0, merged_total = 0;
    for (auto& s : unmerged.streams) unmerged_total += s.size();
    for (auto& s : merged.streams) merged_total += s.size();
    EXPECT_LT(merged_total, unmerged_total);
    auto dec_u = coder.decode(unmerged.streams, subs, unmerged.sub_maxbits,
                              unmerged.total_symbols);
    auto dec_m = coder.decode(merged.streams, subs, merged.sub_maxbits,
                              merged.total_symbols, nullptr, nullptr, true);
    ASSERT_EQ(dec_u.size(), subs.size());
    ASSERT_EQ(dec_m.size(), subs.size());
    for (size_t i = 0; i < subs.size(); ++i) {
        EXPECT_EQ(dec_u[i].coeffs, subs[i].coeffs) << "subband " << i;
        EXPECT_EQ(dec_m[i].coeffs, subs[i].coeffs) << "subband " << i;
    }

    // Legacy compatibility: the direct frame still writes per-subband streams
    // (flag clear) and decodes pixel-exact with the merged-aware decoder.
    auto dbytes = frame_wavelet_encode(r, WaveletFilter::LeGall53, 3, net);
    EXPECT_NE((int)dbytes[4], 4);
    EXPECT_EQ(frame_wavelet_decode(dbytes), r);
}

// Predictor weight set 1 (container v5): a residual frame coded with the
// second baked weight set signals version 5, reconstructs the slim layout
// like v4, and round-trips pixel-exact, including interleaved with set-0
// (v4) frames in one process. Set 0 keeps emitting v4 streams.
TEST(X6Predictor, ResidualRoundtripPredV2) {
    std::mt19937 rng(20261228);
    Raster r = make_raster(64, 48, 3, 8, rng);
    size_t net = 0;
    auto bytes2 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::ROT_GBR, 0, 6,
        LEARNED_CODE_R2_P192_C51_SYMPSEUDO_R3_G8_CS8, 1);
    EXPECT_EQ(bytes2.size(), net);
    EXPECT_EQ((int)bytes2[4], 5); // slim layout + predictor set 1
    WaveletFrame frame2 = wavelet_container_decode(bytes2);
    EXPECT_TRUE(frame2.hdr.pred_v2);
    EXPECT_TRUE(frame2.hdr.merged_rans);
    EXPECT_EQ(frame_wavelet_decode(bytes2), r);
    // Set 0 still writes v4 and decodes with the historical weights.
    auto bytes0 = frame_wavelet_encode_residual(
        r, WaveletFilter::LeGall53, 3, net, ColorTransform::ROT_GBR, 0, 6,
        LEARNED_CODE_R2_P192_C51_SYMPSEUDO_R3_G8_CS8, 0);
    EXPECT_EQ((int)bytes0[4], 4);
    WaveletFrame frame0 = wavelet_container_decode(bytes0);
    EXPECT_FALSE(frame0.hdr.pred_v2);
    EXPECT_EQ(frame_wavelet_decode(bytes0), r);
    // Interleave: set selection is per frame, never leaked across decodes.
    EXPECT_EQ(frame_wavelet_decode(bytes2), r);
    EXPECT_EQ(frame_wavelet_decode(bytes0), r);
    // Odd size through the v5 slim path.
    Raster odd = make_raster(37, 29, 3, 8, rng);
    auto obytes = frame_wavelet_encode_residual(
        odd, WaveletFilter::LeGall53, 3, net, ColorTransform::ROT_LOCO, 0, 6, 0, 1);
    EXPECT_EQ((int)obytes[4], 5);
    EXPECT_EQ(frame_wavelet_decode(obytes), odd);
    // BD16 through the v5 path (colour argument ignored, still set 1).
    Raster r16 = make_raster(40, 40, 3, 16, rng);
    auto b16 = frame_wavelet_encode_residual(
        r16, WaveletFilter::LeGall53, 4, net, ColorTransform::YCoCgR, 0, 6, 0, 1);
    EXPECT_EQ((int)b16[4], 5);
    EXPECT_EQ(frame_wavelet_decode(b16), r16);
}

// VB-X-NET-AUDIT-RESIDUAL: the residual frame sets RESIDUAL_FLAG, round-trips,
// and carries no predictor tables (the weights are baked constants).
TEST(X6Predictor, NetAuditResidual) {
    std::mt19937 rng(555);
    Raster r = make_raster(64, 64, 3, 8, rng);
    size_t net = 0;
    auto bytes = frame_wavelet_encode_residual(r, WaveletFilter::LeGall53, 5, net);
    WaveletFrame frame = wavelet_container_decode(bytes);
    EXPECT_EQ(frame.hdr.residual_mode & 1u, 1u);
    // NET equals the total stream length (payload + header + crc); no model tables.
    EXPECT_EQ(bytes.size(), net);
    Raster dec = frame_wavelet_decode(bytes);
    EXPECT_EQ(dec, r);
}
