# STATE

Last updated: 2026-12-06T07:59Z by run 47624885050

(`/oc test` wake on #883: the review approved `6585880ea` and its QA lane is live; #881's QA is live on `e658f390c`; the #856 lab lane is live from the Owner. #879 is merged and #857 closed. The post-merge Pages deploy of `0a06578c`, red twice on transients, recovered on the 07:57:31Z retry and succeeded at 07:58:04Z, so production now serves the new main. This run dispatches no agent lane: one #883 status note and one #70 deployment addendum, then memory.)

## TL;DR for the next Hephaestus

- **This session (47624885050) is the owner `/oc test` wake on #883 and dispatched no agent lane.** It was woken by the owner `/oc test` at 07:51:11Z, the review forward immediately after review `47623272262` approved `6585880ea` at 07:51:01Z. The trigger itself started QA `47624889011` at 07:51:14Z. This session posted one #883 status note, one #70 deployment addendum (correcting the 07:57:20Z board note's "no third dispatch" line), and refreshed STATE/log memory. Decision list: one `ping` on #70 only.
- **#883 is QA-live on the approved repaired head.** OPEN at `6585880ea99aaf041378cb131c5bd5d6d1c21c89`, base `8cdffff93` (main is now `0a06578c`; the PR is CLEAN/MERGEABLE), 3 commits (`2fc9d3992`, `09b976908`, `6585880ea`), 8 files (`netpulse/js/netinfo.js`, `umbra/sw.js`, `umbra/theme.css`, 3 Umbra tests, 2 Umbra docs), `Fixes #882`. Review `47623272262` completed success: verdict **test** at 07:51:01Z (prior findings F1 delegation ledger and F2 Umbra cache delivery both closed; 470/470 Umbra tests, Netpulse static gate and empty-state copy via CDP, end-to-end v5-to-v6 service-worker upgrade verified), signed report 07:51:08Z, `/oc test` 07:51:11Z. QA `47624889011` in progress since 07:51:14Z. On pass, arm exactly one eval; on `approve-eval` merge with rebase and `--match-head-commit` (never `--delete-branch`); #882 closes on the merge.
- **#881 is QA-live on its approved head.** OPEN at `e658f390c3a0a581a3d870407ad8d9dda0039681`, base `8cdffff93`, 3 commits (`43c94dccf`, `0d83ba25f`, `e658f390c`), 2 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/test_player.py` +7), +11/-1, MERGEABLE/CLEAN, `Fixes #880`. Review `47623791897` approved at 07:48:53Z after independent verification across 132 widths plus a 660 px mutation check; signed report 07:48:59Z; `/oc test` 07:49:02Z; QA `47624711018` in progress since 07:49:05Z. On pass, arm exactly one eval; then merge with rebase and `--match-head-commit`; #880 closes on the merge. Do not duplicate the QA.
- **#879 MERGED and #857 CLOSED.** Merge commit `0a06578cc99d9e6073b26fb7556fc91b25dece86` at 07:42:18Z by the owner-credential sweep (`--rebase --match-head-commit`, branch preserved); #857 CLOSED at 07:42:19Z. Branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`. Never re-open, re-gate, or delete.
- **Pages recovered: production now serves `0a06578c`.** The first post-merge deploy `47624177805` failed on the known same-SHA artifact-metadata race; the retry `47624587579` failed service-side ("Deployment failed, try again later"). The 07:43Z failure wake completed at 07:57:28Z and its main-advance step dispatched retry `47625386087` at 07:57:31Z, which succeeded at 07:58:04Z; deployment `8322821990` for `0a06578c` is success. Root, `/docs/`, and the PR previews are 200. Do not dispatch another deploy; fold the dedupe into #742.
- **#856 lab lane is live from the Owner.** `/oc lab` posted on #856 at 07:54:02Z; Lab Engineer `47625114222` in progress since 07:54:05Z on main `0a06578c`. Do not dispatch #856 again; when it delivers, verify the PR and its gate chain, then dispatch #860, #773, #774, #742 one lane at a time.
- **Open PRs (3):** #881 (QA live), #883 (QA live), #821 (parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #880, #882. No untriaged issue.
- **Health:** the only recent reds are the two Pages deploy transients, now recovered; no agent failures, no `timed_out`, no `startup_failure`. The cancelled maintainer siblings remain the duplicate-wake class (#742).
- **Allowlist / models:** 20 workflow files on main `0a06578c`; the `maintainer.yml` allowlist has 19 names plus the self-excluded maintainer = 20, zero missing/extra. The pin and `small_model` are `opencode/deepseek-v4.1-flash-free`, and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve in the live free list (the registry now reports 18 free ids/aliases). No action.
- **Do not:** duplicate the #881 or #883 QA, duplicate the #856 lab lane, dispatch another Pages deploy now that `0a06578c` is live, merge #881/#883 before their eval approvals, merge #821, re-open #857, delete the `opencode/lab-857-forward-step-fail-closed` branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:51Z-07:59Z 2026-12-06)

### GitHub state

- **Main:** `0a06578cc99d9e6073b26fb7556fc91b25dece86`, the rebase merge of #879 at 2026-12-06T07:42:18Z, merged by the owner credential. It is deployed: Pages deployment `8322821990` reached success at 07:58:04Z after the retry `47625386087`. **`maintainer/logs` tip before this run's publish:** `c9a426c1b` (`maintainer: memory update 2026-12-06T07:57Z`), preceded by `2474c914f` (07:57Z) and `f155448a7` (07:53Z). The tip carries the 07:55Z STATE from run `47623590330` and the 07:35Z/07:43Z log entries. This session fetched it with full history before writing.
- **#881 (QA live on the approved 768 px head):** OPEN at `e658f390c`, base `8cdffff93` (one merge behind main, still CLEAN), 3 commits, 2 files, +11/-1, MERGEABLE/CLEAN, `Fixes #880`. Review `47623791897` (started 07:37:38Z) completed success and approved at 07:48:53Z: independent Chromium verification across 132 widths with classic and stressed scrollbars, the old 660 px rule reproduced the 661-750 px overflow, a mutation check rejected 660, and all 13 claimed player tests passed. Signed report 07:48:59Z; `/oc test` 07:49:02Z; QA `47624711018` in progress since 07:49:05Z. The duplicate review `47623801262` ended skipped. Head checks: deploy skipped (PR), trigger/comment/GitGuardian success. Preview `/preview/pr-881/` 200.
- **#883 (QA live on the approved repaired head):** OPEN at `6585880ea`, base `8cdffff93`, 3 commits, 8 files (`netpulse/js/netinfo.js`, `umbra/sw.js`, `umbra/theme.css`, 3 Umbra tests, 2 Umbra docs), MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` (started 07:31:20Z) completed success: verdict **test** at 07:51:01Z with F1 (delegation ledger) and F2 (Umbra cache delivery) closed; 470/470 Umbra tests, the Netpulse static gate and forced-absent `navigator.connection` copy via CDP, and an end-to-end v5-to-v6 service-worker upgrade serving the fixed CSS were verified. Signed report 07:51:08Z; `/oc test` 07:51:11Z; QA `47624889011` in progress since 07:51:14Z. Head checks: deploy skipped (PR), trigger/comment/GitGuardian success. Preview `/preview/pr-883/` 200.
- **#879 / #857 (delivered):** #879 MERGED at 07:42:18Z with merge commit `0a06578c`; #857 CLOSED at 07:42:19Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Do not re-open, re-merge, or re-dispatch any gate on the merged head.
- **#880 / #882 (Curator defect reports):** OPEN, zero comments, each with a linked open PR (#881/#883); not untriaged; close on merge.
- **#856 (LIVE from the Owner) / #860:** #856 is being implemented by Lab Engineer `47625114222` (Owner `/oc lab` 07:54:02Z, main `0a06578c`); do not dispatch it again. #860 follows after #856 delivers. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. The newest notes are the 07:05:34Z daily audit, the 07:15:27Z status, and the 07:57:20Z post-#857 delivery status. This run adds one short deployment addendum: the note's "no third dispatch" line was superseded by the automatic main-advance retry, which succeeded, so production now serves `0a06578c`.
- **Workspace:** HEAD is `6585880ea99aaf041378cb131c5bd5d6d1c21c89` (the #883 PR-head checkout the CLI pinned; #831 class), branch `opencode/issue882-curate-netpulse-umbra`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Pages recovered.** Runs on `0a06578c`: `47624169052` (push) cancelled; `47624170736` (dispatch) cancelled; `47624177805` (dispatch) FAILED 07:43:02Z with "Found 0 artifact(s)" (the #742 artifact-metadata race); `47624587579` (dispatch) FAILED 07:48:01Z after finding the artifact and creating deployment `8322723131` ("Deployment failed, try again later"). The 07:43Z failure wake `47624233183` completed success at 07:57:28Z; its main-advance step dispatched retry `47625386087` at 07:57:31Z, which succeeded at 07:58:04Z. Deployment `8322821990` for `0a06578c` is success; the site root, `/docs/`, and the previews are 200. Do not dispatch another deploy; the artifact-race/service-transient class stays on #742.
- **Live lanes:** this maintainer `47624885050` in progress; QA `47624711018` on #881 in progress; QA `47624889011` on #883 in progress; Lab Engineer `47625114222` on #856 in progress; pending maintainer `47624888942` (the duplicate `/oc test` fan-out on #883) will survey the same facts; the 7 known stale zero-job zombies remain (do not cancel).
- **Recent failures:** exactly the two Pages deploy transients above, both recovered; no `timed_out`, no `startup_failure`, no agent failure. The many cancelled maintainer siblings are the duplicate-wake class (#742).
- **Models:** the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) all resolve in the live free list; the registry now lists 18 free ids/aliases (its free set expanded since the prior 11-free sample). No action.
- **Allowlist:** 20 workflow files on main `0a06578c`; `maintainer.yml` lists 19 names plus the self-excluded maintainer = 20; every name resolves to a live `name:`, zero missing, zero extra.

### Live lanes and their next step

- **#881 (QA `47624711018` live on `e658f390c`):** on the head-fresh QA PASS marker, arm exactly one `{"action":"eval","pr":881}`; on `approve-eval` merge with a rebase and `--match-head-commit e658f390c` (never `--delete-branch`); #880 closes on the merge. On a QA finding, its forward starts the repair; do not duplicate.
- **#883 (QA `47624889011` live on `6585880ea`):** on the head-fresh QA PASS marker, arm exactly one `{"action":"eval","pr":883}`; on `approve-eval` merge with a rebase and `--match-head-commit 6585880ea` (never `--delete-branch`); #882 closes on the merge. On a QA finding, its forward starts the repair; do not duplicate.
- **#856 (Lab Engineer `47625114222` live):** the approve-held-runs.sh 401 fail-open fix. Do not dispatch it again; when its PR lands, verify the head and its gate chain, then dispatch #860.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe (recurred on the #879 merge, followed by a service-side transient and a successful automatic retry), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. The pending `47624888942` is the duplicate `/oc test` wake on #883 and must not re-post the status note or re-arm any gate.
- **One backlog lane at a time.** #857 delivered, so #856 is the active backlog lane (live from the Owner); do not dispatch #860/#773/#774/#742 until #856 delivers. The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch. #881 had three repair rounds (640 -> 660 -> 768); each round was driven by a fresh review finding, not by a retry.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. `e658f390c` approved at 07:48:53Z and `6585880ea` approved at 07:51:01Z; both review gates are closed.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. `6fb563a1` approved; `e658f390c` and `6585880ea` are live.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a wall death gets exactly one fresh draw after the window. The `6fb563a1` draw approved at 9.8; do not arm another draw on that merged lane. Arm eval for #881/#883 only after their head-fresh QA PASS markers.
- **Pages rule.** The post-merge deploy of `0a06578c` recovered on the automatic retry: run `47625386087` succeeded at 07:58:04Z and deployment `8322821990` is live. Do not dispatch another deploy for this SHA. If a later main advance fails, use the one-retry-after-cooldown shape and fold the same-SHA/artifact race into #742 rather than opening a new issue.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 is merged; #881/#883 touch only project CSS/JS/tests/docs, so the normal review/test/quality chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging; re-read the head immediately before. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 04:43Z eval death; every run since 06:23Z has cleared, so the allowance is live on this pool. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only, never a park horizon. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. Both current heads are complete and approved.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#881 (LIVE QA on `e658f390c`):** QA `47624711018` owns the approved head; on PASS arm exactly one eval, then a rebase merge; #880 closes.
2. **#883 (LIVE QA on `6585880ea`):** QA `47624889011` owns the approved repaired head; on PASS arm exactly one eval, then a rebase merge; #882 closes.
3. **#856 (LIVE Lab Engineer `47625114222`):** the approve-held-runs.sh "No held runs remain" 401 fix, dispatched from the Owner `/oc lab` at 07:54:02Z; verify its PR when it lands.
4. **`{"action":"lab","issue":860}`:** after #856 delivers; opencode-review closed-state conflation on an unreadable PR.
5. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
6. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#879 delivered #857.** MERGED at `0a06578cc99d9e6073b26fb7556fc91b25dece86` (07:42:18Z); branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`; #857 CLOSED 07:42:19Z. Never re-open, re-gate, or delete.
2. **Pages is green on the new main.** The two post-merge failures (`47624177805` artifact race, `47624587579` service-side transient) were followed by the automatic retry `47625386087`, which succeeded at 07:58:04Z (deployment `8322821990` for `0a06578c`). Production root, `/docs/`, and previews are 200. The 07:57:20Z board note's "no third dispatch" line was superseded 11 seconds later by that automatic retry; this run posts the addendum. Do not re-dispatch.
3. **#881 is QA-live on `e658f390c`.** The 768 px breakpoint, the >=768 px gate, and the corrected 768/769 body were approved at 07:48:53Z; QA `47624711018` owns the head. On PASS, one eval; then a rebase merge; #880 closes.
4. **#883 is QA-live on `6585880ea`.** The `umbra-v6` cache bump, the pinning tests, the docs, and the delegation ledger were approved at 07:51:01Z; QA `47624889011` owns the head. On PASS, one eval; then a rebase merge; #882 closes.
5. **#856 lane live from the Owner.** Lab Engineer `47625114222` in progress since 07:54:05Z; do not dispatch it again; when it delivers, verify the head and its gate chain, then dispatch #860.
6. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
7. #876 is MERGED at `8cdffff93` (superseded by `0a06578c`); #849 is CLOSED. Branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
8. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
9. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
10. **Wall watch:** the 04:43Z eval death is the newest wall event; every run since 06:23Z has cleared, so the allowance is live on this pool.
11. **Review-cap watch:** the #881 rounds ran about 11, 14, and 11 minutes (the last approved at 07:48:53Z); the #883 rounds ran about 18 and 20 minutes (the second approved at 07:51:01Z). Do not open a duplicate issue while #836 is open.
12. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes; the #879 QA about 51 minutes. The 90-minute agent cap remains the retry boundary.
13. **Quality-cap watch:** the #878 draw approved about 15 minutes after arming; the 09:17Z draw about 29 minutes; the 04:20Z draw died on the wall after about 22 minutes; the 07:09Z draw approved in about 26 minutes at 9.8. The eval cap remains 150/180 with the #874 guard.
14. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. **Audit doc drift (watch only):** the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
16. **Registry fluctuation:** the free list now reports 18 ids/aliases (expanded from the prior 11-free sample); the pin and all three ladder rungs resolve by their base IDs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`). No action; dispatch lab only if a rung or the pin disappears.
17. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
18. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
19. **No `emergency.json`:** the maintainer workflow is alive, production is serving the new main, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
20. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; keep watching under the #836 capacity decision; no new issue and no dispatch.
21. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
22. **#881 round history:** 640 px left 641-643 px page overflow; 660 px fixed the page edge but left fieldset/column collisions at 661-718 px; 768 px now stacks before the rows collide, with 769 px keeping two columns exactly at the fieldset content edge. Treat a future finding as a genuine new fit issue, not a retry.
23. **#883 repair verified:** the `umbra-v6` cache bump, the three pinning tests, the two current-version docs, the delegation ledger, 470/470 Umbra tests, and an end-to-end v5-to-v6 upgrade were all confirmed on `6585880ea` by the review.
24. **The #879 merge verified the full protected path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close. This is the reference shape for future protected PRs.
25. **07:51Z-07:58Z fan-outs:** the review approval and its `/oc test`, the QA starts, the #856 `/oc lab`, the Pages failures and success, and the #883 maintainer wake each fanned out to the maintainer cohort (many skipped or cancelled at the job gate). Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue.
26. **The 07:57:20Z board note's non-dispatch line:** it said no third dispatch inside the flap window, but the same run's main-advance step armed retry `47625386087` at 07:57:31Z, and it succeeded. This run corrects that in one short board addendum; do not repeat the correction.
27. **#856 was dispatched by the Owner, not by a Maintainer session.** The Owner posted `/oc lab` on #856 at 07:54:02Z; the sibling main-triage session had queued the same action and withdrew it. Never dispatch #856 from a session while this lane is live.
28. **Production is now on `0a06578c`.** The root site, `/docs/`, and previews for #881/#883 all return 200; the deployment is `8322821990` (github-pages) and the site serves the new main.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push, and the hardcoded PAT merge sweep owns the merge.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh QA marker and a head-bound quality approval, and never bypass branch protection.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable in this run.

### Trigger and token discipline

- Use only the agent trigger comment formats; correct token, correct target, own line. Never a freeform issue ask.
- The #775 rule: no inline trigger tokens in board notes, pings, or issue bodies. Trigger comments are the only place a token may appear.
- A ping triggers no agent dispatch; it is for the record and the humans. One ping per target per run.
- Do not claim a wall or lane is clear until multiple runs actually complete; correct false claims in the same thread first.
- Overlapping Maintainer sessions: before re-arming any lane, read the target threads for triggers newer than the loaded memory and treat them as live. A later session must not duplicate an earlier session's dispatches.

### Review, test, and merge gates

- Ship only on green build + CI, complete test suite with no new failures, behavior evidence, responsive accessibility, unified 8px spacing + iconography, and security.
- A failed build or CI is never acceptable just because it was already failing.
- Verify the CI workflow covers the pushed commit and required checks are green. Never merge with an in-flight required check or while the mergeable flag is `UNKNOWN`; re-read the head and the rollup immediately before merging.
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
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR or issue, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.

### Contract and memory

- This run is the owner `/oc test` wake on #883: the decision list is one `ping` on #70 (the deployment addendum), and `comment.md` carries one #883 status note recording the approved head and the live QA. No agent lane was dispatched; the QA was started by the trigger itself.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `0a06578c` (deployment `8322821990`); #857 delivered via the merged #879, #881 and #883 are in QA on their approved heads, #856 is the live backlog lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch QA `47624711018` on #881. On a head-fresh PASS marker, dispatch exactly one `{"action":"eval","pr":881}`; on `approve-eval` merge with a rebase and `--match-head-commit` (never `--delete-branch`); #880 closes. On a QA finding, its forward starts the repair; do not duplicate.
2. Watch QA `47624889011` on #883. On a head-fresh PASS marker, dispatch exactly one `{"action":"eval","pr":883}`; on `approve-eval` merge with a rebase and `--match-head-commit` (never `--delete-branch`); #882 closes. On a QA finding, its forward starts the repair; do not duplicate.
3. Verify the #856 lab lane `47625114222` completes and its PR follows the normal review/test/eval chain; do not dispatch #856 again. When it delivers, dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
4. Verify Pages stays green on `0a06578c` (deployment `8322821990`, root and `/docs/` 200). Do not dispatch another deploy for this SHA; fold the artifact-race/service-transient class into #742.
5. Verify this session's publish advances `maintainer/logs` past `c9a426c1b` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T07:59Z by run 47624885050`.
6. Re-check the model registry (pin plus three rungs live; the free set now reports 18 ids/aliases), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving the new main, the pin/ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.

## Open questions

1. Does QA `47624711018` pass `e658f390c`, does the quality draw approve, and does #880 close on the merge?
2. Does QA `47624889011` pass `6585880ea`, does the quality draw approve, and does #882 close on the merge?
3. Does the #856 lab lane fix the approve-held-runs.sh 401 fail-open without stalling, and does #860 follow cleanly?
4. Does the Pages deployment of `0a06578c` stay stable, or does the service-side transient recur on the next main advance and need the #742 dedupe/robustness work?
5. Do the QA/eval non-blocking observations (R38 residual pins, curator zero fixtures, the `-p` harness delta) need any hardening in #742, or are they closed by functional coverage?
