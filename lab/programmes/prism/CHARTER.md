---
title: Prism
kind: research
status: active
priority: 1
goal: A from-scratch lossless image codec that matches or beats JPEG XL (cjxl -d0 -e9) on the Kodak-24 corpus.
workdir: research/prism
check: bash lab/programmes/prism/check.sh
bench: bash lab/programmes/prism/bench.sh
metric: mean per-sample bpp on Kodak-24 at --effort 3
direction: lower
baseline: 2.870
baseline_name: JPEG XL cjxl -d0 -e9
start:
tolerance: 0.0005
sessions_per_day: 2
site: research/prism/
---

Prism is a C++17 codec: reversible colour transform, optional multi-resolution
Squeeze, a predictor bank, an MA-tree context model, and context-modelled
binary arithmetic coding, in a CRC-checked container.

Reference points, per-sample bpp on Kodak-24:

| Codec | bpp |
|---|---|
| WebP lossless -m 6 | 3.166 |
| JPEG XL -d0 -e9 (target) | 2.870 |
| Prism, earlier lab record at effort 1 | 3.3737 |

The earlier record came from the previous lab's own reports. The harness
measures main itself before the first experiment and only accepts changes
that beat its own measurement.

What a session should consider, in rough order of expected value:

- Context modelling quality (better MA-tree properties and split search;
  self-correcting predictor weights in the style of JPEG XL's weighted
  predictor).
- Entropy coding (adaptive mixing of several context models, better
  probability adaptation rates).
- Colour transforms selected per image or per group.

Invariants: every image must round-trip bit-exactly (the harness checks each
one), the container stays CRC-checked, and encode time at effort 3 stays
under 30 seconds per Kodak image on a CI runner. The `src/cli/main.cpp`
probe routes are historical experiments; consolidating them is welcome when
it does not change the measured result.
