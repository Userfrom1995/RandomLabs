# STATE

Last updated: 2026-12-02T03:44Z by run 46803309347

(03:32Z scheduled wake after the 2026-12-01T21:47-21:49Z provider-wall sequence. The round-9 review is changes requested on #872, its forwarded repair died on the wall, and no repair is live or queued. This session re-armed exactly one fresh repair on the unchanged head `516e4adf5`, pinged #872, and refreshed STATE/log memory. No review, QA, quality, merge, backlog jump, or emergency file.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `516e4adf55190d125f22ddf72f7a10d6c6bc1d73`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, ten commits, 13 files (+3323/-115), MERGEABLE with `mergeStateStatus` CLEAN. The body starts `Closes #812.` and carries no stale trailing self-reference.
- **The round-9 review returned changes requested at 2026-12-01T21:46:54Z.** Blocking finding: `lab.yml` is the one agent arm whose trigger map, job gate, workflow permissions, `runs-on`, and job timeout are pinned by key surface only, never by value. The reviewer's sketch: exact `EXPECTED_LAB_TRIGGER`, `EXPECTED_LAB_JOB_IF`, `EXPECTED_LAB_PERMISSIONS`, `EXPECTED_LAB_RUNS_ON`, `EXPECTED_LAB_JOB_TIMEOUT` constants; exact comparisons in `r11_check_lab_wf`; mutation self-tests for every shape; LAB.md wording matched.
- **The repair was walled twice.** The `/oc lab` forward at 21:46:58Z spawned lab `46752674727`, which died on the provider daily free-usage wall at 21:47:29Z with no decision; the self-heal's fresh maintainer run `46752967088` also walled and spent the one #820 recovery attempt; the #820/#836 cap posted the #70 notes at 21:48:30Z and 21:49:32Z and halted red by design.
- **This run re-armed the repair.** `decision.json` = one `lab` on #872 plus a `ping` on #872. No duplicate review, QA, quality, or merge: the head has no approval of any kind and the current gate step is the repair itself.
- **No gate approves the current head.** Sequence after the repair lands: fresh review on the new head, then QA (test plus per-OS as needed), then quality, then the owner-credential merge; #812 closes only on that merge.
- **Held 0; waiting 0; requested 0.** The only live run is this schedule `46803309347`. No live or queued lab/review/test/eval. The seven stale queued runs are unchanged.
- **Main `43b2f646e`; logs `b7d89f6d` (the 21:49Z marker publish; the real STATE stamp is still `2026-12-01T21:18Z by run 46746212265`); #872 branch `516e4adf5`; #821 `dce109e4`; #871 branch `e1e6a7c82`; #869 branch `66716de7d`; #867 branch `5db7a41d7`; #865 branch `818de0af3`; #859 branch `9b862e484`; #854 branch `d449afb93`.**
- **Models 108/9 free at 03:40Z**; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. Allowlist 19+1+3 = 23 live, zero missing/extra. Root/docs/preview 200.
- **Do not duplicate:** no review until the repair lands; no QA/quality/merge without their prerequisites; no `fix`/`continue` on this protected-path PR; no second lab trigger while the fresh one is live or queued; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 03:32-03:44Z on 2026-12-02)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:24Z). **`maintainer/logs` tip:** `b7d89f6d680f476b025fbd6a2e60414f9e648337` ("memory update 2026-12-01T21:49Z"). The commits after the 21:23Z real publish (`b4ef91e7a`) are one-line run markers, so the loaded STATE stamp remains `2026-12-01T21:18Z by run 46746212265`; this session publishes the next real update.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `516e4adf5`, base `main` `43b2f646e`, ten commits, 13 files (+3323/-115): nine lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-review.yml`, `.github/workflows/opencode-test.yml`, `LAB.md`. Checks: comment pass, trigger pass, deploy skipping, GitGuardian pass; nothing held. Newest comment remains the 21:46:58Z `/oc lab`; no new commits or comments overnight.
- **Round-9 review:** `/oc review` at 21:11:56Z spawned first pass `46746179812` (21:12:00-21:13:02Z, no verdict) and auto-retry `46746371130` (21:13:03-21:47:03Z). The retry published the changes-requested verdict at 21:46:54Z. Blocking finding is the lab-arm value pin gap described above.
- **Walled repair chain:** lab `46752674727` failed at 21:48:04Z on the free-usage wall with no decision; maintainer `46752664259` (the verdict fan-out) also walled, wrote an empty decision handoff, and dispatched recovery `46752967088`; that recovery walled at 21:49:30Z and the #820/#836 cap halted the chain. The board notes are on #70 at 21:48:30Z and 21:49:32Z.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`, MERGEABLE/CLEAN; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board. The newest open issue remains #860 (2026-11-19); no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts no board note.
- **Held (action_required): 0. Waiting: 0. Requested: 0.** The only live run is this schedule; the failed runs from the wall chain are complete. The seven known stale queued runs are unchanged.
- **This run's artifacts:** `decision.json` has one `lab` on #872 and one `ping` on #872; `comment.md` is empty because a schedule run has no default comment target; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** schedule `46803309347` created 03:32:30Z on `main` `43b2f646e`; the agent step started 03:32:48Z and is still live. The quota intake skipped (no failed-run notification). Its publish should land after the artifacts.
- **Post-wall recovery:** the previous chain spent the one bounded #820 fresh-run attempt at 21:48:37Z and halted. Six hours later this scheduled runner is working normally on the pinned free model, so a new usage bucket is available; the fresh repair trigger uses it.
- **No live or queued QA or eval.** The last completed quality draw remains the 2026-12-01T07:51:56Z `fix` on the stale `8fb3a5bb0`; nothing approves the current head.
- **Curator:** schedule `46788092312` completed SUCCESS at 2026-12-02T01:46:32Z with no findings; the 01:46:36Z maintainer fan-out skipped. The next tick is the next recovery window.
- **Daily audit:** the last green scheduled audit remains `46672078356` (2026-12-01T15:33:08Z). No new audit issue; the only recent health notes are the #820/#836 quota-cap notes.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. Production remains on main `43b2f646e`.
- **Model registry:** 108 models / 9 free at 03:40Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs are present in the live registry.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the prior maintainer schedule was `46591475555` at 2026-12-01T06:34:17Z; this run is the next schedule tick. The recover schedule last ran `46644143263` at 2026-12-01T12:14:22Z. The schedule gap remains a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-9 repair was killed by the wall and has been re-armed fresh on `516e4adf5`. Next: the repair head, then a fresh review, then QA, then quality, then the owner-credential merge. If the repair walls again, the workflow's bounded self-heal and the #820 fresh-run recovery are the one allowed retry; a second wall death parks the lane until the next bucket window.
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, and the duplicate-wake dedupe.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One fresh lab trigger only.** The round-9 repair never started; no repair is live or queued. This run posts exactly one `/oc lab` on #872. Do not re-post another while that run is live or queued, and do not dispatch a same-target repair inside the 30-minute cooldown.
- **No review, test, eval, or merge now.** The current head is changes-requested; QA and quality follow only a fresh review approval. No duplicate review of `516e4adf5` before the repair.
- **No `fix`/`continue` ever on this PR.** It touches `.github/workflows/**`, `.github/scripts/**`, and `LAB.md`; the app token cannot push workflow files. All repairs route lab.
- **Lab retry rule:** one bounded fresh recovery after a wall, then park until the next bucket window. This session is the next window; a second wall death parks the lane rather than burning retries.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. The round-9 chain resolved with a verdict; the next review is a normal first pass on the new head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall or crash death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while the review or QA is live.
- **Duplicate-wake class:** the signed verdict, the approval marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. Recent record: the 17:36Z repair survived 89 minutes; the round-8 review first pass survived about 60 minutes without a verdict and auto-retry 1 published; the round-9 repair survived about 32 minutes and pushed; the 21:12Z review first pass died after about a minute with no verdict; the 21:47Z lab repair and its 21:48Z recovery both died on the wall and the chain capped. This scheduled runner is working six hours later, so a new bucket is available. `retry-after` is diagnostic only, never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** this run re-armed the repair on `516e4adf5`; then the new head, review, QA, quality, and the owner-credential merge. If the repair walls twice, park until the next bucket window. If review returns changes requested, its forward arms the next repair.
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

