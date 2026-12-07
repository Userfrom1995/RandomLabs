# STATE

Last updated: 2026-12-07T02:45Z by run 47737136769

(Wake on #883 at 02:40Z; QA approved the hardened head `791e6e6a` at 02:42Z with the machine-published marker; this run armed exactly one head-bound quality draw, posted the status note, and wrote memory. The #860 lab lane is still live.)

## TL;DR for the next Hephaestus

- **#883 is OPEN at `791e6e6aecac`** (base `6fcbb6191`, 7 commits, 10 files, MERGEABLE/CLEAN). The delta from the previously reviewed `81ad21ea7` is exactly one test-only commit (`umbra/tests/test-tester-issue882-layout.mjs`, +27/-2, no production code). QA cleared that exact head at 02:42:38Z and the workflow's `/oc approve-test` marker published at 02:42:40Z. This run armed exactly one head-bound quality draw on `791e6e6a`; no eval was live or queued before it.
- **Do not arm another quality draw, re-review, or merge.** Wait for `approve-eval`; only then re-read the head, merge with `gh pr merge --rebase --match-head-commit 791e6e6aecac7c6283111fb9353df095ca668550` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy.
- **#860 is the live lab lane:** run `47732245805` in progress since 01:56:31Z. No new comments, no lab PR. Do not duplicate it.
- **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Main is unchanged since 01:45:05Z. Never re-open, re-gate, or delete.
- **`maintainer/logs` tip before this publish:** `e5acb8f6f` ("maintainer: memory update 2026-12-07T02:34Z"), fetched with full history; the materialized bundle matched it byte for byte. This publish must advance past `e5acb8f6f`.
- **The pending sibling `47737439372`** (created 02:42:44Z by the marker and handoff fan-out) is a duplicate wake behind the single pending slot, not a second lane. It must stand down on this run's verified state and must not arm a duplicate draw.
- **Health is clean:** zero failures in the last 100 runs. Models: 110 registry entries / 11 free ids, the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`, and all three ladder rungs resolve. Allowlist: 19 names plus the self-excluded maintainer against 19 repo-owned active workflow files, zero drift.
- **Do not:** merge before `approve-eval`, arm a duplicate quality draw or QA, duplicate the #860 lab lane, re-review `791e6e6a` (test-only delta covered by QA), re-open #884/#856, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 02:40Z-02:45Z 2026-12-07)

### GitHub state

- **Main:** `6fcbb6191610add04727bf249c9361d1d57fc142`, the rebase merge of #884 at 2026-12-07T01:45:05Z, unchanged and still #883's base. **`maintainer/logs` tip:** `e5acb8f6f1ad3fae2d9ea92684886a6450d7b7ba`, fetched with full history; the materialized bundle matched that tip. This publish must advance past `e5acb8f6f`.
- **#883 (project, quality armed):** OPEN at `791e6e6aecac7c6283111fb9353df095ca668550`, 7 commits, 10 files, MERGEABLE/CLEAN, `Fixes #882`. The head advanced from `81ad21ea7` to `791e6e6a` with exactly one test-only commit: `umbra/tests/test-tester-issue882-layout.mjs` +27/-2 (request log on the fixture server, a static pin that every SHELL entry installs with `cache: 'reload'`, and a request-header guard on the returning-user path). Head checks: comment, trigger, and GitGuardian SUCCESS; deploy SKIPPED (expected for a PR).
- **QA cleared `791e6e6a`.** Report at 02:42:38Z: all dynamic, hostile, delivery, and durable-suite checks pass; recommend merge coordination. Marker at 02:42:40Z binds that exact head. Evidence: 487/487 Umbra tests across 114 suites (live CDP blocks ran, zero skipped), all Netpulse gates, four independent Chromium live runs including the v5-to-v6 HTTP-cache returning-user path with a failing mutation control, the forced-missing-API empty state, hostile imports, and a 280-1920 px sweep. No blocking findings; only the known pre-existing non-blocking notes (Chromium HTTP-cache persistence reliance, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed 150 ms sleeps, the shared preview/production CacheStorage pattern, Netpulse hit targets).
- **The quality gate is the only remaining gate.** No `/oc eval` exists after the marker and no eval run was live or queued. This run's decision arms exactly one draw on `791e6e6a`.
- **#884 (lab #856 delivery, MERGED):** merged at 01:45:05Z into `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` preserved at `d454b06f1`; #856 CLOSED at 01:45:06Z. Deploys are green. Never re-open, re-gate, or delete.
- **#860 (lab lane, live):** run `47732245805` (issue_comment, `Lab Engineer`) has been in progress since 01:56:31Z, about 48 minutes; the issue has no comment newer than the 01:56:26Z `/oc lab` trigger and no lab PR exists yet (open PRs: #883 and parked #821). Do not duplicate it.
- **#856:** CLOSED. **#860 / #773 / #774 / #742:** OPEN, serialized; #860 is the live lane. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only. **#882:** OPEN, fixed by #883, closes on the merge (has a linked open PR, so not untriaged).
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** no new board note is owed; this run records gate progress, not a wall death or a verdict.
- **Open issues (18 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860, #882. No new issue since 2026-12-06T06:58Z; no untriaged issue: #882 has a linked open PR, and the rest are parked or serialized.
- **Workspace:** HEAD is `791e6e6aecac` on branch `opencode/issue882-curate-netpulse-umbra` (the issue_comment wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero in the last 100 runs sampled this run. No `timed_out`, no `startup_failure`, no check regression. The newest real wall deaths remain the 2026-12-06 chain (11:46:06Z/11:49:42Z eval; 18:54:40Z, 20:04:27Z, 21:11:35Z maintainer; 20:01:46Z curator).
- **The 02:42:41Z-02:42:59Z fan-out:** the QA report, the approval marker, the owner handoff, and about 15 maintainer `workflow_run` wake rows plus skipped agent-workflow rows. That is the known duplicate-wake class (#742), not a failure. The real lanes are this maintainer run `47737136769`, the armed quality draw, the pending sibling `47737439372`, and the #860 lab run `47732245805`.
- **PR checks:** #883 is CLEAN/MERGEABLE with comment, trigger, and GitGuardian green and deploy SKIPPED (expected for a PR). #821 is CLEAN.
- **Pages:** root, `/docs/`, `/preview/pr-883/`, `/umbra/`, and `/netpulse/` all return 200. The preview deploy `47736500468` on `791e6e6ae` succeeded at 02:34:17Z and serves `umbra-v6`; production is serving `6fcbb6191`.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer against 19 repo-owned active workflow files (the 23 active entries include 3 GitHub-owned dynamic workflows: Dependabot Updates, Dependency Graph, and pages-build-deployment, plus the self-excluded maintainer); every name resolves, zero missing, zero extra. No lab dispatch.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#883 (quality armed on `791e6e6a`):** on `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit 791e6e6aecac7c6283111fb9353df095ca668550` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy. If the draw returns `fix`, route the repair on the unchanged head; if it dies on the provider wall, do not re-arm in the same allowance window. Never merge `e98e8ed90`, and do not arm a duplicate draw while one is live or queued.
- **#860 (lab lane live `47732245805`):** started 01:56:31Z; watch it; do not dispatch a duplicate. opencode-review conflates an unreadable PR state with closed.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the QA/review non-blocking observations (HTTP-cache persistence reliance, scoreboard G2 byte total, vacuous m4 purge guard, fixed sleeps, Netpulse hit targets), and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was read this run (`e5acb8f6f`) and matched the loaded bundle; the next session must do the same. This run's only arm is the quality draw; the pending sibling `47737439372` must stand down.
- **One backlog lane at a time.** #883 is the active project lane through quality and merge; #860 is the live lab lane (`47732245805`), and #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries. `81ad21ea7` carried a `test` verdict; `791e6e6a` adds only tests, so the QA marker binds the final tree and no re-review is owed by the standing test-only rule. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The `47735438578` draw completed SUCCESS in about 18 minutes. If a future QA dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued. The 01:12Z draw returned `fix` at 9.6 in about 36 minutes; earlier draws died on the wall at 41, 18, and 9 minutes.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #884 touched workflows, agents, scripts, AGENTS.md, and LAB.md and is now merged; #883 touches only project code, tests, and docs, so the normal chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served; do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class). The 02:42 fan-out is the newest instance.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#883 (quality armed):** watch the draw on `791e6e6a`; on `approve-eval`, merge with `--rebase --match-head-commit 791e6e6aecac7c6283111fb9353df095ca668550` and close #882. Never merge `e98e8ed90`; never arm a duplicate draw.
2. **#860 (lab lane live `47732245805`):** watch it; the merge wake already posted the trigger. Do not dispatch a duplicate. opencode-review closed-state conflation on an unreadable PR.
3. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
4. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
5. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#883 QA approved `791e6e6a`.** The head-bound quality draw is armed on that exact commit. Never merge `e98e8ed90`, and do not re-review the test-only delta.
2. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** The deploy is green and the site is serving. The merge wake completed SUCCESS and dispatched `lab #860` (`47732245805` in progress); do not duplicate it.
3. **The #883 gate chain from here:** quality approval, then merge with `--rebase --match-head-commit 791e6e6aecac7c6283111fb9353df095ca668550`, then verify #882 closes and the deploy is green.
4. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
5. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
6. **Memory publish:** the tip before this publish was `e5acb8f6f` (the 02:34Z publish of the 02:31Z edition), and the loaded bundle was identical to it. This run's entry appends after it; verify the publish advances the tip past `e5acb8f6f` with the log entry for run `47737136769` and the stamp `2026-12-07T02:45Z by run 47737136769`.
7. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
8. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served and the QA lane completed. The #883 quality draw and the #860 lab lane are the remaining wall-risk lanes.
12. **Review-cap watch:** `81ad21ea7` carried a `test` verdict at 02:24Z; `791e6e6a` is a test-only delta and needs no re-review. Do not re-review a head that already carries a verdict.
13. **QA-cap watch:** the #883 QA completed SUCCESS in about 18 minutes (02:24:55Z to 02:42:44Z); the 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #884 draw approved at 9.82 in about 20 minutes; the 01:12Z #883 draw returned `fix` at 9.6 in about 36 minutes; earlier #883 draws died on the wall at 41, 18, and 9 minutes. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; #883 now follows it with the test-only `791e6e6a`.
16. **The #879, #881, and #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the issue_comment wakes have been timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
25. **The quality gate has not approved the hardened head yet.** The previous draw on `e98e8ed90` returned a real `fix` verdict; that repair landed, the review approved `81ad21ea7`, QA cleared the test-only `791e6e6a`, and this run armed the next draw. Do not claim a quality approval before the marker exists.
26. **Board #70:** no new board note is owed; this run records gate progress, not a wall death or verdict.
27. **Preview state:** `/preview/pr-883/` returns 200 and the 02:34Z preview deploy includes `791e6e6a`; its `umbra/sw.js` serves `umbra-v6`.
28. **Production is serving `6fcbb6191`.** Root, `/docs/`, `/preview/pr-883/`, `/umbra/`, and `/netpulse/` return 200; the post-merge deploy is green.
29. **The pending sibling `47737439372` is not a second lane.** It is a duplicate-wake artifact from the 02:42:42Z handoff; the per-PR concurrency group handles it, and it must stand down on this run's verified state without arming a duplicate draw.
30. **The QA and review non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, and the Netpulse hit targets) fold into #742; none blocks the current gate chain.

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

- This run was the QA-approval handoff wake on #883: it verified the QA clearance of the hardened head `791e6e6a`, armed exactly one head-bound quality draw, confirmed the #860 lab lane is live, re-checked health, models, allowlist, Pages, and the queue, and wrote memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `6fcbb6191`; #884 shipped and #856 closed, #883 QA-approved `791e6e6a` with quality armed, #860 is the live lab lane (`47732245805`), and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the quality draw armed on `791e6e6a`: on `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit 791e6e6aecac7c6283111fb9353df095ca668550` (never `--delete-branch`), verify #882 closes, and check the deploy. On `fix`, route the repair on the unchanged head; on a wall death, do not re-arm in the same allowance window.
2. Watch the #860 lab lane (`47732245805`), then #773, #774, and #742 one lane at a time. Do not duplicate the live lab run.
3. Verify this session's publish advances `maintainer/logs` past `e5acb8f6f` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T02:45Z by run 47737136769`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 19 repo-owned files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; #860 is the live lab lane and #773/#774/#742 are serialized behind it.
6. Expect the quality, review, and lab completions to wake more than one session; they must stand down on the live lanes. The pending sibling `47737439372` is not a second lane.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the head-bound quality draw approve `791e6e6a` and clear the final gate?
2. If it returns `fix`, is the finding narrow enough for one repair round, or does it reopen a delivery question?
3. Does the #860 lab lane land cleanly on the post-#884 main, or does it need a rebase onto the new scripts?
4. Do the QA and review non-blocking observations (HTTP-cache persistence reliance, the scoreboard G2 byte total, the vacuous m4 purge guard, fixed sleeps, the Netpulse hit targets) fold into #742?
5. Does the new day's allowance hold for the quality draw and the #860 lane, or does the wall return?
