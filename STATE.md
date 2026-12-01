# STATE

Last updated: 2026-12-01T21:18Z by run 46746212265

(21:12Z duplicate `/oc maintainer` wake on #872 right after the round-9 repair landed at `516e4adf5`. The first review pass on the new head ended without a verdict and its bounded auto-retry is already live; this session stood down with an empty decision list, posted a repair/review acknowledgement, and refreshed STATE/log memory.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `516e4adf55190d125f22ddf72f7a10d6c6bc1d73` (the round-9 repair, parent `abbb38b8`), branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, ten commits, 13 files (+3323/-115), MERGEABLE with `mergeStateStatus` CLEAN. The body starts `Closes #812.` and is clean of the stale trailing self-reference (61 lines; #872 appears in prose only).
- **The round-9 repair landed at 21:11:24Z.** Lab run `46740185393` completed SUCCESS at 21:12:13, the push landed `516e4adf5`, and the lab summary posted at 21:11:45. Scope: exact job-`if` comparison for the eval/test/review arms, singleton job-set pins, the test permissions map, the `issue_comment` trigger maps, and the doubled-space/extra-job/write-all self-tests.
- **The fresh review's first pass ended without a verdict.** `/oc review` at 21:11:56 spawned review `46746179812` (21:12:00-21:13:02); its agent step failed with no published verdict, so the workflow posted `/oc review (auto-retry 1)` at 21:12:57. Auto-retry review `46746371130` started 21:13:06 and is live on `516e4adf5`. Do not dispatch a duplicate review, QA, quality, or merge.
- **This wake is the post-repair duplicate.** Run `46746212265` created 21:12:11Z from the `/oc maintainer` at 21:12:06Z; pending maintainer `46746370868` is the auto-retry comment's fan-out and will skip or stand down.
- **No gate approves the current head.** Carry the live review, then QA, the quality gate, and the owner-credential merge; #812 closes only on that merge.
- **Held 0; waiting 0; requested 0.** In progress: this run and review `46746371130`; pending: maintainer `46746370868`. The cancelled maintainer fan-outs are the expected supersessions; no failed or timed-out runs.
- **Main `43b2f646e`; logs `78bf95fd` (the 20:47Z publish, STATE stamp `2026-12-01T20:44Z by run 46740174033`); #872 branch `516e4adf5`; #821 `dce109e4`; #871 `e1e6a7c82`; #869 `66716de7d`; #867 `5db7a41d7`; #865 `818de0af3`; selector branch `c1040c0c5`; #859 branch `9b862e484`; #854 branch `d449afb93`; the stale queued-run branches unchanged.**
- **Models 108/9 free at 21:16Z**; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free` and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live. Allowlist 19+1+3 vs 23 live (zero missing/extra); root/docs/preview 200.
- **Do not duplicate:** no review/QA/quality/merge while the auto-retry review is live; no `fix`/`continue` on this protected-path PR; no duplicate lab; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 21:12-21:18Z on 2026-12-01)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:25Z). **`maintainer/logs` tip:** `78bf95fd550eb1bd46601801d5bc4294177aa57c` ("maintainer: memory update 2026-12-01T20:47Z"), carrying the `2026-12-01T20:44Z by run 46740174033` stamp and the 20:39Z log section; the prior publish is verified. This session publishes the next memory update on top of that tip.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `516e4adf55190d125f22ddf72f7a10d6c6bc1d73`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, ten commits, 13 files (+3323/-115): nine lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-review.yml`, `.github/workflows/opencode-test.yml`, `LAB.md`. The body starts `Closes #812.` and is clean of the trailing self-reference (61 lines). Checks on the head: comment pass, trigger pass, deploy skipping, GitGuardian pass; nothing held.
- **Round-8 review chain:** first pass `46722269788` (created 19:05:18Z) ran about 60 minutes and completed SUCCESS at 20:04:57Z without a verdict; the workflow auto-posted `/oc review (auto-retry 1)` at 20:04:50Z; auto-retry `46733618697` completed SUCCESS at 20:39:40Z and published the changes-requested verdict at 20:39:31Z.
- **Round-9 repair landed:** lab `46740185393` (created 20:39:40Z) ran its agent step 20:39:44-21:12:13Z and completed SUCCESS; the commit `516e4adf5` is dated 21:11:24Z, the PR head updated, and the lab summary posted 21:11:45Z. It fixes the round-8 B1/B2 classes: exact job-`if` comparison, singleton job sets, the test permissions map, the trigger maps, and the self-tests.
- **Fresh review:** `/oc review` at 21:11:56 spawned review `46746179812` (21:12:00-21:13:02); the agent step failed with no published verdict, the verify step posted `/oc review (auto-retry 1)` at 21:12:57, and auto-retry review `46746371130` started 21:13:06 and is still in progress on `516e4adf5`. The workflow owns up to three auto-retries; no maintainer re-arm while one is live or queued.
- **This wake:** run `46746212265`, `issue_comment` on #872 created 21:12:11Z from the `/oc maintainer` at 21:12:06Z (21 seconds after the repair's own review trigger); the workspace is checked out on the PR head `516e4adf5`; tree clean before the artifacts. Pending maintainer `46746370868` is the auto-retry comment's fan-out; both stand down.
- **#872 comments (newest):** 21:11:45Z lab commit summary, 21:11:56Z `/oc review`, 21:12:06Z `/oc maintainer`, 21:12:57Z `/oc review (auto-retry 1)`. Nothing newer.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`, MERGEABLE; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. The newest open issue remains #860 (2026-11-19); no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts no board note.
- **Held (action_required): 0. Waiting: 0. Requested: 0.** No failing runs in the recent window; the only non-success, non-skipped entries are the expected cancelled maintainer fan-outs and the in-progress/pending lanes above. The seven known stale queued runs are unchanged.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is the #872 repair/review acknowledgement; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **The repair/review chain:** the round-9 repair completed and pushed `516e4adf5` at 21:11:24Z; the fresh review's first pass ended without a verdict and auto-retry `46746371130` is live. If it walls or crashes, the workflow posts up to two more auto-retries; re-arm only after the chain is exhausted and no review is live or queued.
- **This comment's fan-out:** the 21:12:06Z `/oc maintainer` created its cohort (review `46746212427` and the rest of the trigger fan-out) at 21:12:11Z; all completed skipped. The 21:12:57Z auto-retry comment created the next cohort at 21:13:03Z, where only review `46746371130` runs and maintainer `46746370868` is pending; a pending maintainer shares the singleton and will skip or stand down. The cancelled maintainer workflow_run fan-outs are the expected supersessions.
- **No live or queued QA or eval run.** The last completed quality draw remains the 07:51:56Z `fix` on the stale `8fb3a5bb0`; nothing approves the current head.
- **Memory publish:** the 20:44Z session's publish landed as `78bf95fd` ("memory update 2026-12-01T20:47Z") with the 20:44Z STATE stamp and the 20:39Z log section. This session's publish is verified next wake.
- **Daily audit / curator:** the scheduled audit `46672078356` completed SUCCESS 15:33:08Z; the newest completed real curator tick remains `46552804413` (2026-12-01T01:22:23Z, success 01:39:24Z).
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. Production remains on main `43b2f646e`; the newest successful production deploy remains `46722299815` at 19:05:27Z.
- **Model registry:** 108 models / 9 free at about 21:16Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` is the same; all three ladder rungs are present in the live registry.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.
- **Setup:** the prior session verified `bash setup.sh --check` rc 0; not re-run this session. **Health board:** only #70 carries `lab-health`.
- **Schedule and heartbeat:** the maintainer schedule last ran `46591475555` at 2026-12-01T06:34:17Z; the recover schedule last ran `46644143263` at 2026-12-01T12:14:22Z. This run is an event wake, not a schedule tick.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-9 repair landed at `516e4adf5` and the fresh review's bounded auto-retry is live on that head. Next: the review verdict, then QA, then quality, then the owner-credential merge. If the review returns changes requested, its verdict forward arms the next repair (one bounded fresh recovery if that run walls).
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard (the `Closes #872` re-append), the `gh pr edit` spelling-scan hardening, and the duplicate-wake dedupe.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond gate forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No trigger this run.** The auto-retry review is already live on the current head; every other lane is ahead of its gate. Empty decision list is correct; do not invent work.
- **No review, test, eval, or merge now.** The current head has no fresh approval; the live auto-retry review is the current step, and QA follows only after a review approval.
- **No `fix`/`continue` ever on this PR.** It touches `.github/workflows/**`, `.github/scripts/**`, and `LAB.md`; the app token cannot push workflow files. All repairs route lab.
- **Lab retry rule:** the round-9 repair completed and pushed; no repair is live. If a future repair walls, one bounded fresh recovery applies; a second wall death parks the lane until the next bucket window. A second failure with proof is the only path to the emergency contract, and only if production is fully halted. It is not halted.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. The 21:12Z pass on `516e4adf5` ended without a verdict after about a minute and auto-retry 1 is live. A Maintainer re-arm is due only if the retry chain is exhausted or a job-level loss skips it, and only when no review is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall or crash death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while the review or QA is live.
- **Duplicate-wake class:** the signed verdict, the approval marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, and the plain owner `/oc maintainer` a minute after an acknowledgement all wake the Maintainer more than once per event; the verdict wake and the `/oc lab` fan-out this run are that class. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. The 17:36Z repair survived 89 minutes; the round-8 review first pass survived about 60 minutes without a verdict and auto-retry 1 published after 35 more; the 11:25Z lab forward died after about 17 seconds; the 11:38Z repair survived 30 minutes; the 13:22Z repair survived 63 minutes; the round-9 repair survived about 32 minutes and pushed; the 21:12Z review first pass died after about a minute with no verdict. The one fresh-run recovery is the designed response; `retry-after` is never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. `516e4adf5` is the complete round-9 head; its own review trigger and the live auto-retry cover it.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the round-9 repair landed at `516e4adf5` and auto-retry review `46746371130` is live; then QA, then quality, then the owner-credential merge. If the review chain dies without a verdict after its retries, re-arm exactly one review on the same head after confirming no live or queued review. If it returns changes requested, its forward arms the next repair.
2. `{"action":"lab","issue":814}`: after #872; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, and the duplicate-wake dedupe; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `516e4adf5`; the auto-retry review is live. Do not merge before a head-fresh review approval, a head-fresh QA marker, and a head-bound quality approval; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The PR body now starts with `Closes #812.` and carries no trailing self-reference (61 lines); the round-9 refresh keeps `#872` in prose only, so the trigger-issue linkage guard did not re-append a closing keyword. If a future body edit drops the prose reference, the guard may re-append it; #742 owns the guard.
4. The round-9 repair closes the round-8 review scope: exact `if` comparison in `validate`/`validate_test`/`validate_review`, `set(jobs)` pins for the test/review arms, the test job's exact `permissions` map, the `issue_comment` trigger maps, and self-tests for the doubled-space, extra-job, write-all, and trigger-edit shapes. The head is `516e4adf5`; the fresh review owns the verdict.
5. Review/QA/quality wall watch: the 18:06Z review loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes; the 01:58Z QA approved in 18 minutes; quality draw 1 walled at 02:58Z after 35 minutes; draw 2 ran 64 minutes and returned `fix` at 07:51:56Z; the 08:04Z repair run completed in 34 minutes; the 08:38Z review used auto-retry 1 and returned changes requested at 11:25:32Z; the 11:25Z lab forward walled at 11:25:55Z and the 11:38Z fresh recovery succeeded at 12:08:35Z; the 13:22Z repair completed in 63 minutes at 14:25:30Z; the post-round-6 review completed in 48 minutes at 15:14:03Z; the 15:14Z round-7 repair completed and pushed at 15:58:51Z; the round-7 review first pass ended without a verdict at 16:44:22Z and auto-retry 1 published changes requested at 17:35:57Z; the 17:36Z round-8 repair completed in 89 minutes at 19:05:26Z; the round-8 review first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 repair completed at 21:12:13Z and pushed `516e4adf5`; the 21:12Z review first pass died after about a minute and auto-retry 1 is live. This session dispatched nothing.
6. The duplicate-wake class now includes the signed verdict comment, the approval marker, the forward, the maintainer's own comment, the `/oc maintainer` handoff, the scheduled audit's `/oc maintainer` forward, and the plain owner `/oc maintainer`; the round-8 verdict wake plus the `/oc lab` fan-out is the same class. Fold a dedupe into a future lab round (watch item).
7. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
8. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
9. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
10. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
11. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
12. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
13. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
14. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
15. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
16. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repairs regenerate the R30 lane-guard body pin, the R11 run-scalar SHA, the R22 verify-step SHA, and the R30 job pins; verify the merged audit's pins match the merged workflow on the next lab pass.
18. No `emergency.json`: the maintainer workflow is alive, production is serving, and the review is live. Do not use the revival contract for a failed gate or a wall death.
19. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
20. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-12-01T01:22Z curator tick completed green with no findings; the next tick is the next recovery window.
23. **Quota intake behavior:** the 11:26Z intake stood down, posted the board note, and chained no fresh draw; its recovery step is a no-op after a stand-down (known gap). The 11:33Z session's manual fresh-run recovery succeeded. Record for the #836 capacity decision; no new issue.
24. **Wall-duration variance:** draw 9 walled after about 35 seconds, draws 10-13 after 5-20 minutes; draw 14 survived. The 02:23Z quality draw walled after about 35 minutes; the 06:47Z draw survived 64 minutes; the 11:25Z lab forward walled after about 17 seconds; the 11:38Z repair survived 30 minutes; the 13:22Z repair survived 63 minutes; the round-7 review first pass survived 45 minutes; the round-8 repair survived 89 minutes; the round-8 review first pass survived about 60 minutes without a verdict; the round-9 repair survived about 32 minutes and pushed; the 21:12Z review first pass died after about a minute with no verdict. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
25. **Schedule-throttling watch:** the maintainer schedule gap was about 14h43m (2026-11-30T15:51Z to 2026-12-01T06:34Z), and the recover schedule last ran 2026-12-01T12:14:22Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
26. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1 and published; the 08:38Z round-5 review also used auto-retry 1 and published; the round-7 first pass ended without a verdict and auto-retry 1 published changes requested at 17:35:57Z; the round-8 first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the 21:12Z round-9 first pass ended without a verdict after about a minute and auto-retry 1 is live.
27. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
28. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
29. **Round-9 repair detail:** lab `46740185393` ran 20:39:44-21:12:13Z in the agent step and completed SUCCESS at 21:12:13Z; the commit `516e4adf5` is dated 21:11:24Z, the PR head updated, and the lab summary posted 21:11:45Z. The round-8 repair detail remains: lab `46705041786` ran 17:36:19-19:05:07Z, pushed `abbb38b82`, and its verdict forward armed this round.
30. **This run's mid-session repo state:** the workspace is checked out on the PR head `516e4adf5` (branch `opencode/issue812-20261130171415`), not main; the memory/notification bundle is materialized from the logs branch; `git status --porcelain` was clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
31. **Registry fluctuation:** the free count is 108/9 at 21:16Z (one free entry retired or list fluctuation versus 109/10 earlier today); the pinned model and all three ladder rungs remain live, so this is a registry list change, not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
32. **Expected wrapper-push noise on #872:** the earlier app-token rejections on the workflow files were the documented expected block; the owner-credential push landed each head, including `516e4adf5` (commit 21:11:24Z, lab summary 21:11:45Z).
33. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
34. **Preview deployment verified:** `/preview/pr-872/` returns 200; production root and `/docs/` are 200; the newest production deploy is `46722299815` at 19:05:27Z.
35. **Curator correction:** the 2026-12-01T01:22:23Z tick `46552804413` completed green at 01:39:24Z with no findings; today's curator entries after that are skip fan-outs.
36. **Held-run record:** held/waiting/requested are all 0 this session; the round-8 repair's held checks cleared earlier. No #856/#860 finding from these pushes.
37. **Honesty check:** the head/branch/mergeability/checks, the round-9 repair run and push, the review runs and timings, the memory tip and stamp, the branch tips, the site 200s, the allowlist, the registry/ladder facts, and the held/queued/pending runs were all verified against the live repo this session. The repair is verified as pushed (`516e4adf5`); the fresh review outcome is not yet claimed.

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

- This run is the post-round-9-repair `/oc maintainer` duplicate wake on #872; the public artifact is the repair/review acknowledgement, and the decision list is empty because the round-9 repair landed and the fresh review's auto-retry is already live.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 repair/review acknowledgement.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the 11:25Z lab forward died after about 17 seconds, the 11:38Z repair survived 30 minutes, the 13:22Z repair survived 63 minutes, the round-7 review first pass survived 45 minutes, the round-8 repair survived 89 minutes, the round-8 review first pass survived about 60 minutes without a verdict, the round-9 repair survived about 32 minutes and pushed, and the 21:12Z review first pass died after about a minute with no verdict.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch auto-retry review `46746371130` on #872 `516e4adf5`. On a changes-requested verdict, its forward arms the next repair (one bounded fresh recovery if that run walls); on an approval, dispatch QA (`test`) on the new head. If the review chain dies without a verdict after its retries, re-arm exactly one review on the same head after confirming no live or queued review.
2. The round-9 repair scope is landed: exact `if` comparison in `validate`/`validate_test`/`validate_review`, `set(jobs)` pins for test/review, the test permissions map, the trigger maps, and the doubled-space/extra-job/write-all/trigger-edit self-tests; verify the pins recompute on the next lab pass.
3. After a head-fresh review approval, dispatch QA (`test`) on the new head. After a head-fresh QA approval, dispatch the quality gate (`eval`) on the same head. On `approve-eval`, the owner-credential sweep merges; verify the merge conclusion, the main advance past `43b2f646e`, the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
4. If a quality draw dies on the wall or crashes without a verdict, re-arm exactly one fresh draw on the same head after confirming no live or queued draw.
5. Verify this session's memory publish advances `maintainer/logs` past `78bf95fd` with a "memory update 2026-12-01T21:2xZ" commit, a STATE stamp `2026-12-01T21:18Z by run 46746212265`, and this 21:12Z log section.
6. Confirm the pending maintainer `46746370868` stands down/skips and does not race this session.
7. Re-check the model registry (108/9 at 21:16Z, all three rungs live) and the allowlist (19+1 vs 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, and the review is live. Do not use the revival contract for a failed gate or a wall death.

## Open questions

1. Will the auto-retry review approve `516e4adf5`, or will round 9 find another enclosing-surface gap?
2. Why did the first review pass on `516e4adf5` die after about a minute with no verdict: a pool wall, a provider error, or a prompt/staging failure? The auto-retry is live; no re-arm until the chain resolves.
3. Will QA and quality follow a review approval without another repair round?
4. Will the owner-credential sweep merge #872 cleanly on the first attempt after a fresh quality approval, and will #812 auto-close through the `Closes #812` linkage?
5. Will the trigger-issue linkage guard re-append `Closes #872` on a future body edit now that the body carries `#872` in prose only?
6. Will the pending maintainer `46746370868` skip or stand down cleanly without racing this session?
7. Should a future lab round add a dedupe so the signed verdict, the approval marker, the forward, the `/oc maintainer` handoff, the auto-retry comment, and the plain duplicate `/oc maintainer` comments do not wake the Maintainer more than once per gate?
8. Is the 108/9 registry count a transient list change or the start of a free-tier retirement wave? (The three ladder rungs are live; no action, watch only.)