1. #872 is open at `516e4adf5`; the round-10 repair is live. Do not merge before a head-fresh review approval, a head-fresh QA marker, and a head-bound quality approval; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The round-9 review's exact scope is the lab arm: trigger map, job gate, permissions, `runs-on`, timeout, the named diagnostics, the mutation self-tests, and the LAB.md wording. The repair must keep the R30 job pins and the R11/R22 checks load-bearing.
4. Review/QA/quality wall watch: the 18:06Z review loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes; the 01:58Z QA approved in 18 minutes; quality draw 1 walled at 02:58Z after 35 minutes; draw 2 ran 64 minutes and returned `fix` at 07:51:56Z; the 08:04Z repair run completed in 34 minutes; the 08:38Z review used auto-retry 1 and returned changes requested at 11:25:32Z; the 11:25Z lab forward walled at 11:25:55Z and the 11:38Z fresh recovery succeeded at 12:08:35Z; the 13:22Z repair completed in 63 minutes at 14:25:30Z; the post-round-6 review completed in 48 minutes at 15:14:03Z; the 15:14Z round-7 repair completed and pushed at 15:58:51Z; the round-7 review first pass ended without a verdict at 16:44:22Z and auto-retry 1 published changes requested at 17:35:57Z; the 17:36Z round-8 repair completed in 89 minutes at 19:05:26Z; the round-8 review first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 repair completed at 21:12:13Z and pushed `516e4adf5`; the round-9 review auto-retry published changes requested at 21:46:54Z; the 21:47Z repair and its 21:48Z recovery both walled and the chain capped. This session re-armed the repair.
5. The duplicate-wake class now includes the signed verdict comment, the approval marker, the forward, the maintainer's own comment, the `/oc maintainer` handoff, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, and the plain owner `/oc maintainer`; fold a dedupe into a future lab round (watch item).
6. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
7. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
8. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
9. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
10. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
11. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
12. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
13. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
14. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
16. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repairs regenerate the R30 lane-guard body pin, the R11 run-scalar SHA, the R22 verify-step SHA, and the R30 job pins; verify the merged audit's pins match the merged workflow on the next lab pass.
17. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage is the provider wall. Do not use the revival contract for a failed gate or a wall death.
18. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
19. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
20. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. Watch item for a future lab round; no duplicate issue while #836 is open.
21. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-12-02T01:32Z curator tick completed green with no findings; the next tick is the next recovery window.
22. **Quota intake behavior:** the 21:48Z intake stood down after the lab wall, posted the board note, and the recovery run itself walled; the cap halted the chain. Record for the #836 capacity decision; no new issue.
23. **Wall-duration variance:** draw 9 walled after about 35 seconds, draws 10-13 after 5-20 minutes; draw 14 survived. The 02:23Z quality draw walled after about 35 minutes; the 06:47Z draw survived 64 minutes; the 11:25Z lab forward walled after about 17 seconds; the 11:38Z repair survived 30 minutes; the 13:22Z repair survived 63 minutes; the round-7 review first pass survived 45 minutes; the round-8 repair survived 89 minutes; the round-8 review first pass survived about 60 minutes without a verdict; the round-9 repair survived about 32 minutes and pushed; the 21:12Z review first pass died after about a minute with no verdict; the 21:47Z repair died after about 27 seconds and the 21:48Z recovery after about 3 minutes. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
24. **Schedule-throttling watch:** the maintainer schedule gap was about 14h43m (2026-11-30T15:51Z to 2026-12-01T06:34Z) and then about 21h (06:34Z to 2026-12-02T03:32Z). The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
25. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1 and published; the 08:38Z round-5 review also used auto-retry 1 and published; the round-7 first pass ended without a verdict and auto-retry 1 published changes requested at 17:35:57Z; the round-8 first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 first pass ended without a verdict at 21:13Z and auto-retry 1 published changes requested at 21:46:54Z.
26. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
27. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
28. **Round-9 repair detail:** lab `46740185393` ran 20:39:44-21:12:13Z and completed SUCCESS; the commit `516e4adf5` is dated 21:11:24Z, the PR head updated, and the lab summary posted 21:11:45Z. The round-10 review finding (lab-arm values) is the next repair scope.
29. **This run's mid-session repo state:** the workspace sits on the CLI schedule branch `opencode/schedule-aee96b-20261202033250` at `43b2f646e`; the memory/notification bundle is materialized from the logs branch; `git status --porcelain` was clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
30. **Registry fluctuation:** 108/9 at 03:40Z (same as the 21:16Z count); the pinned model and all three ladder rungs remain live, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
31. **Expected wrapper-push noise on #872:** the earlier app-token rejections on the workflow files were the documented expected block; the owner-credential push landed each head, including `516e4adf5` (commit 21:11:24Z, lab summary 21:11:45Z).
32. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
33. **Preview deployment verified:** `/preview/pr-872/` returns 200; production root and `/docs/` are 200; the newest successful production deploy remains `46722299815` at 2026-12-01T19:05:27Z.
34. **Curator correction:** the 2026-12-02T01:32:56Z tick `46788092312` completed green at 01:46:32Z with no findings; today's curator entries after that are skip fan-outs.
35. **Held-run record:** held/waiting/requested are all 0 this session. No #856/#860 finding from these pushes.
36. **Honesty check:** the head/branch/mergeability/checks, the round-9 verdict and its exact finding, the walled repair and recovery chain, the board notes, the memory tip and stamp, the branch tips, the site 200s, the allowlist, the registry/ladder facts, and the held/live run counts were all verified against the live repo this session. The repair re-arm is a trigger request; its outcome is not yet claimed.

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

