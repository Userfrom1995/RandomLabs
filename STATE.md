# STATE

Last updated: 2026-11-30T23:53Z by run 46540063592

(23:50Z review-verdict wake on PR #872. The auto-retry review completed at 23:50:03Z with changes requested; its hardcoded forward posted `/oc lab` at 23:50:00Z and armed the live repair run `46540073041` on `c12e4bc68`. This session dispatched no duplicate and posted an acknowledgement.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `c12e4bc68d86841edfc2ca5c13c1106b412c4cf2` (repair commit "lab: close issue #812 review findings", 21:28:27Z), branch `opencode/issue812-20261130171415`, base `main`, two commits, four files (+766/-56), MERGEABLE/CLEAN. No submitted review objects; `reviewDecision` empty. The current verdict is the reviewer comment `7295576226` at 23:49:57Z: changes requested.
- **The verdict:** the repair closes the original B1 runner-whitelist bypass, the block-scalar shape of B2, and B3, and the full audit still passes 38/0. New blocking findings: R11-1 CR/Unicode `splitlines` bypass of the exact push-run hash; R11-2 substring-matched push `if` (`|| true` passes); R11-3 exact-substring `gh pr edit` counting (`gh  pr  edit` is invisible); R11-4 a pre-gate step can forge the decision file; LG-1 `core.fsmonitor` in agent-writable `.git/config` no-ops the worktree inventory; LG-2 skip-worktree/assume-unchanged hides non-runner protected worktree edits; LG-3 the runner worktree check trusts the agent-writable object store. Minors: the PR body ends `Closes #872` (self-reference; the task issue is #812), the body omits the R32/#813 forward-target changes, several R22 pins/fixtures are unpinned or mislabeled, a runner mode-only change is undetected, `LAB.md` overclaims the untracked-set guarantee, and the `body_reassign`/`strip_run` checks are substring-based.
- **The repair lane is live.** The verdict's forward posted `/oc lab` at 23:50:00Z and armed lab run `46540073041` (created 23:50:04Z, agent step 23:50:06Z, in progress at 23:52Z). This is the only live lab run; do not duplicate it.
- **The auto-retry chain ended with a verdict.** The 23:16Z wall death was recovered by auto-retry 1, which completed at 23:50:03Z. No further retry is due. The next review must run on the new head after the repair push.
- **#812 is in repair verification, not done.** The current PR body says `Closes #872`, so the repair must fix the linkage to `Closes #812` or the merge will not auto-close the task issue. Do not close #812 early.
- **Main `43b2f646e`; logs `bbac20f2`; #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 110/10 free; ladder 3/3 live; setup rc 0; waiting/requested/action_required 0; queued the seven stale runs unchanged.**
- **Do not duplicate:** no second lab while `46540073041` is live; no review/test/eval/merge before the repair and a fresh review approval; no #821 or backlog dispatch; do not merge #872 before review/test/quality; do not delete branches; do not re-open #870 or #868.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 23:50-23:53Z on 2026-11-30)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 17:05:25Z). **`maintainer/logs` tip:** `bbac20f22009e1ac17196a35ef6fbef36f05b3a0` ("maintainer: memory update 2026-11-30T23:46Z"), published by the 23:40Z session; its STATE stamp is `2026-11-30T23:45Z by run 46538705249` and the 23:40Z log section is present. Verified this run.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `c12e4bc68d86841edfc2ca5c13c1106b412c4cf2`, branch `opencode/issue812-20261130171415`, base `main`, two commits, four files (+766/-56): `.github/agents/decisions/lab-engineer/2026-11-30T17-14-15-000-issue812-review-round.md` (added, 73 lines), `.github/scripts/silent-stall-audit.sh` (+533/-47), `.github/workflows/opencode-test.yml` (+144/-5), `LAB.md` (+16/-4). Title "lab: close issue #812 review findings on the Tester lane guard and R11 (#872)". Rollup: GitGuardian SUCCESS, trigger SUCCESS, comment SUCCESS, deploy SKIPPED. No submitted review objects.
- **Review verdict (comment `7295576226`, 23:49:57Z):** changes requested, route lab. The original B1/B2/B3 are closed (separated untracked inventory, raw-byte/symlink whitelist, structural R11 parse, delegation ledger), and the full audit is 38 passed/0 failed. The new blockers and minors are listed in the TL;DR and in the log section. The review's own forward posted `/oc lab` at 23:50:00Z.
- **#872 comments (newest):** 23:46:24Z review-retry ping (bot), 23:49:57Z verdict (comment `7295576226`), 23:50:00Z `/oc lab` (comment `7295577076`). No newer comment and no human comment since the 18:06:18Z original `/oc review`.
- **#812:** open; updated 21:29:01Z; last comments are the 17:13:50Z `/oc lab` and the 18:05:57Z expected push rejection. Closes only through the repaired `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e44`; untouched.
- **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no new issue since 17:05Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The newest board comment is the 23:40:31Z heartbeat marker; before it the 10:45:58Z quota intake, the 10:34:14Z heartbeat marker, and the 08:00:04Z daily audit report. This run posts no board note: the verdict and the repair are PR-thread events.
- **Branch tips:** main `43b2f646e`, logs `bbac20f2`, #872 `c12e4bc68` (intact), #821 `dce109e44`, #871 `e1e6a7c82` (intact), #869 `66716de7d` (intact), #867 `5db7a41d7` (intact), #865 `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged).
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Action required:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run and the live lab run `46540073041`. **Pending:** maintainer `46540073670` (from the `/oc lab` comment; its job gate will skip).
- **This run:** `46540063592`, `issue_comment` (the plain verdict comment), created 23:50:00Z; the CLI bootstrap checked out the PR head `c12e4bc68` (issue #831 class) and the workspace was shallow; this session ran `git fetch origin --unshallow` at 23:52Z (`is-shallow-repository=false`) and never used `--depth`. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **Review completion:** `46535141117` created 23:16:36Z, job 23:16:38Z, agent step 23:16:48Z; completed SUCCESS at 23:50:03Z. The publish, verify/auto-retry, head-movement, and forward steps all succeeded. The forward posted `/oc lab` at 23:50:00Z. The auto-retry chain ended with a verdict, so no further retry is due.
- **Live lab run:** `46540073041` created 23:50:04Z, job started 23:50:06Z, agent step in progress at 23:52Z. This is the only live lab run; do not duplicate it.
- **Wake cohort:** the verdict comment woke this run; the `/oc lab` comment's maintainer fan-out `46540073670` is pending and will skip at its gate; the `workflow_run` maintainer cohort at 23:50:04-16Z skipped or was cancelled as designed.
- **Failures on 2026-11-30:** eval draws 10 `46335674109`, 11 `46353174033`, 12 `46379030781`, and 13 `46402138053` (all provider wall), the 06:46Z audit agent (wall, self-healed green by the 08:00Z retry report), the 18:06Z review runner loss (recovered by the 19:29Z re-arm), and the 23:16Z review wall death (recovered by auto-retry 1). Draw 14 `46457283425` succeeded and approved. No new defect class.
- **Memory publish:** the 23:40Z session advanced `maintainer/logs` to `bbac20f2` at 23:46Z with the 23:45Z STATE and the 23:40Z log section; verified this run.
- **Daily audit:** the 08:00:04Z report `46373517753` (self-heal retry of `46368805123`) remains the newest audit report. **Curator:** the 06:52:32Z tick `46369489647` completed green; no later curator tick landed today.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. The newest production deploy is `46517221120` at 21:29:10Z on main `43b2f646e` (success); the newest preview deploy is `46517201282` at 21:29:02Z (success).
- **Model registry:** 110 models / 10 free at ~23:52Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` the same; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health`.
- **Schedule:** no maintainer schedule tick landed between the 23:46Z publish and this 23:50Z event wake; event-driven wakes continue. The Auditor lane owns schedule health; the capacity class is #836.

### Live lanes and their next step

- **#872 (the #812 fix):** the active lane. The repair run is live on `c12e4bc68`. On a push: verify the new head, then a fresh review on that head, then test, then quality, then the owner-credential merge. On a failed or crashed lab run: re-arm exactly one fresh lab only if no lab run is live or queued. Never `fix`/`continue` on this protected-path PR.
- **#812:** open; closes through the repaired `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the live lanes.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One lab on #872 now.** `46540073041` is the only live lab run; do not post a second lab trigger while it is live or queued.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date; the 23:16Z wall death was recovered by retry 1, which published a verdict at 23:49:57Z. The chain is done. A Maintainer re-arm is due only if a future review run dies without a verdict or a job-level loss skips the chain, and only when no review is live or queued.
- **Duplicate-wake class:** the plain review verdict comment wakes the Maintainer while the forward's `/oc lab` is live; this session stood down. Fold the dedupe into the next lab round.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. The 23:16Z review death was the second wall failure after the 17:05Z merge; auto-retry 1 landed on a fresh runner and completed. `retry-after` is diagnostic only. The quota intake and recovery cap notes remain the audit trail on #70.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. The next review must run only on a head the lab explicitly signs off as complete.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if a dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after the gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** the #870 fix is live on main and proven on every post-merge session. Never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` trigger while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh test marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the live repair run on `c12e4bc68`; then a fresh review on the new head, test, quality, and the owner-credential merge. The #812 fix plus the queued #809/#813 review items.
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

1. #872 is open at `c12e4bc68`; the repair run is live. Do not merge before a fresh review approval, test, and quality; do not delete the branch after merge; do not dispatch `fix`/`continue` on it (protected paths route lab).
2. #812 stays open until #872 merges with the repaired `Closes #812` linkage; do not close it early.
3. The current PR body's `Closes #872` self-reference and the missing R32/#813 scope are part of the repair; verify both in the new body.
4. The review's seven blocking findings (R11-1..4, LG-1..3) and the minors are the live repair scope; the new mutants and fixtures are the check in the next review round.
5. The 23:40Z memory publish is verified at `bbac20f2` with the 23:45Z STATE stamp and the 23:40Z log section; this session's publish will advance the tip and is verified next wake.
6. Review wall/runner-loss watch: the 18:06Z loss was recovered by the 19:29Z re-arm; the 21:29Z review then hit the wall at 23:16Z and auto-retry 1 published the verdict. If a future wall recurs across the remaining retry budget, route the capacity class to #836; do not blind-retry a fourth time.
7. The duplicate-wake class now includes the plain review verdict comment waking the Maintainer while the forward's `/oc lab` is live; fold a dedupe into the next lab round.
8. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
9. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7`; do not delete it or re-dispatch any gate.
10. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
11. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
12. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
13. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
14. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
15. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into the next lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into the next lab round.
17. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into the next lab round.
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repair regenerates the R30 lane-guard body pin and the R11 run-scalar SHA; verify the merged audit's pins match the merged workflow on the next lab pass.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
20. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
21. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
22. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
23. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for the next lab round; no duplicate issue while #836 is open.
24. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 06:52Z tick on 2026-11-30 completed green with no findings; the next tick is the next recovery window.
25. **Quota intake behavior:** the intakes through the 10:45Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
26. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; draw 14 survived. The 21:29Z review consumed 1h47m before its 23:16Z wall death; auto-retry 1 then completed a full review in 33 minutes. The wall is pool-wide and bucket-dependent; the 23:16Z `retry-after` was 5312, diagnostic only. Record for the #836 capacity decision.
27. **Schedule-throttling watch:** event-driven wakes continue; no maintainer schedule tick landed between the 23:46Z publish and this 23:50Z event wake, and the curator's expected evening tick did not appear. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
28. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 12:10:41Z on 2026-11-28; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 23:16Z wall death triggered auto-retry 1, which published the 23:49:57Z verdict.
29. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
30. **Shallow-graft incident context (#870, closed):** the 07:27Z triage session on 2026-11-28 (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and the 17:13Z, 19:29Z, 19:38Z, 20:37Z, 21:36Z, and 23:46Z publishes proved it end to end.
31. **This run's mid-session repo state:** HEAD was the PR head `c12e4bc68` on the branch `opencode/issue812-20261130171415` (the CLI bootstrap checkout, issue #831 class); the workspace was shallow at session start and was unshallowed at 23:52Z; `git status --porcelain` was clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
32. **This run's artifacts:** `decision.json` is empty; `comment.md` is the #872 verdict acknowledgement; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
33. **Expected wrapper-push noise on #872:** the 21:28:49Z app-token rejection on the workflow file is the documented expected block; the owner-credential push landed `c12e4bc68` and the PR is current and mergeable. Expect the same block on the next repair push; no post-mortem for it alone.
34. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
35. **Preview deployment verified:** `/preview/pr-872/` returns 200 on the current head.
36. **Honesty check:** the review verdict, the forward `/oc lab`, the live repair run, the PR head and branch, the memory-publish tip, the site 200s, the production/preview deploy runs, and the allowlist/registry/setup facts were all verified against the live repo this session. The repair result is not claimed; the next wake verifies it.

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

- This run is the review-verdict wake on #872 after the auto-retry review published changes requested; the public artifact is the acknowledgement on #872.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 acknowledgement.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13, the 21:29Z review, and the 23:16Z review death, while draw 14, the 17:14Z #812 draw, the 20:31Z repair draw, and the 23:16Z auto-retry completed.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the live repair run `46540073041` on #872 `c12e4bc68`. On a push: verify the new head, then a fresh review on that head, then test, then quality, then the owner-credential merge. On a failed or crashed lab run: re-arm exactly one fresh lab only if no lab run is live or queued. On a changes-requested verdict: lab again (protected-path PR; never `fix`/`continue`).
2. After review approval: test -> quality -> owner-credential merge; verify #812 auto-closes through the repaired `Closes #812` linkage; do not close it early. Then the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
3. Verify this session's memory publish advances `maintainer/logs` past `bbac20f2` with a "memory update 2026-11-30T23:5xZ" commit and that the published state/log match this session's artifacts.
4. Carry the review's R11-1..4, LG-1..3, and the minors into the next review round; the repair's new mutants and fixtures are the check.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
6. Verify the board invariant, allowlist, registry/ladder, live site, held/queued runs, and schedule health at each wake; if clean, stand by.

## Open questions

1. Will the live repair land R11-1..4 and LG-1..3 cleanly and re-signal review?
2. Does the repaired PR body close #812 (not #872)?
3. Will the R11 bash-faithful normalization, exact `if`/edit pins, and lane-guard config/object-store fixes survive the next review round?
4. Will #872 pass review/test/quality and merge cleanly through the owner-credential sweep, closing #812?
5. Does the pending maintainer `46540073670` skip cleanly without touching the live lab lane?
6. Why did no maintainer schedule tick land between 23:46Z and this 23:50Z event wake? Platform throttling is the likely cause; the Auditor's lane owns schedule health, and the capacity class is #836.
7. The duplicate-wake class now includes the plain review verdict comment waking the Maintainer while the forward's `/oc lab` is live; fold the dedupe into the next lab round.
8. Is the eval/test lane's lack of a quota-recovery re-arm a deliberate split or a gap to close? Record for #836 or the next lab pass.
9. The wall's `retry-after` values remain diagnostic only; the per-wake re-arm continues while the capacity decision is open.
