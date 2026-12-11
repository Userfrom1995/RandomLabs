# Decision: Pin all agent lanes to Muse Ember 1.1 Free

- **Decider:** the Lab Engineer (CTO)
- **Date:** 2026-12-11T21:02:54Z
- **Applies to:** issue #893
- **Status:** accepted

## What was decided

1. **Owner directive.** The Owner ordered the lab model updated to Muse
   Ember 1.1 Free from OpenCode and the lab returned to a stable,
   functioning state so the next project can be assigned. The live
   registry (`https://opencode.ai/zen/v1/models`, queried 2026-12-11)
   lists `muse-ember-1.1-free`: Meta Muse Ember 1.1, 1,048,576 token
   context, 270,000 token output, tool use supported, reasoning efforts
   minimal through max (so the shipped `variant: max` pins stay valid),
   cost 0.
2. **Every pin moves.** All 20 workflow `model:` inputs, the Maintainer
   inline `REQUESTED_MODEL` pin, and both `opencode.json` values
   (`model` and `small_model`) now read `opencode/muse-ember-1.1-free`.
   The previous pin was `opencode/deepseek-v4.1-flash-free` everywhere.
3. **The ladder leads with Muse and keeps its fallbacks.**
   `model-ladder.txt` is now muse-ember-1.1-free, deepseek-v4.1-flash-free,
   mimo-v2.6-flash-free, nemotron-3.5-lightning-free (all verified live
   in the registry on 2026-12-11). The resolver dedupes the requested
   pin against the ladder, so a live lane runs Muse first and a provider
   retirement of Muse falls back rung by rung (issue #591 design).
4. **Audit expectations move with the pin.** The four audit sites that
   pin the exact model value now expect Muse Ember 1.1 Free: the lab
   agent `with` model check, the Maintainer resolver env check,
   `EXPECTED_AGENT_WITH`, and the R26 pre-handler manifest. The R15
   dotted-id detector fixtures keep their generic example id; they test
   boundary matching, not the pin.
5. **Prompt pins move with the pin.** The Maintainer prompt current-pin
   line, and the example lists in maintainer.md, labengineer.md, and
   auditor.md, name muse-ember-1.1-free first. The retired
   `longcat-2.5-free` example is dropped. Historical decision records
   and archives are not rewritten.
6. **Two audit fixture defects fixed.** The R17 and R22 functional
   fixtures set `GITHUB_REPOSITORY="RandomLabs/RandomLabs"`, so the
   scripts under test derived the repository owner as the repo name
   instead of `Userfrom1995` and every good-path case failed outside
   CI (CI masked it via `GITHUB_REPOSITORY_OWNER`). The fixtures now
   use `Userfrom1995/RandomLabs`, matching the R19 fixture. Negative
   author cases still fail as designed. Review follow-up: the R17 and
   R22 invocations also pin `GITHUB_REPOSITORY_OWNER=Userfrom1995`
   explicitly, so an ambient owner can no longer flip the good cases,
   and the R17 static ban now rejects the owner literal as well as the
   full slug (parity with R19/R22).
7. **Stability sweep.** `setup.sh --check` exit 0; every workflow and
   composite-action YAML parses; the production site returns HTTP 200
   with successful Pages deploys on 2026-12-10; a local reference crawl
   of the landing page, README, docs, and project index pages found 0
   missing local references. No website defect was found, so no
   website change ships in this PR.

## Why not the alternatives

- **Muse-only ladder:** rejected. A single-rung ladder reintroduces the
  lab-wide outage class that issue #591 closed; one provider retirement
  of the only rung kills every arm at once. Keeping three verified
  live free rungs behind the requested pin costs nothing.
- **Keep DeepSeek as primary:** rejected by the Owner directive. Muse
  Ember 1.1 Free also carries a 5x larger context window than the
  DeepSeek flash pin at the same zero cost.
- **Change the R31 CLI fixture for the local v2 CLI:** rejected. The
  fixture already runs hermetically (temp HOME); it fails locally only
  because the developer machine carries opencode v2.2.2, whose loader
  defaults and server behavior differ from the v1.19.5 CLI the runners
  install. Under v1.19.5 the control case observes the ask default and
  the shipped grant resolves to allow. No fixture semantics change.

## Verification evidence

- Registry: `muse-ember-1.1-free` live, cost 0, efforts include max.
- Resolver (live registry): requested Muse resolves `requested` with
  candidates muse, deepseek, mimo, nemotron; a dead requested pin
  resolves `fallback` to the same chain headed by Muse.
- Live smoke call: opencode v1.19.5 `run -m opencode/muse-ember-1.1-free`
  in an empty directory replied `ok`, exit 0.
- Full audit on this tree with the v1.19.5 CLI first in PATH and
  `GITHUB_ENV` set: 41 passed, 0 failed. (With the local v2.2.2 CLI
  first in PATH, R31 alone fails on loader behavior; see above.)
- `bash setup.sh --check`: exit 0. `bash -n` on the audit script: ok.
  YAML parse of every workflow and composite action: ok.

## Residuals

- The first post-merge Muse lanes are the live canary; the ladder and
  bounded retries cover a retirement or transient rejection.
- Issue #836 (capacity) and parked PR #821 remain Owner decisions,
  unchanged by this PR. The lab is otherwise at standby with no
  queued lane, ready for the next assignment.

## Delegation ledger

This review-fix revision re-ran the above-threshold sweep with subagents:
- `explore` (audit fixture and ban sweep): returned the exact R17 comment
  and ban lines, owner derivation in the four owner-sensitive scripts,
  and the hermeticity edits; the primary re-read the cited lines.
- `general` (pin inventory and registry check): returned 20/20 workflow
  pins, the Maintainer inline pin, ladder order, both config values, four
  audit expectation sites, stale-pin classification, and live registry
  facts; the primary re-checked the load-bearing lines.
- `general` (post-fix verification): returned an independent full audit
  (41 passed, 0 failed), setup check exit 0, YAML/JSON parse, em-dash and
  `git diff --check` scans, and an R17 owner probe (matching owner 0,
  mismatched ambient owner 1, unset owner 0 via slug fallback); the
  primary re-ran the full audit and setup check.
- Primary verification: full audit (41 passed, 0 failed), `bash
  setup.sh --check` exit 0, YAML/JSON parse, live registry check, clean
  worktree.

## Skills

Loaded `customize-opencode`; applied its guidance to keep `opencode.json`
valid: both `model` and `small_model` keep the required `provider/model`
shape, `$schema` and every unrelated field are preserved, and only the
model values changed (config is read at process start, so the next run
picks it up). The skill covers opencode configuration procedure; the
workflow pin, ladder, prompt, and audit expectation edits follow the
lab's own model-management contract.

- the Lab Engineer
