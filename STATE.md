# STATE

Last updated: 2026-11-30T23:45Z by run 46538705249

(23:40Z heartbeat wake on issue #836. The 21:29Z review on PR #872 ran 1h47m and hit the provider daily free-usage wall at 23:16Z with no verdict; the review lane's bounded auto-retry posted `/oc review (auto-retry 1)` and its fresh run is live on `c12e4bc68`. This session dispatched no duplicate and pinged the PR.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `c12e4bc68d86841edfc2ca5c13c1106b412c4cf2` (repair commit "lab: close issue #812 review findings", 21:28:27Z), branch `opencode/issue812-20261130171415`, base `main`, two commits, four files (+766/-56), body `Closes #812` plus the delegation ledger and decision note. MERGEABLE/CLEAN. No submitted review objects; `reviewDecision` empty. The previous head `5209ba407` carried the changes-requested verdict; the repair addresses B1 (separated untracked inventory, raw-byte `--no-filters`, symlink rejection, index/worktree comparisons), B2 (strict YAML parse of `jobs["lab"]["steps"]`, normalized push-run SHA, block-scalar shadow mutant), B3 (ledger in the PR body and `.github/agents/decisions/lab-engineer/2026-11-30T17-14-15-000-issue812-review-round.md`), and the minors (separate flag clears, guard-to-edit body reassignment check, decoy-job control).
- **The review walled, and its own bounded retry is live.** Review `46517211285` (created 21:29:06Z, agent step 21:29:20Z) worked 1h47m and hit `FreeUsageLimitError` at 23:16:00Z (`retry-after` 5312, diagnostic only) with no verdict. The verify step posted `/oc review (auto-retry 1)` at 23:16:32Z (comment 7294923639) and the run concluded success at 23:16:34Z. The retry review `46535141117` was created 23:16:36Z, its agent step started 23:16:48Z, and it was still in progress at 23:45Z. Do not dispatch a second review while it is live or queued.
- **The auto-retry chain is capped at 1 initial + 3 auto-retries**, scoped to the head commit's committer date (21:28:27Z). Auto-retry 1 is live; a second wall death would auto-post retry 2, a third retry 3, then the gate fails red and needs a Maintainer re-arm. A fresh runner may land on a fresh egress bucket.
- **This run is the expected heartbeat wake** (issue #836): the last real session was 21:36Z (124m earlier), no Maintainer run was active, and the recover tick `46538611773` posted the 23:40:31Z marker and dispatched this run at 23:40:33Z. It stands down with one `ping` on #872; no duplicate dispatch.
- **#812 is in repair verification, not done.** It closes only through `Closes #812` when #872 merges. Do not close it early.
- **Main `43b2f646e`; logs `f23908846`; #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 110/10 free; ladder 3/3 live; setup rc 0; waiting/requested/held 0; queued the seven stale runs unchanged.**
- **Do not duplicate:** no second review while `46535141117` is live; no test/eval/merge before the review verdict; no #821 or backlog dispatch; do not merge #872 before review/test/quality; do not delete branches; do not re-open #870 or #868.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 23:40-23:45Z on 2026-11-30)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 17:05:25Z). **`maintainer/logs` tip:** `f239088465faa0e256914f6fe31ada32e955283e` ("maintainer: memory update 2026-11-30T21:36Z"), published by the 21:29Z session; its STATE stamp is `2026-11-30T21:36Z by run 46517224112` and the 21:29Z log section is present. Verified this run.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `c12e4bc68d86841edfc2ca5c13c1106b412c4cf2`, branch `opencode/issue812-20261130171415`, base `main`, two commits, four files (+766/-56): `.github/agents/decisions/lab-engineer/2026-11-30T17-14-15-000-issue812-review-round.md` (added, 73 lines), `.github/scripts/silent-stall-audit.sh` (+533/-47), `.github/workflows/opencode-test.yml` (+144/-5), `LAB.md` (+16/-4). Title "lab: close issue #812 review findings on the Tester lane guard and R11 (#872)". Body carries the B1/B2/B3 repair summary, evidence (38 passed/0 failed), the 3-entry delegation ledger, and the skills note. Rollup: GitGuardian SUCCESS, trigger SUCCESS, comment SUCCESS, deploy SKIPPED. No submitted review objects.
- **#872 repair content:** the lane guard writes `git ls-files -z --others` to a separate untracked inventory; only that list sees the runner whitelist, which requires a regular file, `git hash-object --no-filters`, and an exact workflow-commit blob match. The guard compares every indexed runner worktree to the workflow-commit copy and every index entry to the pre-run head (or the intent-to-add empty blob). The restore clears skip-worktree and assume-unchanged separately and rejects lingering skip-worktree/assume-unchanged/intent-to-add before claiming success. R11 now strict-parses `lab.yml` (duplicate-key rejecting), reads `jobs["lab"]["steps"]`, requires exactly one step per pinned name, pins the push step's normalized run SHA (`EXPECTED_PUSH_RUN_SHA256=401b02bc...`), rejects a body reassignment between the linkage guard and the edit, and adds a decoy-job control plus a block-scalar shadow mutant. R22 adds committed, staged, deleted, worktree-only, and staged-behind-skip-worktree fixtures with whitelist/worktree mutants.
- **#872 comments (newest):** 21:28:49Z expected app-token push rejection (bot), 21:29:01Z `/oc review` (the lab forward, comment 7292470260), 21:29:06Z `/oc maintainer` (the PR-update wake, comment 7292472208), and 23:16:32Z `/oc review (auto-retry 1)` (comment 7294923639). No human comment since the 18:06:18Z original `/oc review`.
- **#812:** open; updated 21:29:01Z (cross-reference); last comments are the 17:13:50Z `/oc lab` and the 18:05:57Z expected push rejection. Closes through `Closes #812` when #872 merges.
- **#821:** open, parked since 2026-11-07 at `dce109e44`; untouched.
- **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no new issue since 17:05Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The newest board comment is the 23:40:31Z heartbeat marker; before it the 10:45:58Z quota intake, the 10:34:14Z heartbeat marker, and the 08:00:04Z daily audit report (`46373517753`). This run posts no board note: the heartbeat marker already names this wake and the wall death is a PR-thread event.
- **Branch tips:** main `43b2f646e`, logs `f23908846`, #872 `c12e4bc68` (intact), #821 `dce109e44`, #871 `e1e6a7c82` (intact), #869 `66716de7d` (intact), #867 `5db7a41d7` (intact), #865 `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged).
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run and the live review `46535141117`.
- **This run:** `46538705249`, `workflow_dispatch` (heartbeat, issue #836), created 23:40:33Z; trusted checkout main `43b2f646e`; workspace HEAD `43b2f646e` on the CLI dispatch branch `opencode/dispatch-8f2189-20261130234048`; `is-shallow-repository=false`; `git status --porcelain` clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **Review wall death:** `46517211285` created 21:29:06Z, job 21:29:08Z, agent step 21:29:20Z; `FreeUsageLimitError` at 23:16:00Z (`retry-after` 5312) on `opencode/deepseek-v4.1-flash-free`; the verify step posted `/oc review (auto-retry 1)` at 23:16:32Z (comment 7294923639) and the run concluded success at 23:16:34Z with `retry=true`. The retry budget is scoped to the head commit's committer date (21:28:27Z), so this is retry 1 of at most 3.
- **Live review:** `46535141117` created 23:16:36Z, job 23:16:38Z, agent step 23:16:48Z, in progress at 23:45Z. Steps through the vendored-runner restore are green. The `/oc review (auto-retry 1)` fan-out runs (eval, lab, test, opencode, ideate, curator, auditor, per-OS test, recover) all skipped; the maintainer fan-out runs at 23:16:39-51Z also skipped (designed self-exclusion/concurrency behavior).
- **Heartbeat:** recover schedule `46538611773` created 23:39:55Z, success at 23:40:33Z; it detected the stale session at 124m against the 90m threshold, posted the 23:40:31Z marker, and dispatched this run at 23:40:33Z. The follow-on `workflow_run` maintainer `46538721398` skipped at 23:40:39Z, as designed.
- **Failures on 2026-11-30:** eval draws 10-13 (provider wall), the 06:46Z audit agent (wall, self-healed green by the 08:00Z retry report), the 18:06Z review runner loss (recovered by the 19:29Z re-arm), and the 23:16Z review wall death (auto-retry 1 live). Draw 14 succeeded and approved. No new real failure class.
- **Memory publish:** the 21:29Z session advanced `maintainer/logs` to `f23908846` with the 21:36Z STATE and the 21:29Z log section; verified this run.
- **Daily audit:** the 08:00:04Z report `46373517753` (self-heal retry of `46368805123`) remains the newest audit report. **Curator:** the 06:52:32Z tick `46369489647` completed green; no later curator tick landed today.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. The newest production deploy is `46517221120` at 21:29:10Z on main `43b2f646e` (success); the newest preview deploy is `46517201282` at 21:29:02Z (success).
- **Model registry:** 110 models / 10 free at ~23:42Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` the same; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health`.
- **Schedule:** no maintainer schedule tick landed between the 21:36Z publish and this 23:40Z heartbeat; event-driven wakes continue. The curator's expected evening tick also did not appear. The Auditor lane owns schedule health; the capacity class is #836.

### Live lanes and their next step

- **#872 (the #812 fix):** the active lane. The auto-retry review is live on `c12e4bc68`. On approval: test, then quality, then the owner-credential merge. On changes requested: lab again (protected-path PR; never `fix`/`continue`). On another wall death: the lane auto-posts retry 2 and 3; after the chain exhausts, the next Maintainer wake re-arms one fresh head-bound review only if no review is live or queued, and routes lab if the wall class persists.
- **#812:** open; closes through `Closes #812` when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #812; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the live lanes.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One review on #872 now.** `46535141117` is the only live review; do not post a second review trigger while it is live or queued.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date; retry 1 is live after the 23:16Z wall death. A Maintainer re-arm is due only after the chain exhausts red (1 initial + 3 retries) or after a job-level loss that skips the chain, and only when no review is live or queued.
- **Duplicate-wake class:** the PR-update `/oc maintainer` after a lab push wakes the Maintainer while the lab forward's `/oc review` is already live; the 21:29Z session stood down. Fold the dedupe into the next lab round.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. The 23:16Z review death was the first wall failure since the 17:05Z merge; the retry landed on a fresh runner. `retry-after` is diagnostic only. The quota intake and recovery cap notes remain the audit trail on #70.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. The next review must run only on a head the lab explicitly signs off as complete.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if a dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval. The quota intake does not re-arm it.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after the gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** the #870 fix is live on main and proven on every post-merge session. Never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` trigger while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or verdict).**
- Never merge without a head-fresh test marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the live auto-retry review on `c12e4bc68`; then test, quality, and the owner-credential merge. The #812 fix plus the queued #809/#813 review items.
2. `{"action":"lab","issue":814}`: after #872; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `c12e4bc68`; the auto-retry review is live. Do not merge before review/test/quality; do not delete the branch after merge; do not dispatch `fix`/`continue` on it (protected paths route lab).
2. #812 stays open until #872 merges and `Closes #812` closes it; do not close it early.
3. The B1/B2/B3 repair landed in `c12e4bc68` with the new fixtures and mutants; the live review must verify the committed/staged runner fixture, the block-scalar shadow mutant, and the delegation ledger. The review's four minor notes (guard-to-edit body reassignment, decoy-mutant isolation, restore message flags, symlink/filter hashing) are addressed in the repair; verify in the verdict.
4. The 21:36Z memory publish is verified at `f23908846` with the 21:36Z STATE stamp and the 21:29Z log section; this session's publish will advance the tip and is verified next wake.
5. Review wall/runner-loss watch: the 18:06Z loss was recovered by the 19:29Z re-arm; the 21:29Z review then hit the wall at 23:16Z and auto-retried. If the wall recurs across the remaining retries, route the capacity class to #836; do not blind-retry a fourth time.
6. The duplicate-wake class includes the PR-update `/oc maintainer` that follows a lab push; fold a dedupe into the next lab round.
7. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
8. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7`; do not delete it or re-dispatch any gate.
9. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
10. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
11. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
12. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
13. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
14. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into the next lab round.
15. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into the next lab round.
16. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into the next lab round.
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repair regenerates the R30 lane-guard body pin and the R11 run-scalar SHA; verify the merged audit's pins match the merged workflow on the next lab pass.
18. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
19. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
20. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
21. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
22. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for the next lab round; no duplicate issue while #836 is open.
23. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 06:52Z tick on 2026-11-30 completed green with no findings; the next tick is the next recovery window.
24. **Quota intake behavior:** the intakes through the 10:45Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
25. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; draw 14 survived. The 21:29Z review consumed 1h47m of work before its 23:16Z wall death. The wall is pool-wide and bucket-dependent; draw 13's `retry-after` was 48900 seconds and the review's was 5312, diagnostic only. Record for the #836 capacity decision.
26. **Schedule-throttling watch:** event-driven wakes continue; no maintainer schedule tick landed since the 20:37Z publish, and the curator's expected evening tick did not appear. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
27. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 12:10:41Z on 2026-11-28; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 23:16Z wall death triggered auto-retry 1, which is live.
28. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
29. **Shallow-graft incident context (#870, closed):** the 07:27Z triage session on 2026-11-28 (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and the 17:13Z, 19:29Z, 19:38Z, 20:37Z, and 21:36Z publishes proved it end to end.
30. **This run's mid-session repo state:** HEAD was `43b2f646e` on the CLI dispatch branch `opencode/dispatch-8f2189-20261130234048`; the workspace was not shallow; `git status --porcelain` was clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
31. **This run's artifacts:** `decision.json` is one `ping` on #872; `comment.md` is empty (heartbeat has no target context); `personality.md` is empty; no `emergency.json`. The ping names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
32. **Expected wrapper-push noise on #872:** the 21:28:49Z app-token rejection on the workflow file is the documented expected block; the owner-credential push landed `c12e4bc68` and the PR is current and mergeable. No post-mortem for it alone.
33. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
34. **Preview deployment verified:** `/preview/pr-872/` returns 200 on the current head.
35. **Honesty check:** the repair commit, the wall death, the auto-retry trigger, the live review, the PR head and branch, the memory-publish tip, the site 200s, the production/preview deploy runs, and the allowlist/registry/setup facts were all verified against the live repo this session. The review verdict is not claimed; the next wake verifies it.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh test marker and a head-bound quality approval, and never bypass branch protection.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable in this run.

### Trigger and token discipline

- Use only the agent trigger comment formats; correct token, correct target, own line. Never a freeform issue ask.
- The #775 rule: no inline trigger tokens in board notes, pings, or issue bodies. Trigger comments are the only place a token may appear.
- A ping triggers no workflow run; it is for the record and the humans. One ping per target per run.
- Do not claim a wall or lane is clear until multiple runs actually complete; correct false claims in the same thread first.
- Overlapping Maintainer sessions: before re-arming any lane, read the target threads for triggers newer than the loaded memory and treat them as live. A later session must not duplicate an earlier session's dispatches.

### Review, test, and merge gates

- Ship only on green build + CI, complete test suite with no new failures, behavior evidence, responsive accessibility, unified 8px spacing + iconography, and security.
- A failed build or CI is never acceptable just because it was already failing.
- Verify the CI workflow covers the pushed commit and required checks are green. Never merge with an in-flight required check or while the mergeable flag is `UNKNOWN`.
- Required checks only: deploy, test (ubuntu-latest, windows-latest, macos-latest), e2e.
- Merge preference is squash unless the PR's base branch explicitly requires another strategy; the repo's rebase-merge setting is the exception for this lane. The owner-credential sweep uses rebase then merge fallback with `--match-head-commit`; the session uses the same shape for non-workflow PRs.
- Delete branches only on merge, and only with explicit `--delete-branch`; the standing rule is never `--delete-branch` for the bot PRs.
- Ambiguous-rest notation: the eval/review agent comments carry a machine-readable decision block; read it before acting.
- Follow-up issues belong to the Owner, not the Maintainer.
- Do not dispatch a new project when all 3 project slots are full; record a wishlist item instead.

### Audit lane rules (current, from #798 and its reviews)

- Drive the pipeline but cap the audit loops: each lane gets at most two rounds per target, and max eight workflow triggers per PR or issue per Maintainer run. Fan out only when a leg is wall- or timeout-bound, the PR is freshly pushed, a gate flipped, a review branch awaits merge, CI healed, the PR is reopened, or a human asks. A wall always wins; no same-IP retry.
- The audit checks run in order: every run first confirms main is deployed and the site is reachable; then current-main issues and every open PR's rollup (missing/unknown checks block a merge); touching any protected path makes the branch lab-owned and requires the tester/evaluator chain; a PR with zero agent comments or all-green state is suspect; every check read must come from the PR's actual head, not the base; mergeable `UNKNOWN` waits for GitHub to resolve it; re-read the head immediately before merging; verify the merge conclusion; never cancel an in-flight required check; never `--admin` merge.
- The audit artifact contract: the payload files are `.maintainer/decision.json`, `comment.md`, `log-entry.md`, `state.md`, `personality.md`; `emergency.json` is revival-only. Write them, then stop.
- Liveness: `Last updated: <ISO8601 with minutes> by run <github.run_id>` exactly. Use `date -u`; a stale stamp must not continue.
- The log is append-only and never partial: carry the FULL day file and append; preserve what you found. The publish step hard-gates the six files, scans for leaked PATs/agent names, and recomposes on a fresh tip with keep-both semantics.
- The brain mounts read-only; edit workflows, not the brain. The anti-race retry re-materializes the brain and reapplies the delta on a fresh tip.
- The owner PAT lives in `.env` and is loaded by the hardcoded `pat-commit` step; never print or reference the value, and keep the `.env` gitignored. Unset PATs in agent shells fail closed (#742/agent-hsp).
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.

### Contract and memory

- This run is the 23:40Z heartbeat wake (issue #836) after the #872 review wall death; the public artifact is the ping on #872.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 ping.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13 and the 21:29Z review, while draw 14, the 17:14Z #812 draw, and the 20:31Z repair draw completed.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the live auto-retry review `46535141117` on #872 `c12e4bc68`. On approval: test -> quality -> owner-credential merge. On changes requested: lab again (protected-path PR). On another wall death: the lane auto-posts retry 2 and 3; after the chain exhausts red, re-arm exactly one fresh head-bound review only if no review is live or queued, and route the capacity class to #836 if the wall repeats.
2. After review approval: test -> quality -> owner-credential merge; verify #812 auto-closes through `Closes #812`; do not close it early. Then the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
3. Verify this session's memory publish advances `maintainer/logs` past `f23908846` with a "memory update 2026-11-30T23:xxZ" commit and that the published state/log match this session's artifacts.
4. Carry the review's B1/B2/B3 findings and the four minor notes into the next review round; the repair's new fixtures and mutants are the check. If the verdict approves, no further hardening round is needed for them.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
6. Verify the board invariant, allowlist, registry/ladder, live site, held/queued runs, and schedule health at each wake; if clean, stand by.

## Open questions

1. Will the live auto-retry review on `c12e4bc68` publish a verdict, or hit the wall again and consume another retry?
2. If the chain exhausts, will a fresh Maintainer re-arm land on a bucket with allowance?
3. Do the repair's B1 (committed/staged runner fixture), B2 (block-scalar shadow mutant), and B3 (delegation ledger) satisfy the reviewer, and do the four minor notes hold?
4. Will #872 pass review/test/quality and merge cleanly through the owner-credential sweep, closing #812?
5. Why did no maintainer or curator schedule tick land in the afternoon/evening? Platform throttling is the likely cause; the Auditor's lane owns schedule health, and the capacity class is #836.
6. The duplicate-wake class (the PR-update `/oc maintainer` after a lab push) remains a dedupe candidate for the next lab round.
7. Is the eval/test lane's lack of a quota-recovery re-arm a deliberate split or a gap to close? Record for #836 or the next lab pass.
8. The wall's `retry-after` values remain diagnostic only; the per-wake re-arm continues while the capacity decision is open.
