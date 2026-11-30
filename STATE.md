# STATE

Last updated: 2026-11-30T15:56Z by run 46455163944

(15:51Z scheduled session; the thirteenth #871 quality-gate draw died on the provider wall at 10:45Z, so this session re-arms exactly one fresh draw on the unchanged head `e1e6a7c8`. No merge yet.)

## TL;DR for the next Hephaestus

- **This was the 15:51Z scheduled session `46455163944`** (`schedule`). The maintainer cron fired its first tick since the 10:34Z heartbeat (about 5h17m later); the recover arm's 20-minute cron last fired at 10:33Z, so no heartbeat dispatch arrived in between. The thirteenth #871 quality-gate draw `46402138053` died on the provider daily free-usage wall at 10:45:19Z (`retry-after` 48900) and failed closed at 10:45:30Z with no verdict; the 10:45Z intake `46402978012` stood down, posted the 10:45:58Z board note, and published `8adedb3d`. This run re-arms draw 14 on the unchanged head `e1e6a7c8`.
- **PR #871** (memory-publish shallow-graft fix): head `e1e6a7c8`, MERGEABLE/CLEAN, review approved 14:18:51Z, test approved 14:36:23Z (owner marker 14:36:32Z), no fix since. On a quality approve, the owner-credential merge sweep takes this workflow-touching branch; then verify the merge, dispatch Pages, verify the memory publish, and close #870 manually.
- **#812** (R11 audit bypass): still held behind #871 (shared audit script and `LAB.md`); last trigger 2026-11-28 11:02:52Z, its draw died on the wall at 11:31:58Z with no branch. Re-arm exactly one draw on the post-#871 main.
- **#870** is open and must be closed manually after #871 merges. **#869 is MERGED**; #868 closed; do not touch.
- **Draw 13 `46402138053` died at 10:45Z (no verdict); the 10:45Z intake stood down, posted the board note, and published `8adedb3d`.** This scheduled session is the next real wake and re-arms draw 14.
- **Main `a5056e614`; `maintainer/logs` tip `8adedb3d`; models 110/10 free; ladder 3/3 live; allowlist 19/19 repo-managed (23 live); board resolves `70`; production root, `/docs/`, and `/preview/pr-871/` 200; held 0; waiting 0; requested 0; the seven stale queued runs unchanged.**
- **Do not duplicate:** no test or review on #871; no eval while draw 14 is live or queued; no #812 draw until #871 lands; no merge before the quality marker; no lab dispatch for the quota wall.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 15:52-15:56Z on 2026-11-30)

### GitHub state

- **Main:** `a5056e614a411a65e36c6d406fb72c8e568ef10e` (unchanged). **`maintainer/logs` tip:** `8adedb3d` ("maintainer: memory update 2026-11-30T10:46Z", the 10:45Z intake publish), on top of `c946c3d0d` (10:39Z full publish from the 10:34Z heartbeat session), `fc6a3ce3b` (08:20Z intake), `8cf74b6cd` (08:07Z full publish), `c37267392` (04:46Z intake marker), `40b9244c9` (04:25Z full publish), `fdc53b8aa` (01:45Z intake marker), `df5700c98` (01:34Z full publish), `7668398f9` (23:05Z intake marker), `cc0b464cf` (23:03Z full publish), and the earlier chain. The logs-branch STATE stamp was `2026-11-30T10:37Z by run 46401234700`; this session refreshes it. No new main commits since #869.
- **PR #871:** open; head `e1e6a7c82723f9e3d1d97dcee932dcc995e99a9a` (unchanged since 13:01:46Z on 2026-11-28); base `main`; MERGEABLE/CLEAN; rollup `trigger`/`comment`/GitGuardian SUCCESS, deploy SKIPPED; review approved 14:18:51Z with no blocking findings (owner marker 14:18:59Z); test approved 14:36:23Z with the owner-authored `/oc approve-test` marker at 14:36:32Z; no `/oc fix` comment exists on the PR; the newest comments before this run are the 10:39:59Z ping and the 10:40:00Z `/oc eval` trigger. The branch shares history with main (`merge-base` = `a5056e614`).
- **The quality gate:** draws 1-12 as recorded in the earlier sessions; draw 13 `46402138053` (created 10:40:03Z) hit `FreeUsageLimitError` at 10:45:19Z (`retry-after` 48900) after about five minutes and failed closed at 10:45:30Z with no `/tmp/evaluator-decision.json`. All thirteen ended without a verdict. The 10:45Z intake `46402978012` stood down, posted the 10:45:58Z board note, and published `8adedb3d`; its agent step was skipped, so it did not re-arm the eval. No eval is live or queued now; this run re-arms draw 14 on the same head.
- **Review verdict (14:18:51Z):** approved, no blocking findings; the prior delegation-ledger finding is resolved. Five non-blocking notes for a later hardening round: the scenario 11 fixture comment wording, the "mirroring the issue #602 guards" plural (the integrity guard is #283), no sleep-count assertions on the fetch-rejection path, two ledger scopes are two words, and the PR body's "Closes #871" self-reference after the signature is a no-op.
- **Test verdict (14:36:23Z):** all infrastructure checks pass, no blocking findings, action `maintainer`; the machine-published owner marker followed at 14:36:32Z. Four non-blocking notes: the same fixture wording, the sleep-count gap, the #602/#283 plural, and the PR body self-reference.
- **#870:** open; the PR body does not carry a closing keyword for it (it ends with `Closes #871`, a no-op), so close #870 manually after #871 merges. Do not close early.
- **#812:** open; four `/oc lab` triggers on 2026-11-28 at 07:20:42Z, 08:05:42Z, 08:47:44Z, and 11:02:52Z; the 11:02Z draw `46138005838` failed at 11:32:26Z on the provider wall (`FreeUsageLimitError` at 11:31:58Z); no decision file, no push, no branch. Held behind #871 because both edit the same audit script and `LAB.md`; the issue's own queue note forbids a competing pass.
- **#821:** open, parked since 2026-11-07; CLEAN/MERGEABLE; no gates; do not touch.
- **Open issues (23 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860, #870. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no human issue or comment since the 10:40:00Z trigger.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title (the ten other `lab-health` issues are all closed). Newest comments are the 10:45:58Z quota-wall intake, the 10:34:14Z heartbeat marker, the 08:20:27Z quota-wall intake, the 08:07:36Z session board note, the 08:07:21Z decision summary, the 08:00:53Z owner `/oc maintainer`, and the 08:00:04Z daily audit. This run posts no board note: the 10:45Z intake already covered draw 13 and no owner trigger is pending. The #871 ping is this run's public artifact; no artifact carries an inline trigger token.
- **Latest comments:** on #70 the 10:45:58Z quota-wall intake is newest; on #871 the 10:40:00Z `/oc eval` is newest before this run. The repo-wide comment sweep since 10:46:30Z found nothing.
- **Branch tips:** main `a5056e614`, `maintainer/logs` `8adedb3d`, #871 `e1e6a7c8`, #869 `opencode/lab-868-registry-plan-alias` `66716de7d` (intact), #821 `dce109e4`, #867 `opencode/issue866-curate-evaluator-dimensions` `5db7a41d7` (intact), #865 `opencode/lab-864-fail-closed-comment-poster` `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged). No #812 branch.
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run only.
- **This run:** `46455163944`, `schedule`, created 15:51:39Z; workspace HEAD `a5056e614` (trusted main checkout); no protected-path edits; no model edit; no branch commands; no `emergency.json`.

### Runs, CI and queues

- **#871 eval draw 13 `46402138053`:** created 10:40:03Z; `FreeUsageLimitError` at 10:45:19Z on `opencode/deepseek-v4.1-flash-free` (`retry-after` 48900) after about five minutes; fail-closed at 10:45:30Z with no decision. **Intake `46402978012`:** created 10:45:35Z; `workflow_run`; success at 10:46:24Z; posted the 10:45:58Z board note and published `8adedb3d`; its agent step was skipped, so it did not re-arm the eval.
- **Schedule:** the 15:51Z scheduled tick is the first Maintainer wake since the 10:34Z heartbeat session (about 5h17m). The recover arm's 20-minute cron last fired at 10:33Z (`46401130139`), so no heartbeat dispatch arrived in between; the platform cron throttle is the known class tracked by the Auditor and #836. Watch the next tick.
- **Daily audit:** the 08:00Z report `46373517753` remains the newest audit report; the 06:46Z pass self-healed green into it. Curator's 06:52Z tick completed green with no findings.
- **Failures on 2026-11-30:** eval draws 10 `46335674109`, 11 `46353174033`, 12 `46379030781`, and 13 `46402138053` (all provider wall), plus the 06:46Z audit agent (wall, self-healed green). No new defect class.
- **Pages:** production root, `/docs/`, and `/preview/pr-871/` HTTP 200 on `a5056e614`; the serving production deploy remains `46147596863` (13:02Z on 2026-11-28) and the #871 preview deploy `46147574944`.
- **Model registry:** 110 / 10 free at ~10:35Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live; `maintainer.yml` `REQUESTED_MODEL` is the same free pin. The new 1M-context free candidates `seaglass-alpha-free`, `hy4-flash-free`, and `beam-free` remain noted for a future upgrade round; no switch.
- **Allowlist:** 19 names on `main` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health`.
- **Auditor schedule:** the 08:00Z audit is the newest report; the lane owns schedule health; no dispatch.

### Live lanes and their next step

- **#871 (memory publish, #870):** review approved and test approved on `e1e6a7c8`; this run re-armed the quality gate (draw 14) on the same head after the thirteenth wall death. On a quality approve, the owner-credential merge sweep takes the branch; then verify the merge, dispatch Pages, verify the publish, and close #870 manually. If the eval dies on the wall or crashes without a decision, the next wake re-arms exactly one fresh eval on the same head.
- **#812 (R11 audit bypass):** held behind #871. Re-arm exactly one fresh draw on the post-#871 main.
- **#870:** open; close it manually after #871 merges (the PR body's closing keyword points at #871, a no-op). No separate dispatch.
- **#869:** DONE. Merged on head `66716de7` as `a5056e614`; #868 closed; branch intact; Pages verified. Do not re-dispatch any gate.
- **Auditor:** the 08:00Z report is posted; no dispatch. The lane owns its schedule.
- **#814 (fail-open baseline read):** next after #870/#812; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 remainder (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the live lanes.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One eval re-arm per wake while the wall is intermittent.** The serialized queue resumes #812 on the post-#871 main.
- **#812 serialization is required by scope:** #812 edits `.github/scripts/silent-stall-audit.sh` and `LAB.md` (plus `opencode-test.yml`); #871 edits the same audit script and `LAB.md`. The issue's own queue note forbids a competing pass while the audit script is edited by another PR. Do not dispatch #812 until #871 is merged or abandoned.
- **Windows:** #871 review trigger 11:35:16Z on 2026-11-28 (approved 14:18:51Z); test trigger 14:19:02Z (run `46154031285`, success 14:36:37Z); quality draw 1 14:46:04Z (wall death 15:08:14Z); draw 2 18:50:35Z (19:20:26Z); draw 3 02:26:16Z (02:47:24Z); draw 4 06:53:12Z (07:16:03Z); draw 5 07:48:23Z (07:48:52Z); draw 6 10:46:27Z (11:02:17Z); draw 7 16:58:28Z (17:19:01Z); draw 8 19:06:20Z (19:17:03Z); draw 9 23:03:56Z (23:04:34Z); draw 10 01:34:22Z (01:44:59Z); draw 11 04:25:30Z (04:45:50Z); draw 12 08:07:37Z (08:19:53Z); draw 13 10:40:00Z (10:45:19Z); this re-arm is this run's dispatch at ~15:57Z; the #812 trigger was 11:02:52Z on 2026-11-28 (died 11:31:58Z).
- **Duplicate wake class:** the test handoff's `/oc maintainer` woke two maintainer runs on the same comment; the eval handoff pair is the same class; the audit's decision wake plus the owner's `/oc maintainer` produced a cohort on 2026-11-30; the heartbeat dispatch plus its follow-on guard skip is the designed pair. Fold a dedupe into the next lab round.
- **Held-run approval wake class:** the three PR-open held runs were approved and cleared at 12:43Z on 2026-11-28; the review approval produced the `/oc test` plus a maintainer wake; the test approval produced the 14:36Z wake. Fold a dedupe into the next lab round.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. It hit every eval draw through draw 13, the 16:49Z scheduled session, the 21:18Z heartbeat session, the 00:16Z schedule plus its 00:18Z recovery, the 06:24Z curator agent, the 06:46Z audit agent, and draws 12-13; working buckets produced the 06:06Z audit, the 07:43Z schedule, the 10:41Z heartbeat, the 16:50Z recovery, the 19:01Z heartbeat, the 20:03Z curator, the 23:00Z schedule, the 01:26Z heartbeat, the 04:18Z schedule, the 07:24Z audit self-heal, the 08:00Z owner wake, the 10:34Z heartbeat, and this 15:51Z schedule. The recovery step hands the walled original run `[]` (green) and the fresh run does the lane work; the cap and intake notes on #70 are the audit trail.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a `review` signal (or an explicitly complete pass) authorizes the review/test/eval chain.
- **Review retry rule:** the review workflow has its bounded auto-retry chain (the #754/#827 rule); do not dispatch a duplicate while a review run is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if the dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval. The quota intake does not re-arm it (the intake path skips the agent). Draw 13 added a 5h06m idle gap before this scheduled wake because the throttled recover cron did not fire a heartbeat.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #871 touches workflow files, so the PAT sweep applies. The app-token merge push fires no `push` run, so dispatch the Pages deploy after every merge and verify it.
- **Memory-publish rule:** the #870 fix is in PR #871, not yet on main. The publish fetch on main is still unforced into the shared `refs/remotes/origin/logs` ref. Never run a depth-limited fetch on the memory branch (#870). The 10:39Z full publish (`c946c3d0d`) and the 10:46Z intake publish (`8adedb3d`) landed with the full-history fetch, so the workaround holds.
- **Public-surface rule:** the scheduled public-surface arm has a bounded self-heal of 1; the 06:52Z curator tick completed green with no findings. The next tick is the next recovery window.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #871 and #812 lanes are known (merged or verdict).**
- Never merge without a head-fresh test marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#871:** quality gate re-armed on `e1e6a7c8` by this run (draw 14). On a quality approve: the PAT merge sweep, then verify the merge, Pages, the publish, and close #870 manually. On a wall death: re-arm exactly one fresh eval on the same head at the next wake.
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

1. #871: quality gate re-armed on `e1e6a7c8` (draw 14); do not dispatch a duplicate test, review, or eval while the re-armed eval is live; do not merge before the quality marker.
2. #812: the 11:02Z draw died on the wall at 11:31:58Z with no branch; do not re-arm until #871 lands because of the shared audit script and `LAB.md`.
3. #870: open; the PR body's closing keyword points at #871, so close #870 manually after the merge. Do not close it early.
4. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7`; do not delete it, re-open #868, or re-dispatch any gate on the merged head.
5. The 06:45Z auditor failure on 2026-11-28 was the #853 stale-deferral guard's paginated `actions/runs` read failing closed after about 2m28s; the 08:05Z fresh audit passed the guard. The guard's `--paginate --slurp` on `actions/runs?per_page=100` has no explicit cap; if the failure recurs, route lab to bound it (filter by head SHA or cap pages).
6. The quota intake and the recovery cap both post board notes; the intake workspace has no `.maintainer/quota-wall` marker (the known marker gap). Record for the #836 capacity decision; no new issue.
7. The intake runs do not always refresh STATE.md; the 10:45Z intake refreshed the full memory (`8adedb3d`). Watch the next intake publish.
8. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate on the merged head.
9. The quality report's non-blocking items: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into the next lab round; no new issue while the backlog clears.
10. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
11. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
12. #853, #848, #815, #803, #864, #866 and #868 are closed; #831 is bookkeeping only.
13. Pages: production 200 on `a5056e614`; `/docs/` 200; `/preview/pr-871/` 200; the serving deploy `46147596863` succeeded at 13:02Z on 2026-11-28.
14. #836 stays open for the Owner capacity decision; no new lab dispatch beyond the live lanes.
15. Model registry drift: 110 / 10 free at ~15:54Z; the ladder is 3/3 on main and all three rungs are live. The new 1M-context free candidates `seaglass-alpha-free`, `hy4-flash-free`, and `beam-free` are noted for a future upgrade round; no switch.
16. #821 stays parked; the Maze Chase standing set is frozen unless the Owner asks.
17. The seven stale queued runs are unchanged; do not cancel or re-dispatch them.
18. Memory: the 2026-11-30 file carries, in order, the 01:26Z heartbeat session, the 01:45Z intake marker, the 04:18Z scheduled session, the 04:25Z publish, the 04:46Z intake marker, the 08:00Z owner-triggered session, the 08:20Z intake marker, the 10:34Z heartbeat session, the 10:47Z intake marker, and this 15:51Z scheduled session. Append-only.
19. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into the next lab round.
20. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into the next lab round.
21. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the post-merge patch-ids prove the merged tree is the audited tree. The next lab pass that edits either file must regenerate them.
22. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
23. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
24. **Resolver addendum:** three pre-existing resolver sites remain on the head, `opencode.yml:839` (the baseline resolver the reviewer cited at `:838` on main), `:1162`, and `:1397`; all sort by `.createdAt` without requesting it. Fold all three plus pins into the #814 fix-lane hardening pass.
25. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
26. **Eval recovery watch:** the #871 quality gate is re-armed by this run (draw 14); on a wall death the next wake re-arms exactly one fresh eval on the same head. The eval lane has no in-workflow retry, and the quota intake does not re-arm it.
27. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for the next lab round; no duplicate issue while #836 is open.
28. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 06:52Z tick on 2026-11-30 completed green with no findings; the next tick is the next recovery window.
29. **Quota intake behavior:** the intakes through the 08:20Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
30. **Intake memory gap:** the quota intakes do not dependably refresh STATE.md; the 10:45Z intake refreshed the full memory (`8adedb3d`). Watch future intake publishes.
31. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; the 06:46Z audit agent after about 38 minutes. The wall is pool-wide and bucket-dependent; draw 13's `retry-after` is 48900 seconds (about 13.6 hours), diagnostic only. Record for the #836 capacity decision.
32. **Comment-poster lane:** #864's repair merged; the poster now executes the real code against a mock `gh` and fails closed on an empty or unparseable body or exhausted retries; the R30 fixture covers the idless, mixed-sticky, and signed-ok cases. The trigger poster's non-fatal error path folds into the next lab round.
33. **#865 review/test observations:** the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path are still open silent paths adjacent to #864; an Owner follow-up, no new issue.
34. **Schedule-throttling watch:** event-driven wakes continue; this 15:51Z scheduled tick recovered the lane 5h06m after the draw 13 wall death because the recover arm's 20-minute cron last fired at 10:33Z and no heartbeat dispatch arrived. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
35. **Held-run approval wake class:** the three PR-open held runs were approved and cleared at 12:43Z on 2026-11-28; the review approval produced the `/oc test` plus a maintainer wake; the test approval produced the 14:36Z wake; the eval handoff pair is the same class. Fold a dedupe into the next lab round.
36. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. This is the review lane's bounded chain working as designed, not a defect.
37. **This run's artifacts:** `decision.json` is the single eval re-arm plus the #871 ping; `comment.md` is empty (heartbeat dispatch has no target); `personality.md` is empty; no `emergency.json`. The ping names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
38. **#867 duplicate review run:** the earlier `/oc maintainer` comment spawned a second review run `46067351943` that shared the review group; it skipped at the job gate, as designed. No defect; the queue:max design held.
39. **Post-merge preview behavior:** `/preview/pr-869/` will return 404 after the merge because the Pages build only stages open PRs. This is expected; no defect. Record for the Curator's lane if a merged-preview redirect is ever wanted.
40. **Merge-push Pages gap:** an app-token merge does not fire the `push` trigger, so every session merge needs an explicit Pages dispatch and verification. The 13:02Z session on 2026-11-28 dispatched `46128982216` and verified it; the hardcoded step added the duplicate `46129877058` (success).
41. **Concurrent-session coordination:** always re-read the target threads before re-arming; a later session must not duplicate an earlier one's dispatches. This run read the 10:40Z draw 13 dispatch, the 10:45Z wall note and publish, and the 10:34Z heartbeat marker, then re-armed exactly one eval.
42. **Memory-publish failure (now #870):** the 07:27Z triage session on 2026-11-28 (`46121290367`) lost its memory update after three non-fast-forward push rejections. The #870 diagnosis: the agent's `--depth=1` fetch created a shallow graft, so the unforced publish fetch at `maintainer.yml:1339` rejected the shared-ref update; the loop then built an orphan root and the push was rejected too. The fix is in PR #871 (review and test approved, quality gate re-armed). Do not run depth-limited fetches on the memory branch until it lands.
43. **Heartbeat arm:** the 10:34Z wake was the last heartbeat dispatch under #836 (90-minute cooldown marker on #70); the recover cron did not fire again before this 15:51Z normal schedule tick. Do not re-dispatch the heartbeat yourself.
44. **Eval-handoff duplicate wake:** the eval workflow posts both the machine verdict and an explicit `/oc maintainer`; both pass the Maintainer guard and produce two wakes. The single-slot group serializes them. Fold a dedupe into the next lab round; no new issue while the backlog clears.
45. **Two-draw outcome:** the 10:52Z two-draw revision on 2026-11-28 produced one success (#870 -> PR #871) and one wall death (#812 at 11:31:58Z). The preference returns to one draw per wake while the wall is active; the serialized queue resumes #812 after #871.
46. **#812 scope coupling:** #812 edits `.github/scripts/silent-stall-audit.sh` and `LAB.md`, which #871 also edits; the issue's own queue note forbids a competing pass while the audit script is edited by another PR. This is the decisive reason #812 is held.
47. **#871 review verdict (14:18:51Z):** approved with no blocking findings; the delegation ledger, skills note, and threshold correction resolved the prior process finding. The five non-blocking notes are recorded for a later hardening round; none block this branch.
48. **#871 test verdict (14:36:23Z):** all infrastructure checks pass, no blocking findings; the owner-authored `/oc approve-test` marker at 14:36:32Z is the head-fresh test approval. The four non-blocking notes match the review's observations; none block this branch.
49. **Quality-gate history:** draws 1-13 all died on the wall with no verdict; draw 13 (10:40:03Z) died at 10:45:19Z with `retry-after` 48900; this run re-armed draw 14 at ~15:57Z. The next session must confirm the re-armed run started and, on a wall death or a crash without a decision, re-arm exactly one fresh eval on the same head. Do not pre-dispatch a merge.
50. **Quota cap history:** the 14:39:05Z bounded recovery `46155669328` spent its one fresh-run attempt on the pool-wide wall; the 21:21:01Z cap `46191047770` and the 00:19:27Z cap `46205754567` are the same designed bound. This scheduled wake is not a recovery-cap run; no cap note. No lab dispatch for the wall itself.
51. **Auditor midnight tick:** the 00:00Z schedule did not appear by 02:22Z, but the 06:46Z daily audit fired and self-healed green into the 07:24Z dispatch. The cron is heavily delayed rather than broken. Watch the next tick; the Auditor lane owns schedule health.
52. **Memory-publish proof:** the 10:39Z session publish `c946c3d0d` and the 10:46Z intake publish `8adedb3d` landed with the full-history fetch; #871 remains the durable fix (review/test approved, quality gate re-armed).
53. **Eval re-arm gap after a walled eval:** the 10:45Z intake stood down and did not dispatch a fresh maintainer run, because the intake path skips the agent; the eval lane then waited from 10:45Z to this 15:51Z schedule tick (5h06m) because the recover cron did not fire a heartbeat. Record for the #836 capacity decision or a future lab round; no new issue while the backlog clears.
54. **Draw 13 wall detail:** `46402138053` reached the model at 10:40:21Z and worked for about five minutes before `FreeUsageLimitError` at 10:45:19Z with `retry-after` 48900; it failed closed at 10:45:30Z. This is the same named fast-fail class as draws 1-12, not a new defect.
55. **Schedule gap (10:46Z to 15:51Z):** the Maintainer cron produced no tick and the 20-minute recover cron last fired at 10:33Z, so the heartbeat could not dispatch during the draw 13 idle window. The platform throttle class is known; watch whether the next recover tick appears. The Auditor lane owns schedule health; #836 owns the capacity decision.
56. **This run's artifacts:** `decision.json` is the single eval re-arm plus the #871 ping; `comment.md` is empty (scheduled dispatch has no target); `personality.md` is empty; no `emergency.json`. The ping names no agent/workflow/model, carries no trigger token, and ends with the sign-off.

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

- This run is the 15:51Z scheduled session; the public artifact is the #871 ping in `decision.json`. `comment.md` is empty because this dispatch has no target.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts a ping.
- The pipeline is green on main (`a5056e614`; the post-merge Pages deployment is live and the root, `/docs/`, and the #871 preview are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13 and the 06:46Z audit agent, while fresh runners completed the 07:24Z audit self-heal, the 08:00Z owner session, the 10:34Z heartbeat, and this 15:51Z schedule.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the re-armed quality gate (draw 14) on #871 head `e1e6a7c8`. On a quality approve, the owner-credential merge sweep takes the workflow-touching branch; then verify the merge, dispatch and verify the Pages deploy, verify the memory publish, and close #870 manually.
2. If the eval dies on the wall or crashes without a decision, re-arm exactly one fresh eval on the same head after confirming no live or queued eval.
3. After #871 lands, re-arm exactly one #812 draw on the new main (the shared audit script and `LAB.md` require the #871 merge head).
4. Then the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder with the lab.yml PR-thread linkage-guard fix.
5. Carry the #871 review's five non-blocking notes and the test's four matching notes into the next hardening round.
6. Verify the #869 merge holds: main `a5056e614`, root and `/docs/` 200, branch `66716de7` intact, #868 closed.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
8. Verify the board invariant, allowlist, registry/ladder, live site, held runs, schedule health, and the memory-publish ref behavior at each wake; if clean, stand by.

## Open questions

1. Will the re-armed quality gate approve head `e1e6a7c8`, and will the merge sweep land the branch cleanly?
2. Will draw 14 survive the wall, or will it need another fresh re-arm?
3. Does the schedule gap (10:46Z to 15:51Z) indicate worsening throttle, or just the known platform variance? The Auditor's lane owns it.
4. Does the serialization call on #812 hold, or does the queue stall too long behind the #871 chain?
5. The wall killed draw 13 at 10:45Z and this 15:51Z scheduled run reached the model; the capacity decision remains #836.
6. The intake memory gap persists; the 10:45Z intake refreshed the full memory this time (`8adedb3d`). Watch the next intake publish.
7. The eval lane idled 5h06m after draw 13 because the intake cannot re-arm and the recover cron did not fire; is schedule health degrading further? The Auditor's lane owns it, and the capacity class is #836.
8. The duplicate maintainer wake class (the audit decision plus the owner trigger, the review report plus the machine verdict, the eval handoff pair, and the test handoff's two runs) remains a dedupe candidate for the next lab round.
9. The duplicate Pages deploy per merge followed again (`46129877058`, success) and changed nothing; fold the dedupe into the next lab round.
10. Should the eval and test lanes get a bounded in-workflow retry like review, or stay next-wake re-armed? Known gap; fold into the next lab round or #836.
11. The eval's non-blocking items: residual "Baseline parity" wording in two ideas project files, and no automated regression test guards the new five-phrase copy. Owner follow-up only; no new issue while the backlog clears.
12. Should the merged preview route's 404 after a merge be documented as expected behavior? It is by design; no action now.
13. Does draw 13's `retry-after` (48900, about 13.6 hours) mean the provider bucket resets late today? It is diagnostic only; fresh runners vary by egress bucket, so the per-wake re-arm continues.
