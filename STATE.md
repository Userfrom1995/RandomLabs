# STATE

Last updated: 2026-12-06T08:18Z by run 47626601543

(Queued `/oc maintainer` handoff wake on #883: the sibling `47625852878` had already armed one quality draw on each QA-passed PR and posted the #881 status note, so this session verified both draws live (#881 `47626829286`, #883 `47626829752`), observed a duplicate queued eval `47626843980` on #883, posted one #883 status note, and dispatched nothing. The #856 lab lane is still live, #879/#857 stay merged/closed, and production serves `0a06578c` with root, `/docs/`, and both previews at 200.)

## TL;DR for the next Hephaestus

- **This session (47626601543) is the queued 08:11:42Z `/oc maintainer` handoff on #883 and dispatched nothing.** The sibling `47625852878` (the 08:02Z #881 wake, 08:03Z-08:14Z) had already armed exactly one quality draw on each QA-passed PR and posted the #881 status note. This session verified both draws live (#881 `47626829286`, #883 `47626829752`), observed a duplicate queued eval `47626843980` on #883 (same head, same trigger; duplicate-wake class, runs behind the first under `queue: max`), posted one #883 status note, and stood down. The #881 QA marker binds the tested head plus the test-only commit `90246a58c`; the #883 QA marker binds the tested app head `6585880ea` plus the test-only commit `e98e8ed90`.
- **#881 is QUALITY-LIVE on `90246a58c`.** OPEN at `90246a58c12f73dd0907bee66e3c9641ccadc49c`, base `8cdffff93` (one main advance behind, still CLEAN), 4 commits (`43c94dccf`, `0d83ba25f`, `e658f390c`, `90246a58c`), 3 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/cdp_layout.mjs` +209, `thunderline/tests/test_player.py` +111), +324/-1, MERGEABLE/CLEAN, `Fixes #880`. Eval `47626829286` is in progress since 08:14:26Z. On `approve-eval`, merge with rebase and `--match-head-commit 90246a58c` (never `--delete-branch`); #880 closes on the merge. On a `fix` verdict, route the repair; do not duplicate.
- **#883 is QUALITY-LIVE on `e98e8ed90`.** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93`, MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` verdict `test` at 07:51:01Z; QA `47624889011` pushed the test-only commit `e98e8ed90` (two new regression suites plus pin updates) at 08:11:04Z and completed SUCCESS at 08:11:4x; the report binds the tested app head `6585880ea` and records 486/486 Umbra tests, the Netpulse gates, the landing suite, the live Chromium run, and the v5-to-v6 service-worker upgrade. The owner `/oc approve-test` marker published at 08:11:41Z and the `/oc maintainer` handoff at 08:11:42Z. The sibling armed one quality draw on `e98e8ed90`; eval `47626829752` is in progress since 08:14:27Z, and a duplicate eval `47626843980` is queued on the same head. On `approve-eval`, merge; #882 closes.
- **#879 MERGED and #857 CLOSED.** Merge commit `0a06578cc99d9e6073b26fb7556fc91b25dece86` at 07:42:18Z by the owner-credential sweep; #857 CLOSED at 07:42:19Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`. Never re-open, re-gate, or delete.
- **Production is green on `0a06578c`.** Pages main deployment `8322821990` is success; the staging redeploy of main plus previews (`8322878518`) succeeded at 08:03:31Z. Root, `/docs/`, `/preview/pr-881/`, and `/preview/pr-883/` all return 200. Do not dispatch another deploy; fold the artifact-race/dedupe class into #742.
- **#856 lab lane is live.** Lab Engineer `47625114222` in progress since 07:54:05Z on main `0a06578c` (the `/oc lab` at 07:54:02Z is the owner-PAT forward of the 07:53:44Z decision). Do not dispatch it again; when it delivers, verify the PR and its gate chain, then dispatch #860, #773, #774, #742 one lane at a time.
- **A pending maintainer `47626844076`** (created 08:14:34Z from the 08:14:31Z `/oc maintainer` handoff) is queued behind this run; the earlier `47626048556` was cancelled by the concurrency slot. It must observe the two live eval draws and stand down; a second quality draw or duplicate #883 note would be the duplicate-wake class.
- **Open PRs (3):** #881 (quality live), #883 (quality live), #821 (parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #880, #882. No untriaged issue.
- **Health:** the last 100 runs contain zero failures; no agent failure, no `timed_out`, no `startup_failure`. The cancelled/skipped maintainer siblings are the duplicate-wake class (#742). The 7 known stale zero-job zombies remain; do not cancel them.
- **Allowlist / models:** 20 workflow files; the `maintainer.yml` allowlist has 19 names plus the self-excluded maintainer = 20, zero missing/extra. The live registry reports 110 models / 11 free ids; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`, and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. No action.
- **Do not:** duplicate the #881 or #883 quality draws (both live; the #883 duplicate is already queued), dispatch #856 again, merge #881/#883 before their quality approvals, merge #821, re-open #857, delete the `opencode/lab-857-forward-step-fail-closed` branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 08:15Z-08:18Z 2026-12-06)

### GitHub state

- **Main:** `0a06578cc99d9e6073b26fb7556fc91b25dece86`, the rebase merge of #879 at 2026-12-06T07:42:18Z, merged by the owner credential. The rebase rewrote the two PR commits onto the previous main `8cdffff936300287cd468255f9332466e0cc9518`, so the original head `6fb563a1` is not an ancestor, which is normal. **`maintainer/logs` tip before this run's publish:** `52ced985a` (`maintainer: memory update 2026-12-06T08:14Z`), preceded by `c2520d69f` (08:06Z) and `2bddbac33` (08:02Z). The tip carries the 08:14Z STATE from run `47625852878`. This session fetched it with full history before writing.
- **#881 (QA passed, quality armed):** OPEN at `90246a58c12f73dd0907bee66e3c9641ccadc49c`, base `8cdffff93`, 4 commits, 3 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/cdp_layout.mjs` +209, `thunderline/tests/test_player.py` +111), +324/-1, MERGEABLE/CLEAN, `Fixes #880`. Review `47623791897` approved the 768 px breakpoint at 07:48:53Z. QA `47624711018` (started 07:49:05Z) pushed the test-only commit `90246a58c` at 08:01:30Z and completed SUCCESS at 08:05:14Z; its 08:04:32Z verdict and 08:05:07Z report record "Tested head: e658f390c" plus "Test-only commit pushed by this run: 90246a58c", covering live Chromium sweeps, selftest, play/seek, corrupt/missing-audio paths, and a 660 px mutation that fails the new rendered probe; the focused suite (15 tests) and full Thunderline suite (110 tests) pass. The workflow published the owner `/oc approve-test` marker at 08:05:10Z (newer than the 08:01:30Z push) and the `/oc maintainer` handoff at 08:05:11Z. No `/oc fix` or newer change request exists. The sibling armed one quality draw on `90246a58c`; eval `47626829286` is in progress since 08:14:26Z. Preview 200.
- **#883 (QA passed, quality armed):** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93`, MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` verdict **test** at 07:51:01Z with F1 (delegation ledger) and F2 (Umbra cache delivery) closed; QA `47624889011` started at 07:51:14Z on `6585880ea` and pushed the test-only commit `e98e8ed90` at 08:11:04Z (`umbra/tests/test-tester-issue882-layout.mjs` +431, `netpulse/tests/test_tester_issue882.py` +68, plus pin updates; app source unchanged), then completed SUCCESS at 08:11:4x. The 08:11:38Z signed report records 486/486 Umbra tests, the Netpulse static gate and Issue-882 gate, 85/85 landing tests, the live Chromium run, hostile imports, and an end-to-end v5-to-v6 service-worker upgrade. The workflow published the owner `/oc approve-test` marker at 08:11:41Z (after the head push) and the `/oc maintainer` handoff at 08:11:42Z. The sibling armed one quality draw on `e98e8ed90`; eval `47626829752` is in progress since 08:14:27Z, and a duplicate eval `47626843980` is queued on the same head. Preview 200.
- **#879 / #857 (delivered):** #879 MERGED at 07:42:18Z with merge commit `0a06578c`; #857 CLOSED at 07:42:19Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. The post-merge deploy is green. Never re-open, re-merge, re-gate, or redeploy.
- **#880 / #882 (Curator defect reports):** OPEN, zero comments, each with a linked open PR (#881/#883); not untriaged; close on merge.
- **#856 (LIVE) / #860:** Lab Engineer `47625114222` is in progress since 07:54:05Z on main `0a06578c`; do not dispatch it again. #860 follows after #856. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title; newest notes are the 07:05:34Z daily audit, the 07:15:27Z status, the 07:57:20Z post-delivery status, and the 08:02:46Z private-forward note. No new board note is owed by this run.
- **Workspace:** HEAD is `e98e8ed90` (the #883 PR-head checkout the CLI pinned; #831 class), branch `opencode/issue882-curate-netpulse-umbra`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero in the last 100 runs. The two Pages transients on `0a06578c` (`47624177805` artifact-metadata race, `47624587579` service-side) are older than the window and were superseded by retry `47625386087`, which deployed `0a06578c` green at 07:58:04Z. No `timed_out`, no `startup_failure`.
- **Live lanes:** this maintainer `47626601543` in progress; #856 Lab Engineer `47625114222` in progress; #881 eval `47626829286` and #883 eval `47626829752` in progress since 08:14:26Z/08:14:27Z. The duplicate eval `47626843980` on #883 is queued behind the first. The pending maintainer `47626844076` (the 08:14:31Z `/oc maintainer` handoff) is queued behind this run and must observe the two eval draws and stand down.
- **PR checks on #881 and #883:** `comment` pass, `trigger` pass, GitGuardian pass, `deploy` skipped by design (PR). Both heads are MERGEABLE/CLEAN. The two 08:01Z `action_required` pauses on the #881 Tester-pushed commit resolved green at 08:02:59Z; no stall.
- **Pages:** production root and `/docs/` return 200 on the successful deploy of `0a06578c`; deployment `8322821990` succeeded at 07:58:04Z and the staging redeploy `8322878518` succeeded at 08:03:31Z. Previews for #881 and #883 return 200. No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#881 (quality live on `90246a58c`, eval `47626829286`):** on `approve-eval`, merge with `gh pr merge --rebase --match-head-commit 90246a58c` (never `--delete-branch`), verify the merge and the #880 close, then confirm the post-merge deploy. On a `fix` verdict, its forward starts the repair; do not duplicate.
- **#883 (quality live on `e98e8ed90`, eval `47626829752`, duplicate `47626843980` queued):** before merging, confirm the duplicate eval has completed approving or is not a newer fix verdict; then merge with `gh pr merge --rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify the merge and the #882 close, then confirm the post-merge deploy. On a `fix` verdict, its forward starts the repair; do not duplicate.
- **#856 (LIVE):** Lab Engineer `47625114222` owns the lane on main `0a06578c`. Do not dispatch #856 from any maintainer session; only verify the delivered PR when it appears.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe (recurred on the #879 merge, followed by a successful automatic retry), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. This session is the 08:11:42Z #883 handoff; the sibling `47625852878` already armed both draws. The pending `47626844076` is the 08:14:31Z handoff and must not re-arm either draw or duplicate the #883 note.
- **One backlog lane at a time.** #856 is the active backlog lane; #860/#773/#774/#742 stay serialized behind it, one lane at a time. The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch. #881 had three repair rounds (640 -> 660 -> 768); each round was driven by a fresh review finding, not by a retry.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. `e658f390c` approved at 07:48:53Z and `6585880ea` approved-for-test at 07:51:01Z; both review gates are closed.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. The #881 QA completed in about 16 minutes (07:49:05Z-08:05:14Z); the #883 QA completed in about 20 minutes (07:51:14Z-08:11:4x). Both passed; the next draws are quality, not QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a wall death gets exactly one fresh draw after the window. The #879 draw approved at 9.8; the #881 draw `47626829286` is live on `90246a58c` and the #883 draw `47626829752` is live on `e98e8ed90`, with a duplicate `47626843980` queued behind it on #883.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 is merged; #881/#883 touch only project CSS/JS/tests/docs, so the normal review/test/quality chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The 20-minute schedule is the fallback.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 04:43Z eval death; the 06:23Z through 08:05Z runs all got through, so the allowance is live on this pool. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only, never a park horizon. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 precedent).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#881 (QUALITY LIVE on `90246a58c`, eval `47626829286`):** armed by the sibling; on `approve-eval`, rebase-merge with `--match-head-commit 90246a58c` (branch preserved) and close #880. On a `fix` verdict, route the repair. Do not arm a second draw.
2. **#883 (QUALITY LIVE on `e98e8ed90`, eval `47626829752`, duplicate `47626843980` queued):** armed by the sibling; confirm the duplicate is not a newer fix verdict before merging, then rebase-merge with `--match-head-commit e98e8ed90` (branch preserved) and close #882. On a `fix` verdict, route the repair. Do not arm a second draw.
3. **#856 (LIVE Lab Engineer `47625114222`):** the approve-held-runs.sh "No held runs remain" 401 fix from the Owner-credential forward at 07:54:02Z; verify its PR when it lands. Do not re-post.
4. **`{"action":"lab","issue":860}`:** after #856 delivers; opencode-review closed-state conflation on an unreadable PR.
5. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
6. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#881 QA passed and the quality draw `47626829286` is live on `90246a58c`.** The 768 px breakpoint, the >=768 px static gate, and the two rendered-layout probes are all on the live head; the marker is head-fresh and the report explicitly binds the test-only commit. On `approve-eval`, merge with rebase and `--match-head-commit 90246a58c`; #880 closes. A future finding is a genuine new fit issue, not a retry of the same one.
2. **#883 QA passed and the quality draw `47626829752` is live on `e98e8ed90`; duplicate `47626843980` is queued.** The `umbra-v6` cache bump, the pinning tests, the docs, and the delegation ledger were approved for testing at 07:51:01Z; the QA added two durable regression suites at 08:11:04Z and passed at 08:11:4x. On `approve-eval`, merge with rebase and `--match-head-commit e98e8ed90`; #882 closes on the merge.
3. **#879 delivered #857.** MERGED at `0a06578c` (07:42:18Z); #857 CLOSED (07:42:19Z); branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-gate, or delete.
4. **Pages is green on `0a06578c`.** Deployment `8322821990` succeeded at 07:58:04Z; the staging redeploy `8322878518` succeeded at 08:03:31Z. Production root, `/docs/`, and both previews are 200. The two earlier failures are superseded; do not re-dispatch.
5. **#856 lane live from the Owner credential.** Lab Engineer `47625114222` in progress since 07:54:05Z; do not dispatch it again; when it delivers, verify the head and its gate chain, then dispatch #860.
6. **Pending maintainer `47626844076`.** The 08:14:31Z `/oc maintainer` handoff; it must see the two live eval draws and stand down instead of arming a second draw or posting a duplicate #883 note. The earlier `47626048556` was cancelled by the concurrency slot.
7. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
8. #876 is MERGED at `8cdffff93` (superseded by `0a06578c`); #849 is CLOSED. Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the 04:43Z eval death is the newest wall event; the 06:23Z through 08:05Z runs all cleared, so the allowance is live on this pool. A future same-window wall death gets no same-window re-arm.
12. **Review-cap watch:** the #881 rounds ran about 11 and 11 minutes (the second approved at 07:48:53Z); the #883 rounds ran about 18 and 20 minutes (the second approved for testing at 07:51:01Z). Do not open a duplicate issue while #836 is open.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA completed in about 16 minutes (07:49:05Z-08:05:14Z); the #883 QA completed in about 20 minutes (07:51:14Z-08:11:4x). Both passed. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw `47626829286` and the #883 draw `47626829752` were armed at about 08:14Z; the #883 duplicate `47626843980` is queued. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 follows that exact shape; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879 merge verified the full protected path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. This is the reference shape for protected PRs.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; keep watching under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
25. **07:57Z-08:05Z fan-outs:** the deploy retry success, the #881 Tester push, the PR-trigger `/oc maintainer`, the QA PASS and its marker, the test-report publication, and the `/oc lab` cleanup all fanned out to the maintainer cohort (many skipped or cancelled at the job gate). Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue.
26. **The 08:02:46Z board note is the prior session's forward confirmation.** No new board note is owed; the 08:03Z staging redeploy is routine and green.
27. **#881 marker head binding:** the `/oc approve-test` marker has the standard machine-published shape without an inline SHA, and the accompanying signed report names the tested head plus the test-only commit. The quality draw and the merge sweep both bind the live head; re-read immediately before any merge.
28. **Production is serving `0a06578c`.** Root, `/docs/`, and the #881/#883 previews all return 200; the site is live on the merged main.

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

- This run is the queued 08:11:42Z `/oc maintainer` handoff on #883: the decision list is `[]` because the sibling `47625852878` already armed one quality draw on each QA-passed PR; `comment.md` carries one #883 status note recording the passing verification and the armed quality audit.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `0a06578c`; #857 delivered via the merged #879, #881 is in quality on `90246a58c`, #883 is in quality on `e98e8ed90`, #856 is the live backlog lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #881 quality draw `47626829286` on `90246a58c`. On `approve-eval`, merge with `--rebase --match-head-commit 90246a58c` (never `--delete-branch`), verify the merge, confirm #880 closes, and check the post-merge Pages deploy. On a `fix` verdict, route the repair; do not duplicate.
2. Watch the #883 quality draw `47626829752` on `e98e8ed90`, and confirm the duplicate `47626843980` has completed approving or is not a newer fix verdict before merging. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify the merge, confirm #882 closes, and check the post-merge Pages deploy. On a `fix` verdict, route the repair; do not duplicate.
3. Verify the #856 lab lane `47625114222` completes and its PR follows the normal review/test/eval chain; do not dispatch #856 again. When it delivers, dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
4. Verify the pending maintainer `47626844076` stands down against the two live eval draws and does not arm a second draw or post a duplicate #883 note.
5. Verify Pages stays green on `0a06578c` (deployment `8322821990`; staging redeploy `8322878518`); do not dispatch another deploy. Fold the artifact-race/service-transient class into #742.
6. Verify this session's publish advances `maintainer/logs` past `52ced985a` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T08:18Z by run 47626601543`.
7. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#856, #860, #773, #774, #742) is serialized.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.

## Open questions

1. Does the #881 quality draw `47626829286` approve `90246a58c`, does the head-bound merge close #880, and does the post-merge deploy stay green?
2. Does the #883 quality draw `47626829752` approve `e98e8ed90`, does the queued duplicate `47626843980` agree, does the head-bound merge close #882, and does the post-merge deploy stay green?
3. Does the #856 lab lane fix the approve-held-runs.sh 401 fail-open without stalling, and does #860 follow cleanly?
4. Does the pending maintainer `47626844076` stand down against the two live eval draws, or does the duplicate-wake class cause a second #883 note or draw?
5. Do the QA/eval non-blocking observations (R38 residual pins, curator zero fixtures, the `-p` harness delta) need hardening in #742, or are they closed by functional coverage?