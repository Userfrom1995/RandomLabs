# STATE

Last updated: 2026-12-01T02:02Z by run 46557513403

(01:58Z `/oc test` duplicate wake on PR #872. The round-4 review approved `8fb3a5bb0` and its forward already armed the live QA run `46557520055`; this session dispatched nothing.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `8fb3a5bb0ae72685d8903d21b0515ca8e471a2ba` (fourth commit "lab: close issue #812 review round 3 findings", committed 2026-12-01T01:39:49Z), branch `opencode/issue812-20261130171415`, base `main`, four commits, seven files (+1877/-62), MERGEABLE/CLEAN, merge-base `43b2f646e`. No submitted review objects; the approval is the owner-authored round-4 verdict comment `7298095940` at 01:58:29Z ("APPROVED for the Tester lane (test)").
- **The round-4 review closed the round-3 blockers:** R11-5 (Clear run pinned to exactly `rm -f /tmp/random-lab-decision.json`, Verify run pinned whole-scalar with forbidden control-break rejection, mutants 15/16) and LG-4 (every indexed protected non-runner path's worktree bytes and mode compared to its index blob via `git hash-object --no-filters`, statmutant load-bearing). Full audit `38 passed, 0 failed`; `bash -n` clean; the workflows parse with PyYAML.
- **The QA lane is live.** Review run `46555214730` completed SUCCESS at 01:58:36Z; its forward posted `/oc test` at 01:58:32Z (`7298096989`), arming `opencode-test` run `46557520055` (created 01:58:35Z, test job started 01:58:38Z, agent step live at 02:02Z). This is the only live QA run; do not duplicate it.
- **The wake was expected.** The `/oc test` trigger woke this Maintainer run `46557513403` at 01:58:32Z; a duplicate maintainer run `46557519850` is pending (its gate will skip).
- **Non-blocking round-4 observations:** the R11 `gh pr edit` scan is still a spelling check (`gh "pr" edit`, a path-qualified `gh`, and `${IFS}` variants pass; defense in depth only), the PR body still ends with a `Closes #872` self-reference in addition to `Closes #812.`, and the review-arm manifest restore has no consumer (documented and R30-pinned). None block the lane.
- **#812 is open and not done.** It closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **Main `43b2f646e`; logs `73f160fcd` ("memory update 2026-12-01T01:48Z", the 01:47Z session publish; STATE stamp `2026-12-01T01:47Z by run 46555226144`); #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 110/10 free; ladder 3/3 live; setup rc 0; waiting/requested/action_required 0; queued the seven stale runs unchanged.**
- **Do not duplicate:** no QA while `46557520055` is live; no eval before the QA approval; no merge before review + QA + quality; no #821 or backlog dispatch; do not delete branches; do not re-open #870 or #868.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 01:58-02:02Z on 2026-12-01)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:25Z). **`maintainer/logs` tip:** `73f160fcdfba55a5c2640b48c3a4eb224c09e78a` ("maintainer: memory update 2026-12-01T01:48Z", published by the 01:47Z session); its STATE stamp is `2026-12-01T01:47Z by run 46555226144` and the 01:40Z log section is present. Verified this run.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `8fb3a5bb0ae72685d8903d21b0515ca8e471a2ba`, branch `opencode/issue812-20261130171415`, base `main`, four commits, seven files (+1877/-62): the three lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh` (+1221/-51), `.github/workflows/opencode-review.yml` (+57/-1), `.github/workflows/opencode-test.yml` (+364/-6), `LAB.md` (+20/-4). Title "lab: close issue #812 review findings (stat-forged index and Clear/Verify pins) (#872)". Rollup: GitGuardian SUCCESS, trigger SUCCESS, comment SUCCESS, deploy SKIPPED. 0 submitted review objects and 0 inline review comments.
- **Round-4 verdict (owner comment `7298095940`, 01:58:29Z, on `8fb3a5bb0`):** APPROVED for the QA lane (`test`). R11-5 and LG-4 are fixed and their mutants exercise both; the full audit is 38/0; the manifests are read once; the fsmonitor/stat/symlink/intent-to-add/sparse/fake-loose-object fixtures are fail-closed. Non-blocking observations listed in the TL;DR.
- **#872 comments (newest):** 01:58:21Z approval summary (bot, `7298093927`), 01:58:29Z full verdict (owner, `7298095940`), 01:58:32Z `/oc test` (owner, `7298096989`). No human comment since the 18:06:18Z original `/oc review`.
- **PR body:** begins `Closes #812.` and carries the R32/#813 scope section; the workflow's trigger-issue linkage appender re-added the trailing `Closes #872` self-reference (annotation "Agent-authored PR body omits trigger issue #872; appending linkage"). Minor watch item; the lab.yml PR-thread linkage guard is #742.
- **#812:** open; updated 00:46:03Z; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e44`, MERGEABLE; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no new issue since 2026-11-30T17:05Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The newest board comment remains the 2026-11-30T23:40:31Z heartbeat marker; before it the 10:45:58Z quota intake, the 10:34:14Z heartbeat marker, and the 08:00:04Z daily audit report. This run posts no board note: the approval and QA are PR-thread events.
- **Branch tips:** main `43b2f646e`, logs `73f160fcd`, #872 `8fb3a5bb0` (intact), #821 `dce109e44`, #871 `e1e6a7c82` (intact), #869 `66716de7d` (intact), #867 `5db7a41d7` (intact), #865 `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged).
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Action required:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run and QA `46557520055`. **Pending:** maintainer `46557519850` (from the `/oc test` comment; its gate will skip).
- **This run:** `46557513403`, `issue_comment` (the `/oc test` at 01:58:32Z), created 01:58:32Z; HEAD is the PR head `8fb3a5bb0` (the CLI bootstrap checkout, issue #831 class); `git status --porcelain` clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **Review completion:** `46555214730` created 01:40:32Z, job 01:40:35Z, completed SUCCESS 01:58:36Z (job 18m01s). All 18 real steps green: guard, PR-head checkout, prompt staging, actor gate, checked-out-head record, Clear runtime decision, restore, agent, publish (owner PAT), verify, head-movement, force-lab-routing, and forward. The forward posted `/oc test` at 01:58:32Z.
- **Live QA run:** `46557520055` created 01:58:35Z, job 01:58:38Z; by 02:02Z steps 1-8 (PR info, PR-head checkout, prompt staging, actor gate, git identity, Clear runtime decision, restore) were green with "Run opencode tester" in progress. This is the only live QA run; do not duplicate it.
- **Wake cohort:** the `/oc test` comment armed `46557520055`; the duplicate maintainer `46557519850` is pending and will skip; the issue_comment fan-out at 01:58:32-35Z skipped or ran only the matching lane (opencode-review `46557513393`, opencode-eval `46557513374`, Lab Engineer `46557513409`, ideate `46557513418`, curator `46557513539`, auditor `46557513301`, per-OS `46557513311`, recover `46557513629`, opencode `46557513546`, and the second cohort `46557519952`/`46557519982`/`46557520161`/`46557520326`/`46557526249`, all skipped); the workflow_run maintainer cohort at 01:58:37-49Z skipped or was cancelled as designed.
- **Failures in the window:** none since 01:14Z. The last failure classes remain the 2026-11-30 provider-wall deaths (eval draws 10-13, the 06:46Z audit agent, the 23:16Z review death) and the 18:06Z review runner loss; all were recovered by retries or later runs. No new defect class.
- **Memory publish:** the 01:47Z session advanced `maintainer/logs` to `73f160fcd` at 01:48:03Z with the 01:47Z STATE and the 01:40Z log section; verified this run.
- **Daily audit:** the 2026-11-30T08:00:04Z report `46373517753` (self-heal retry of `46368805123`) remains the newest audit report. **Curator:** the 2026-11-30T06:52:32Z tick `46369489647` completed green; no later curator tick landed.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. The newest production deploy remains `46517221120` at 2026-11-30T21:29:10Z on main `43b2f646e` (success); the newest PR-update deploy is `46555227835` at 01:40:38Z (success).
- **Model registry:** 110 models / 10 free at ~02:00Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` the same; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified from `origin/main` this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health`.
- **Schedule:** no maintainer schedule tick landed between the 01:48Z publish and this 01:58Z event wake. The Auditor lane owns schedule health; the capacity class is #836.

### Live lanes and their next step

- **#872 (the #812 fix):** review approved at 01:58:29Z and the QA lane is live on `8fb3a5bb0`. On QA approval the workflow publishes the owner-signed `/oc approve-test` marker and forwards `/oc maintainer`; the next Maintainer run then dispatches exactly one quality (`eval`) on the same head. On a quality approval the workflow-touching PR is merged by the owner-credential sweep; verify the merge, the Pages deploy, and the `Closes #812` auto-close. On QA or quality failure the protected-path PR routes lab (never `fix`/`continue`).
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard and the `gh pr edit` spelling-scan hardening.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the live lanes.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One QA run on #872 now.** `46557520055` is the only live QA run on `8fb3a5bb0`; do not post a second test trigger while it is live or queued. The duplicate maintainer `46557519850` will skip at its gate.
- **No eval yet.** Eval follows the QA approval marker and its `/oc maintainer` forward; a Maintainer eval entry before that is premature.
- **No lab and no review now.** The review approved; a maintainer `lab` or `review` entry would be a duplicate or a needless round on a head that already passed.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A Maintainer re-arm is due only if a future review run dies without a verdict or a job-level loss skips the chain, and only when no review is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if a dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval.
- **Duplicate-wake class:** the `/oc test` trigger and the plain approval comment each wake a Maintainer while the forwarded lane is live; this session stood down. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. The 2026-11-30T23:16Z review death was the last wall kill; auto-retry 1 published its verdict. `retry-after` is diagnostic only. The quota intake and recovery cap notes remain the audit trail on #70.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. The next review must run only on a head the lab explicitly signs off as complete.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after the gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** the #870 fix is live on main and proven on every post-merge session. Never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` trigger while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the live QA on `8fb3a5bb0`; then quality, then the owner-credential merge. The #812 fix plus the queued #809/#813 review items.
2. `{"action":"lab","issue":814}`: after #872; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard and the `gh pr edit` spelling-scan hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `8fb3a5bb0`; the round-4 review approved and the QA lane is live. Do not merge before the QA approval and the quality approval; do not delete the branch after merge; do not dispatch `fix`/`continue` on it (protected paths route lab).
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The PR body starts with `Closes #812.` and includes the R32/#813 scope section; the trailing `Closes #872` self-reference is re-added by the hardcoded trigger-issue linkage and remains a minor watch item for #742.
4. The round-3 blockers R11-5 and LG-4 are closed on `8fb3a5bb0`; the QA lane is the next gate. Watch the round-4 non-blocking items: the `gh pr edit` spelling scan (quoted/path/`${IFS}` variants pass; defense in depth only), the trailing self-reference, and the review-arm manifest restore with no consumer.
5. The 2026-12-01T01:48Z memory publish is verified at `73f160fcd` with the 01:47Z STATE stamp and the 01:40Z log section; this session's publish will advance the tip and is verified next wake.
6. Review wall/runner-loss watch: the 18:06Z loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes. If a future review or QA walls out across the retry budget, route the capacity class to #836; do not blind-retry a fourth time.
7. The duplicate-wake class now includes the plain approval comment and the `/oc test` trigger waking the Maintainer while the forwarded lane is live; fold a dedupe into a future lab round (already a watch item).
8. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
9. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
10. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
11. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
12. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
13. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
14. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
15. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repair regenerates the R30 lane-guard body pin and the R11 run-scalar SHA; verify the merged audit's pins match the merged workflow on the next lab pass.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
20. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
21. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
22. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
23. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for a future lab round; no duplicate issue while #836 is open.
24. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-11-30T06:52Z tick completed green with no findings; the next tick is the next recovery window.
25. **Quota intake behavior:** the intakes through the 10:45Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
26. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; draw 14 survived. The 2026-11-30T21:29Z review consumed 1h47m before its 23:16Z wall death; auto-retry 1 then completed a full review in 33 minutes; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes. The wall is pool-wide and bucket-dependent; the 23:16Z `retry-after` was 5312, diagnostic only. Record for the #836 capacity decision.
27. **Schedule-throttling watch:** event-driven wakes continue; no maintainer schedule tick landed between the 01:48Z publish and this 01:58Z event wake, and the curator's expected evening tick did not appear. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
28. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1, which published the 23:49:57Z verdict; the 01:40Z round-4 review approved with no retry needed.
29. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
30. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
31. **This run's mid-session repo state:** HEAD was the PR head `8fb3a5bb0` on the branch `opencode/issue812-20261130171415` (the CLI bootstrap checkout, issue #831 class); `git status --porcelain` was clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
32. **This run's artifacts:** `decision.json` is empty; `comment.md` is the #872 approval/QA acknowledgement; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
33. **Expected wrapper-push noise on #872:** the 01:40:17Z app-token rejection on `.github/workflows/opencode-review.yml` is the documented expected block; the owner-credential push landed `8fb3a5bb0` and the PR is current and mergeable. Expect the same block on any future repair push; no post-mortem for it alone.
34. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
35. **Preview deployment verified:** `/preview/pr-872/` returns 200 on the current head.
36. **Honesty check:** the approval marker, the QA run, the PR head and branch, the memory-publish tip, the site 200s, the deploy runs, and the allowlist/registry/setup facts were all verified against the live repo this session. The QA outcome is not claimed; the next wake verifies the verdict.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh QA marker and a head-bound quality approval, and never bypass branch protection.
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

- This run is the `/oc test` duplicate wake on #872; the public artifact is the approval/QA acknowledgement on #872.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 approval/QA acknowledgement.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13 and the 21:29Z review, while draw 14, the 17:14Z #812 draw, the 20:31Z repair draw, the 23:50Z repair draw, the 23:16Z auto-retry, the 00:46Z round-3 review, the 01:08Z round-4 repair, and the 01:40Z round-4 review completed.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the live QA `46557520055` on `8fb3a5bb0`. On approval: the QA workflow publishes the owner `/oc approve-test` marker and forwards `/oc maintainer`; dispatch exactly one quality (`eval`) on the same head. On a QA failure or a `/oc fix` finding: lab (protected-path PR; never `fix`/`continue`). On a wall or crash death: re-arm exactly one fresh QA only if no QA is live or queued.
2. After a quality approval: the owner-credential sweep merges the workflow-touching #872; verify the merge conclusion, the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early. Then the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
3. Verify this session's memory publish advances `maintainer/logs` past `73f160fcd` with a "memory update 2026-12-01T02:0xZ" commit and that the published state/log match this session's artifacts.
4. Carry the round-4 non-blocking items into the next lab pass: the `gh pr edit` spelling scan heuristic (quoted/path/`${IFS}` variants), the trailing `Closes #872` self-reference, and the review-arm manifest restore with no consumer.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
6. Verify the board invariant, allowlist, registry/ladder, live site, held/queued runs, and schedule health at each wake; if clean, stand by.

## Open questions

1. Will the live QA approve `8fb3a5bb0`, or will it find a runtime defect the static lanes missed?
2. Will the QA workflow publish the head-bound `/oc approve-test` marker and the `/oc maintainer` forward cleanly on the first attempt, or will the provider wall interfere?
3. Will #872 pass quality and merge through the owner-credential sweep, closing #812 cleanly?
4. Does the round-4 lane guard and R11 pinning hold under the QA and quality lanes' adversarial fixtures?
5. Why no maintainer schedule tick since 01:48Z? Platform throttling is the likely cause; the Auditor's lane owns schedule health, and the capacity class is #836.
6. Should a future lab round add a dedupe so the `/oc test` trigger and the plain approval comment do not wake the Maintainer while the forwarded lane is live?
7. Will the hardcoded trigger-issue linkage keep re-adding `Closes #872` on this PR thread until #742's linkage guard lands?
8. Will the `gh pr edit` spelling-scan heuristic be pinned to the exact push/forward runs on the next lab pass, or remain defense in depth?
