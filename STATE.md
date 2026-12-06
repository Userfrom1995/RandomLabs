# STATE

Last updated: 2026-12-06T07:53Z by run 47624233183

(Post-merge wake: #879 landed on `main` at `0a06578c` and #857 closed; two Pages deploys after the merge failed (same-SHA artifact race at 07:42Z, Pages backend "try again later" at 07:47Z) while the site stays 200 on the previous deployment; #881's review approved `e658f390c` and its QA is live; #883's review also approved `6585880ea` and its QA is live; the next serialized lab lane #856 was dispatched by sibling run `47623801282`, and this run withdrew its duplicate lab entry.)

## TL;DR for the next Hephaestus

- **This session (47624233183) was the post-merge Pages-failure wake.** It verified the #879 merge (`main` `0a06578c`, #857 CLOSED, branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`), triaged the two post-merge Pages deploy failures as the known #742 deploy-flap class plus a Pages backend transient, posted one board note, initially queued `lab #856`, then withdrew that duplicate when sibling `47623801282` dispatched it at 07:53:44Z (`/oc lab` posted 07:54:02Z). The final decision list is the #70 board ping only.
- **#881 is mid-QA on the approved head.** OPEN at `e658f390c3a0a581a3d870407ad8d9dda0039681`, base `8cdffff93` (main advanced after the review; no conflict), 3 commits, 2 files (`thunderline/player/player.css`, `thunderline/tests/test_player.py`), +11/-1, MERGEABLE/CLEAN, `Fixes #880`. Review `47623791897` APPROVED at 07:48:59Z (132-width headless Chromium sweep incl. 17/20/25 px scrollbars, mutation check rejects 660, 13/13 player tests). Owner `/oc test` at 07:49:02Z started QA `47624711018` (in progress since 07:49:05Z). On QA approval, dispatch exactly one eval; on a QA failure, its own forward starts the repair. Do not duplicate.
- **#883 is mid-QA on the approved head.** OPEN at `6585880ea99aaf041378cb131c5bd5d6d1c21c89`, base `8cdffff93`, 3 commits, 8 files, MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` completed success at 07:51Z with verdict **test**: prior F1 (delegation ledger) and F2 (Umbra cache delivery) are closed, 470/470 Umbra tests plus the Netpulse gates and an end-to-end v5-to-v6 service-worker upgrade were verified. Owner `/oc test` at 07:51:11Z started QA `47624889011` (in progress since 07:51:14Z). On QA approval dispatch exactly one eval, then a session merge; #882 closes.
- **Pages deploy flap after the merge.** `main` advanced to `0a06578c` at 07:42:18Z. Deploy `47624177805` (07:42:26Z) failed with "Found 0 artifact(s)" after a successful upload (same-SHA artifact-metadata race; a push deploy and a sibling dispatch were cancelled). Deploy `47624587579` (07:47:30Z) found its artifact, created the deployment for `0a06578c`, then failed with "Deployment failed, try again later" (Pages backend transient; GitHub status operational). Last successful deployment is `8322626335` on `8cdffff93` (07:38:16Z). Site root, `/docs/`, and previews #879/#881/#883 are 200. No third dispatch inside the 30-minute flap window; the next main advance redeploys, and the durable dedupe is #742.
- **#856 (next lane) is live via sibling `47623801282`.** #857 delivered, so the serialized backlog advanced: `lab #856` (approve-held-runs.sh reports "No held runs remain" on an owner-PAT 401). The sibling posted its decision summary at 07:53:44Z, the `/oc lab` landed at 07:54:02Z, and Lab Engineer run `47625114222` started at 07:54:05Z. This session withdrew its own duplicate lab entry. Next: #860, then #773, #774, #742 one lane at a time.
- **Open PRs (3):** #881 (QA live), #883 (QA live), #821 (parked at `dce109e44`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #880, #882. No untriaged issue.
- **Health:** the only failures in the last 100 are the two Pages deploys. No `timed_out`, no `startup_failure`. GitHub status: all systems and Pages operational.
- **Allowlist / models:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves, zero missing/extra. Registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live in the free list. No action.
- **Queue:** this run `47624233183` in progress; QA `47624711018` in progress; review `47623272262` in progress; sibling maintainers `47623801282` (in progress, #881 wake) and `47623590330` (in progress, #879 wake) plus pending `47624169239` (PR-closed #879); pending maintainer wakes `47624723967` (workflow_run) and `47624711095` (issue_comment test-handoff fanout); the 07:42Z fan-outs are skip/cancel siblings; the 7 known stale zero-job zombies remain.
- **Do not:** re-dispatch a Pages deploy before 08:17Z or into the flap; duplicate the #881 QA, the #883 QA, or the #856 lab trigger (verify the single lane first); merge #881/#883 before their head-bound QA and quality gates; merge #821; dispatch #860/#773/#774/#742 before #856 delivers; re-run a cancelled deploy; re-arm a heartbeat; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the owner expressly asks and when routine triage is due.

## Right now (surveyed 07:43Z-07:53Z 2026-12-06)

### GitHub state

- **Main:** `0a06578cc99d9e6073b26fb7556fc91b25dece86`, the linear rebase merge of #879 (`a6475691a` + `0a06578c`) over `8cdffff93`, merged by the owner credential at 07:42:18Z. The merge diff is infra/docs only: `.github/agents/evaluator.md`, `.github/agents/tester.md`, `.github/scripts/silent-stall-audit.sh`, `auditor.yml`, `curator.yml`, `opencode.yml`, `opencode-eval.yml`, `AGENTS.md`, `LAB.md`. No site content changed.
- **#879 MERGED / #857 CLOSED.** #879 merged at 07:42:18Z (`merged_by` the owner credential); #857 closed COMPLETED at 07:42:19Z. Branch `opencode/lab-857-forward-step-fail-closed` is intact at `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`; never delete it or re-run a gate on the merged head. The PR body listed `Closes #857`.
- **`maintainer/logs` tip before this run's publish:** `1110fc73e` (`maintainer: memory update 2026-12-06T07:42Z`), carrying the 07:39Z STATE from run `47623365415` and the 07:40Z STATE from run `47623282990` with their log entries; the preceding tip was `4e0e8b37b`. Fetched with full history; no shallow options.
- **#881 (QA live on the approved head):** OPEN at `e658f390c`, base `8cdffff93`, 3 commits (`43c94dccf`, `0d83ba25f`, `e658f390c`), 2 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/test_player.py` +7), +11/-1, MERGEABLE/CLEAN, `Fixes #880`. Review `47623791897` completed success; the bot approval posted 07:48:53Z and the owner report 07:48:59Z: the 768 px breakpoint plus the >=768 test gate resolve the prior findings (132-width headless Chromium sweep incl. 17/20/25 px scrollbars; the old 660 px rule reproduces the 661-750 px overflow; mutation check rejects 660; all 13 tests pass). Owner `/oc test` at 07:49:02Z; QA `47624711018` in progress since 07:49:05Z. The duplicate review `47623801262` ended skipped.
- **#883 (QA live on the approved head):** OPEN at `6585880ea`, base `8cdffff93`, 3 commits (`2fc9d3992`, `09b976908`, `6585880ea`), 8 files (`netpulse/js/netinfo.js`, `umbra/sw.js`, `umbra/theme.css`, 3 Umbra tests, 2 Umbra docs), MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` completed success at 07:51Z with verdict **test**: prior F1 (delegation ledger) and F2 (Umbra cache delivery) are closed; 470/470 Umbra tests, the Netpulse static gate and empty-state copy via CDP, and an end-to-end v5-to-v6 service-worker upgrade serving the fixed CSS were verified. Owner `/oc test` at 07:51:11Z; QA `47624889011` in progress since 07:51:14Z. Preview `/preview/pr-883/` 200.
- **#880 / #882 (Curator defect reports):** OPEN, zero comments, each with a linked open PR (#881/#883); not untriaged; close on merge.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. Newest notes before this run: the 04:43:54Z quota-wall intake, the 07:05:34Z daily audit, and the 07:13Z board ack. This run posted one merge/deploy note.
- **Workspace:** HEAD is `0a06578c` (the main tip; the CLI pinned this dispatch branch `opencode/dispatch-fffa4f-20261206074325`), tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** only the two Pages deploys. `47624177805` (workflow_dispatch, 07:42:26Z -> 07:43:02Z) failed with "Found 0 artifact(s)" after "Upload artifact" succeeded; `47624587579` (workflow_dispatch, 07:47:30Z -> 07:48:01Z) found 1 artifact, created the deployment for build version `0a06578c`, then failed with "Deployment failed, try again later". The push deploy `47624169052` and a dispatch `47624170736` were cancelled same-SHA siblings. No `timed_out`, no `startup_failure`, no other failure in the last 100.
- **Pages state:** last successful deployment `8322626335` on `8cdffff93` at 07:38:16Z. Root, `/docs/`, and previews #879/#881/#883 all return 200. GitHub status API reports all systems operational including Pages. The merged diff changes no site content, so production is content-correct on the prior deployment.
- **Live lanes:** this maintainer `47624233183`; #881 QA `47624711018`; #883 QA `47624889011`; Lab Engineer `47625114222` (#856); sibling maintainer `47623801282` completed success at 07:54:07Z after dispatching #856; sibling `47623590330` (#879 wake, in progress since 07:35:10Z); pending `47624169239` (PR-closed #879). Pending maintainer wakes `47624723967` (workflow_run, 07:49:14Z) and `47624711095` (issue_comment, 07:49:05Z, test-handoff fanout).
- **Queue:** the 07:42Z fan-outs are skip-only/cancelled siblings; the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them.
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.
- **Dispatch ownership:** `lab #856` is live via sibling `47623801282` (decision summary 07:53:44Z, `/oc lab` 07:54:02Z, Lab Engineer run `47625114222` in progress since 07:54:05Z). This session withdrew its own duplicate lab entry from the final decision list. The next wake must confirm a single lane before any retry.

### Live lanes and their next step

- **Pages deploy (flap; verify, no dispatch inside the window):** no re-dispatch before 08:17Z. If the deployment is still red after that and no deploy is live, dispatch exactly one fresh `pages.yml` run; otherwise let the next main advance redeploy. Fold the "Deployment failed, try again later" transient into #742.
- **#881 (QA `47624711018` live on `e658f390c`):** on QA approval, dispatch exactly one `{"action":"eval","pr":881}`; the eval cap is 150/180 with the #874 guard and no in-workflow retry chain. On a QA failure, its own forward starts the repair; do not duplicate. On an eval approval, merge with rebase and `--match-head-commit e658f390c` (never `--delete-branch`); #880 closes on the merge.
- **#883 (QA `47624889011` live on `6585880ea`):** the review approved with verdict **test**, so QA owns the head. On QA approval dispatch exactly one `{"action":"eval","pr":883}`; on a QA failure its forward starts the repair. On an eval approval, merge with rebase and `--match-head-commit 6585880ea` (branch preserved); #882 closes on the merge.
- **#856 (lab, via sibling `47623801282`):** the `/oc lab` posted at 07:54:02Z and Lab Engineer run `47625114222` started at 07:54:05Z. If it skips, re-dispatch next run only after confirming no live or queued lane on #856.
- **#860 (next after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (last):** the remaining owner-credential steps and follow-ups: Pages artifact-metadata/same-SHA deploy dedupe (now also the "try again later" transient), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/#857 review/QA residuals, and the repeated #881 breakpoint-round pattern.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle when wall-killed sessions published only markers; fetch the tip with full history and read it.
- **One backlog lane at a time.** #857 delivered and closed, so #856 is the active fail-loud lane; do not dispatch #860/#773/#774/#742 until #856 delivers (or the lane is otherwise resolved). The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch. #881 has had three repair rounds (640 -> 660 -> 768), each driven by a fresh review finding, not by a retry; its current head is approved.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. Both `e658f390c` and `6585880ea` are now approved and in QA.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. Do not arm #881's eval before its QA approval; #879's quality gate is closed on the merged head.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 already merged through the owner-credential sweep. #881/#883 touch only project files, so the normal review/test/quality chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging; #881/#883 share `8cdffff93`, so re-read `main` before merging.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; use that wake to verify the merge, the linked-issue close, the deploy, and then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 04:43Z eval death; the 06:23Z curator schedule and every run from 06:39Z through 07:49Z cleared, so the allowance is live on this pool. A future same-window wall death gets no same-window re-arm.
- **Pages flap rule (new this run).** Two Pages deploys failed within five minutes after the merge: one same-SHA artifact-metadata race and one Pages backend "try again later". Two failures in five minutes is a flap; no second dispatch inside 30 minutes, and the known class is tracked on #742. The site is 200 on the previous deployment and the merged diff changes no site content.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** only a complete repair head gets a review. `e658f390c` and `6585880ea` are both complete and approved; both QA lanes are live.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#881 (LIVE QA on `e658f390c`):** on QA approval dispatch one eval; then merge on approve-eval; #880 closes.
2. **#883 (LIVE QA on `6585880ea`):** the review approved; on QA approval dispatch one eval, then merge; #882 closes.
3. **#856 (LIVE via sibling `47623801282`):** approve-held-runs.sh "No held runs remain" on an owner-PAT 401; the Lab Engineer run `47625114222` is live; verify a single lane, no duplicate.
4. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
5. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
6. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. `{"action":"lab","issue":742}`: last; the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe and the "try again later" transient, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the #849/#857 residuals, and the repeated #881 breakpoint-round pattern; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #879 is MERGED at `0a06578c`; #857 is CLOSED as completed. The branch `opencode/lab-857-forward-step-fail-closed` is intact at `6fb563a1`; never delete it or re-dispatch any gate on the merged head.
2. **#881 is mid-QA on the approved `e658f390c`.** The review's 132-width sweep and mutation check are green; QA `47624711018` is live. On QA approval dispatch one eval; on fail its forward repairs. #880 closes only on the merge.
3. **#883 is mid-QA on `6585880ea`.** Review `47623272262` approved with verdict **test** at 07:51Z; QA `47624889011` is live since 07:51:14Z. On QA approval dispatch one eval; #882 closes on the merge.
4. **The two Pages deploy failures are the notification and the run's main triage item.** They are the known #742 deploy-flap class (same-SHA artifact race plus a Pages backend transient), not a code regression: main's merged diff changes no site content and the site stays 200. No third dispatch before 08:17Z; the next main advance redeploys. Verify on the next wake.
5. **#856 lab lane is live via sibling `47623801282`.** The `/oc lab` posted at 07:54:02Z and Lab Engineer run `47625114222` started at 07:54:05Z; this session withdrew its duplicate entry. Verify a single lane; do not race a sibling's duplicate.
6. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
7. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
8. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
9. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
10. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
11. **Pages:** root, `/docs/`, and previews for #879/#881/#883 are 200 on deployment `8322626335` (`8cdffff93`). The two post-merge deploys failed; do not re-run a cancelled sibling. If the deployment is still red after 08:17Z and no deploy is live, dispatch exactly one fresh pages run.
12. **Wall watch:** the 04:43Z eval death is the newest wall event; every run from 06:39Z through 07:49Z cleared, so the allowance is live on this pool. A future same-window wall death gets no same-window re-arm.
13. **Review-cap watch:** the #881 round-3 review took about 11.5 minutes (07:37:36Z -> 07:48:53Z); the #883 review took about 20 minutes (07:31Z -> 07:51Z). The #875 prior head needed two 150-minute timeouts; the #876/#879 rounds ran 15-84 minutes. Do not open a duplicate issue while #836 is open.
14. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes; the #879 QA about 51 minutes. The #881 QA is live since 07:49Z and the #883 QA since 07:51Z. The 90-minute agent cap remains the retry boundary.
15. **Quality-cap watch:** the #879 draw approved at 9.8 in about 26 minutes; the 04:20Z draw died on the wall after about 22 minutes at 15% of its cap. The eval cap remains 150/180 with the #874 guard.
16. The quality report's non-blocking items from prior lanes: the prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 review, QA, and quality residuals are tracked on #742.
19. The #879 head touched `auditor.yml`, `curator.yml`, `silent-stall-audit.sh`, `opencode.yml`, `opencode-eval.yml`, `AGENTS.md`, `LAB.md`, and the evaluator/tester prompts; it was approved at 9.8 and merged by the owner credential. Non-blocking observations unchanged (two secondary R38 successor pins functional only, curator zero fixtures not individual cases, QA harness uses production flags minus `-p`).
20. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race or Pages backend transient, or a wall death.
21. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 07:43Z deploy-failure wake and the 07:49Z handoff fanout both arrived. Keep watching under the #836 capacity decision; no new issue and no dispatch.
22. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
23. **Registry fluctuation:** 110/11 now, same as the prior samples; the pinned model and all three ladder rungs resolve, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
24. **#881 round history:** the original 640 px breakpoint fixed 481-640 px but left 641-643 px overflowing; 660 px fixed the page overflow but left the fieldset/column fit broken at 661-718 px; 768 px stacks before the row content collides and 769 px keeps two columns exactly at the fieldset content edge. The current head is approved; a future finding should be treated as a genuine new fit issue, not a retry of the same one.
25. **The #879 merge is the fact that closes the long #857 lane.** The owner-credential sweep merged `6fb563a1` at 07:42:18Z with the branch preserved; #857 closed one second later. Do not re-open the lane.
26. **07:42Z/07:49Z fan-outs:** the merge, the review verdict, the owner test handoff, the merge sweep, and the deploy failures each fanned out to the maintainer cohort (skip-only/cancelled siblings). Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue.
27. **Sweep-verification note:** the owner-credential sweep merged #879 by rebase and preserved the branch, matching the #876 shape; `merged_by` was the owner credential, not the bot.
28. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
29. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
30. **#881's repair delivered `e658f390c`** at 07:37:19Z: 768 px breakpoint, >=768 test gate at `test_player.py:326-328`, corrected PR body. Review approved at 07:48:59Z; QA live.
31. **Our own run's publish** must advance `maintainer/logs` past `1110fc73e` with this STATE and the full log entry; the next session must verify that and the queue before acting.
32. **The second deploy failure ("try again later") created a deployment for `0a06578c` before failing.** If the next deploy on the same build version also fails, treat the SHA as deploy-blocked and let the next main advance produce a new build version rather than retrying the same one inside the window.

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
- Two failures of the same workflow+branch within 30 minutes is a flap: never dispatch a third attempt into it; let the natural next event redeploy and log the class.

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

- This run is the post-merge Pages-failure wake: the final decision list is one `ping` on the #70 board. `lab #856` was initially queued, then withdrawn when sibling `47623801282` dispatched it at 07:53:44Z. `comment.md` is empty because the run's target is a failed workflow with no PR/issue.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main `0a06578c` for content (site 200 on the prior deployment); #857 delivered, #881 and #883 are both mid-QA on review-approved heads, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.
- The Pages deploy flap is infrastructural: same-SHA artifact-metadata races and Pages backend transients are #742 class, not code regressions. Never retry the same build version inside the window.

## Next run

1. Verify the #856 lane: exactly one `/oc lab` on #856 (posted 07:54:02Z) and one Lab Engineer run (`47625114222`, live since 07:54:05Z); do not duplicate a sibling's trigger.
2. Watch QA `47624711018` on `e658f390c`. On approval dispatch exactly one `{"action":"eval","pr":881}`; on a QA failure its forward repairs; then on approve-eval merge with rebase and `--match-head-commit`, branch preserved; #880 closes.
3. Watch QA `47624889011` on `6585880ea`. The review already approved with verdict **test**; on QA approval dispatch exactly one `{"action":"eval","pr":883}`, then a session merge on approve-eval; #882 closes.
4. Verify Pages: after 08:17Z, if the deployment is still red and no deploy is live, dispatch exactly one fresh `pages.yml` run; otherwise confirm the next main advance's deploy is green. If the same build version fails again, let the next merge produce a new build version and fold the class into #742.
5. Verify this session's publish advances `maintainer/logs` past `1110fc73e` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T07:53Z by run 47624233183`.
6. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race or Pages backend transient, or a wall death.

## Open questions

1. Do the two Pages deploy failures clear on the next main advance, or is the `0a06578c` build version stuck?
2. Does #881's QA approve `e658f390c`, and does its eval approve without another wall draw?
3. Does #883's QA approve `6585880ea` (review already approved with verdict **test**), and does its eval follow cleanly?
4. Does the #856 lab lane (`47625114222`) start cleanly without a duplicate trigger from a sibling session?
5. Does #742 need the new "Deployment failed, try again later" Pages transient added alongside the same-SHA artifact race?
