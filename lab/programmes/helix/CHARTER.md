---
title: Helix
kind: research
status: paused
priority: 3
goal: A from-scratch approximate nearest-neighbour engine (HNSW plus product quantisation) competitive with hnswlib on recall at fixed query throughput.
workdir: research/helix
check: cd research/helix && go vet ./... && go test ./...
sessions_per_day: 1
site: research/helix/
---

Paused until it has a harness benchmark. To activate it, add a `bench.sh` to
this folder that downloads a standard dataset (for example SIFT-1M or
GloVe-100 from ann-benchmarks), builds the index, and prints
`{"value": <recall@10 at 1,000 queries per second>}`, then set `bench`,
`metric`, `direction: higher`, `baseline` (hnswlib on the same runner), and
`status: active` above.

Known gap: the `opq` rotation is a single seeded random orthogonal matrix,
not the iterative OPQ optimisation, so it does not reduce distortion.
