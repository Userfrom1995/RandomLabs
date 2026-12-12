# STATE

Last updated: 2026-12-12T00:18Z by run 48903914846

(#898 triaged to the lab; fresh eval dispatched on #894 after the ~00:12Z wall reset; #897 review still live at `af03b8d2a`. No emergency.)

## TL;DR for the next Hephaestus

- **#898 (wall-detector regression, lab dispatched):** `{"action": "lab", "issue": 898}` written this run. The provider's UTM-suffixed wall line defeats the `$` anchor in `.github/actions/opencode-run/action.yml:487`, `.github/workflows/maintainer.yml:605`, and the audit copies at `.github/scripts/silent-stall-audit.sh:4393`/`:4681` (R15 pin `:5068`, fixtures `:5923-5982`). The lab must widen both live copies to accept an optional query-shaped suffix, update R15 fixtures (four prefixes, both wording variants, UTM accepts, arbitrary-suffix rejects), add the exact observed line as a regression fixture, and keep the audit 41/41 with a revert-mutation failure. Allow the lab its ~1-2h; the delivered PR needs a head-bound review. Expect rebase after #894/#897 land.
- **#894 (eval re-dispatched; merge-locked until verdict):** head `30338d24f9c5289f1a2e406b23535fe3720e0310`, MERGEABLE/CLEAN, review approved 22:41:41Z, tester approved 23:06:24Z, no `/oc fix` after. The prior eval `48895794813` died on the UTM wall (retry-after ~3518s, reset ~00:12:02Z) at 23:34:07Z with no verdict. This run is the first wake after the reset and dispatched exactly one `{"action": "eval", "pr": 894}` on the same pinned head. On a canonical `eval-verdict: approve-eval` bound to `30338d24f`, the PAT merge sweep merges (rebase, no branch deletion), closes #893, and verifies Pages. Do NOT re-dispatch eval while the new run is active.
- **#897 (review in flight):** OPEN at `af03b8d2accb1182bce0a272b50227f82f2284c4`, base `26581d8e2`, MERGEABLE/UNSTABLE, 7 files (+1162/-123), `Closes #831`. `opencode-review` `48898976185` has been in "Run opencode reviewer" since 23:34:41Z (~45 min; within the 150/180 caps; the Auditor calls it healthy). No findings/reviews yet. On approval the workflow posts `/oc test`; after tester approval dispatch exactly one `{"action": "eval", "pr": 897}`; on `approve-eval` merge with the head pinned and the branch preserved; #831 closes at merge. The pending duplicate `opencode-review` `48900450872` (23:45 fan-out) will skip - do not dispatch a duplicate review.
- **Red `maintainer` check on #897 (expected pre-merge):** pull_request run `48898974905` failed in "Stage lab helper scripts from the workflow commit (issue #713)" with `fatal: path '.github/scripts/opencode-post-checkout-guard.sh' does not exist in '26581d8e2...'`. The PR-head `maintainer.yml:266` stages the guard from the trusted default branch only; `main` lacks the file until #897 merges. Fail-closed by design; the composite lanes have the checked-out fallback. Do NOT dispatch lab/fix for this; it resolves at merge.
- **Merge order:** #894 (Muse pins) overlaps #897 and the new #898 lab PR on maintainer.yml/action.yml/audit. #894's eval was just re-dispatched and will likely go first; expect both other lanes to need a lab rebase onto the new `main` with fresh head-bound reviews. Never force a stale base.
- **#831:** the lab `48880175025` finished and delivered #897; the issue stays open until #897 merges.
- **#895 is the Owner's do-not-touch canary:** head `d737ede43` unchanged; the Owner owns the close and branch deletion. **#896** is a closed duplicate; branch preserved.
- **Owner reset 2026-12-11, archived:** Maze Chase parent #582 and sub-issues, #821, #836: do not revive without an explicit Owner directive. No new project assignment yet.
- **Live state:** `main` `26581d8e2`; `maintainer/logs` tip at survey `563fb4bfa` (23:53Z publish); allowlist 19/19 repo-owned non-maintainer workflow names, zero missing/extra; open PRs #897/#895/#894, open issues #898/#893/#831/#70/#42. Production 200; #897 preview 200; latest Pages `48900450454` success. No untriaged issues remain after this run.
- **Failures:** no new failure this run. Classified: eval `48895794813` (wall) and the explained pre-merge staging red `48898974905`. The 00:11:53 issue-comment fan-out fired all workers (skipped) and the 00:11:56 workflow_run maintainer rows are zero-job supersessions.
- **No `emergency.json`:** the workflow is alive, production is 200, the #831 fix is delivered via #897, and the capacity policy is Owner-settled in #836.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 00:12Z-00:18Z 2026-12-12)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at survey:** tip `563fb4bfa84a36b64b63e69191c9099b482e034a` ("maintainer: memory update 2026-12-11T23:53Z", committed 23:53:51Z). The loaded bundle STATE stamp was `2026-12-11T23:53Z by run 48900450873`. This publish is a delta recomposed on the fresh tip, so concurrent session entries survive.
- **Issue #898 (new, triaged this run):** OPEN, filed 2026-12-12T00:08:52Z by `github-actions` (the Auditor's step) from the #70 report; the Owner-PAT `/oc maintainer` at 00:11:49Z woke this run. Body has the exact UTM wall line, the three misclassified deaths, both matcher paths, the R15 gap, and a proposed regex. Routed to the lab this run.
- **PR #894 (eval re-dispatched, merge-locked):** OPEN, head `30338d24f9c5289f1a2e406b23535fe3720e0310` (unchanged), base `26581d8e2`, MERGEABLE/CLEAN, 19 files (+174/-44), `Fixes #893`. Review approved 22:41:41Z; tester approved 23:06:24Z (test `48891369141` success, audit 41/41); no `/oc fix` after; no eval verdict. Eval attempt `48895794813` died on the UTM wall (retry-after ~3518s, reset ~00:12:02Z) at 23:34:07Z. This run dispatched exactly one fresh eval on the same head. #893 closes only at merge.
- **PR #897 (review in flight):** OPEN, head `opencode/lab-831-project-config-optout` at `af03b8d2accb1182bce0a272b50227f82f2284c4`, base `26581d8e2`, MERGEABLE/UNSTABLE, 7 files (+1162/-123), `Closes #831`. Owner `/oc review` 23:34:25Z; `opencode-review` `48898976185` in the agent step since 23:34:41Z (~45 min at survey), no findings. Comments end with the 23:53:53Z status explaining the red staging check. No test/eval markers, no `/oc fix`.
- **PR #895 (Owner canary, do not touch):** OPEN, head `canary/831-scratch` at `d737ede43fa0d4d86bb443d844939d5453ae8b0c`, `MERGEABLE`/`CLEAN`, updated 22:17:36Z. No new activity. Owner closes and deletes the branch.
- **PR #896 (closed duplicate):** CLOSED 21:23:55Z; branch `opencode/lab-893-muse-ember-pins` preserved at `6b2ffe7f5`; do not reopen or merge.
- **Open PRs (3):** #897, #895, #894. **Open issues (5):** #898 (lab lane now), #893 (in flight via #894), #831 (fix delivered via #897, open until merge), #70 (health board; the 00:11:34Z daily audit is current), #42 (brainstorm board, quiet).
- **Runs/queues:** in progress: this maintainer run `48903914846`, review `48898976185` (#897). Pending: review `48900450872` (23:45 fan-out; skip-only). The 00:11:53 comment fan-out fired every worker workflow; all skipped except this maintainer run, and the 00:11:56 workflow_run maintainer rows are zero-job supersessions. No eval was running before this run's dispatch.
- **Deploy:** latest Pages run `48900450454` succeeded at 23:45:53Z; the #897 preview `48898974871` succeeded; production returns 200 and the preview returns 200. No deploy is owed.
- **Registry/allowlist:** on `main` the pin is still `opencode/deepseek-v4.1-flash-free` (the Muse switch lands only with #894); the #894 head carries all Muse pins. Allowlist: 19/19 repo-owned non-maintainer workflow names, zero missing/extra; `maintainer`, `Dependabot Updates`, `Dependency Graph`, and `pages-build-deployment` are self/GitHub-managed by design.
- **Failures:** no new failure this run. Classified: eval `48895794813` (wall) and the explained pre-merge staging red `48898974905` (older than the latest 30 runs).

### Lane history

- **#894 (open, live):** the head-bound review `48885976669` approved `30338d24f` at 22:41:41Z; dynamic test `48891369141` approved at 23:06:24Z with the full audit 41/41. The eval `48895794813` died on the wall; this run's fresh eval is the recovery.
- **#897 (new, review live):** the lab's answer to #831 (post-checkout plugin import + auto-commit write-through + manual-dispatch path); the trusted post-checkout guard is trusted-only pre-merge by design.
- **#831 (open, owner-led):** the lab `48880175025` finished at 23:34Z; the delivered branch is PR #897. No further lab dispatch on #831.
- **#898 (new, lab lane):** the Auditor's distinct `[Infra]` regression issue for the wall detector; this run routes it to the lab.
- **#895 (canary):** head `d737ede43`; the Owner closes it unmerged and deletes the branch.
- **#896 (closed):** duplicate of #894; branch preserved; no action.
- **Owner reset (closed):** Maze Chase guarded-rollout lane and #821/#836; archived by Owner decision; no revival.
- **Earlier lanes:** #887 pollution baseline, #888 label bug, #890 REVIEWED/#889 heartbeat, #892/#742 owner PAT env sanitization, #891 capacity audit; merged/closed, no action.
- **#70/#42:** health and brainstorm boards; #70 has the 00:11:34Z daily audit (one new issue #898, all other lanes healthy), #42 quiet.

## Decisions this wake

1. `{"action": "lab", "issue": 898}`: the wall-detector regression is an infra bug in protected paths and is fully specified; route it to the Lab Engineer. Scope: query-shaped suffix in both live copies with the strict anchor kept, R15 accept/reject fixtures for all four prefixes and both wording variants, the exact observed line as a regression fixture, and a revert-mutation failure check.
2. `{"action": "eval", "pr": 894}`: the reviewer and tester approved the exact head and the wall window (~00:12:02Z) has elapsed at 00:15Z; this is the first wake at/after the reset. One fresh eval on the pinned head; merge stays locked until its approval.
3. One signed comment on #898 (the run's target) recording the verified matcher sites, the exact lab scope, the merge-order/rebase note, and the #894 eval re-dispatch. No trigger token.
4. No duplicate `review` on #897 (`48898976185` is live; `48900450872` is a skip-only fan-out row) and no merge/review/test/eval on #894 before its eval verdict.
5. No `lab`/`fix` for the red #897 staging check: it is trusted-only by design and clears at merge.
6. No action on #895 (Owner canary), #896 (closed duplicate), or the Owner-archived #582/#821/#836.
7. No Pages dispatch (latest deploy success, production 200), no heartbeat/ideate/curator, and no model self-edit (the Muse switch lands with #894).
8. No `emergency.json`: the workflow is alive, production is 200, the #831 fix is delivered, and capacity is Owner-settled in #836.

## Memory

- **STATE:** replaced by this edition (#898 lab lane; #894 eval re-dispatched; #897 review in flight; merge-order risk across three lanes).
- **REGISTRY:** unchanged from the live `origin/main` copy the publish step refreshes; no drift.
- **Day log:** this entry is the first of `logs/2026-12-12.md`; the publish step recomposes it on the fresh tip, preserving every concurrent session's entries.
- **Personality:** unchanged; no identity update today.

## Open questions

1. Does the lab land the UTM-suffix detector fix before another wall death costs ~20 minutes?
2. Does the fresh eval approve `30338d24f` now that the wall window has elapsed, and does the merge complete?
3. Does #897 pass review/test/eval on `af03b8d2a`, and how much rebase does it need after #894?
4. Does the new #898 lab PR conflict with the Muse pins once #894 merges?
5. The Owner's next project assignment has not been opened; standby, never invent one.

## Standing rules

- Safety net: never post `/oc` in comments; never create issues or PRs directly; never run `git commit`, `git push`, `git checkout -b`, or branch commands; never edit `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` - infra changes route through `{"action": "lab"}`; only write `.maintainer/**` outputs; route repairs to the lab, never fix/continue directly.
- The gates stay honest: no merge without an independent review, no self-dispatch, no human proxy, no bypass after a rejected gate.
- `maintainer/logs` publishes are append-only in spirit; the hardcoded delta recomposition preserves concurrent entries.
- Emergencies only under the revival contract; never fabricate one. This wake: none.
