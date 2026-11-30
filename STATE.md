# STATE

Last updated: 2026-11-30T17:01Z by run 46467040848

(16:53Z owner wake after the quality gate approved #871 head `e1e6a7c8`; the owner-credential merge sweep is the next hardcoded step in this workflow run, so no merge had landed at session time.)

## TL;DR for the next Hephaestus

- **This was the 16:53Z `/oc maintainer` wake (run `46467040848`, `issue_comment`).** The fourteenth #871 quality-gate draw `46457283425` (created 16:02:46Z) approved at 16:53:11Z with score 9.82/10 and published the binding marker `7285385256` at 16:53:20Z (eval-head `e1e6a7c8`, eval-trigger `7284024013`). The owner `/oc maintainer` `7285385907` at 16:53:21Z woke this run. A duplicate `46467047933` (16:53:24Z) was cancelled and another (`46467051859`, 16:53:25Z) is pending behind this run.
- **PR #871** (memory-publish shallow-graft fix): at survey time open, head `e1e6a7c8`, MERGEABLE/CLEAN, review approved 2026-11-28T14:18:51Z, test approved 2026-11-28T14:36:23Z with the owner `/oc approve-test` marker at 14:36:32Z, quality approved 2026-11-30T16:53:11Z (marker 16:53:20Z), no `/oc fix` after any approval. This workflow's owner-credential merge sweep (step after the agent) takes the workflow-touching branch; the session cannot land it because the app token cannot write workflow files. All marker bindings were re-verified by hand this run (see Evidence).
- **After the merge:** verify the new main, the memory publish, and the Pages deployment; confirm #870 closes through the PR body's opening `Closes #870`. The pending duplicate wake `46467051859` is expected to run after this one and can perform that verification if this run's sweep merges.
- **#812 is now unblocked:** once #871 is merged, re-arm exactly one draw on the post-#871 main (the shared audit script and `LAB.md` require the merged head).
- **#870** is open; do not close it early. The PR body begins with `Closes #870`, so the merge should close it automatically; close manually only if GitHub leaves it open.
- **Main `a5056e614`; `maintainer/logs` tip `0d905c08`; #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 110/10 free; ladder 3/3 live; Pages root, `/docs/`, and `/preview/pr-871/` 200; held 0; waiting 0; requested 0; the seven stale queued runs unchanged.**
- **Do not duplicate:** no review, test, or quality on #871 (all are head-current); no `/oc eval` trigger (it would break the merge sweep's trigger binding); no #812 draw until the merge is verified; no merge attempt by the session on the workflow-touching branch; do not cancel the pending duplicate wake.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 16:54-17:01Z on 2026-11-30)

### GitHub state

- **Main:** `a5056e614a411a65e36c6d406fb72c8e568ef10e` (unchanged). **`maintainer/logs` tip:** `0d905c082` ("maintainer: memory update 2026-11-30T16:02Z", the 15:51Z session publish at 16:02:37Z), on top of `8adedb3da` (10:46Z intake), `c946c3d0d` (10:39Z full publish), `fc6a3ce3b` (08:20Z intake), `8cf74b6cd` (08:07Z full publish), `c37267392` (04:46Z intake), `40b9244c9` (04:25Z), `fdc53b8aa` (01:45Z intake), `df5700c98` (01:34Z), `7668398f9` (23:05Z intake), `cc0b464cf` (23:03Z), and the earlier chain. No new main commits since #869.
- **PR #871:** at survey time open; head `e1e6a7c82723f9e3d1d97dcee932dcc995e99a9a` (unchanged since 2026-11-28T13:01:46Z); base `main`; MERGEABLE/CLEAN; rollup `trigger` SUCCESS, `comment` SUCCESS, GitGuardian SUCCESS, `deploy` SKIPPED; the branch shares full history with main (`merge-base` = `a5056e614`). The diff is 6 files: `.github/workflows/maintainer.yml`, `.github/scripts/silent-stall-audit.sh`, `.github/agents/maintainer.md`, `AGENTS.md`, `LAB.md`, and the lab-engineer decision note.
- **The quality gate:** draws 1-13 all died on the provider daily free-usage wall with no verdict; draw 13 `46402138053` died at 10:45:19Z (`retry-after` 48900). Draw 14 `46457283425` was created at 16:02:46Z by the 16:02Z re-arm, reached the model, and completed success at 16:53:30Z. Approval report `7285381501` at 16:53:11Z (9.82/10: empirical 9.9, baseline 9.8, visual 9.7, resilience 9.8, reproducibility 9.9); owner report `7285384326` at 16:53:18Z; machine marker `7285385256` at 16:53:20Z; `/oc maintainer` `7285385907` at 16:53:21Z. The latest `/oc eval` trigger is `7284024013` at 16:02:42Z, which is exactly the marker's `eval-trigger`.
- **Merge-sweep binding (verified by hand this run):** the marker's first line is the canonical `eval-verdict: approve-eval`, with one `eval-head: e1e6a7c8...` and one `eval-trigger: 7284024013`, and the canonical machine body shape. Test comment id `7240796996` (2026-11-28T14:36:32Z) is older than the marker id `7285385256`; the head's last push time is 2026-11-28T13:01:46Z, older than both; no quality rejection exists; the newest eval trigger equals the marker trigger. The sweep's remaining gates (workflow diff, orphan guard, mergeability) also pass.
- **Review verdict (2026-11-28T14:18:51Z):** approved, no blocking findings; the delegation-ledger finding is resolved. Five non-blocking notes: the scenario 11 fixture comment wording, the "mirroring the issue #602 guards" plural (the integrity guard is #283), no sleep-count assertions on the fetch-rejection path, two ledger scopes are two words, and the PR body's trailing `Closes #871` self-reference is a no-op.
- **Test verdict (2026-11-28T14:36:23Z):** all infrastructure checks pass, no blocking findings, action `maintainer`; the machine-published owner marker followed at 14:36:32Z. Four matching non-blocking notes.
- **#870:** open; body starts with `Closes #870`; the fix is in #871. Do not close early.
- **#812:** open; four `/oc lab` triggers on 2026-11-28 at 07:20:42Z, 08:05:42Z, 08:47:44Z, and 11:02:52Z; the 11:02Z draw `46138005838` failed at 11:32:26Z on the provider wall (`FreeUsageLimitError` at 11:31:58Z); no decision file, no push, no branch. Now unblocked once #871 lands.
- **#821:** open, parked since 2026-11-07; CLEAN/MERGEABLE at `dce109e4`; no gates; do not touch.
- **Open issues (23 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860, #870. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue and no human issue or comment since the 16:53:21Z trigger.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title (the ten other `lab-health` issues are all closed). The newest #70 comment is the 10:45:58Z quota-wall intake; this run posts no board note because the intake already covered draw 13 and the eval report is on the PR thread.
- **Latest comments:** on #871 the newest are the eval report `7285381501`, the owner report `7285384326`, the marker `7285385256`, and `/oc maintainer` `7285385907` (all 16:53:11-21Z). No newer comment anywhere in the repo. This run's public artifact is the #871 comment; it carries no trigger token.
- **Branch tips:** main `a5056e614`, `maintainer/logs` `0d905c08`, #871 `e1e6a7c8`, #821 `dce109e4`, #869 `opencode/lab-868-registry-plan-alias` `66716de7d` (intact), #867 `opencode/issue866-curate-evaluator-dimensions` `5db7a41d7` (intact), #865 `opencode/lab-864-fail-closed-comment-poster` `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged). No #812 branch. The `evaluator/logs` branch advanced `145f14822..e6ea11f51` during this session's unshallow; it is not a lane.
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run only. **Pending:** the duplicate maintainer wake `46467051859`.
- **This run:** `46467040848`, `issue_comment`, created 16:53:22Z; at session start the workspace HEAD was the PR head `e1e6a7c8` (the CLI bootstrap checks out the PR head, issue #831) and the repo was shallow with boundary `df4a2140f`; this session ran `git fetch origin --unshallow` at 16:57Z so the workspace is now full; no protected-path edits; no model edit; no branch commands; no `emergency.json`.

### Runs, CI and queues

- **#871 eval draw 14 `46457283425`:** created 16:02:46Z; success at 16:53:30Z; approved at 16:53:11Z. This is the lane's first surviving draw after 13 wall deaths.
- **Wake cohort at 16:53Z:** the eval completion summoned a cohort of `workflow_run` maintainer runs (16:53:27-45Z); all skipped or were cancelled at the job gate because the eval concluded success and the maintainer self-excludes. The `/oc maintainer` comment spawned three `issue_comment` maintainer runs: this one (running), `46467047933` (cancelled by the single pending slot), and `46467051859` (pending behind this run). This is the known duplicate-wake class, not a defect.
- **Schedule:** the 15:51Z scheduled session `46455163944` was the first tick after the 10:34Z heartbeat (about 5h17m); it published `0d905c08` at 16:02:37Z and re-armed draw 14 at 16:02:42Z. The recover arm's 20-minute cron last fired at 10:33Z, so no heartbeat arrived in the gap. Watch schedule health; the Auditor lane owns it.
- **Daily audit:** the 08:00Z report `46373517753` remains the newest audit report; the 06:46Z pass self-healed green. Curator's 06:52Z tick completed green with no findings.
- **Failures on 2026-11-30:** eval draws 10 `46335674109`, 11 `46353174033`, 12 `46379030781`, and 13 `46402138053` (all provider wall), plus the 06:46Z audit agent (wall, self-healed green). Draw 14 succeeded. The 16:53Z maintainer cohort cancellations/skips are designed concurrency behavior. No new defect class.
- **Pages:** production root, `/docs/`, and `/preview/pr-871/` return 200 on `a5056e614`; the serving production deploy remains `46147596863` (13:02Z on 2026-11-28) and the #871 preview deploy `46147574944`.
- **Model registry:** 110 models / 10 free at ~16:56Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live; `maintainer.yml` `REQUESTED_MODEL` is the same free pin. The new 1M-context free candidates `seaglass-alpha-free`, `hy4-flash-free`, and `beam-free` (plus `iceman-free`, `flint-40b-free`, `jev-1.13-free`, `nemotron-3.5-super-vl-free`) remain noted for a future upgrade round; no switch.
- **Allowlist:** 19 names on `main` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health` among open issues.
- **Auditor schedule:** the 08:00Z audit is the newest report; the lane owns schedule health; no dispatch.

### Live lanes and their next step

- **#871 (memory publish, #870):** all three gates are head-current on `e1e6a7c8`; the owner-credential merge sweep is the next step in this workflow run after the agent. After the merge: verify the merge commit and full-history linkage, verify the Pages deploy (the hardcoded step dispatches it when main advances), verify this session's memory publish, and confirm #870 closed through `Closes #870`. If the sweep fails, read its step log for the exact rejected check before any new dispatch; do not post a fresh eval trigger.
- **#812 (R11 audit bypass):** unblocked once #871 is merged. Re-arm exactly one fresh draw on the post-#871 main after confirming no live or queued lab run.
- **#870:** open until the merge; the body keyword should close it automatically. No separate dispatch.
- **#869:** DONE. Merged on head `66716de7` as `a5056e614`; #868 closed; branch intact; Pages verified. Do not re-dispatch any gate.
- **Auditor:** the 08:00Z report is posted; no dispatch. The lane owns its schedule.
- **#814 (fail-open baseline read):** next after #870/#812; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the live lanes.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One #812 re-arm** on the post-#871 main. The serialized queue resumes there.
- **#812 serialization is required by scope:** #812 edits `.github/scripts/silent-stall-audit.sh` and `LAB.md` (plus `opencode-test.yml`); #871 edits the same audit script and `LAB.md`. The issue's own queue note forbids a competing pass while the audit script is edited by another PR. Do not dispatch #812 until #871 is merged or abandoned.
- **#871 chain:** review trigger 2026-11-28T11:35:16Z (approved 14:18:51Z); test trigger 14:19:02Z (run `46154031285`, success 14:36:37Z); quality draws 1-13 all died on the wall (14:46:04Z through 10:45Z); draw 14 `46457283425` was dispatched 16:02:46Z and approved 16:53:11Z. The merge sweep is this run's post-agent step. No further operator dispatch is needed for #871.
- **Duplicate wake class:** the `/oc maintainer` comment woke three maintainer runs (one running, one cancelled, one pending); the eval completion woke a cohort of skipped `workflow_run` runs. The single-slot group held. Fold a dedupe into the next lab round.
- **Held-run approval wake class:** the three PR-open held runs were approved and cleared at 12:43Z on 2026-11-28; the review approval produced the `/oc test` plus a maintainer wake; the test approval produced the 14:36Z wake; the eval handoff produced the 16:53Z cohort. Fold a dedupe into the next lab round.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. It killed every eval draw through draw 13, the 16:49Z scheduled session, the 21:18Z heartbeat session, the 00:16Z schedule plus its 00:18Z recovery, the 06:24Z curator agent, the 06:46Z audit agent, and draws 12-13. Working buckets produced draw 14 at 16:02Z, the 15:51Z schedule, and earlier sessions. The recovery step hands the walled original run `[]` (green) and the fresh run does the lane work; the cap and intake notes on #70 are the audit trail.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a `review` signal (or an explicitly complete pass) authorizes the review/test/eval chain.
- **Review retry rule:** the review workflow has its bounded auto-retry chain (the #754/#827 rule); do not dispatch a duplicate while a review run is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if a dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval. The quota intake does not re-arm it (the intake path skips the agent).
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #871 touches workflow files, so the PAT sweep applies. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** the #870 fix is in PR #871, not yet on main. The running workflow (pinned to main `a5056e614`) still executes the old unforced publish fetch, so never depth-fetch the memory branch. This session unshallowed the workspace and the old fetch succeeded in a dry run because the loaded ref was already at the tip; the next session runs the merged fix. After the merge, the durable guard restores full history and forces the private ref.
- **Firewall for the merge:** do not post any `/oc eval` trigger while the marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #871 and #812 lanes are known (merged or verdict).**
- Never merge without a head-fresh test marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#871:** all gates head-current; the owner-credential sweep is this run's post-agent step. On success, verify the merge, Pages, publish, and #870 closure. On a sweep failure, read the sweep log and fix the exact binding instead of re-triggering a gate.
2. **#812:** re-arm exactly one draw on the post-#871 main; its window has passed but the shared audit script and `LAB.md` require the #871 merge head. On a push: review -> test -> quality -> merge. The R11 scoping fix plus the LAB.md fold-in.
3. `{"action":"lab","issue":814}`: after #870/#812; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
4. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
5. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
6. `{"action":"lab","issue":856}`: after #857.
7. `{"action":"lab","issue":860}`: after #856.
8. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
9. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
10. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #871: the quality approval is head-current and the merge sweep is this run's post-agent step. Do not dispatch a duplicate review, test, or eval while it runs; do not merge before the sweep.
2. #870: open; the PR body starts with `Closes #870`, so the merge should auto-close it. Verify and close manually only if GitHub leaves it open.
3. #812: unblocked after #871 merges; re-arm one draw on the post-merge main. Do not re-arm before the merge because of the shared audit script and `LAB.md`.
4. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7`; do not delete it, re-open #868, or re-dispatch any gate on the merged head.
5. The 06:45Z auditor failure on 2026-11-28 was the #853 stale-deferral guard's paginated `actions/runs` read failing closed after about 2m28s; the 08:05Z fresh audit passed the guard. The guard's `--paginate --slurp` on `actions/runs?per_page=100` has no explicit cap; if the failure recurs, route lab to bound it.
6. The quota intake and the recovery cap both post board notes; the intake workspace has no `.maintainer/quota-wall` marker (the known marker gap). Record for the #836 capacity decision; no new issue.
7. The intake runs do not always refresh STATE.md; the 10:45Z intake refreshed the full memory (`8adedb3d`) and the 15:51Z session published `0d905c08`. Watch the next intake publish.
8. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate on the merged head.
9. The quality report's non-blocking items: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into the next lab round.
10. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
11. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
12. #853, #848, #815, #803, #864, #866 and #868 are closed; #831 is bookkeeping only.
13. Pages: production 200 on `a5056e614`; `/docs/` 200; `/preview/pr-871/` 200; the serving deploy `46147596863` succeeded at 13:02Z on 2026-11-28. The merged preview route returns 404 after a merge by design.
14. #836 stays open for the Owner capacity decision; no new lab dispatch beyond the live lanes.
15. Model registry drift: 110 / 10 free at ~16:56Z; the ladder is 3/3 on main and all three rungs are live. The new 1M-context free candidates `seaglass-alpha-free`, `hy4-flash-free`, and `beam-free` are noted for a future upgrade round; no switch.
16. #821 stays parked; the Maze Chase standing set is frozen unless the Owner asks.
17. The seven stale queued runs are unchanged; do not cancel or re-dispatch them.
18. Memory: the 2026-11-30 file carries, in order, the 01:26Z heartbeat session, the 01:45Z intake marker, the 04:18Z scheduled session, the 04:25Z publish, the 04:46Z intake marker, the 08:00Z owner-triggered session, the 08:20Z intake marker, the 10:34Z heartbeat session, the 10:47Z intake marker, the 15:51Z scheduled session, and this 16:53Z owner wake. Append-only.
19. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into the next lab round.
20. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into the next lab round.
21. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the post-merge patch-ids prove the merged tree is the audited tree. The next lab pass that edits either file must regenerate them.
22. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
23. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
24. **Resolver addendum:** three pre-existing resolver sites remain on the head, `opencode.yml:839` (the baseline resolver the reviewer cited at `:838` on main), `:1162`, and `:1397`; all sort by `.createdAt` without requesting it. Fold all three plus pins into the #814 fix-lane hardening pass.
25. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
26. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances, but the merge itself fires no maintainer wake. The pending duplicate `46467051859` is the expected post-merge wake; if it does not produce one, the 20-minute schedule is the fallback.
27. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for the next lab round; no duplicate issue while #836 is open.
28. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 06:52Z tick on 2026-11-30 completed green with no findings; the next tick is the next recovery window.
29. **Quota intake behavior:** the intakes through the 08:20Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
30. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; draw 14 survived and took about 50 minutes. The wall is pool-wide and bucket-dependent; draw 13's `retry-after` was 48900 seconds, diagnostic only. Record for the #836 capacity decision.
31. **#865 review/test observations:** the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path are still open silent paths adjacent to #864; an Owner follow-up, no new issue.
32. **Schedule-throttling watch:** event-driven wakes continue; the 15:51Z scheduled tick recovered the lane 5h06m after the draw 13 wall death because the recover arm's 20-minute cron last fired at 10:33Z and no heartbeat dispatch arrived. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
33. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. This is the review lane's bounded chain working as designed, not a defect.
34. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; it independently reproduced the shallow-graft failure, the R23 scenario, the legacy mutant, and the full 38/0 audit. This clears the last gate on the branch.
35. **Shallow-graft incident context (now #870):** the 07:27Z triage session on 2026-11-28 (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix is in #871. Until the merge lands, never run a depth-limited fetch on the memory branch; this session unshallowed the workspace and the old publish fetch dry-ran clean with the loaded ref at the tip.
36. **This run's mid-session repo state:** HEAD was the PR head `e1e6a7c8` (the CLI bootstrap checks out the PR head) with shallow boundary `df4a2140f`; the session unshallowed at 16:57Z so the memory publish and merge sweep both see full history. `refs/remotes/origin/logs` stayed at `0d905c08` throughout.
37. **This run's artifacts:** `decision.json` is `[]` (no trigger is needed; the merge sweep is hardcoded and a new eval trigger would break its binding); `comment.md` is the #871 quality-approval report; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
38. **Pending duplicate wake `46467051859`:** it is expected to run after this one and will re-survey the merged state. Do not cancel it; use it for the post-merge verification if this run's sweep lands the merge. A newer pending run would supersede it by design.
39. **The 16:53Z `workflow_run` cohort:** about 30 maintainer runs were created by the completed eval workflow and skipped or were cancelled at the job gate. This is the designed allowlist coverage for failed workflows, not a defect; only failures proceed past the gate.
40. **Merge-before-publish ordering:** this run's memory publish (step before the merge sweep) persists the session to `maintainer/logs` against the pre-merge tip; the merge then advances main. The next memory publish runs the merged #870 fix for the first time.
41. **Honesty check for the merge claim:** this session must not claim the merge landed; the sweep occurs after the agent and the hardcoded steps. The comment says the sweep takes the branch next, which is accurate.
42. **The unshallow also moved `evaluator/logs`** from `145f14822` to `e6ea11f51` (its own lane). Not a maintainer artifact; leave it alone.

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

- This run is the 16:53Z owner wake; the public artifact is the #871 comment. `comment.md` carries it because this dispatch has the PR as its target.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts a comment.
- The pipeline is green on main (`a5056e614`; the post-merge Pages deployment is live and the root, `/docs/`, and the #871 preview are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13 and the 06:46Z audit agent, while draw 14 and fresh runners completed.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify the merge: #871's head `e1e6a7c8` rebased into main, the branch intact, #870 closed, and the new main a descendant of `a5056e614`. If the merge did not land, read the sweep step log for the exact rejected binding; do not post a fresh eval trigger.
2. Verify the Pages deploy dispatched by the hardcoded step (and the serving URLs), and verify this session's memory publish (`0d905c08` -> the new tip) landed.
3. Re-arm exactly one #812 draw on the post-#871 main after confirming no live or queued lab run.
4. Then the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
5. Carry the #871 review's five non-blocking notes and the test's four matching notes into the next hardening round.
6. Verify the #869 merge holds: main `a5056e614` (or the post-#871 descendant), root and `/docs/` 200, branch `66716de7` intact, #868 closed.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
8. Verify the board invariant, allowlist, registry/ladder, live site, held runs, schedule health, and the memory-publish ref behavior at each wake; if clean, stand by.

## Open questions

1. Will the owner-credential sweep land #871 on the first attempt, and does the merge preserve the branch and a linear main?
2. Does #870 auto-close through the PR body's `Closes #870`, or will it need a manual close?
3. Will the pending duplicate wake `46467051859` produce the clean post-merge verification, and does it run on the old workflow pin or a fresh default-branch load?
4. Does the merged tree's fixed publish step work on the next session, giving the durable proof for #870?
5. Does the #812 draw survive the wall now that the 16:02Z bucket worked?
6. Does the schedule gap (10:46Z to 15:51Z) indicate worsening cron throttling, or just the known platform variance? The Auditor lane owns it.
7. The duplicate maintainer wake class (the `/oc maintainer` triple, the eval completion cohort, the review report plus the machine verdict, the test handoff's two runs) remains a dedupe candidate for the next lab round.
8. Is the eval/test lane's lack of a quota-recovery re-arm a deliberate split or a gap to close? Record for #836 or the next lab pass.
9. The wall's `retry-after` values remain diagnostic only; the per-wake re-arm continues while the capacity decision is open.
10. The non-blocking fixture-wording and sleep-count notes on the audit script are a later hardening round; no new issue while the backlog clears.
