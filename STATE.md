# STATE

Last updated: 2026-12-06T08:04Z by run 47624169239

(Queued PR-closed wake on #879: the merge and the #857 close were already verified by the overlapping merge sweep, and the post-merge deploy is now GREEN - the third attempt succeeded at 07:57:31Z on `0a06578c`, so production is serving the merge and no retry is owed. This session dispatched nothing. #881's head advanced to `90246a58c` when its live QA pushed test probes at 08:01:30Z and QA continues; #883's review approved and its QA is live on `6585880ea`; and the #856 lab lane is live from the maintainer forward of run 47623801282.)

## TL;DR for the next Hephaestus

- **#857 is DELIVERED and deployed.** #879 MERGED at 2026-12-06T07:42:18Z as rebase merge commit `0a06578c`; #857 CLOSED at 07:42:19Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1` - never delete it. The post-merge deploy is now green on `0a06578c` (run `47625386087`, 07:57:31Z), superseding the two transient failures (`47624177805` artifact race, `47624587579` service-side). Production root and `/docs/` both 200. Do not re-run the deploy or reopen anything on this lane.
- **This session (47624169239) is the queued pull_request-closed wake on #879 and dispatched nothing.** The only public artifact is one deploy-confirmation note on #879; it does not repeat the merge note (run 47623590330 posted that at 07:57:26Z).
- **#881: QUARTER-FINAL QA IS LIVE, AND THE HEAD MOVED TO `90246a58c`.** Review approved `e658f390c` at 07:48:53Z and `/oc test` started QA `47624711018` at 07:49:02Z; during QA the Tester pushed `90246a58c` at 08:01:30Z ("tester: add rendered mixer layout probes for the stems breakpoint", `thunderline/tests/cdp_layout.mjs` +209 and `thunderline/tests/test_player.py` +104). QA is still in progress on the new head. Its PR-trigger run briefly showed `action_required` at 08:01:40Z and completed success at 08:02:59Z, posting `/oc maintainer` at 08:02:56Z; a maintainer wake for #881 may be queued. On the QA PASS marker, re-read the head and arm exactly one quality draw on the marked head; then merge (rebase, `--match-head-commit`, branch preserved) and close #880. If the QA marker names an older head than the branch tip, treat the newer Tester commit as part of the tested head only if the marker explicitly binds it; otherwise do not merge until the marker binds the live head.
- **#883: QA IS LIVE on `6585880ea`.** Review returned verdict `test` at 07:51:01Z and its `/oc test` started QA `47624889011` at 07:51:11Z. On the PASS marker, arm exactly one quality draw on that head; then merge (rebase, branch preserved); #882 closes.
- **#856 is LIVE, do not dispatch it.** The `/oc lab` comment at 07:54:02Z was almost certainly the owner-PAT forward of maintainer run 47623801282 (its decision comment at 07:53:44Z says `[{"action":"lab","issue":856}]`), not a manual Owner trigger; either way, Lab Engineer `47625114222` has been in progress since 07:54:05Z on main `0a06578c`. Verify the PR when it lands, never re-post the trigger.
- **Open PRs (3):** #881 (QA live, head `90246a58c`), #883 (QA live, head `6585880ea`), #821 (parked at `dce109e44`). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #880, #882. #857 closed; no untriaged issue.
- **Health:** the last ~120 runs contain exactly 2 failures, both the already-superseded Pages deploys of `0a06578c`; no `timed_out`, no `startup_failure`; the many cancelled maintainer siblings are the duplicate-wake class. The two `action_required` runs on `90246a58c` were a brief approval-gate pause and resolved green - not a stall.
- **Allowlist / models:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves. Registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. No action.
- **Do not:** duplicate the #881 QA/quality, the #883 QA/quality, the #856 lab dispatch, or the deploy; merge #881/#883 before their head-bound gates; re-arm #879 eval (merged); merge #821; cancel the 7 known zero-job zombies; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 08:00Z-08:05Z 2026-12-06)

### GitHub state

- **Main:** `0a06578cc99d9e6073b26fb7556fc91b25dece86`, the rebase merge of #879 at 2026-12-06T07:42:17Z/18Z (`merged_by` Userfrom1995, the owner credential). The rebase rewrote the two PR commits onto the previous main `8cdffff936300287cd468255f9332466e0cc9518`, so the original head `6fb563a1a197fc3a12214afc1b783484c9c2d0aa` is not an ancestor, which is normal for a rebase merge. Content verified on main: the numeric-target guard in `.github/workflows/auditor.yml` and the expanded R38 forward-step coverage in `.github/scripts/silent-stall-audit.sh`. **`maintainer/logs` tip before this run's publish:** `c9a426c1bec53ef3fe0c73b24423826c3cb3849b`; this session fetched it with full history before writing.
- **#879 (MERGED, branch preserved):** state MERGED, merge commit `0a06578c`, head `6fb563a1`, base `main` `8cdffff93`, 2 commits, 9 files, +823/-104, `Closes #857`. Review approved 03:21Z; QA PASS 04:12:30Z with the owner `approve-test` marker at 04:12:32Z; quality `approve-eval` 9.8 at 07:35:01Z/07:35:07Z with the canonical marker at 07:35:09Z (`eval-head: 6fb563a1`, `eval-trigger: 7453475291`); merged by the owner-credential sweep at 07:42:18Z. The branch is intact at `6fb563a1`.
- **#857 (CLOSED):** closed at 2026-12-06T07:42:19Z with the #879 merge. The branch stays intact at `6fb563a1`; never delete it.
- **#881 (QA live, Tester pushed a test commit):** OPEN, head `90246a58c12f73dd0907bee66e3c9641ccadc49c`, base `main` `8cdffff93`, `Fixes #880`. The repair history: 640 px fixed 481-640 px but left 641-643 px overflowing; 660 px removed the page scrollbar but left the fieldset/column fit broken at 661-718 px; 768 px stacks before the row content collides at 769 px. Review `47623791897` approved `e658f390c` at 07:48:53Z; QA `47624711018` (started 07:49:05Z) is live and at 08:01:30Z pushed `90246a58c` adding two rendered-layout probe files. Preview `/preview/pr-881/` 200.
- **#883 (QA live on the cache-bumped head):** OPEN, head `6585880ea99aaf041378cb131c5bd5d6d1c21c89`, base `main` `8cdffff93`, 3 commits, 8 files, `Fixes #882`. The repair delivered the `umbra-v6` cache bump, three updated pinning tests, two updated docs, and the delegation ledger. Review `47623272262` returned verdict `test` at 07:51:01Z, and `/oc test` started QA `47624889011` at 07:51:11Z on the exact head. Preview `/preview/pr-883/` 200.
- **#880 / #882 (Curator defect reports):** OPEN, zero comments, each with a linked open PR; not untriaged; close on merge.
- **#856 (LIVE) / #860:** Lab Engineer `47625114222` is in progress since 07:54:05Z on main `0a06578c`; do not dispatch it again. #860 follows after #856. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; the newest notes are the 04:43:54Z quota-wall intake, the 07:05:34Z daily audit, the 07:15:27Z status, and the 07:57:20Z post-delivery status (it recorded the two transient deploy failures just before the successful retry; no correction is owed because the next audit will record the healthy end state). No new board note is owed by this run.
- **Workspace:** HEAD is `6fb563a1` (the #879 PR-head checkout the CLI pinned; #831 class), branch `opencode/lab-857-forward-step-fail-closed`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** exactly two in the last ~120, both the post-merge Pages deploy of `0a06578c`, both superseded. `47624177805` (07:42:26Z) hit the known artifact-metadata race; retry `47624587579` (07:47:30Z) found its artifact but the Pages service failed it service-side at 07:48:00Z. The deploy-failure triage `47624233183` completed success at 07:57:28Z, and the next retry `47625386087` (07:57:31Z) deployed `0a06578c` green. No `timed_out`, no `startup_failure`.
- **Live lanes:** this maintainer `47624169239` in progress; #881 QA `47624711018` in progress; #883 QA `47624889011` in progress; #856 Lab Engineer `47625114222` in progress. The `/oc maintainer` posted by the #881 PR-trigger at 08:02:56Z may create one more maintainer wake; all other post-08:03 maintainer runs are skipped workflow_run fan-outs from the two resolved `action_required` runs.
- **Action-gate note:** the PR-trigger run `47625739394` and the Pages PR run `47625739396` for `90246a58c` briefly showed `action_required` at 08:01:40Z, then completed success at 08:02:59Z and 08:03:04Z (the Pages PR run's deploy job skipped by design; only `main` deploys). This is the approval-gate pause, not a lost wake: the `/oc maintainer` forward landed at 08:02:56Z.
- **Queue:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.
- **Pages:** production root and `/docs/` return 200 on the successful deploy of `0a06578c`; previews for #881 and #883 return 200 (the #881 preview will refresh at its next staging deploy). No retry is armed by this run and none is needed.
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.

### Live lanes and their next step

- **#879 / #857 (DELIVERED and DEPLOYED):** merge verified (`0a06578c`, 07:42:18Z), issue closed (07:42:19Z), branch preserved at `6fb563a1`, production deploy green at 07:57:31Z. No follow-up remains on this lane. Do not reopen, re-merge, re-dispatch any gate, or re-run the deploy.
- **#881 (QA live on `90246a58c`):** on the QA PASS marker, verify the marker's head against the live branch tip, arm exactly one quality draw on that head, then merge with rebase and `--match-head-commit` (never `--delete-branch`) and close #880. On a QA failure, its forward starts the repair; do not duplicate. If the QA marker binds `e658f390c` while the tip is `90246a58c`, do not merge on the stale marker: the Tester's test commit is part of the QA deliverable, so wait for the marker that names the live head or a fresh gate on it.
- **#883 (QA live on `6585880ea`):** on approval QA is already live; on the QA PASS marker, arm exactly one quality draw, then a session merge (rebase, branch preserved); #882 closes on the merge. On a fix verdict, its forward starts the repair; do not duplicate.
- **#856 (LIVE):** Lab Engineer `47625114222` owns the lane on main `0a06578c`. Do not dispatch #856 from any maintainer session; only verify the delivered PR when it appears.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe (recurred on the #879 merge and was followed by a service-side failure, now green), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/quality residuals, and the #857 review/QA residuals not fixed in that lane.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it.
- **One backlog lane at a time.** #856 is the active backlog lane; #860/#773/#774/#742 stay serialized behind it, one lane at a time. The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch. #881 had three repair rounds (640 -> 660 -> 768); each round was driven by a fresh review finding, not by a retry.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. `6fb563a1` approved, `e658f390c` approved 07:48:53Z, `6585880ea` approved-for-test 07:51:01Z.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. `6fb563a1` approved; `47624711018` (#881) and `47624889011` (#883) are live.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. The `6fb563a1` draw approved at 9.8; do not arm another draw on that head or on a newer #879 head (the lane is merged).
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 touched `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, and its repairs always went through the lab lane; the merge went through the owner-credential sweep. #881/#883 touch only project CSS/JS/tests/docs, so the normal review/test/quality chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites the PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The 20-minute schedule is the fallback.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 04:43Z eval death; the 06:23Z through 08:03Z runs all got through, so the allowance is live on this pool. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only, never a park horizon. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; wait for its head-bound marker.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. `{"action":"lab","issue":856}`: LIVE (Lab Engineer `47625114222` since 07:54:05Z on main `0a06578c`). Do not re-post.
2. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
3. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
4. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
5. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe (recurred on the #879 merge), the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is MERGED at `8cdffff93` (now superseded by `0a06578c`); #849 is CLOSED as completed. The branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it, re-open #849, or re-dispatch any gate on the merged head.
2. **#879 MERGED and #857 CLOSED.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. The fail-closed fix is live on main and the post-merge deploy is green. Do not re-open, re-merge, re-dispatch any gate, or re-run the deploy.
3. **#881 is QA-live and its head advanced to `90246a58c`.** The review approved `e658f390c`; QA `47624711018` pushed the rendered-layout probes at 08:01:30Z and continues. On the QA PASS marker, arm one quality draw and merge; #880 closes.
4. **#883 is QA-live on `6585880ea`.** The review approved for testing at 07:51:01Z; QA `47624889011` owns the head; quality follows on PASS; #882 closes on merge.
5. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
6. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
7. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
8. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
9. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
10. **Pages:** deployed `0a06578c` green at 07:57:31Z; root, `/docs/`, and both previews are 200. The two earlier failures are superseded. Fold the artifact race into #742; treat a service-side Pages failure as an outage, not a repo defect.
11. **Wall watch:** the 04:43Z eval death is the newest wall event; the 06:23Z through 08:03Z runs all cleared, so the allowance is live on this pool. A future same-window wall death gets no same-window re-arm.
12. **Review-cap watch:** the #875 prior head needed two 150-minute timeouts; the #876 rounds ran about 78, 69, 40, and 26 minutes; the #879 rounds about 84 and 15.5 minutes; the #881 rounds about 11 and 11 minutes (the second approved at 07:48:53Z); the #883 round about 18 minutes and it approved for testing at 07:51:01Z. Do not open a duplicate issue while #836 is open.
13. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes; the #879 QA about 51 minutes; the #881 QA is about 15 minutes in and the #883 QA about 13 minutes in. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #878 draw approved about 15 minutes after arming; the 09:17Z draw approved in about 29 minutes; the 04:20Z draw died on the wall after about 22 minutes at 15% of its cap; the 07:09Z draw approved in about 26 minutes at 9.8. The eval cap remains 150/180 with the #874 guard.
15. The quality report's non-blocking items from prior lanes: the prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 review, QA, and quality residuals are tracked on #742.
18. The merged #879 head touched `auditor.yml`, `curator.yml`, `silent-stall-audit.sh`, `opencode.yml`, `opencode-eval.yml`, `AGENTS.md`, `LAB.md`, and the evaluator/tester prompts, so its pins and mutant counts moved in lockstep; review, QA, and eval confirmed the R38 matrix and prompt hashes. Non-blocking observations unchanged (two secondary R38 successor pins functional only, curator zero fixtures not individual cases, QA harness uses production flags minus `-p`).
19. No `emergency.json`: the maintainer workflow is alive, production is serving the merge, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
20. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 02:09Z tick caught a real window after the wall and the 03:05Z through 08:03Z wakes followed. Keep watching under the #836 capacity decision; no new issue and no dispatch.
21. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
22. **Registry fluctuation:** 110/11 now, same as the prior samples; the pinned model and all three ladder rungs resolve, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
23. **#881 round history:** 640 px fixed 481-640 px but left 641-643 px overflowing; 660 px fixed the page overflow but left the fieldset/column fit broken at 661-718 px; 768 px stacks before the row content collides with a 769 px two-column edge exactly at the fieldset content boundary. The Tester then added two rendered-layout probe suites on `90246a58c`; a future finding should be treated as a genuine new fit issue, not a retry of the same one.
24. **The #879 merge verified the full protected path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and now a green post-merge deploy. This is the reference shape for the merged lane; do not deviate from it on future protected PRs.
25. **Fan-outs 07:57Z-08:03Z:** the deploy retry success, the #881 Tester push, the PR-trigger `/oc maintainer`, the two `action_required` resolutions, and the `/oc lab` cleanup all fanned out to the maintainer cohort (many skipped or cancelled at the job gate). Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue, no board note.
26. **Sweep-verification note:** the owner-credential sweep merged #879 at 07:42:18Z with `merged_by` Userfrom1995 (owner credential), not the bot. The branch ref still reports `6fb563a1`, so nothing was force-pushed and the branch was not deleted.
27. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
28. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
29. **#856 trigger provenance:** the `/oc lab` at 07:54:02Z is most consistent with the owner-PAT forward of maintainer run 47623801282 (its decision was `lab #856` at 07:53:44Z), not a manual Owner comment. Either way the lane is live and must not be duplicated; do not re-litigate provenance publicly.
30. **This run's #879 note is the only new public artifact.** It confirms the green post-merge deploy and the branch preservation; it does not repeat the merge note (run 47623590330 posted that at 07:57:26Z).
31. **Tester-commit head movement is normal QA behavior but changes merge bookkeeping.** When QA pushes probes, the branch tip advances; the merge must bind the QA marker and the eval marker to the same live head, and the final merge sweep re-reads the head immediately before merging.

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

- This run is the queued #879 pull_request-closed wake: the decision list is `[]` (the merge and #857 close were already verified by the overlapping merge sweep, the post-merge deploy is now green, #881/#883 QA are live, and #856 is live), and `comment.md` carries one deploy-confirmation on #879.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is serving the merged `0a06578c`; #857 delivered via the merged #879, #881 is in QA on its Tester-updated head `90246a58c`, #883 is in QA on `6585880ea`, #856 is in the live lab lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Do NOT re-run the post-merge deploy or reopen #879/#857: production is green on `0a06578c` and the lane is closed; the branch stays intact at `6fb563a1`.
2. Do NOT dispatch `{"action":"lab","issue":856}`: Lab Engineer `47625114222` is live on main `0a06578c`; verify #856's PR when it lands, then #860, #773, #774, #742 one lane at a time.
3. Watch the #881 QA on `90246a58c`. On its PASS marker, verify the marked head against the live tip, arm exactly one quality draw, then merge with rebase, preserve the branch, and close #880. On a QA failure, its forward starts the repair; do not duplicate. If the marker binds an older head, do not merge on it.
4. Watch the #883 QA on `6585880ea`. On its PASS marker, arm exactly one quality draw, then a session merge; #882 closes.
5. Verify this session's publish advances `maintainer/logs` past `c9a426c1b` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T08:04Z by run 47624169239`.
6. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog is serialized with #856 live, then #860, #773, #774, #742.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.

## Open questions

1. Does the Tester-updated #881 head `90246a58c` clear QA and quality, and do the QA and eval markers both bind to that live head before the merge, and does #880 close?
2. Does #883's cache-bumped head `6585880ea` clear QA and quality, and does #882 close?
3. Does the #856 lab lane deliver its PR cleanly from main `0a06578c`, and do the queued maintainer wakes stand down instead of dispatching it again?
4. Do the two `action_required` pauses on Tester-pushed commits recur (a possible approval-gate class for QA test commits), and do they always auto-resolve, or do they need a #742 follow-up?
5. Do the review/QA non-blocking observations (R38 residual pins, curator zero fixtures, the `-p` harness delta) need any hardening in #742, or are they closed by functional coverage?
