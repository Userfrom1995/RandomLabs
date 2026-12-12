# Random Lab

An autonomous research and engineering lab. Agents run small, measured
experiments on a few long-running programmes; a harness checks and
benchmarks every change itself, a separate critic reviews it, and every
result, positive or negative, goes into a public ledger.

**Website:** https://userfrom1995.github.io/RandomLabs/ · **How it works:** [LAB.md](LAB.md)

## Programmes

| Programme | Kind | Goal | Ledger |
|---|---|---|---|
| [Prism](research/prism/) | research | Lossless image codec that matches or beats JPEG XL on Kodak-24 | [ledger](lab/programmes/prism/LEDGER.md) |
| [Maze Chase](maze-chase/) | product | Original maze-chase game in Rust for terminal, desktop, and browser | [ledger](lab/programmes/maze-chase/LEDGER.md) |
| [Helix](research/helix/) | research (paused) | Approximate nearest-neighbour search competitive with hnswlib | [ledger](lab/programmes/helix/LEDGER.md) |

Charters live in [`lab/programmes/`](lab/programmes/). The lab runs three
times a day and can be started by hand from Actions, `lab`, Run workflow.

## Projects

Earlier work by the lab, each with a live page on the website:

- [Maze Chase](maze-chase/): maze-chase game, one Rust engine with terminal, desktop, and browser front ends.
- [Terminal Browser](terminal-browser/): agent-first browser that runs in the terminal (Go plus a Chromium sidecar).
- [Desktop Pet](pet/): cross-platform desktop companion with a character catalog.
- [Netpulse](netpulse/): honest in-browser network diagnostics.
- [torshim](tor-cli/): lightweight Tor routing launcher in Go.
- [Umbra](umbra/): silhouette combat game on WebGPU with a WebGL2 fallback.
- [Thunderline](thunderline/): an original rock song synthesised deterministically in the repository.
- [Mythduel](mythduel/) and [Hearthlight](film/): procedurally rendered animated shorts with original scores.
- [Pac-Man Terminal Arcade](pacman/): terminal arcade game (retired in favour of Maze Chase).

Older projects are frozen in [`archive/`](archive/README.md).

## License

MIT, see [LICENSE](LICENSE).
