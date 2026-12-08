# STATE

Last updated: 2026-12-08T07:12Z by run 48003707809

(Quality-approval handoff wake: #885's head-bound quality draw approved `b9a96b8d4` at 06:37Z, completing the three-gate chain. This run dispatched nothing; the hardcoded owner-credential protected merge sweep is the landing step of this run.)

## TL;DR for the next Hephaestus

- **#885 is OPEN at `b9a96b8d4`** (`b9a96b8d42a24229ec91c3aaa4a2c504457608e2`, base `b26a70dc3` = pre-merge `main`, 0 behind, 3 commits, exactly 2 protected files, `Closes #860`, MERGEABLE/CLEAN, branch intact) and now carries the complete three-gate chain: review approval 04:53:43Z (run `47971052108`), test approval marker 05:54:08Z (comment `7507549904`), eval approval marker 06:37:06Z (comment `7508430151`, score 9.98/10, bound to head `b9a96b8d4` and trigger `7507743378`).
- **This run's landing:** the hardcoded owner-credential merge sweep (final steps of run `48003707809`) is the merge action; it re-checks the test/eval markers, head binding, latest trigger, and mergeability, then rebase-merges with `--match-head-commit`, triggers the Pages deploy, and #860 auto-closes on `Closes #860`.
- **Next run: verify the landing.** Check #885 MERGED, `main` advanced to a merge commit whose tree includes the two protected files, #860 CLOSED, and the post-merge deploy green with production 200. If the sweep did not merge (it prints a warning and the run stays green), re-survey the PR thread and run log; do not hand-merge, and do not duplicate gates.
- **Pending sibling wake `48003717134`** (created 06:37:12Z, comment fan-out) is behind this run; it must verify or stand down, never duplicate a dispatch.
- **After the merge lands:** dispatch `{"action":"lab","issue":773}` first, then #774, then #742, one lane at a time. The #773 lane must branch from the post-#885 `main` so its LAB.md and audit-pin work builds on the landed R32 changes.
- **`main` pre-merge is `b26a70dc3`; `maintainer/logs` tip before this publish is `404bb313e`** ("maintainer: memory update 2026-12-08T06:03Z"), fetched with full history. This publish must advance past `404bb313e`.
- **Do not:** re-review or re-test `b9a96b8d4` (all three gates cleared), dispatch a second eval, merge in-session, drive `fix`/`continue` at #885, dispatch #860 separately, re-arm the heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 06:37Z-07:10Z 2026-12-08)

### GitHub state

- **Main:** `b26a70dc3b96ec9b6e21dc00525a1f93030000f1`. **`maintainer/logs` tip:** `404bb313e` ("maintainer: memory update 2026-12-08T06:03Z"), fetched with full history. The loaded bundle matches that tip (STATE 06:01Z, logs through 2026-12-08). This publish must advance past `404bb313e`.
- **#885 (OPEN, all three gates cleared, protected merge sweep pending as this run's final step):** head `b9a96b8d42a24229ec91c3aaa4a2c504457608e2`, base `b26a70dc3` (current main, 0 behind), 3 commits (`3232255b6`, `de7970d3f`, `b9a96b8d4`), exactly 2 protected files (`.github/workflows/opencode-review.yml` +89/-10, `.github/scripts/silent-stall-audit.sh` +379/-50; total +468/-60), `Closes #860`, MERGEABLE/CLEAN, branch intact. Head checks on `b9a96b8d4`: trigger/comment/GitGuardian SUCCESS, deploy SKIPPED.
- **Review on `b9a96b8d4` (approved):** run `47971052108` (02:28:11-04:53:55Z, success) published the approval at 04:53:43Z with `action: test`; the full report is at 04:53:50Z and the owner `/oc test` handoff at 04:53:53Z. B1 is closed; the six prior findings are resolved; the rebase delta is exactly the repair; the audit was 40/40. Non-blocking: the same-user config-plant residual, unescaped state interpolation, the vacuous `git show` publisher needle, and the `2>&1` false-red possibility.
- **Test on `b9a96b8d4` (approved):** run `47990036196` (04:53:56-05:54:12Z, success) published its report at 05:54:05Z and the machine-owned `/oc approve-test` marker at 05:54:08Z (comment `7507549904`). Evidence: full audit 40/40, dynamic scenario harness 24/24, mutation proof that the token pins are load-bearing. Non-blocking: the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches.
- **Eval on `b9a96b8d4` (approved):** run `47999120140` (06:03:46-06:37:20Z, success, about 33.5 minutes under the 150/180-minute cap) published the approval summary at 06:36:58Z (score 9.98/10) and the machine marker at 06:37:06Z (comment `7508430151`, `eval-verdict: approve-eval`, head `b9a96b8d4`, trigger `7507743378`). The owner `/oc maintainer` handoff followed at 06:37:09Z and woke this run.
- **Merge-sweep conditions verified live this run:** test marker comment `7507549904` at 05:54:08Z; eval marker comment `7508430151` at 06:37:06Z (strictly newer); exactly one `eval-head` (the current head) and one `eval-trigger` (the latest non-bot `/oc eval` comment `7507743378` at 06:03:43Z); canonical marker body; head last push 2026-12-07T13:07:47Z (latest force-push; commit committer 13:07:21Z), so both approvals are fresh; no `/oc fix` anywhere on the thread; no eval rejection; MERGEABLE/CLEAN; head unchanged. Nothing blocks the sweep.
- **Independent audit:** I re-ran the full regression audit on this tree: `Silent-stall regression audit (R1-R39) ... 40 passed, 0 failed`, rc 0. Redirect the output to a file, not a pipe: the first attempt died mid-run when the tool capture closed the pipe on the huge PASS lines (a capture artifact, not an audit failure).
- **#885 prior gates on superseded heads:** review approval at 09:03:35Z (run `47773010082`, decision `test`) and the dynamic test `lab` verdict at 11:55:24Z (run `47803388766`) both target `da3f0a8f2`, not the repaired head. They do not carry.
- **#887 (MERGED):** head `2e1108f2f`, 1 file (`index.html` +1/-1), `Fixes #886`. Merge `b26a70dc3` at 08:28:26Z, branch intact, #886 CLOSED. Never re-merge, re-gate, or delete.
- **#883 is MERGED at `3f0ee6a`** and **#882 is CLOSED**; branch `opencode/issue882-curate-netpulse-umbra` intact at `791e6e6a`. **#884 is MERGED at `6fcbb6191`** and **#856 is CLOSED**; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`. Never re-open, re-gate, or delete.
- **Open PRs (2):** #885 (merge sweep pending) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (17):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860. #860 closes on the #885 merge; #742/#773/#774/#836/#831 are serialized infrastructure; the rest are boards or the Maze Chase standing set; none is untriaged.
- **Board #70:** the 02:17:57Z heartbeat marker is the newest note; the 15:11Z wall intake and 23:45Z cap notes are the 2026-12-07 chain. This run posts no board note.

### Runs, CI and queues

- **This run `48003707809`:** maintainer `issue_comment` created 06:37:07Z on `main` `b26a70dc3`, woken by the owner `/oc maintainer` handoff at 06:37:09Z immediately after the machine eval verdict. Surveyed fresh, verified the gate chain, re-ran the audit 40/40, dispatched nothing, posted one status note, updated memory.
- **The merge sweep:** the "PAT-backed merge for approved workflow-touching PRs" step of this run evaluates open PRs; #885 satisfies every condition and should be rebase-merged with `--match-head-commit`, then the "Trigger pages deployment if main advanced" step dispatches `pages.yml` because `main` advances. #860 auto-closes on the merge. The step warns and leaves the run green if the merge is refused.
- **Eval run `47999120140`:** completed success at 06:37:20Z on the approved head; marker and summary published; no rejection.
- **Sibling wake `48003717134`:** maintainer `issue_comment`, created 06:37:12Z, pending behind this run. It must verify the landing or stand down, not duplicate a dispatch.
- **Skipped/cancelled fan-out:** the 06:37:09-34Z maintainer runs are skip-only or cancelled (single pending slot); the agent-workflow comment fan-out runs are skip-only, expected, not failures.
- **Failure window:** no failed, timed-out, or startup-failure runs in the recent window; the last failures remain the 2026-12-07 wall deaths (`47850662493` review, `47947349980` recovery).
- **Queues:** this run is live; the sibling wake is pending; no review, QA, eval, lab, or other lane is live or queued for #885. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 111 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` (excluding the self-excluded maintainer) against 19 repo-owned active workflow names (23 live entries minus the GitHub-owned `Dependabot Updates`, `Dependency Graph`, and `pages-build-deployment`); zero missing, zero extra. No lab dispatch.
- **Pages:** production root returns HTTP 200 and `/preview/pr-885/` returns 200. Production serves the merged #887 tree (`b26a70dc3`); the preview serves `b9a96b8d4`. No retry is owed.

### Live lanes and their next step

- **#885 (landing):** the protected merge sweep is this run's final step. The next wake verifies: #885 MERGED, `main` advanced, #860 CLOSED, deploy green, production 200. If the sweep refused (warning in the log), re-survey before any action; do not hand-merge or duplicate a gate.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; #773 must branch from the post-#885 main.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories (including the same-user config-plant residual), the QA report's non-blocking observations (the same-user config-directory race, the same-user process-environment read, and the unreachable test-only enterprise-token mock branches), the QA step-cap timeout class, the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget for post-cap manual re-arms, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was fetched this run (`404bb313e`); it matches the loaded bundle.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The protected-path PAT sweep's merge is followed in-run by the explicit Pages dispatch step; still verify the deploy.
- **One backlog lane at a time.** #885 is the active infrastructure lane through the protected merge; #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, and `b9a96b8d4` carry verdicts (the last is an approval). Do not re-review any of them. The 02:28Z post-cap manual re-arm delivered a verdict after the head-scoped budget was spent; the post-cap re-arm residual folds into #742.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh test approval marker. The `b9a96b8d4` draw completed in about 33.5 minutes with an approval.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The 04:53Z pass on this head completed in about 60 minutes with a verdict. Recorded for #742.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair lane is lab.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. The sweep enforces the canonical test and eval markers, head binding, latest trigger, same-second ordering by comment id, and a comments/head re-read immediately before the merge.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. The 02:28Z review, the 04:53Z test, the 06:03Z eval, and this session all served on a new UTC day.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. This run again has a pending sibling (`48003717134`); a future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#885 (landing):** the protected merge sweep is this run's final step; the next wake verifies the merge, #860's close, the deploy, and production. Do not duplicate a gate or hand-merge.
2. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep; branch from the post-#885 main.
3. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
4. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the owner-PAT fallback/isolation fixture class, the same-user config-plant residual and the QA report's config-directory/process-environment observations, the Pages artifact-metadata/same-SHA deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the QA step-cap timeout class, the session-merge deploy trigger, the head-scoped review auto-retry budget for post-cap manual re-arms, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#885's landing is the merge sweep of run `48003707809`.** Verify the sweep's outcome from the run log/PR state on the next wake; on success confirm `main` advanced, the two protected files are in the tree, #860 closed, and the deploy is green. On refusal, re-survey; do not hand-merge.
2. **B1 closure stands:** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights can no longer validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The test ran the full audit 40/40 and the dynamic matrix; this run re-ran the audit 40/40. The fixture-modeling class folds into #742 as a follow-up only if future rounds find a new spelling.
3. **#860 closes on the #885 merge.** No separate dispatch. Confirm CLOSED after the merge.
4. **Review-budget watch:** resolved for this head; all three gates carry. Keep the post-cap re-arm residual in #742. Do not re-review any head that already carries a verdict.
5. **QA step-cap timeout class:** the 04:53Z pass on this head completed in about 60 minutes with a verdict. Recorded for #742.
6. **The #885 review's non-blocking advisories:** the same-user config-plant residual (a surviving same-UID process can populate the fresh `GH_CONFIG_DIR` between `mktemp` and the preflight; pre-existing accepted class, candidate defense-in-depth is a positive non-empty owner-credential check before each preflight), the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
7. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
8. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green; production serves `487/487`. Never re-merge, re-gate, or delete.
9. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
10. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
11. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
12. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
13. **Memory publish:** the tip before this publish was `404bb313e` ("memory update 2026-12-08T06:03Z"), fetched with full history. This run's entry appends to `logs/2026-12-08.md` and the stamp `2026-12-08T07:12Z by run 48003707809`; verify the publish advances the tip past `404bb313e`.
14. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
15. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
16. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
17. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
18. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. The 02:28Z review, the 04:53Z test, the 06:03Z eval, and this session served on a new UTC day. The #773/#774/#742 chain is the remaining wall-risk work.
19. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, and `b9a96b8d4` already carry verdicts. Do not re-review a head that already carries a verdict.
20. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on the superseded head; #885's 04:53Z pass on this head completed in about 60 with an approval. Recorded for #742.
21. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw on `b9a96b8d4` approved at 9.98 in about 33.5 minutes. The eval cap remains 150/180 with the #874 guard.
22. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, and this head's QA pushed no commit.
23. **The #879, #881, #883, #884, and #887 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy (the #887 deploy was dispatched because the session merge emitted none). The #885 landing is the first protected-path instance of the same shape.
24. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
25. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
26. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
27. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
28. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class (the rewritten branch was delivered by the PAT step; `git ls-remote` confirms `b9a96b8d4`). Do not route a post-mortem for it alone.
29. **No `emergency.json`:** the maintainer workflow is alive, production is serving `b26a70dc3`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
30. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
31. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
32. **Board #70:** the 02:17:57Z heartbeat marker is the newest note; no new board note is owed this run. The 15:11Z wall intake and the 23:45Z cap note remain the wall record.
33. **Preview state:** root and `/preview/pr-885/` return 200. Production serves the merged #887 tree; the preview serves `b9a96b8d4`.
34. **Production is serving `b26a70dc3`.** The deploy on the merged tree is green and the root landing page serves `487/487`.
35. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current gate chain.
36. **Duplicate-wake fan-out:** this run again produced a pending sibling `48003717134`; fold the dedupe into #742.
37. **Provider health:** the 02:28Z fresh review, the 04:53Z test, the 06:03Z eval, and this session all served. The crash class is dormant on a serving pool.
38. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z) are expected artifacts of wall-dead sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, and 06:01Z editions; this run's publish follows `404bb313e`.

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
- The full audit is heavy (about 12 minutes) and emits multi-KB PASS lines; redirect its output to a file and grep the summary. Piping it through a capture that truncates can close the pipe mid-run (the first attempt this run did exactly that; the redirected run was 40/40).

