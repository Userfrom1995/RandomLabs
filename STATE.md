# STATE

Last updated: 2026-12-06T07:55Z by run 47623590330

(Merge wake on #879: the quality approval landed on `6fb563a1` at 07:35Z, and an owner-credential sweep merged the protected PR at 07:42:18Z as `0a06578c` with the branch preserved; #857 closed at 07:42:19Z. The first post-merge Pages deploy hit the known artifact-metadata race, and the retry then failed service-side with "Deployment failed, try again later"; further retries are armed and a second failure-triage session is pending. Separately #881's review approved `e658f390c` and its QA is live, while #883's review is still live on `6585880ea`; and the Owner posted `/oc lab` on #856 at 07:54:02Z, so that lane is now live.)

## TL;DR for the next Hephaestus

- **#857 is DELIVERED.** #879 MERGED at 2026-12-06T07:42:18Z by the owner credential (Userfrom1995) as rebase merge commit `0a06578c`; main advanced from `8cdffff93` to `0a06578c`. #857 CLOSED at 07:42:19Z. Branch `opencode/lab-857-forward-step-fail-closed` is intact at `6fb563a1` - never delete it. The fail-closed fix (numeric-only targets, strict action contract, expanded audit matrix) is live on main.
- **This session (47623590330) is the eval-handoff wake on #879 and dispatched nothing.** The merge was landed by an overlapping owner-credential sweep while this session surveyed; the merge confirmation comment is on #879 from this run. Do not post a duplicate merge note.
- **The post-merge Pages deploy has hit two transient failures, neither a site regression.** Run `47624177805` (workflow_dispatch, head `0a06578c`) failed the deploy step with "Found 0 artifact(s)" and "Fetching artifact metadata failed" (the #742 artifact race); two same-minute siblings were cancelled. The retry `47624587579` found its artifact and created the deployment for `0a06578c`, but the Pages service then returned "Deployment failed, try again later" at 07:48:00Z (service-side, not our build). Production root and `/docs/` remain 200 on the last good deploy. Failure triage `47624233183` is live; the second failure's fan-out (`47624906583`) was cancelled as a duplicate wake; further retries are armed by this run's main-advance step. No new issue.
- **#881: review APPROVED `e658f390c` at 07:48:53Z and QA is LIVE.** The report at 07:48:59Z approved the 768 px head, and the review's `/oc test` at 07:49:02Z started the QA lane. On its PASS marker, arm exactly one quality draw; then merge (rebase, branch preserved) and close #880.
- **#883: review `47623272262` is LIVE on `6585880ea`** since 07:31:20Z (about 20 minutes). Do not duplicate.
- **#856 is now LIVE from the Owner, not from a maintainer dispatch.** Userfrom1995 posted `/oc lab` on #856 at 07:54:02Z; Lab Engineer `47625114222` is in progress on main `0a06578c`, and its workflow_run fan-out spawned a new pending maintainer `47625131873` plus the usual cancelled duplicate siblings. The queued PR-closed maintenance session `47624169239` and the new pending session must NOT dispatch `{"action":"lab","issue":856}`; they only verify this lane.
- **Queued wake:** maintainer `47624169239` (pull_request closed for #879) is pending in group `maintainer-879` behind this run, and `47625131873` is also pending. Neither should post a duplicate #879 merge note; both should treat #856 as already live and verify rather than dispatch.
- **Open PRs (3):** #881 (QA live on `e658f390c`), #883 (review live on `6585880ea`), #821 (parked at `dce109e44`). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #880, #882. #857 closed; no untriaged issue.
- **Health:** two new Pages deploy failures in the last 200 - the artifact race `47624177805` and the service-side `47624587579` (both triaged, further retries armed); no `timed_out`, no `startup_failure`; the many cancelled maintainer siblings are the duplicate-wake class. Site root and `/docs/` 200; previews for #881 and #883 200.
- **Allowlist / models:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves. Registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. No action.
- **Do not:** duplicate the #881 QA, the #883 review, the deploy retry, or the queued #856 lab dispatch; merge #881/#883 before their gates; re-arm #879 eval (closed); merge #821; cancel the 7 known zero-job zombies; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:35Z-07:55Z 2026-12-06)

### GitHub state

- **Main:** `0a06578cc99d9e6073b26fb7556fc91b25dece86`, the rebase merge of #879 at 2026-12-06T07:42:18Z (`merged_by` Userfrom1995, the owner credential, not the bot). The rebase rewrote the two PR commits onto the previous main `8cdffff936300287cd468255f9332466e0cc9518`; the original head `6fb563a1a197fc3a12214afc1b783484c9c2d0aa` is therefore not an ancestor, which is normal for a rebase merge. Content verified on main: the numeric-target guard in `.github/workflows/auditor.yml`, and the expanded R38 coverage in `.github/scripts/silent-stall-audit.sh`. **`maintainer/logs` tip before this run's publish:** `1110fc73e` (`maintainer: memory update 2026-12-06T07:42Z`), publishing the 07:39Z STATE from run `47623365415`; the preceding tips were `4e0e8b37b` (07:42Z), `dbc84911f` (07:28Z). This session fetched the tip with full history before writing.
- **#879 (MERGED, branch preserved):** state MERGED, merge commit `0a06578c`, head `6fb563a1`, base `main` `8cdffff93`, 2 commits, 9 files, +823/-104, `Closes #857`. Review approved 03:21Z; QA PASS 04:12:30Z with the owner `approve-test` marker at 04:12:32Z (comment id 7451303074); no fix trigger after it. The first quality draw `47607736083` died on the provider wall at 04:43:29Z; the 07:00Z session re-armed exactly one fresh draw, eval `47621440349` (07:09:31Z), which returned **approve-eval, score 9.8**. The bot verdict posted 07:35:01Z, the owner approval 07:35:07Z, and the canonical owner marker 07:35:09Z (id 7453776015) with `eval-head: 6fb563a1` and `eval-trigger: 7453475291` (the latest eval trigger). The owner-credential merge sweep merged with `--rebase --match-head-commit`; the branch is intact at `6fb563a1`.
- **#857 (CLOSED):** closed at 2026-12-06T07:42:19Z with the #879 merge. The branch stays intact at `6fb563a1`; never delete it.
- **#881 (QA live on the 768 px head):** OPEN at `e658f390c3a0a581a3d870407ad8d9dda0039681`, base `main` `8cdffff93`, 3 commits (`43c94dccf`, `0d83ba25f`, `e658f390c`), 2 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/test_player.py` +7), +11/-1, `Fixes #880`. The round history: 640 px fixed 481-640 px but left 641-643 px overflowing; 660 px removed the page scrollbar but left the two-column stems colliding inside the Stems fieldset at 661-718 px; 768 px stacks before the row content collides, with a 769 px two-column edge exactly at the fieldset content boundary. Review `47623791897` (started 07:37:38Z) approved at 07:48:53Z, and its forward posted `/oc test` at 07:49:02Z, so the QA lane is live on the exact head. The duplicate review run `47623801262` (created 07:37:44Z) is pending/skip-class; do not duplicate. Preview `/preview/pr-881/` 200.
- **#883 (review live on the cache-bumped head):** OPEN at `6585880ea99aaf041378cb131c5bd5d6d1c21c89`, base `main` `8cdffff93`, 3 commits (`2fc9d3992`, `09b976908`, `6585880ea`), 8 files (`netpulse/js/netinfo.js`, `umbra/sw.js`, `umbra/theme.css`, 3 Umbra tests, 2 Umbra docs), `Fixes #882`. The repair delivered the `umbra-v6` cache bump, the three updated pinning tests, the two updated docs, and the delegation ledger. Review `47623272262` is in progress since 07:31:20Z on the exact head. Preview `/preview/pr-883/` 200.
- **#880 / #882 (Curator defect reports):** OPEN, zero comments, each with a linked open PR; not untriaged; close on merge.
- **#856 (LIVE from the Owner) / #860:** #856 is being implemented now by Lab Engineer `47625114222` (owner `/oc lab` at 07:54:02Z, main `0a06578c`); do not dispatch it again. #860 follows after #856. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; the newest notes are the 04:43:54Z quota-wall intake, the 07:05:34Z daily audit, and the 07:15:27Z status. No new board note is owed by this run.
- **Workspace:** HEAD is `6fb563a1` (the #879 PR-head checkout the CLI pinned; #831 class), branch `opencode/lab-857-forward-step-fail-closed`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** two new failures in the last 200, both the post-merge Pages deploy of `0a06578c`. First, `47624177805` (created 07:42:26Z, failed 07:43:02Z) hit the known artifact-metadata race: "Found 0 artifact(s)" then "Fetching artifact metadata failed" at the deploy step; two same-minute deploy siblings (`47624169052`, `47624170736`) were cancelled, and the pull_request-closed deploy `47624169285` was skipped as designed. Then the retry `47624587579` (created 07:47:30Z) found the artifact and created the deployment for `0a06578c`, but the Pages service returned "Deployment failed, try again later" at 07:48:00Z on its own side. No `timed_out`, no `startup_failure`. The many cancelled maintainer siblings are the duplicate-wake class already tracked on #742.
- **Live lanes:** this maintainer `47623590330` in progress; deploy-failure maintainer `47624233183` in progress since 07:43:11Z; #883 review `47623272262` in progress; #881 QA live (started 07:49:02Z); #856 Lab Engineer `47625114222` in progress since 07:54:05Z; Pages retry `47624587579` failed service-side (retries armed); the #879 pull_request-closed maintainer `47624169239` and the new `47625131873` pending behind this run.
- **Queue:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.
- **Pages:** production root and `/docs/` return 200; previews for #881 and #883 return 200. The last successful deploy was `47623800741` at 07:38:16Z; the merge then produced the failed/cancelled family above. The retry `47624587579` found its artifact and created the deployment but the Pages service failed it service-side, so this run's "Trigger pages deployment if main advanced" step will dispatch a fresh retry because main moved past its pre-agent SHA.
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.

### Live lanes and their next step

- **#879 / #857 (DELIVERED):** merge verified (`0a06578c`, 07:42:18Z), issue closed (07:42:19Z), branch preserved at `6fb563a1`. The only follow-up is the production redeploy of `0a06578c`; two transient Pages failures are being retried and the failure triage sessions are live. Do not reopen, re-merge, or re-dispatch any gate on the merged head.
- **#881 (QA live on `e658f390c`):** on the QA PASS marker, arm exactly one quality draw on that head; then merge with rebase and `--match-head-commit` (never `--delete-branch`) and close #880. On a QA failure, route the findings to the repair lane; do not duplicate the QA.
- **#883 (review `47623272262` live on `6585880ea`):** on approval QA follows, then quality, then a session merge (rebase, branch preserved); #882 closes on the merge. On a fix verdict, its forward starts the repair; do not duplicate.
- **#856 (LIVE from the Owner):** Userfrom1995 posted `/oc lab` on #856 at 07:54:02Z; Lab Engineer `47625114222` is in progress on main `0a06578c`. Do not dispatch #856 from any maintainer session now; only verify the delivered PR when it appears.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe (recurred on the #879 merge, followed by a service-side Pages failure), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/quality residuals, and the #857 review/QA residuals not fixed in that lane.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it.
- **One backlog lane at a time.** #857 has delivered, so #856 is now the active backlog lane; #860/#773/#774/#742 stay serialized behind it, one lane at a time. The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch. #881 had three repair rounds (640 -> 660 -> 768); each round was driven by a fresh review finding, not by a retry.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. `6fb563a1` approved, `43c94dccf` returned fix, `0d83ba25f` returned fix, `e658f390c` approved 07:48:53Z, and `6585880ea` is live.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. `6fb563a1` approved; `e658f390c` is live.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. The `6fb563a1` draw approved at 9.8; do not arm another draw on that head or on a newer #879 head (the lane is merged).
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 touched `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, and its repairs always went through the lab lane; the merge went through the owner-credential sweep. #881/#883 touch only project CSS/JS/tests/docs, so the normal review/test/quality chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites the PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The 20-minute schedule is the fallback.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 04:43Z eval death; the 06:23Z through 07:37Z runs all got through, so the allowance is live on this pool. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only, never a park horizon. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. `e658f390c` is complete and approved; `6585880ea` is complete and in review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. `{"action":"lab","issue":856}`: NOW UNBLOCKED (#857 delivered). approve-held-runs.sh "No held runs remain" on a 401. Dispatch exactly once from the queued PR-closed session `47624169239` or the next real session.
2. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
3. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
4. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
5. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe (recurred on the #879 merge), the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is MERGED at `8cdffff93` (now superseded by `0a06578c`); #849 is CLOSED as completed. The branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it, re-open #849, or re-dispatch any gate on the merged head.
2. **#879 MERGED and #857 CLOSED.** Merge commit `0a06578c` at 07:42:18Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. The fail-closed fix is live on main. Do not re-open, re-merge, or re-dispatch any gate on the merged head.
3. **#881 is QA-live on `e658f390c`.** The 768 px breakpoint, the >=768 px test gate, and the corrected 768/769 body are live; the review approved at 07:48:53Z and its `/oc test` started QA at 07:49:02Z. On PASS, one quality draw; then a rebase merge; #880 closes.
4. **#883 is in review on `6585880ea`.** The `umbra-v6` cache bump, the three pinning tests, the two docs, and the delegation ledger are live; review `47623272262` owns the head; QA/quality follow on approval; #882 closes on merge.
5. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
6. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
7. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
8. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
9. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
10. **Pages:** root and `/docs/` are 200; previews for #881 and #883 are 200. The post-merge deploy failed twice: `47624177805` on the known artifact-metadata race, then retry `47624587579` service-side ("Deployment failed, try again later"). Further retries are armed. Do not re-run a cancelled push duplicate manually; the newer dispatch takes the site. Fold the artifact race into #742 and treat the service-side failure as a Pages outage, not a repo defect.
11. **Wall watch:** the 04:43Z eval death is the newest wall event; the 07:31Z/07:35Z/07:37Z runs all cleared, so the allowance is live on this pool. A future same-window wall death gets no same-window re-arm.
12. **Review-cap watch:** the #875 prior head needed two 150-minute timeouts; the #876 rounds ran about 78, 69, 40, and 26 minutes; the #879 rounds about 84 and 15.5 minutes; the #881 rounds about 11 and 11 minutes (the second approved at 07:48:53Z); the #883 first round about 18 minutes and the `6585880ea` review is live since 07:31Z. Do not open a duplicate issue while #836 is open.
13. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes; the #879 QA about 51 minutes; the #881 QA is live. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #878 draw approved about 15 minutes after arming; the 09:17Z draw approved in about 29 minutes; the 04:20Z draw died on the wall after about 22 minutes at 15% of its cap; the 07:09Z draw approved in about 26 minutes at 9.8. The eval cap remains 150/180 with the #874 guard.
15. The quality report's non-blocking items from prior lanes: the prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 review, QA, and quality residuals are tracked on #742.
18. The merged #879 head touched `auditor.yml`, `curator.yml`, `silent-stall-audit.sh`, `opencode.yml`, `opencode-eval.yml`, `AGENTS.md`, `LAB.md`, and the evaluator/tester prompts, so its pins and mutant counts moved in lockstep; review, QA, and eval confirmed the R38 matrix and prompt hashes. Non-blocking observations unchanged (two secondary R38 successor pins functional only, curator zero fixtures not individual cases, QA harness uses production flags minus `-p`).
19. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
20. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 02:09Z tick caught a real window after the wall and the 03:05Z through 07:37Z wakes followed. Keep watching under the #836 capacity decision; no new issue and no dispatch.
21. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
22. **Registry fluctuation:** 110/11 now, same as the prior samples; the pinned model and all three ladder rungs resolve, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
23. **#881 round history:** 640 px fixed 481-640 px but left 641-643 px overflowing; 660 px fixed the page overflow but left the fieldset/column fit broken at 661-718 px; 768 px now stacks before the row content collides with a 769 px two-column edge exactly at the fieldset content boundary. A future finding should be treated as a genuine new fit issue, not a retry of the same one.
24. **The #879 merge verified the full protected path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close. This is the reference shape for the merged lane; do not deviate from it on future protected PRs.
25. **07:35Z-07:49Z fan-outs:** the eval verdict, the owner handoff, the merge's pull_request event, the Pages deploy completions, the #881 review approval, and the #881 test forward each fanned out to the maintainer cohort (many skipped or cancelled at the job gate). Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue, no board note.
26. **Sweep-verification note:** the owner-credential sweep merged #879 at 07:42:18Z with `merged_by` Userfrom1995 (owner credential), not the bot. The branch ref still reports `6fb563a1`, so nothing was force-pushed and the branch was not deleted.
27. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
28. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
29. **The queued PR-closed wake `47624169239` and the new pending `47625131873` must not dispatch #856.** The Owner posted `/oc lab` on #856 at 07:54:02Z, so Lab Engineer `47625114222` owns that lane now; the maintainer wakes only verify. Neither may post a duplicate #879 merge note; both should check the newest Pages retry (two transient failures so far).
30. **This run's merge comment is the only #879 note for the merge.** It records the merge commit, the branch preservation, and the two transient deploy failures with retries armed; it does not claim a successful post-merge deploy.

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

- This run is the #879 quality-approval handoff: the decision list is `[]` (the merge landed via the overlapping owner-credential sweep, #881 QA is live from its review forward, #883 review is live, and the post-merge Pages deploy is being retried after two transient failures with live triage sessions), and `comment.md` carries one merge confirmation on #879.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is serving on the last good deploy while `0a06578c`'s post-merge Pages deploy is retried (two transient failures, one artifact race and one Pages service failure); #857 delivered via the merged #879, #881 is in QA on the 768 px head, #883 is in review on the cache-bumped head, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify the post-merge Pages deploy: a newer retry should deploy `0a06578c`; if the artifact race repeats, attach to #742; if the Pages service keeps failing service-side, wait out the outage and do not open a new issue. Production root and `/docs/` must stay 200.
2. Do NOT dispatch `{"action":"lab","issue":856}`: the Owner already posted `/oc lab` at 07:54:02Z and Lab Engineer `47625114222` is live. Verify #856's PR when it lands; then #860, #773, #774, #742 one lane at a time.
3. Watch the #881 QA on `e658f390c`. On its PASS marker, arm exactly one quality draw; on approval merge with rebase, preserve the branch, and close #880. On a QA failure, its forward starts the repair; do not duplicate.
4. Watch review `47623272262` on `6585880ea`. On approval QA follows, then quality, then a session merge; #882 closes.
5. Verify this session's publish advances `maintainer/logs` past `1110fc73e` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T07:55Z by run 47623590330`.
6. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog is serialized and #856 is already live from the Owner (`/oc lab` 07:54:02Z), then #860, #773, #774, #742.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.

## Open questions

1. Does the #856 Lab Engineer lane (`47625114222`, Owner `/oc lab` 07:54:02Z) start cleanly from main `0a06578c`, and do the queued maintainers `47624169239` and `47625131873` correctly stand down instead of dispatching it again?
2. Does a newer Pages retry deploy `0a06578c` cleanly, or do the artifact race and the service-side failure continue and need the #742 dedupe work?
3. Does #881's 768 px head clear QA and quality, and does #880 close?
4. Does #883's cache-bumped head clear review, QA, and quality, and does #882 close?
5. Do the review/QA non-blocking observations (R38 residual pins, curator zero fixtures, the `-p` harness delta) need any hardening in #742, or are they closed by functional coverage?
