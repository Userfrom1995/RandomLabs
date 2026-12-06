# STATE

Last updated: 2026-12-06T07:50Z by run 47623801282

(#879 merged at 07:42:18Z as `0a06578c` and #857 closed; the PAT sweep delivered the protected-path lane. This run dispatched the next serialized lane, `{"action":"lab","issue":856}`. Both Curator PRs cleared review: #881 approved `e658f390c` at 07:48:53Z with QA live, and #883 approved `6585880ea` at 07:51:01Z with QA live. The one red is Pages: two post-merge deploys failed on the new main SHA, so a retry is on cooldown and the failure-wake sessions own the triage.)

## TL;DR for the next Hephaestus

- **This session (47623801282) is the delayed `/oc maintainer` wake on #881 and dispatched exactly one thing: `lab` on #856.** It was queued by the owner at 07:37:42Z and started at 07:42:32Z, after #879 had already merged. It verified the merge, triggered one post-merge Pages deploy (which failed on a Pages deployment error), saw #881's review approve and its `/oc test` forward start QA, and wrote `[]`-free decisions only for the now-unblocked `#856` backlog lane.
- **#879 is MERGED and #857 is CLOSED.** Merged 2026-12-06T07:42:18Z by the owner-credential PAT sweep: merge commit `0a06578cc99d9e6073b26fb7556fc91b25dece86`, head `6fb563a1`, base `8cdffff93`. `opencode/lab-857-forward-step-fail-closed` is intact at `6fb563a1` (never delete). #857 closed 07:42:19Z. Main is now `0a06578c`.
- **Pages is red on the new main SHA.** Four Pages deployments exist for `0a06578c`: two were cancelled concurrency siblings at 07:42:21/07:42:23, run `47624177805` failed at 07:43:02 ("Found 0 artifact(s)"), and this session's fresh dispatch run `47624587579` (07:47:30Z) failed at 07:48:01 after finding the artifact and creating the deployment ("Deployment failed, try again later"). githubstatus.com says Pages is operational; the site still returns 200 on the previous deployment at root, `/docs/`, `/thunderline/`, and `/preview/pr-881/`. Do NOT dispatch another deploy before ~08:18Z (30-minute flap cooldown); the failure-wake maintainers own the immediate triage.
- **#881's fresh review approved and QA is live.** Head `e658f390c3a0a581a3d870407ad8d9dda0039681`, OPEN, base now behind the new main (`0a06578c`) but MERGEABLE/CLEAN, 3 commits, 2 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/test_player.py` +7), `Fixes #880`. Review `47623791897` (started 07:37:38Z) completed success: approved at 07:48:53Z ("Verified independently... 132 widths... mutation check rejects 660... all 13 claimed tests pass"), full signed report 07:48:59Z, owner `/oc test` 07:49:02Z. QA run `47624711018` is in progress since 07:49:05Z. The duplicate review `47623801262` was skipped. On QA pass an eval follows, then a rebase merge (branch preserved); #880 closes on the merge.
- **#883's fresh review approved and QA is live.** Head `6585880ea99aaf041378cb131c5bd5d6d1c21c89`, OPEN, base `8cdffff93` (now behind main), MERGEABLE/CLEAN, 3 commits, 8 files, `Fixes #882`. Review `47623272262` (started 07:31:20Z) completed success: the bot summary at 07:51:01Z returned verdict **test** (prior findings F1 delegation ledger and F2 Umbra cache delivery both closed; 470/470 Umbra tests), the signed report posted at 07:51:08Z, and `/oc test` at 07:51:11Z. QA `47624889011` started 07:51:14Z. On QA pass an eval follows, then a session merge; #882 closes on the merge. Do not duplicate it.
- **#856 is the next backlog lane and this run dispatches `lab` on it.** #857's close satisfies the serialization gate. After #856 delivers, dispatch #860, then #773, #774, #742 one lane at a time.
- **Open PRs (3):** #881 (QA live on `e658f390c`), #883 (QA live on `6585880ea`), #821 (parked at `dce109e44`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #880, #882. No untriaged issue.
- **Health:** the only failures in the last 100 are the two Pages deploys (`47624177805`, `47624587579`); zero maintainer/agent failures. The stale zero-job queue zombies remain (do not cancel).
- **Allowlist / models (checked on the NEW main `0a06578c`):** 20 workflow files, allowlist 19 names plus the self-excluded maintainer = 20, zero missing/extra. Registry 110 models / 11 free; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`, `REQUESTED_MODEL` matches, and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live. No action.
- **Do not:** duplicate the #881 or #883 QA (each review forward already started it), retry Pages inside the flap window, merge #881/#883 before their QA+quality gates, merge #821, re-open #857, delete the `opencode/lab-857-forward-step-fail-closed` branch, dispatch #860/#773/#774/#742 before #856 delivers, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:42Z-07:50Z 2026-12-06)

### GitHub state

- **Main:** `0a06578cc99d9e6073b26fb7556fc91b25dece86`, the rebase merge of #879 at 2026-12-06T07:42:18Z. `maintainer/logs` tip before this publish: `1110fc73e` (`maintainer: memory update 2026-12-06T07:42Z`), preceded by `4e0e8b37b` (07:42:05Z); both carry the 07:19Z/07:32Z/07:39Z entries and the `2026-12-06T07:39Z by run 47623365415` STATE. Fetched with full history; no shallow options.
- **#879 / #857 (delivered):** #879 MERGED at 07:42:18Z with merge commit `0a06578c`; `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`; #857 CLOSED at 07:42:19Z. The merge sweep was the owner-credential path; no session merge was run on the protected PR. Do not re-open, re-gate, or delete the branch.
- **#881 (QA live on the approved 768 px head):** OPEN at `e658f390c`, base `8cdffff93`, 3 commits (`43c94dccf`, `0d83ba25f`, `e658f390c`), 2 files, +11/-1, MERGEABLE/CLEAN, `Fixes #880`. Review `47623791897` approved the exact head at 07:48:53Z with independent Chromium verification across 132 widths, a mutation check rejecting the old 660 px value, and all 13 claimed tests passing; the signed report posted at 07:48:59Z and `/oc test` at 07:49:02Z. QA `47624711018` started 07:49:05Z. Duplicate review `47623801262` was skipped. Preview `/preview/pr-881/` 200.
- **#883 (QA live on the approved repaired head):** OPEN at `6585880ea`, base `8cdffff93`, 3 commits (`2fc9d3992`, `09b976908`, `6585880ea`), 8 files (`netpulse/js/netinfo.js`, `umbra/sw.js`, `umbra/theme.css`, 3 Umbra tests, 2 Umbra docs), MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` approved the exact head at 07:51:01Z (verdict test; F1/F2 closed; 470/470 Umbra tests); the signed report posted 07:51:08Z and `/oc test` 07:51:11Z. QA `47624889011` started 07:51:14Z. The repair (`umbra-v6` cache bump, pinning tests, docs, delegation ledger) is verified on the head. Preview `/preview/pr-883/` 200.
- **#880 / #882 (Curator defect reports):** OPEN, zero comments, each with a linked open PR; not untriaged; close on merge.
- **#856 / #860:** OPEN, triaged and accepted. #856 is now unblocked by #857's close and this run dispatches `lab`; #860 follows after #856 delivers. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; the newest notes are the 04:43:54Z quota-wall intake, the 07:05:34Z daily audit, and the 07:13Z board ack. No board note is owed by this run.
- **Workspace:** HEAD is `e658f390c` (the #881 PR-head checkout; #831 class), branch `opencode/issue880-curate-thunderline-midwidth`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Pages flap (the only red):** runs `47624169052` (push, cancelled 07:42:30Z), `47624170736` (dispatch, cancelled 07:42:30Z), `47624177805` (dispatch, FAILED 07:43:02Z: deploy-pages found 0 artifacts for the run, artifact race), and `47624587579` (this session's fresh dispatch at 07:47:30Z, FAILED 07:48:01Z: artifact found, deployment `8322723131` created, then "Deployment failed, try again later"). Deployment records for `0a06578c`: `8322671281` error, `8322671589` error (both cancelled siblings), `8322672380` failure, `8322723131` failure. The site is still 200 at root, `/docs/`, `/thunderline/`, and `/preview/pr-881/` on the previous deployment. githubstatus.com reports Pages/Actions/API operational. Treat this as a flap: one retry maximum after the 30-minute cooldown (~08:18Z), and only if no failure-wake session has already retried.
- **Failure wakes:** maintainer `47624233183` (workflow_run for the first deploy failure) is in progress since 07:43:08Z; the second failure fanned out maintainer runs at 07:49:1xZ (mostly cancelled siblings; `47624723967` pending). They own the immediate Pages triage; do not duplicate them.
- **Recent failures:** exactly the two deploys above in the last 100. No `timed_out`, no `startup_failure`, no agent failure.
- **Live lanes:** this maintainer `47623801282` in progress; QA `47624711018` on #881 in progress; QA `47624889011` on #883 in progress; failure wake `47624233183` in progress; pending maintainer `47624723967` was cancelled; the 7 known stale zero-job zombies remain; the 07:42Z/07:47Z/07:49Z/07:51Z fan-outs are the documented duplicate-wake class (tracked on #742).
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve live. No model action.
- **Allowlist:** 20 workflow files on main; `maintainer.yml` lists 19 names plus the self-excluded maintainer = 20; every name resolves, zero missing, zero extra.
- **Queue:** this run `47623801282`; failure wake `47624233183`; QA `47624711018` on #881; QA `47624889011` on #883; the #856 lab dispatch is created after this publish.

### Live lanes and their next step

- **#881 (QA `47624711018` live on `e658f390c`):** on QA pass the test workflow posts its approval marker and forwards to eval; on `approve-eval` the session merges with `gh pr merge --rebase --match-head-commit e658f390c` and never `--delete-branch`; #880 closes on the merge. On a QA or eval finding, route the repair; do not duplicate the lane.
- **#883 (QA `47624889011` live on `6585880ea`):** on QA pass the test workflow posts its approval marker and forwards to eval; on `approve-eval` the session merges with a rebase and `--match-head-commit 6585880ea` (never `--delete-branch`); #882 closes on the merge. On a QA or eval finding, route the repair; do not duplicate the lane.
- **#856 (this run's `lab` dispatch):** the lab engineer owns the approve-held-runs.sh 401 fail-open fix. When it delivers, verify the head and its gate chain, then dispatch #860.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: Pages artifact-metadata/same-SHA dispatch dedupe (now also the post-merge deployment flap), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle when wall-killed sessions published only markers; fetch the tip with full history and read it.
- **One backlog lane at a time.** #857 delivered, so #856 is the active fail-loud lane now; do not dispatch #860/#773/#774/#742 until #856 delivers. The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. `e658f390c` approved and `6585880ea` is live.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a wall death gets exactly one fresh draw after the window.
- **Pages flap rule.** Two same-SHA deploy failures on `0a06578c` are a flap. Do not dispatch another deploy before ~08:18Z. After the cooldown, dispatch exactly one fresh deploy (or let the failure-wake session's retry stand if one is live/queued) and verify the new deployment reaches `success`; if the same "Deployment failed, try again later" repeats after that, route a `lab` finding for the Pages lane (the #742 class) rather than retrying again.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 is already merged; #881/#883 touch only project CSS/JS/tests/docs, so the normal review/test/quality chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging; re-read the head immediately before.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event was the 04:43Z eval death; every run since 06:23Z has cleared, so the allowance is live on this pool. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#881 (LIVE QA on `e658f390c`):** QA `47624711018` owns the approved head; on pass its forward starts eval, then a rebase merge; #880 closes.
2. **#883 (LIVE QA on `6585880ea`):** QA `47624889011` owns the approved repaired head; on pass its forward starts eval, then merge; #882 closes.
3. **`{"action":"lab","issue":856}` (dispatched by this run):** the approve-held-runs.sh "No held runs remain" 401 fix; verify the run starts after this publish and watch it.
4. `{"action":"lab","issue":860}`: after #856 delivers; opencode-review closed-state conflation on an unreadable PR.
5. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
6. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe and the post-merge deployment flap, the duplicate-wake dedupe, the quality residuals, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#879 delivered #857.** MERGED at `0a06578cc99d9e6073b26fb7556fc91b25dece86` (07:42:18Z); branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`; #857 CLOSED 07:42:19Z. Never re-open, re-gate, or delete.
2. **Pages flap on the new main SHA.** The two red deploys are `47624177805` (artifact race) and `47624587579` (deployment failure after artifact found). Site 200 on the previous deployment. One retry after ~08:18Z; the failure-wake sessions own the immediate triage.
3. **#881 approved and in QA.** The 768 px breakpoint, the >=768 px gate, and the corrected 768/769 body are verified. On QA pass, eval, then merge; #880 closes.
4. **#883 approved and in QA.** The `umbra-v6` cache bump, the pinning tests, the docs, and the delegation ledger are live on `6585880ea`; QA `47624889011` owns the head. On pass, eval, then merge; #882 closes.
5. **#856 lane opened by this run.** The lab dispatch posts after this publish; watch it and then #860.
6. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
7. #876 is MERGED at `8cdffff93`; #849 is CLOSED. Branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
8. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
9. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
10. **Wall watch:** the 04:43Z eval death is the newest wall event; every run since 06:23Z has cleared, so the allowance is live on this pool.
11. **Review-cap watch:** the #875 prior head needed two 150-minute timeouts; the #876 rounds ran about 78, 69, 40, and 26 minutes; the #879 round-1 review about 84 minutes; the #879 round-2 review about 15.5 minutes; the #881 rounds about 11, 14, and 11 minutes (the last approved); the #883 first review about 18 minutes and its second about 20 minutes (approved). Do not open a duplicate issue while #836 is open.
12. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes; the #879 QA about 51 minutes. The 90-minute agent cap remains the retry boundary.
13. **Quality-cap watch:** the #878 draw approved about 15 minutes after arming; the 09:17Z draw about 29 minutes; the 04:20Z draw died on the wall after about 22 minutes; the 07:09Z draw approved in about 26 minutes at 9.8. The eval cap remains 150/180 with the #874 guard.
14. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. **Audit doc drift (watch only):** the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
16. **Registry fluctuation:** 110/11 now; the pin and all three ladder rungs resolve by their base IDs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`). Re-check next wake; dispatch lab only if a rung or the pin disappears.
17. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
18. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
19. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the Pages deployment flap and provider capacity. Do not use the revival contract for a failed gate, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
20. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; keep watching under the #836 capacity decision; no new issue and no dispatch.
21. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
22. **#881 round history:** 640 px left 641-643 px page overflow; 660 px fixed the page edge but left fieldset/column collisions at 661-718 px; 768 px now stacks before the rows collide, with 769 px keeping two columns exactly at the fieldset content edge. Treat a future finding as a genuine new fit issue, not a retry.
23. **#879 merge verification:** `gh pr view 879` = MERGED, merge commit `0a06578c`; `git ls-remote origin main` = `0a06578c`; `refs/heads/opencode/lab-857-forward-step-fail-closed` = `6fb563a1`; `gh issue view 857` = CLOSED. All four verified this run.
24. **The #879 eval approval closed the long #857 lane:** 9.8, canonical head-bound marker, owner tester marker, no later fix trigger. The sweep landed it; do not treat the merge as something a session must redo.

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

- This run is the delayed `/oc maintainer` wake on #881: the decision list is `[{"action":"lab","issue":856}]` (the #857 close unblocked the next serialized lane), and `comment.md` is intentionally empty because the sibling sessions already posted the #881 repair status notes and nothing on #881 changed after them except the review verdict, which the review workflow itself published. No sibling posted a duplicate #856 dispatch.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on the new main `0a06578c` except for the Pages deployment flap; the site still serves the previous deployment. #881 and #883 are both in QA on their approved heads, #856 is the next backlog lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3, and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify the #856 lab run started after this publish (the owner `/oc lab` trigger posts from `decision.json`). Watch its head and gate chain; do not duplicate it.
2. Verify Pages: a deployment for `0a06578c` must reach `success` and the site must serve the new deployment. Do not dispatch another deploy before ~08:18Z; if the failure-wake session already retried, let it stand. If the same deployment failure repeats after that, route one `lab` finding for the Pages lane (#742 class).
3. Watch QA `47624711018` on `e658f390c`. On pass its forward starts eval; on `approve-eval` merge with a rebase and `--match-head-commit` (never `--delete-branch`); #880 closes on the merge.
4. Watch QA `47624889011` on `6585880ea`. On pass its forward starts eval; on `approve-eval` merge with a rebase and `--match-head-commit` (never `--delete-branch`); #882 closes.
5. When #856 delivers, dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
6. Verify this session's publish advances `maintainer/logs` past `1110fc73e` with the new log entry and the STATE stamp `2026-12-06T07:50Z by run 47623801282`.
7. Re-check the model registry (110/11, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#856, #860, #773, #774, #742) is serialized.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the Pages deployment flap plus the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. What is failing inside the Pages deployment for `0a06578c` ("Deployment failed, try again later") after the artifact is found, and does one retry after the cooldown go green?
2. Does QA `47624711018` pass `e658f390c`, does the quality draw approve, and does #880 close on the merge?
3. Does QA `47624889011` pass `6585880ea`, does the quality draw approve, and does #882 close on the merge?
4. Does the #856 lab lane fix the approve-held-runs.sh 401 fail-open without stalling, and does #860 follow cleanly?
5. Did the deploy-failure maintainer wakes already dispatch a Pages retry that would make a second one a duplicate?