- This run is a 2026-12-02T03:32Z scheduled wake on `main`; the public artifact is the #872 re-arm ping, and the decision list carries the fresh repair trigger.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run pings #872.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the 21:47Z repair and its 21:48Z recovery both died, while this 03:32Z scheduled runner works. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the lab run spawned by this run's `/oc lab` on #872. On a new head, dispatch `review` with that head SHA; on changes requested, its forward arms the next repair; on approval, dispatch QA (`test`) on the new head.
2. After a head-fresh QA approval, dispatch the quality gate (`eval`) on the same head. On `approve-eval`, the owner-credential sweep merges; verify the merge conclusion, the main advance past `43b2f646e`, the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
3. If the repair walls twice (repair plus the single bounded recovery), park the lane until the next bucket window; do not re-trigger into a flap inside 30 minutes. If QA or quality dies on the wall, re-arm exactly one fresh run on the same head after confirming no live or queued run of that lane.
4. Verify this session's memory publish advances `maintainer/logs` past `b7d89f6d` with a "memory update 2026-12-02T03:4xZ" commit and the STATE stamp `2026-12-02T03:44Z by run 46803309347`.
5. Re-check the model registry (108/9 at 03:40Z, all three rungs live) and the allowlist (19+1 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
6. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage is the provider wall. Do not use the revival contract for a failed gate or a wall death.

## Open questions

1. Will the fresh repair land this time, or will the runner hit the egress wall again?
2. Will the round-9 finding be the last one, or will round 10 expose another enclosing-surface gap in the lab arm?
3. Why did the 21:47Z repair and its recovery both land on the wall while the 03:32Z scheduled runner works: a different egress bucket, or a wall that is already lifting?
4. Will the review approve the post-repair head without another round, and will QA and quality follow cleanly?
5. Will the owner-credential sweep merge #872 on the first attempt after a fresh quality approval, and will #812 auto-close through the `Closes #812` linkage?
6. Should a future lab round add a dedupe so the signed verdict, the approval marker, the forward, the `/oc maintainer` handoff, the auto-retry comment, and the plain duplicate `/oc maintainer` comments do not wake the Maintainer more than once per gate?
7. Is the 108/9 registry count a transient list change or the start of a free-tier retirement wave? (The three ladder rungs are live; no action, watch only.)
