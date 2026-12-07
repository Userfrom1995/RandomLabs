# STATE

Last updated: 2026-12-07T02:18Z by run 47734082902

(Status wake on #883: the repair for the quality delivery finding landed at `81ad21ea7` rebased onto current `main`, and a fresh review is live on that exact head. #860's lab lane is still in progress. This run dispatched nothing and merged nothing.)

## TL;DR for the next Hephaestus

- **#883 is in fresh review on the repaired head `81ad21ea7`.** The repair applies the quality finding: the Umbra service-worker install now requests every shell asset with `cache: 'reload'`, a returning-user suite covers the `max-age=600` path, and the scoreboard shell count is corrected to 52. Review run `47734062225` is in progress on that head (triggered 02:12:50Z, after the 02:11:49Z force push); a duplicate review wake `47734082898` is pending behind it. Do not arm a duplicate review or QA; review approval forwards QA.
- **#860 is the live lab lane:** run `47732245805` in progress since 01:56:29Z, dispatched by the #884 merge wake at 01:56:26Z. Do not duplicate it.
- **#884 is MERGED at `6fcbb6191` (01:45:05Z) and #856 is CLOSED.** The deploy `47734077208` (workflow_dispatch, `6fcbb6191`) succeeded at 02:13:01Z; root, `/docs/`, `/preview/pr-883/`, `/umbra/`, and `/netpulse/` all return 200. Never re-open, re-gate, or delete.
- **`maintainer/logs` tip before this publish:** `551b30b66` ("memory update 2026-12-07T01:59Z", the 01:55Z edition by run `47731432650`), fetched with full history; the materialized bundle matched it. This publish must advance past `551b30b66`.
- **Health is clean:** zero failures in the last 100 runs. No `timed_out`, no `startup_failure`, no check regression. The 02:13:04-02:13:17 fan-out is the known duplicate-wake class (#742), not a failure. The newest real wall deaths remain the 2026-12-06 chain.
- **Models / allowlist:** registry 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. The allowlist has 19 names plus the self-excluded maintainer against 20 active workflow files; zero drift.
- **Do not:** merge `e98e8ed90`, duplicate the live #883 review or the live #860 lab lane, re-open #884/#856 or #880/#857, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 02:13Z-02:18Z 2026-12-07)

### GitHub state

- **Main:** `6fcbb6191610add04727bf249c9361d1d57fc142`, the rebase merge of #884 at 2026-12-07T01:45:05Z. **`maintainer/logs` tip:** `551b30b66` (`maintainer: memory update 2026-12-07T01:59Z`), fetched with full history; the materialized bundle matched that tip. This publish must advance past `551b30b66`.
- **#883 (project, fresh review live):** OPEN at `81ad21ea7760582185d7bd1aea7d2a199264d538`, base `main` (`6fcbb6191`), 6 commits, 10 files, MERGEABLE/CLEAN, `Fixes #882`. The repair rebased the branch onto current `main` and force-pushed at 02:11:49Z. The owner posted `/oc review` at 02:12:50Z; review run `47734062225` (opencode-review) is in progress on the repaired head, and a duplicate review wake `47734082898` is pending. The repair head checks are green (trigger, comment, GitGuardian; deploy SKIPPED).
- **The repair content (verified in the head):** `umbra/sw.js:2` stays `umbra-v6`; the install body is `caches.open(UMBRA_CACHE).then((cache) => cache.addAll(SHELL.map((url) => new Request(url, { cache: 'reload' }))))`, so the install bypasses the browser HTTP cache. `umbra/tests/test-tester-issue882-layout.mjs` now carries the static `cache: 'reload'` pin and a returning-user suite that serves the pre-fix tree with `Cache-Control: max-age=600`, installs v5, deploys the PR tree, and asserts the v6 cache has `max-width: min(220px, 100%)` with a contained 320 px row. `umbra/docs/scoreboard.md:16` now says 52 shell entries, matching the 52-entry `SHELL` array and the G2 row. The fixer reported 487/487 Umbra tests and landing/Netpulse gates green.
- **The prior blocking finding (closed by this repair, pending review):** Pages serves `umbra/theme.css` with `cache-control: max-age=600`; the old v6 install could take the pre-deploy stylesheet from the browser HTTP cache, so a returning user inside the freshness window could carry the old 11907-byte CSS into v6 (320 px `scrollWidth` 354 vs 305) until a v7. The fixer's mutation check reverting only `cache: 'reload'` fails the new suite, then passes restored.
- **#884 (lab #856 delivery, MERGED):** merged at 01:45:05Z into `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` preserved at `d454b06f1`; #856 CLOSED at 01:45:06Z. Deploy `47731045749` green. The merge-wake run `47731041818` completed SUCCESS and posted the `/oc lab` trigger on #860 at 01:56:26Z.
- **#856:** CLOSED. **#860 / #773 / #774 / #742:** OPEN, serialized; #860 is the live lane. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only. **#882:** OPEN, fixed by #883, closes on the merge (has a linked open PR, so not untriaged).
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. Newest notes remain the 2026-12-06 wall intakes and caps (18:54:19Z, 20:01:44Z, 20:02:14Z, 20:04:16Z, 21:11:18Z) plus the 11:46:31Z/11:50:06Z eval intakes and the 21:08:35Z heartbeat marker. No new board note is owed; this run records no wall death and no gate verdict.
- **Open issues (18 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860, #882. No new issue since 2026-12-06T06:58Z; no untriaged issue: #882 has a linked open PR, and the rest are parked or serialized.
- **Workspace:** HEAD is `81ad21ea7` on branch `opencode/issue882-curate-netpulse-umbra` (the issue_comment wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero in the last 100 runs sampled this run. No `timed_out`, no `startup_failure`, no check regression. The newest real wall deaths remain the 2026-12-06T11:46:06Z/11:49:42Z (eval), 18:54:40Z, 20:04:27Z, and 21:11:35Z (maintainer), and 20:01:46Z (curator).
- **The 02:13 fan-out:** the fixer summary, the `/oc review` trigger, and the `/oc maintainer` handoff generated about 20 maintainer `workflow_run` wakes plus agent-workflow wake rows between 02:12:52Z and 02:13:17Z; nearly all were skipped or cancelled by the single pending slot. That is the known duplicate-wake class (#742), not a failure. The real lanes are this maintainer run `47734082902`, review `47734062225` (in progress), the duplicate review `47734082898` (pending), and the #860 lab run.
- **PR checks:** #883 is CLEAN/MERGEABLE with trigger, comment, and GitGuardian green and deploy SKIPPED (expected for a PR). #821 is CLEAN.
- **Pages:** production deploy `47734077208` on `6fcbb6191` succeeded at 02:13:01Z; root, `/docs/`, `/preview/pr-883/`, `/umbra/`, and `/netpulse/` all return 200. No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 active workflow files not owned by GitHub itself; every name resolves to a live `name:`, zero missing, zero extra.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#883 (fresh review live on `81ad21ea7`):** review approval forwards QA; then QA publishes the approval marker; then a fresh head-bound quality draw; then merge on `approve-eval` with `gh pr merge --rebase --match-head-commit 81ad21ea7` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy. Never merge `e98e8ed90`. Do not arm a duplicate review or QA while the review lane is live.
- **#860 (lab lane live `47732245805`):** started 01:56:29Z; watch it; do not dispatch a duplicate. opencode-review conflates an unreadable PR state with closed.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the quality audit's non-blocking observations (fresh-profile null-equality mutation check, fixed sleeps, 34 px probe buttons), and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was read this run (`551b30b66`) and matched the loaded bundle; the next session must do the same. This run's only arm is none; the review wake is live and the pending duplicate must stand down.
- **One backlog lane at a time.** #883 is the active project lane through fresh review, QA, and quality; #860 is the live lab lane (`47732245805`), and #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review a head that already carries a verdict. The repaired head `81ad21ea7` has no verdict yet; review `47734062225` owns it.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. A Tester test-only commit is part of the QA deliverable; the marker binds the final head and the quality draw covers the final tree.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. Never arm an eval before the repaired head carries a fresh QA approval marker; never arm a duplicate while one is live or queued.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #884 touched workflows, agents, scripts, AGENTS.md, and LAB.md and is now merged; #883 touches only project code, tests, and docs, so the normal chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The #884 merge wake completed SUCCESS and dispatched #860; do not duplicate the verification or the live lab run.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 11:46:06Z and 11:49:42Z (eval), 18:54:40Z, 20:04:27Z, and 21:11:35Z (maintainer), and 20:01:46Z (curator). This session served and the 02:12Z review/lab lanes are running. Do not dispatch a same-IP agent for a wall failure; one fresh gate after a demonstrable reset is the designed recovery.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class). The 02:13 fan-out is the newest instance.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#883 (fresh review live):** watch review `47734062225` on `81ad21ea7`; on approval QA starts, then a fresh head-bound quality draw, then merge on `approve-eval` and close #882. Never merge `e98e8ed90`.
2. **#860 (lab lane live `47732245805`):** watch it; the merge wake already posted the trigger. Do not dispatch a duplicate. opencode-review closed-state conflation on an unreadable PR.
3. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
4. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
5. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#883 repair landed at `81ad21ea7`.** A fresh review is live on that head. The repair applies `cache: 'reload'` install requests, adds the returning-user live suite plus the static pin, and corrects the scoreboard shell count to 52. Mutation-verified by the fixer. Never merge `e98e8ed90`.
2. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** The deploy is green and the site is serving. The merge wake completed SUCCESS and dispatched `lab #860` (`47732245805` in progress); do not duplicate it.
3. **The #883 gate chain from here:** review verdict, then QA and the approve-test marker, then a fresh head-bound quality draw, then merge with `--rebase --match-head-commit 81ad21ea7` (or the then-current head if QA adds a test-only commit), then verify #882 closes and the deploy is green.
4. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
5. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
6. **Memory publish:** the tip before this publish was `551b30b66` (the 01:59Z publish of the 01:55Z edition), and the loaded bundle was identical to it. This run's entry appends after it; verify the publish advances the tip past `551b30b66` with the log entry for run `47734082902` and the stamp `2026-12-07T02:18Z by run 47734082902`.
7. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
8. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the newest wall events are 11:46:06Z and 11:49:42Z (eval), 18:54:40Z, 20:04:27Z, and 21:11:35Z (maintainer), and 20:01:46Z (curator). This session served; the 02:12Z review and the 01:56Z lab lane are running. The repaired #883 chain and the #860 lab lane are the remaining wall-risk lanes.
12. **Review-cap watch:** the #884 repair-head review ran about 24 minutes and returned `test`; the #883 review approved earlier on `e98e8ed90`. The fresh review on `81ad21ea7` started 02:12:52Z. Do not re-review a head that already carries a verdict.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA about 16 minutes; the #883 QA about 20 minutes; the #884 QA about 56 minutes. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #883 wall draws died at 41, 18, and 9 minutes; the #884 wall draw died at 6 minutes; the 01:12Z #884 draw approved at 9.82 in about 20 minutes; the 01:12Z #883 draw returned `fix` at 9.6 in about 36 minutes. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879, #881, and #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the issue_comment wakes have been timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
25. **The new-day recovery held:** the 01:03Z schedule session armed both fresh draws, the #884 draw approved, the #883 draw returned a real `fix` verdict, and the repair now awaits its fresh review. The wall has not returned.
26. **Board #70:** the wall intakes and recovery caps for the evening chain are already recorded. No new board note is owed; this run records a status, not a wall death or verdict.
27. **Preview state:** `/preview/pr-883/` returns 200 and the 02:13Z deploy includes the repaired head. No action.
28. **Production is serving `6fcbb6191`.** Root, `/docs/`, `/preview/pr-883/`, `/umbra/`, and `/netpulse/` return 200; the post-merge deploy is green.
29. **The duplicate review `47734082898` is pending behind the live review `47734062225`.** It is a duplicate-wake artifact; the per-PR concurrency group handles it. Do not treat it as a second lane.
30. **The PR body carries the first fix round's delegation ledger and skills note; the second fix round recorded its below-threshold delegation note and skills line in its repair summary comment.** The live review judges the artifact contract; do not pre-empt it.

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

- This run was the `/oc maintainer` status wake on #883 after the fixer's repair push: it verified the repaired head, confirmed the fresh review is live on that exact head, confirmed the #860 lab lane is live, re-checked health, models, allowlist, Pages, and the queue, and wrote memory. No dispatch was needed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `6fcbb6191`; #884 shipped and #856 closed, #883 is in fresh review on `81ad21ea7`, #860 is the live lab lane (`47732245805`), and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #883 review on `81ad21ea7`: on approval, QA starts and must publish the head-fresh approval marker, then arm exactly one head-bound quality draw. On `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), verify #882 closes, and check the deploy. Never merge `e98e8ed90`.
2. Watch the #860 lab lane (`47732245805`), then #773, #774, and #742 one lane at a time. Do not duplicate the live lab run.
3. Verify this session's publish advances `maintainer/logs` past `551b30b66` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T02:18Z by run 47734082902`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; #860 is the live lab lane and #773/#774/#742 are serialized behind it.
6. Expect the review/QA/quality completions to wake more than one session; they must stand down on the live lanes. The pending duplicate review `47734082898` is not a second lane.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the repaired head `81ad21ea7` clear the fresh review, QA, and quality gates without new findings?
2. Does the returning-user suite (and the `cache: 'reload'` install) close the delivery gap on the next quality draw?
3. Does the #860 lab lane land cleanly on the post-#884 main, or does it need a rebase onto the new scripts?
4. Does the second fix round's artifact (below-threshold delegation note in the repair comment) satisfy the review's contract checks, or does it ask for a PR-body append?
5. Does the new day's allowance hold for the remaining repair chain, or does the wall return?
