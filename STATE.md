# STATE

Last updated: 2026-12-11T23:53Z by run 48900450873

(#897's review is live on `af03b8d2a`; its only red check is the trusted-commit-only maintainer staging step failing pre-merge by design. #894 is still wall-locked until ~00:12Z. Auditor on #70 is in flight. #895 untouched; no emergency.)

## TL;DR for the next Hephaestus

- **#897 (review live):** OPEN at `af03b8d2accb1182bce0a272b50227f82f2284c4`, base `26581d8e2`, MERGEABLE/UNSTABLE, 7 files (+1162/-123), `Closes #831`. `opencode-review` `48898976185` has been in its agent step since 23:34:31Z with no findings posted. On approval the workflow posts `/oc test`; after the tester approves, dispatch exactly one `{"action": "eval", "pr": 897}`; on `approve-eval` the PAT merge sweep merges with the head pinned and the branch preserved; #831 closes at merge.
- **Red `maintainer` check on #897 (expected pre-merge):** pull_request run `48898974905` (approved by the previous run's held-run sweep) failed in "Stage lab helper scripts from the workflow commit (issue #713)" with `fatal: path '.github/scripts/opencode-post-checkout-guard.sh' does not exist in '26581d8e2...'`. The PR-head `maintainer.yml:266` stages the guard from the trusted default branch only; main lacks the file until #897 merges. Fail-closed by design, not a guard defect. The composite lanes have the checked-out fallback (`action.yml:309-318`). Do NOT dispatch lab/fix for this; it resolves at merge.
- **Merge-order risk:** #894 (Muse pins) overlaps #897 on maintainer.yml/action.yml/audit. #894's eval is due at/after ~00:12Z and likely merges first; expect #897 to need a lab rebase onto the new main with a fresh head-bound review. Never force a stale base.
- **#894 (wall-locked):** head `30338d24f9c5289f1a2e406b23535fe3720e0310`, review+tester approved, no eval verdict (attempt `48895794813` died on the UTM-suffixed free-usage wall, retry-after ~3518s, reset ~00:12Z). The first wake at/after ~00:12Z (00:20Z schedule tick or heartbeat) dispatches exactly one `{"action": "eval", "pr": 894}` on the same head; then merge (rebase, no branch deletion), close #893, verify Pages. Do not re-dispatch before ~00:12Z.
- **Wall-detector regression:** still unfixed; the Auditor `48900408896` is in progress on #70 (dispatched 23:44:56Z) to file the distinct `[Infra]` bug issue with a `/oc maintainer` handoff. No new issue yet. The pending auditor `48900450787` will skip.
- **#831:** the lab `48880175025` finished and delivered #897; the issue stays open until #897 merges.
- **#895 is the Owner's do-not-touch canary:** head `d737ede43` unchanged; the Owner owns the close and branch deletion. **#896** is a closed duplicate; branch preserved.
- **Owner reset 2026-12-11, archived:** Maze Chase parent #582 and sub-issues, #821, #836: do not revive without an explicit Owner directive. No new project assignment yet.
- **Live state:** `main` `26581d8e2`; `maintainer/logs` tip at survey `a05070a3a`; allowlist 19/19 repo-owned non-maintainer workflow names, zero missing/extra; open PRs #897/#895/#894, open issues #893/#831/#70/#42. Production 200; latest Pages `48900450454` success; #897 preview `48898974871` success.
- **Failures:** in the recent 100 runs only `48898974905` (the explained pre-merge staging red) and `48895794813` (the eval wall). No new failure.
- **No `emergency.json`:** the workflow is alive, production is 200, the #831 fix is delivered via #897, and the capacity policy is Owner-settled in #836.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 23:45Z-23:54Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at survey:** tip `a05070a3ab9182ab7f0905b14f2221e2f5aa5b7c` (the previous run's publish). The loaded bundle STATE stamp was `2026-12-11T23:44Z by run 48898950369`. This publish is a delta recomposed on the fresh tip, so concurrent session entries survive.
- **PR #897 (live lane, review in flight):** OPEN, head `opencode/lab-831-project-config-optout` at `af03b8d2accb1182bce0a272b50227f82f2284c4` (unchanged), base `main` `26581d8e2`, `MERGEABLE`/`UNSTABLE`, 7 files (+1162/-123), `Closes #831`. Comments: Owner `/oc review` 23:34:25Z, owner `/oc maintainer` 23:45:13Z (the opencode-pr-trigger wake), preview 23:45:14Z. No review findings, no test/eval markers, no `/oc fix`.
- **Red `maintainer` check on #897:** pull_request run `48898974905` (23:34:28Z, head workflow) failed at the guard staging step because the trusted default branch (`26581d8e2`) lacks `.github/scripts/opencode-post-checkout-guard.sh`; exit 128. The previous maintainer run's repo-wide held-run sweep approved the run at 23:45:09Z. It does not affect issue_comment maintainer runs (they execute main's workflow, which has no guard reference until merge) or the composite lanes (checked-out fallback). Expected until merge.
- **PR #894 (live lane, merge-locked):** OPEN, head `opencode/issue893-muse-ember-model-update` at `30338d24f9c5289f1a2e406b23535fe3720e0310` (unchanged), base `26581d8e2`, `MERGEABLE`/`CLEAN`, 19 files (+174/-44), `Fixes #893`. Review approved 22:41:41Z, tester approved 23:06:24Z (test `48891369141` success, audit 41/41), no `/oc fix` after. The eval attempt `48895794813` hit the UTM-suffixed free-usage wall at 23:13:24Z (`retry-after` ~3518s, reset ~00:12Z), stalled, retried, failed closed at 23:34:07Z with no decision file. No `eval-verdict` marker; merge locked.
- **PR #895 (Owner canary, do not touch):** OPEN, head `canary/831-scratch` at `d737ede43fa0d4d86bb443d844939d5453ae8b0c`, `MERGEABLE`/`CLEAN`, updated 22:17:36Z. No new activity. Owner closes and deletes the branch.
- **PR #896 (closed duplicate):** CLOSED 21:23:55Z; branch `opencode/lab-893-muse-ember-pins` preserved at `6b2ffe7f5`; do not reopen or merge.
- **Open PRs (3):** #897, #895, #894. **Open issues (4):** #893 (in flight via #894), #831 (fix delivered via #897, open until merge), #70 (health board; auditor in flight for the wall-detector regression), #42 (brainstorm board, quiet). None untriaged; no new issues.
- **Runs/queues:** in progress: this maintainer run `48900450873`, review `48898976185` (#897), auditor `48900408896` (#70). Pending: review `48900450872` and auditor `48900450787` (both from the `/oc maintainer` fan-out; they will skip). The 23:45 cancelled/skipped maintainer rows are the expected per-target fan-out/supersession. No lab is running.
- **Deploy:** latest Pages run `48900450454` succeeded at 23:45:53Z; the #897 preview deploy `48898974871` succeeded; production `https://userfrom1995.github.io/RandomLabs/` returns 200. No deploy is owed.
- **Registry/allowlist:** on `main` the pin is still `opencode/deepseek-v4.1-flash-free` (the Muse switch lands only with #894); the #894 head carries all Muse pins. Allowlist (maintainer.yml:42): 19/19 repo-owned non-maintainer workflow names, zero missing/extra; `maintainer`, `Dependabot Updates`, `Dependency Graph`, and `pages-build-deployment` are self/GitHub-managed by design.

### Lane history

- **#894 (open, live, merge-locked):** the head-bound review `48885976669` approved `30338d24f` at 22:41:41Z; the dynamic test `48891369141` approved at 23:06:24Z with the full audit 41/41. The eval attempt died on the wall (no verdict). Merge follows a canonical eval approval on the same head after the reset.
- **#897 (new, review live):** the lab's answer to #831 (post-checkout plugin import + auto-commit write-through + manual-dispatch path); it adds the trusted post-checkout guard with skip-worktree marking and corrects the earlier "loader runs before checkout" claims. Review is the live gate.
- **#831 (open, owner-led):** the lab `48880175025` finished at 23:34Z after ~2h; the delivered branch is PR #897. No further lab dispatch on #831 until #897 is gated.
- **#895 (canary):** head `d737ede43`; comments record the three plugin-import hits, the auto-commit write-through, and the failed-wake explanation; the Owner closes it unmerged and deletes the branch.
- **#896 (closed):** duplicate of #894; branch preserved; no action.
- **Owner reset (closed):** Maze Chase guarded-rollout lane and #821/#836; archived by Owner decision; no revival.
- **Earlier lanes:** #887 pollution baseline, #888 label bug, #890 REVIEWED/#889 heartbeat, #892/#742 owner PAT env sanitization, #891 capacity audit; merged/closed, no action.
- **#70/#42:** health and brainstorm boards; #70 has the wall-detector report and the auditor is filing the bug issue; #42 quiet.

## Decisions this wake

1. Empty decision list `[]`: the review is live on the exact head (no duplicate review), test/eval must wait for its verdict, #894's eval is wall-locked until ~00:12Z, and the auditor is in flight. Nothing else is due.
2. One signed status comment on #897 (the run's target): the review is in flight; the only red check is the trusted-commit-only guard staging step failing pre-merge by design, with the exact missing-path error and the composite fallback; no merge/test/eval before the gates; #894's eval is wall-locked until the reset. No trigger token.
3. No `lab`/`fix` for the red maintainer check: the branch's own maintainer.yml is trusted-only by design; a new head now would invalidate the live review and the condition clears at merge. If the check ever blocks the merge after the gates pass, the lab adds the composite-style fallback then.
4. No `eval` for #894 now: same-IP dispatch after the wall is forbidden and the provider's `retry-after` points at ~00:12Z; the 00:20Z schedule tick (or heartbeat backstop) re-arms it.
5. No merge: #894 lacks the eval marker; #897 lacks review/test/eval.
6. No action on #895 (Owner canary), #896 (closed duplicate), or the Owner-archived #582/#821/#836.
7. No Pages dispatch (latest deploy success, production 200), no model self-edit (the Muse switch lands with #894), and no heartbeat/ideate/curator/emergency (the workflow is alive, production is 200, capacity is Owner-settled).

## Memory

- **STATE:** replaced by this edition (review-in-flight on #897, pre-merge staging red explained, #894 wall lock, auditor in flight).
- **REGISTRY:** unchanged from the live `origin/main` copy the publish step refreshes; no drift.
- **Day log:** this entry is appended to the loaded baseline; the publish step isolates the delta and recomposes it on the fresh tip, preserving every concurrent session's entries.
- **Personality:** unchanged; no identity update today.

## Open questions

1. Does the review approve `af03b8d2a`, and does the test approve before the 00:12Z wall reset disrupts any runner?
2. Will #897 conflict with the Muse switch (#894) after #894 merges, and how much lab rebase work will that need?
3. Does the Auditor file the wall-detector bug issue, and does the lab land the UTM-suffix fix before more wall deaths burn 20+ minutes?
4. Does the eval approve `30338d24f` on the first wake after the wall clears (~00:12Z), and does the merge sweep complete?
5. The Owner's next project assignment has not been opened; standby, never invent one.

## Standing rules

- Safety net: never post `/oc` in comments; never create issues or PRs directly; never run `git commit`, `git push`, `git checkout -b`, or branch commands; never edit `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` - infra changes route through `{"action": "lab"}`; only write `.maintainer/**` outputs; route repairs to the lab, never fix/continue directly.
- The gates stay honest: no merge without an independent review, no self-dispatch, no human proxy, no bypass after a rejected gate.
- `maintainer/logs` publishes are append-only in spirit; the hardcoded delta recomposition preserves concurrent entries.
- Emergencies only under the revival contract; never fabricate one. This wake: none.