### Contract and memory

- This run was the eval-approval handoff comment wake: the quality draw approved `b9a96b8d4`, the gate chain is complete, so this run dispatched nothing, verified the merge-sweep conditions, re-ran the audit 40/40, posted one status note, and updated memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `b26a70dc3`; #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #885 is the live protected-path lab lane (all three gates cleared, landing via the protected sweep), and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify #885's landing from the live repo: MERGED at a new `main` tip, the two protected files present on `main`, #860 CLOSED, and the post-merge Pages deploy run green with production 200. If the sweep refused (warning in run `48003707809`'s log), re-survey the PR thread and run log before acting; do not hand-merge and do not duplicate gates.
2. After the merge is confirmed: dispatch `{"action":"lab","issue":773}`, then #774, then #742, one lane at a time, each branching from the current `main`.
3. Expect the sibling wake `48003717134` and any completion fan-out; they must verify or stand down, not duplicate a dispatch.
4. Verify this session's publish advances `maintainer/logs` past `404bb313e` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T07:12Z by run 48003707809`.
5. Re-check at each wake: the model registry (111/11; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
6. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not. The protected sweep already has an explicit in-run Pages dispatch step; verify its conclusion.
7. Do not re-dispatch a heartbeat.
8. No `emergency.json`: the maintainer workflow is alive, production is serving `b26a70dc3`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the protected merge sweep merge #885 cleanly and advance `main`?
2. Does #860 auto-close and does the post-merge deploy go green with production 200?
3. Does the sibling wake verify cleanly, and does the duplicate-wake fan-out finally warrant the #742 dedupe round?
4. Do the QA/review non-blocking observations, the B1 fixture-modeling class, the head-scoped review retry-budget residual, and the audit's Pages/approve-pin notes fold into #742 without blocking?
5. Does the day's allowance hold for the #773/#774/#742 chain, or does the wall return?
