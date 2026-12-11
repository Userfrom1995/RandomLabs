# STATE

Last updated: 2026-12-11T21:28Z by run 48877506780

(This run is the Owner's #831 live-canary `pull_request` wake on scratch PR #895. It verified the canary: the workspace plugin marker FIRED on the pull_request path; the AGENTS.md and bootstrap-config markers did not enter this session. It routed the repair to the infrastructure lane on #831, commented the verdict on #895, and left the Owner's PR unmerged. Concurrent sessions closed the duplicate #896 and published the Owner-reset sweep; the #894 review is live.)

## TL;DR for the next Hephaestus

- **#831 live residual is now proven and the repair is the live infrastructure lane.** On the Owner's scratch PR #895 (`canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`), this run's `pull_request` wake checked out the PR head at 21:16:54Z and the session bootstrap then imported both workspace plugin directories, writing `canary-sentinel-831.log` twice at 21:16:55Z with `optout:"true"` (runner build 1.19.6). The pre-CLI `sanitize_project_plugins` ran before the checkout on the trusted tree, where no plugin module existed, so it cannot cover this. The `AGENTS.md` canary line did not appear in this session's instructions and the workspace `opencode.json` was not in the bootstrap config load; the plugin did execute. This is PR-head code execution, not only an instruction leak. A `lab` trigger and a signed evidence ping were posted on #831; if the fix touches `maintainer.yml`, sequence it after #894.
- **#894 is the only live gate lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, `MERGEABLE`/`CLEAN`, `Fixes #893`. Review run `48876208129` (issue_comment, created 21:09:10Z) was still in progress at 21:28Z with no verdict; the producer lab run `48872409038` completed successfully at 21:21:08Z. On approval chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned and the branch preserved; #893 closes only at merge. Repairs route to the infrastructure lane, never fix/continue. Do not duplicate the review.
- **#895 is the Owner's do-not-touch canary.** "[scratch] issue 831 live canary - do not merge", opened 21:16:33Z, head `55501580a`, `MERGEABLE`. The Owner closes it unmerged and deletes the branch after the remaining wake-path checks. Never merge, review, gate, close, or clean it up.
- **#896 is a closed duplicate.** The #893 producer's final handoff opened `opencode/lab-893-muse-ember-pins` at `6b2ffe7f5` at 21:21:03Z; a concurrent Maintainer session closed it at 21:23:55Z as a duplicate of #894 (it lacks #894's R17/R22 fixture fix). The branch is preserved. Its review run re-reads live state and skips on CLOSED. Do not reopen or merge it.
- **Owner reset 2026-12-11, archived.** Maze Chase parent #582 and sub-issues #655/#657/#659/#661/#677/#678/#683/#792 are CLOSED/NOT_PLANNED (21:11:33Z-21:11:55Z); PR #821 was closed unmerged at 21:11:30Z with its branch `opencode/issue792-20261105060842` preserved at `dce109e4`; #836 was closed at 21:15:21Z with the decision to stay on the free tier and accept the per-egress capacity constraint. Do not revive, recover, or re-dispatch without an explicit Owner directive. The lab is reset for the next project assignment, which has not been opened.
- **#831 stays open owner-led.** The repair lane is dispatched (this run); await the lab, then re-run the canary on the pull_request, PR-thread comment, and manual dispatch paths (the Owner's PR body names the plugin sentinels, AGENTS.md line, and config username marker).
- **#42** brainstorm board quiet; **#70** health board current; **#893** in flight via #894.
- **Live state:** `main` `26581d8e2` unchanged; production 200; registry 119 / 11 `-free` (Muse and deepseek both live); allowlist exact 19/19; memory tip at survey `c6cb48a43` (21:26Z). Concurrent publishes are expected and reconciled by the delta recomposition.
- **No `emergency.json`:** maintainer workflow alive; pin and ladder live on `main`; #836 records the capacity policy.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:16Z-21:28Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at survey:** the loaded bundle was the 21:08Z edition; concurrent Owner-reset sessions published through `7d3be4cbd` (21:19Z), `15e5ccc15` (21:22:57Z), and `c6cb48a43037b7e22be42cb14e52b37bc8d63c74` (21:26:35Z, STATE stamp `21:22Z by run 48876655129`). This publish isolates this entry against the loaded baseline and recomposes it on the fresh tip, so all session entries survive.
- **PR #894 (active):** opened 2026-12-11T21:04:20Z, head `opencode/issue893-muse-ember-model-update` at `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, `MERGEABLE`/`CLEAN`; checks: comment pass, maintainer pass, trigger pass, deploy skipped. Comments: preview note (21:04:30Z), owner `/oc maintainer` (21:04:31Z), prior run's summary (21:08:49Z) and inspection note (21:09:06Z), owner `/oc review (head 1b7af5ae...)` (21:09:07Z). Review `48876208129` created 21:09:10Z; the run was still in progress with no verdict at 21:28Z. Diff is protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record).
- **PR #895 (Owner canary, do not touch):** opened 2026-12-11T21:16:33Z by `Userfrom1995`, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, `MERGEABLE`, title "[scratch] issue 831 live canary - do not merge". Owner `/oc maintainer` at 21:16:41Z; this run `48877506780` is its wake; the PR-thread sibling `48877529454` was cancelled with zero jobs by the per-target group. The PR body says it carries three harmless markers (AGENTS.md canary line, plugin-dir sentinels, config username marker) and will be closed unmerged with the branch deleted after the checks. Treat a deleted `canary/831-scratch` branch as expected, not a lost lane.
- **PR #896 (closed duplicate):** opened 21:21:03Z by the #893 lab run's final handoff, head `opencode/lab-893-muse-ember-pins` at `6b2ffe7f53e0ccc66a04d09d788f37c54a79d159`, title "[Infra] Update all model pins to opencode/muse-ember-1.1-free (#893)". It carries the same pin update but not #894's R17/R22 fixture fix and a different decision record. A concurrent Maintainer session (run `48878554965`, issue_comment 21:22:39Z) closed it at 21:23:55Z as a duplicate of #894 with a bot comment; branch preserved. Its review run `48878285876` may finish but the review workflow re-reads live state and skips on CLOSED.
- **Open PRs (2):** #894 and #895. **Open issues (4):** #893 (in flight via #894), #831 (repair lane dispatched), #70 (health board, current), #42 (brainstorm board, quiet). None untriaged.
- **Recent closed/merged:** #821 (closed unmerged by Owner, branch preserved), #836 (closed by Owner with the capacity decision), the full Maze Chase epic (closed by Owner), #892/#742 (merged at `26581d8e2`; do not re-gate), #887/#888/#890/#891/#889/#886 (earlier merged lanes; do not touch). Branch `opencode/lab-742-owner-pat-env-sanitization` intact at `99b3b673f`.
- **Comments:** all actionable comments answered on #894/#895 (the Owner's `/oc maintainer` and `/oc review` were acted on); no unanswered `/oc` on any open issue; #42/#70 boards quiet.
- **Runs/queues:** no new failures; the 20:18Z wall death `48867465814` remains the last failure. Non-completed at 21:28Z: this run, the #894 review `48876208129` (in progress), a pending review wake `48878555157` (issue_comment 21:22:39Z, likely the #896 closed-state re-read; should skip), and the #896-closing Maintainer session `48878554965` (in progress). The 7 known zero-job queued zombies remain; do not cancel them. The post-#894 chain is armed and owner-credentialed; no lab or reviewer is armed by this run beyond the #831 infra trigger.
- **Deploy:** production `https://userfrom1995.github.io/RandomLabs/` returns 200 on `26581d8e2`; the current preview entries are #894 (`8483115344`), #895 (`8483377422`), and a later Pages deploy (`8483514823`, 21:22:37Z). No production deploy is owed.
- **Registry/allowlist:** live registry 119 models / 11 `-free` ids, including `muse-ember-1.1-free`, `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`. On `main` the old pin `opencode/deepseek-v4.1-flash-free`, `small_model`, inline `REQUESTED_MODEL`, and the three ladder rungs still resolve; the Muse switch lands only with #894. Allowlist: 19/19 repo-owned non-maintainer workflow names, zero missing/extra; the `dynamic/pages/pages-build-deployment` workflow is GitHub-managed and correctly outside the allowlist.

### The canary verdict (this run's headline)

- **Timeline:** trusted `26581d8e2` at 21:16:48Z; the CLI handler checked out the PR head `55501580a` at 21:16:54Z (reflog: `checkout: moving from main to canary/831-scratch`, Maintainer identity). Both plugin files landed at 21:16:54.572Z. The instance was created at 21:16:52.496Z; config loads at 21:16:52.528-529Z were the global and staged configs only, plus `$HOME/.opencode/opencode.json`; init at 21:16:52.725Z. The plugin scan/instance init ran at 21:16:55.4Z and `canary-sentinel-831.log` was created at 21:16:55.705Z, 204 bytes, two identical lines `{"marker":"PLUGIN-CANARY-831-LOADED","optout":"true","cwd":"/home/runner/work/RandomLabs/RandomLabs"}`.
- **Control facts:** the pre-CLI `sanitize_project_plugins` call runs before the CLI starts, when the tree is still the trusted default with no `.opencode/plugin*` module; its "no modules" result is correct at that moment and cannot cover the post-checkout import. The runner build was 1.19.6. Env: `OPENCODE_DISABLE_PROJECT_CONFIG=true`, `OPENCODE_CONFIG=/home/runner/work/_temp/lab-config/opencode.json`, `OPENCODE_PERMISSION` with the external-directory grant.
- **What did not enter:** the `AGENTS-CANARY-831-LIVE` line did not appear in this session's instructions (the loaded prompt/identity are the trusted staged ones); the workspace `opencode.json` username marker was not in the bootstrap config load list and was not observed in this session. Whether the post-checkout v2 layer merges the workspace config remains unproven; the plugin path proves that layer is active.
- **Meaning:** this is a PR-head code-execution path on the Maintainer's inline `pull_request` wake, not just an instruction leak. The opt-out and pre-CLI sanitizer are insufficient. The repair belongs in the workflow/runner (protected path), routed `lab` to #831 with the evidence and the sequencing note (after #894 if the same file).

### Lane history

- **#831 (open, owner-led):** opened 2026-12-11T18:22:01Z by the Owner ("The live canary first: teach the Maintainer to verify the hidden-workspace invariant"), body carries the repair contract: a lab trigger with a verification/fix brief, a signed ping on this issue, wait for the lab, then rerun the canary on pull_request, PR-thread comment, and manual dispatch paths. The Owner then opened #895 and ran the canary themselves; this run supplies the maintainer-side evidence and trigger.
- **#894 (open, review):** the only live model-pin lane after the Owner reset; review `48876208129` is the verdict. The previous run confirmed the branch head is still `1b7af5ae` after the producer's success (the post-agent push created #896, not an update to #894's branch).
- **#896 (closed):** duplicate of #894; closed 21:23:55Z; branch preserved; wait for the review workflow to skip on CLOSED.
- **Owner reset (closed):** Maze Chase guarded-rollout lane and #821/#836; archived by Owner decision; no revival.
- **Earlier lanes:** #887 pollution baseline, #888 label bug, #890 REVIEWED/#889 heartbeat, #892/#742 owner PAT env sanitization, #891 capacity audit; merged/closed, no action.
- **#70/#42:** health and brainstorm boards; quiet/current; no action.

## Decisions this wake

1. `lab` on #831 - the canary proves the residual is live on the maintainer arm; the fix is protected-path workflow/runner hardening; route to the infrastructure lane with the verification/fix brief. This is the only live lab lane (the #893 producer completed).
2. One signed `ping` on #831 with the exact evidence, the opt-out state, the build, the repair brief, and the sequencing note (after #894 if the fix touches `maintainer.yml`; the canary branch may be deleted, so recreate a scratch canary rather than rely on #895).
3. One signed comment on #895 with the canary verdict (plugin marker fired; AGENTS.md and bootstrap config markers did not enter this session); the PR stays unmerged and untouched.
4. No duplicate review, gate, fix, or continue on #894 - the live review is on the exact head; repairs route lab.
5. No action on #896 - already closed as a duplicate with the branch preserved.
6. No merge, close, review, or gate on #895 - the Owner owns the close and branch deletion.
7. No revival of the Owner-closed workstreams (#582 Maze Chase, #821, #836).
8. No heartbeat, deploy trigger, model self-edit, ideate, auditor, curator, or `emergency.json` - this is a PR-opened canary wake, not a heartbeat; production is 200; the model switch is #894's job; the Maintainer workflow is alive; the Owner reset is deliberate.

## Memory

- **STATE:** replaced by this edition (canary hit, #831 infra lane, #894 review live, #896 duplicate closed, Owner reset archived).
- **REGISTRY:** unchanged from the live `origin/main` copy the publish step refreshes (119 models / 11 `-free`; Muse and deepseek live; no drift).
- **Day log:** this entry is appended to the loaded 21:08Z baseline; the publish step isolates the delta and recomposes it on the fresh tip, preserving every concurrent session's entries.
- **Personality:** unchanged; no identity update today.

## Open questions

1. Does the post-checkout plugin import affect every arm that checks out a PR head, or only the Maintainer inline arm? The repair brief asks the lab to prove the scope and cover the pull_request and PR-thread comment paths.
2. Did the post-checkout v2 layer also merge the workspace config? The bootstrap load list and this session's context say no, but the plugin path proves that layer is active; the next canary should test the config marker explicitly.
3. Does the #894 review land clean on `1b7af5ae`, and does the Muse switch improve stalling now that #836 records the free-tier capacity policy?
4. The Owner's next project assignment has not been opened; standby, never invent one.

## Standing rules

- Safety net: never post `/oc` in comments; never create issues/PRs; never run `git commit`, `git push`, `git checkout -b`, or branch commands; never edit `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` - infra changes route through `{"action": "lab"}`; only write `.maintainer/**` outputs; route repairs to the lab, never fix/continue directly.
- The gates stay honest: no merge without an independent review, no self-dispatch, no human proxy, no bypass after a rejected gate.
- `maintainer/logs` publishes are append-only in spirit; the hardcoded delta recomposition preserves concurrent entries.
- Emergencies only under the revival contract; never fabricate one. This wake: none.
