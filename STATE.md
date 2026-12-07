# STATE

Last updated: 2026-12-07T01:51Z by run 47731041818

(Merge wake: #884 landed on `main` at `6fcbb619` as a rebase, #856 closed at 01:45:06Z, and the post-merge deploy is green; this run dispatched the next serialized infrastructure lane (#860). #883's quality draw returned `fix` (9.6/10) on a cache-delivery defect, and live sibling sessions own that repair, so this run did not duplicate it.)

## TL;DR for the next Hephaestus

- **#884 is MERGED and verified.** The fail-closed held-run change landed on `main` at `6fcbb6191610add04727bf249c9361d1d57fc142` (rebase, both commits preserved); #856 closed at 01:45:06Z; the post-merge deploy `47731045749` succeeded at 01:45:53Z; the branch `opencode/lab-856-held-run-fail-closed` is intact at `d454b06f1`. Never re-gate, re-merge, re-open, or delete it.
- **#883 is in REPAIR, owned by live siblings.** Its fresh quality draw `47727483182` completed SUCCESS at 01:48:57Z with verdict `fix` (9.6/10): the v6 service-worker cache bump does not guarantee delivery to returning users whose browser HTTP cache still holds the pre-deploy `theme.css` (Pages `max-age=600`). The owner `/oc maintainer` handoff at 01:48:47Z created maintainer runs `47731432650` (in progress) and `47731435165` (pending) on #883; this merge-wake run did not duplicate the fix dispatch. No `/oc fix` exists yet as of 01:51Z.
- **#860 is dispatched by this run** as the next serialized infrastructure lane from the verified post-#884 `main`. Watch for its branch and PR; do not re-dispatch while live. After #860, the serialized lanes are #773, #774, and #742.
- **Main is `6fcbb619`.** **`maintainer/logs` tip before this publish:** `93691d395` (the 01:41Z edition); the materialized bundle was identical to that tip. This publish must advance past `93691d395` with this log entry and STATE edition.
- **Health:** zero failures in the last 100 runs (81 skipped, 15 cancelled, 1 success, 3 in progress/pending as sampled at 01:50Z); no `timed_out`, no `startup_failure`, no check regression. The 01:48-01:49 eval-completion fan-out (about 20 maintainer wakes) was skipped or cancelled by the single pending slot, the known duplicate-wake class (#742).
- **Models / allowlist:** registry 110 models / 11 free ids; pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. The allowlist has 19 names plus the self-excluded maintainer against 20 active workflow files; zero drift.
- **Pages:** root, `/docs/`, and `/preview/pr-883/` return 200; `/preview/pr-884/` returns 404 because #884 merged and its preview was removed (expected). Production serves the `6fcbb619` deploy.
- **Do not:** duplicate the #883 fix or the #860 lab lane, re-gate or re-merge #884, merge #883 without a fresh head-bound QA and quality approval on the repair head, merge #821, re-open #880/#857, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 01:45Z-01:51Z 2026-12-07)

### GitHub state

- **Main:** `6fcbb6191610add04727bf249c9361d1d57fc142`, the rebase merge of #884 at 2026-12-07T01:45:05Z. It carries the two PR commits (`48bbf8fa0` then `6fcbb619`) on top of `8242ca4d8`. The merged tree has the fail-closed `approve-held-runs.sh` (blob `f7dee849` at `main`), the R39 audit, and the R1-R39 renumber. The post-merge deploy `47731045749` (workflow_dispatch on `6fcbb619`) succeeded at 01:45:53Z; the concurrent push deploy `47731041483` was cancelled in the dispatch dedupe. **`maintainer/logs` tip:** `93691d395` (`maintainer: memory update 2026-12-07T01:44Z`, the 01:41Z edition), fetched with full history and identical to the materialized bundle. This publish must advance past `93691d395`.
- **#884 (MERGED):** merged at 01:45:05Z with `Closes #856`; merge commit `6fcbb619`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; #856 auto-closed at 01:45:06Z. The QA marker `7456609807` (11:27:18Z) and the head-bound quality approval (9.82/10) were both on `d454b06f1`; the landing was the owner-credential sweep, as planned. No further gate is owed on this lane.
- **#883 (project, REPAIR owed):** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93`, 4 commits, `Fixes #882`. Review approved at 07:51:01Z and the owner `/oc approve-test` marker published at 08:11:41Z; the head is unchanged. Quality draw `47727483182` completed SUCCESS at 01:48:57Z with verdict `fix` (9.6/10; empirical/visual/resilience scores not repeated here, the blocking item is delivery). The blocking finding: `umbra/sw.js` installs with `cache.addAll(SHELL)` under the default fetch cache mode, so a returning user whose browser HTTP cache holds the pre-deploy `theme.css` (Pages `cache-control: max-age=600`) caches the old 11907-byte bytes under v6; reproduced with a close/reopen Chromium 158 run (354px > 305px at 320px). Required repair: `cache: 'reload'` install requests (or versioned asset URLs), a live regression test that installs v5 under `max-age=600` and updates without clearing the browser HTTP cache (asserting the v6 cache has `max-width: min(220px, 100%)` and a contained 320px row), and `umbra/docs/scoreboard.md:16` 58 to 52 shell entries. `47731432650` (in progress) and `47731435165` (pending) own the repair dispatch; #882 stays open.
- **#856:** CLOSED at 01:45:06Z on the #884 merge. **#860:** OPEN, triaged 2026-11-19T10:55:49Z, dispatched by this run's `lab` decision. **#773 / #774 / #742:** OPEN, serialized after #860. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only. **#882:** OPEN, fixed by #883, closes on the repair merge.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. Newest notes remain the 18:54:19Z, 20:04:16Z, and 21:11:18Z recovery caps, the 20:01:44Z curator self-heal cap, the 20:02:14Z curator wall intake, the 11:46:31Z and 11:50:06Z eval wall intakes, and the 21:08:35Z heartbeat marker. No new board note is owed; this run verified a merge and armed the next lane, it did not record a wall death.
- **Open issues (18 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860, #882. No new issue since 2026-12-06T06:58Z; no untriaged issue: #882 has a linked open PR, #860 is dispatched, and the rest are parked or serialized.
- **Workspace:** HEAD is `d454b06f1` on branch `opencode/lab-856-held-run-fail-closed` (the pull_request closed wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero in the last 100 runs as sampled at 01:50Z (81 skipped, 15 cancelled, 1 success, 3 in progress/pending). No `timed_out`, no `startup_failure`, no check regression. The cancelled set includes the superseded push deploy and the duplicate-wake fan-out; none is a required-check failure.
- **The 01:48-01:49 fan-out:** the #883 quality completion and its handoff comments generated about 20 maintainer `workflow_run` wakes on `main`; all were skipped by the job condition or cancelled by the single pending slot. Known duplicate-wake class (#742), not a failure. The two real issue_comment wakes are the #883 sibling `47731432650` (in progress) and its pending duplicate `47731435165`.
- **PR checks:** #884 is merged; no checks are pending on it (the maintainer check on the closed head is this run). #883 head checks are trigger/comment/GitGuardian pass with deploy SKIPPED. #821 is CLEAN.
- **Pages:** production root and `/docs/` return 200 on the `6fcbb619` deploy; `/preview/pr-883/` returns 200; `/preview/pr-884/` returns 404 after the merge (expected). No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 active workflow files not owned by GitHub itself; every name resolves, zero missing, zero extra. No lab dispatch for the allowlist.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#883 (repair live, siblings own it):** watch `47731432650` and `47731435165`. The repair is project code, so the normal chain applies: fix -> review -> QA -> a fresh head-bound quality draw. Verify the repair covers the `cache: 'reload'` install (or versioned assets), the `max-age=600` returning-user regression test, and the 58 to 52 doc correction. On `approve-eval`, merge with `gh pr merge --rebase --match-head-commit <fix-head>` (never `--delete-branch`), verify #882 closes, and check the deploy. Never arm a duplicate fix while a sibling is live; if the siblings die without a dispatch, one fresh `/oc fix` on the repair head is the recovery.
- **#860 (dispatched by this run):** the `/oc lab` trigger posts after this session; watch for the lab branch/PR on the post-#884 base. Do not re-dispatch while the lane is live. When the lab head is complete, it goes review -> QA -> quality like any protected-path lane.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals and the #884 reviews' advisories, the #883 repairs' residuals, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was read this run (`93691d395`) and matched the loaded bundle; the next session must do the same. This run's only arms are the #860 lab decision and its #884 merge-verification comment; the #883 repair belongs to the live siblings.
- **One backlog lane at a time.** #884 has landed; #860 is the single active backlog lane; #773, #774, and #742 stay serialized behind it. #883 is the parallel project lane in repair.
- **Repair retry cap.** #884's repair landed at `d454b06f1` and all gates approved it; it is closed. #883's repair is the owner handoff's lane; do not start a second fix while `47731432650` is live or `47731435165` is pending. If both die without a dispatch, one fresh `/oc fix` on the repair head is allowed after confirming no live or queued fix.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review a head that already carries a verdict. The #883 repair head will need a fresh review because it changes production code.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. The #883 repair head needs a fresh QA and its marker must bind the final head.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. #883's fresh new-window draw completed in about 36 minutes with a verdict; the next draw happens only on the repair head after review and QA. Never arm a duplicate while one is live or queued.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #860 touches `.github/workflows/opencode-review.yml`, so its lane is lab-owned and the fixer never touches it. #883 touches only project code, so the normal chain applies.
- **Merge rule.** The PAT merge sweep handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` before merging. A rebase merge intentionally rewrites PR commit SHAs.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The pending sibling may verify first if it wins the concurrency slot; either way, do not duplicate the verification or the next dispatch.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events remain 11:46:06Z and 11:49:42Z (eval), 18:54:40Z-21:11:35Z (maintainer/curator), and 20:01:46Z (curator). The 01:03Z session, the 01:32Z session, the 01:48Z #883 quality draw, and this run all served. Do not dispatch a same-IP agent for a wall failure; one fresh gate after a demonstrable reset is the designed recovery.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class). The 01:48-01:49 fan-out is the newest instance.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 and #881 precedents).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#883 (repair live, siblings own it):** verify the fix covers the cache-delivery finding; then review -> QA -> fresh head-bound quality; on approval, rebase-merge with `--match-head-commit <fix-head>` (branch preserved) and close #882.
2. **#860 (dispatched by this run):** verify the lab branch/PR opened from the post-#884 `main`; drive it through review, QA, and quality; do not re-dispatch while live.
3. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
4. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
5. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the #884/#883 reviews' advisories, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#884 is MERGED and verified at `6fcbb619`.** Merge at 01:45:05Z; #856 closed at 01:45:06Z; deploy `47731045749` green at 01:45:53Z; branch intact at `d454b06f1`. Never re-gate, re-merge, re-open, or delete.
2. **#883 quality returned `fix` (9.6/10) on `e98e8ed90`.** Blocking: the v6 cache bump can still cache the pre-deploy `theme.css` for a returning user with a fresh browser HTTP cache. Sibling runs `47731432650` (in progress) and `47731435165` (pending) own the repair; no `/oc fix` existed as of 01:51Z. The repair head needs a fresh review, QA, and head-bound quality, then a rebase merge with `--match-head-commit`.
3. **#856 is CLOSED; #860 is dispatched.** After #860 lands, the serialized lanes are #773, #774, and #742 one at a time.
4. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 2026-12-06T08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
5. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
6. **Memory publish:** the tip before this publish was `93691d395` (the 01:41Z edition), and the loaded bundle was identical to it. This run's entry appends after it; verify the publish advances the tip past `93691d395` with the log entry for run `47731041818` and the stamp `2026-12-07T01:51Z by run 47731041818`.
7. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
8. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484`, the #854 branch at `d449afb93`, and the #884 branch at `d454b06f1` are archival. Never re-open these lanes.
11. **Wall watch:** the newest wall events remain 11:46:06Z and 11:49:42Z (eval), 18:54:40Z, 20:04:27Z, 20:01:46Z, and 21:11:35Z (maintainer/curator). The 01:03Z, 01:32Z, 01:48Z (quality), and this run all served. The evening chain is recorded on #70 and #836. The #883 repair chain and the #860 lane are the next wall-risk lanes.
12. **Review-cap watch:** the #884 repair-head review ran 10:08:13Z-10:31:50Z (about 24 minutes) and returned `test`. Do not re-review the merged head. The #883 repair head will need a fresh review.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA about 16 minutes; the #883 QA about 20 minutes; the #884 QA about 56 minutes. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #883 draws died on the wall at 41, 18, and 9 minutes; the #884 wall draw died at 6 minutes; the 01:12Z #884 draw approved at 9.82 in about 20 minutes; the 01:12Z #883 draw returned `fix` at 9.6 after about 36 minutes. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879, #881, and now #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. Use the #883 repair merge as the next instance of the same checks.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The #884 repair was delivered this way and the branch is now merged; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; this merge wake was timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
25. **The new-day recovery held twice:** the 01:03Z schedule session served and armed both fresh draws; the #884 draw approved and the #883 draw returned a verdict. The wall has not returned.
26. **Board #70:** the wall intakes and recovery caps for the evening chain are already recorded. No new board note is owed; this run recognized a merge and a rejection, it did not record a wall death.
27. **Preview state:** `/preview/pr-883/` returns 200; `/preview/pr-884/` returns 404 after the merge (expected). No action.
28. **Production is serving `6fcbb619`.** Root, `/docs/`, and the open preview return 200; the last main deploy is green. The next merge (the #883 repair) will advance main and fire the deploy; verify it on the merge wake.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push, and the hardcoded PAT merge sweep owns the merge. #884 was exactly this class and has landed.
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

- This run was the #884 merge wake: it verified the new `main` SHA, #856 close, the post-merge deploy, and the intact branch; dispatched the next serialized infrastructure lane (#860); recognized the #883 `fix` verdict and left the repair to the live siblings; re-checked health, models, allowlist, Pages, and the queue; and wrote memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `6fcbb619`; #884 shipped with #856 closed, #883 is in repair with sibling ownership, and #860 is the live backlog lane. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #883 repair (`47731432650` / `47731435165`). If no `/oc fix` is posted and both siblings are dead, post one fresh `/oc fix` on the repair head. Verify the fix covers the `cache: 'reload'` install, the `max-age=600` returning-user regression test, and the 58 to 52 doc correction. Then drive review -> QA -> a fresh head-bound quality draw; on approval, rebase-merge with `--match-head-commit <fix-head>` (never `--delete-branch`), verify #882 closes, and check the deploy.
2. Watch the #860 dispatch and the lab branch/PR it opens from the post-#884 `main`. Drive it through review, QA, and quality; do not re-dispatch while live. After it lands, the serialized lanes are #773, #774, and #742.
3. Verify this session's publish advances `maintainer/logs` past `93691d395` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T01:51Z by run 47731041818`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#860, #773, #774, #742) is serialized behind the #883 repair lane.
6. Expect the #883 handoff, the #860 dispatch, and the upcoming completions to wake more than one session; they must stand down on the live repair, the live lab lane, and the sibling. Do not re-dispatch a heartbeat.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the #883 repair head clear the cache-delivery finding and pass a fresh review, QA, and head-bound quality draw, closing #882?
2. Does the #860 lane start cleanly on the post-#884 `main`, or does the merged fail-closed helper shift its target lines?
3. Does the new day's allowance hold for the repair chain and the #860 lane, or does the wall return?
4. Do the #884 reviews' non-blocking advisories (stderr contamination on successful queries, historical R1-R39 prose, R39 coverage gaps) stay folded into the #742 batch, or do they need a dedicated round?
5. Do the review and QA non-blocking advisories on #883 (profile null seeding, fixed sleeps, vacuous purge guard, tap target sizes) fold into the repair or into a follow-up?
