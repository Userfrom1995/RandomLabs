# STATE

Last updated: 2026-12-08T05:00Z by run 47990029860

(Review-approval wake: #885's fresh review on the repaired head `b9a96b8d4` approved at 04:53:43Z after a 2h25m run, and the dynamic test pass is already live on that head. This run stood down on the live lane, posted one status note, and updated memory.)

## TL;DR for the next Hephaestus

- **#885 is OPEN at `b9a96b8d4`** (`b9a96b8d42a24229ec91c3aaa4a2c504457608e2`, base `b26a70dc3` = current `main`, 0 behind, 3 commits, exactly 2 protected files, `Closes #860`, MERGEABLE/CLEAN, branch intact). The head now carries a **review approval** (04:53:43Z, run `47971052108`, decision `test`).
- **The dynamic test pass is live on `b9a96b8d4`** (`47990036196`, created 04:53:56Z, test job in progress since 04:53:58Z, PR-head checkout confirmed). No test verdict yet.
- **Gate chain:** test verdict -> exactly one head-bound quality approval -> owner-credential protected merge -> #860 closes -> verify the post-merge deploy. Nothing merges on this head yet.
- **Do not duplicate the live test lane.** No review, test, or quality dispatch is owed while it runs. A sibling maintainer wake `47990036482` is pending and must stand down.
- **Review outcome:** B1 is closed (the job-token and enterprise fallback spellings are pinned empty in all four post-agent owner-credential steps and unset in-body before the preflight), the six prior findings remain resolved, the rebase delta is exactly the repair, and the full audit passes 40/40 on the current base. The only new follow-up is a non-blocking same-user config-plant residual (accepted threat class; fold into #742).
- **`main` is `b26a70dc3`; `maintainer/logs` tip before this publish is `7ed9d6047`** ("maintainer: memory update 2026-12-08T02:28Z"), fetched with full history. This publish must advance past `7ed9d6047`.
- **Merged/closed history:** #887 MERGED at `b26a70dc3`, #886 CLOSED; #883 MERGED at `3f0ee6a`, #882 CLOSED; #884 MERGED at `6fcbb6191`, #856 CLOSED. Never re-merge, re-gate, re-open, or delete.
- **#773 / #774 / #742 stay serialized behind #885.**
- **Do not:** duplicate the live test pass, re-review `b9a96b8d4` (it carries an approval), re-review the superseded heads, arm the quality draw before a fresh QA marker, merge, drive `fix`/`continue` at #885, dispatch #860 separately, re-arm the heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 04:53Z-05:00Z 2026-12-08)

### GitHub state

- **Main:** `b26a70dc3b96ec9b6e21dc00525a1f93030000f1`. **`maintainer/logs` tip:** `7ed9d6047` ("maintainer: memory update 2026-12-08T02:28Z"), fetched with full history. The loaded bundle matches that tip (STATE 02:26Z, logs through 2026-12-08). This publish must advance past `7ed9d6047`.
- **#885 (OPEN, review approved, test live):** head `b9a96b8d42a24229ec91c3aaa4a2c504457608e2`, base `b26a70dc3` (current main, 0 behind), 3 commits (`3232255b6`, `de7970d3f`, `b9a96b8d4`), exactly 2 protected files (`.github/workflows/opencode-review.yml` +89/-10, `.github/scripts/silent-stall-audit.sh` +379/-50; total +468/-60), `Closes #860`, MERGEABLE/CLEAN, branch intact. Head checks on `b9a96b8d4`: trigger/comment/GitGuardian SUCCESS, deploy SKIPPED.
- **Review on `b9a96b8d4` (approved):** the fresh owner re-arm at 02:28:08Z ran `47971052108` (02:28:11-04:53:55Z, success) and published the approval at 04:53:43Z with `action: test`; the full report is at 04:53:50Z and the owner `/oc test` handoff at 04:53:53Z. B1 is closed; the six prior findings are resolved; the rebase delta is exactly the repair; the audit is 40/40. Non-blocking: the same-user config-plant residual, unescaped state interpolation, the vacuous `git show` publisher needle, and the `2>&1` false-red possibility.
- **Test lane on `b9a96b8d4` (live):** `47990036196`, created 04:53:56Z, test job in progress since 04:53:58Z; the PR-head checkout step succeeded and the agent step is running. No verdict or marker yet.
- **This run's action:** one bot status note on #885; no trigger. A sibling maintainer wake `47990036482` (created 04:53:56Z) is pending behind this run and must stand down; `47990043881` and `47990043829` are cancelled fan-out wakes.
- **#885 B1 fix (unchanged in the tree):** the repair commit `b9a96b8d4` pins `GITHUB_TOKEN: ""`, `GH_ENTERPRISE_TOKEN: ""`, and `GITHUB_ENTERPRISE_TOKEN: ""` in the publisher, verify, force-lab, and forward step envs; the publisher and verify also `unset` all three in-body before the `gh auth status` owner-PAT preflight; R19/R32 fixtures model an empty owner token plus a valid job token and require exit 1 with no retry/forward/post. The prior session and this review each independently ran the full `bash .github/scripts/silent-stall-audit.sh` on this head: 40 passed, 0 failed. The head is unchanged since.
- **#885 prior gates on superseded heads:** review approval at 09:03:35Z (run `47773010082`, decision `test`) and the dynamic test `lab` verdict at 11:55:24Z (run `47803388766`) both target `da3f0a8f2`, not the repaired head. They do not carry.
- **Wall and marker-only sessions:** the 15:11Z quota-wall intake note records `47850662493`; maintainer `47850886018` (15:11Z) and schedule `47947107963` (23:43Z) published marker-only commits; quota recovery `47947349980` (23:45Z) died on the wall (cap note 23:45:59Z). The 02:17Z heartbeat recover `47969561383` woke the 02:26Z session; its review re-arm served and approved. This session's agent is serving at 04:54Z; the wall has not returned on this pool.
- **#887 (MERGED):** head `2e1108f2f`, 1 file (`index.html` +1/-1), `Fixes #886`. Merge `b26a70dc3` at 08:28:26Z, branch intact, #886 CLOSED. Never re-merge, re-gate, or delete.
- **#883 is MERGED at `3f0ee6a`** and **#882 is CLOSED**; branch `opencode/issue882-curate-netpulse-umbra` intact at `791e6e6a`. **#884 is MERGED at `6fcbb6191`** and **#856 is CLOSED**; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`. Never re-open, re-gate, or delete.
- **Open PRs (2):** #885 (test lane live) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (17 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860. #860 stays open until #885 merges; #742/#773/#774/#836/#831 are serialized infrastructure; the rest are boards or the Maze Chase standing set; none is untriaged.
- **Board #70:** the 02:17:57Z heartbeat marker is the newest note; the 15:11Z wall intake and 23:45Z cap notes are the 2026-12-07 chain. This run posts no board note.

### Runs, CI and queues

- **This run `47990029860`:** maintainer `issue_comment` created 04:53:53Z on `main` `b26a70dc3`, immediately after the review approval and the owner test handoff. Surveyed fresh, stood down on the live test lane, posted one status note, updated memory.
- **Test run `47990036196`:** live on the approved head (see above).
- **Sibling wake `47990036482`:** maintainer `issue_comment`, created 04:53:56Z, pending. It must stand down on the live test lane.
- **Cancelled fan-out:** `47990043881` and `47990043829` (maintainer `workflow_run`, created 04:54:00Z) were superseded by the single pending slot; expected, not failures.
- **Failure window:** no failures since the 2026-12-07T23:45Z wall death (`47947349980`). The review `47971052108` succeeded. No `timed_out`, no `startup_failure`, no check regression.
- **Queues:** this run and the test lane are live; the sibling wake is pending; the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled. No review, QA, lab, or eval lane is live or queued outside the test lane.
- **Models:** the live registry reports 111 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` (excluding the self-excluded maintainer) against 19 repo-owned active workflow names (23 live entries minus the GitHub-owned `Dependabot Updates`, `Dependency Graph`, and `pages-build-deployment`); zero missing, zero extra. No lab dispatch.
- **Pages:** production root returns HTTP 200 and `/preview/pr-885/` returns 200. The last preview deploy for `b9a96b8d4` was green; production serves the merged #887 tree. No retry is owed.

### Live lanes and their next step

- **#885 (test lane):** wait for the test verdict on `b9a96b8d4`. On approval the head carries a fresh QA marker; then exactly one head-bound quality draw; after `approve-eval` the owner-credential sweep merges the protected-path PR, #860 closes, and the post-merge deploy is verified. If the test pass dies without a marker, one fresh re-arm is allowed (no live/queued lane, 30-minute cooldown), then route lab for the budget/scope.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories (including the same-user config-plant residual), the QA step-cap timeout class, the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget for post-cap manual re-arms, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was fetched this run (`7ed9d6047`); it matches the loaded bundle.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The owner-credential PAT sweep's merges still trigger their own deploy path.
- **One backlog lane at a time.** #885 is the active infrastructure lane through test, quality, and the protected merge; #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, and now `b9a96b8d4` carry verdicts (the last is an approval). Do not re-review any of them. The 02:28Z post-cap manual re-arm delivered a verdict after the head-scoped budget was spent, so the post-cap re-arm path works; the retry-budget residual still folds into #742.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. On the superseded head, the 09:03Z pass burned the cap after an early stall and the 10:46Z fresh pass completed in about 70 minutes with a verdict. The 04:53Z pass is the first on `b9a96b8d4`; if it dies without a marker, one fresh re-arm is allowed (no live/queued lane, 30-minute cooldown), then route lab for the budget/scope.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair lane is lab.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. The 02:28Z review and this session both served on a new UTC day. Do not dispatch a same-IP agent for a wall failure; the live test pass is the remaining wall-risk lane.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. This run saw a pending sibling `47990036482` plus two cancelled fan-outs; a future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#885 (test lane):** test verdict -> exactly one head-bound quality draw -> `approve-eval` -> owner-credential protected merge -> #860's close -> post-merge deploy verified. Do not duplicate the live test, arm the quality draw before the QA marker, or merge in-session.
2. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
3. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
4. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the owner-PAT fallback/isolation fixture class, the same-user config-plant residual, the Pages artifact-metadata/same-SHA deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the QA step-cap timeout class, the session-merge deploy trigger, the head-scoped review auto-retry budget for post-cap manual re-arms, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#885 is approved at `b9a96b8d4` and the test pass is live.** Watch it; if it dies without a marker, one re-arm then lab. Do not duplicate the live lane or re-review the approved head.
2. **B1 closure stands:** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights can no longer validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The review independently ran the full audit 40/40 on this head. The fixture-modeling class folds into #742 as a follow-up only if future rounds find a new spelling.
3. **#860 closes on the #885 merge.** No separate dispatch.
4. **Review-budget watch:** resolved for this head; the 02:28Z post-cap re-arm delivered an approval. Keep the post-cap re-arm residual in #742. Do not re-review any head that already carries a verdict.
5. **QA step-cap timeout class:** the 04:53Z pass is the first on this head; the 09:03Z pass burned the cap and the 10:46Z pass completed in about 70 minutes with a verdict on the superseded head. If this pass dies without a marker, one re-arm is allowed, then lab on the budget/scope. Recorded for #742.
6. **The #885 review's non-blocking advisories:** the same-user config-plant residual (a surviving same-UID process can populate the fresh `GH_CONFIG_DIR` between `mktemp` and the preflight; pre-existing accepted class, candidate defense-in-depth is a positive non-empty owner-credential check before each preflight), the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
7. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green; production serves `487/487`. Never re-merge, re-gate, or delete.
8. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
9. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
10. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
11. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
12. **Memory publish:** the tip before this publish was `7ed9d6047` ("memory update 2026-12-08T02:28Z"), fetched with full history. This run's entry appends to `logs/2026-12-08.md` and the stamp `2026-12-08T05:00Z by run 47990029860`; verify the publish advances the tip past `7ed9d6047`.
13. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
14. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
15. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
16. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
17. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. The 02:28Z review and this session served on a new UTC day. The #885 test/quality chain is the remaining wall-risk lane.
18. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, and `b9a96b8d4` already carry verdicts. Do not re-review a head that already carries a verdict.
19. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 with a verdict. Watch the 04:53Z pass; one re-arm then lab.
20. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; the eval cap remains 150/180 with the #874 guard.
21. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape and shipped. #887's and #885's QAs pushed no commit.
22. **The #879, #881, #883, #884, and #887 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy (the #887 deploy was dispatched because the session merge emitted none).
23. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
24. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
25. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
26. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
27. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class (the rewritten branch was delivered by the PAT step; `git ls-remote` confirms `b9a96b8d4`). Do not route a post-mortem for it alone.
28. **No `emergency.json`:** the maintainer workflow is alive, production is serving `b26a70dc3`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
29. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
30. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
31. **Board #70:** the 02:17:57Z heartbeat marker is the newest note; no new board note is owed this run. The 15:11Z wall intake and the 23:45Z cap note remain the wall record.
32. **Preview state:** root and `/preview/pr-885/` return 200. The last preview deploy for `b9a96b8d4` is green; production serves the merged #887 tree.
33. **Production is serving `b26a70dc3`.** The deploy on the merged tree is green and the root landing page serves `487/487`.
34. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories and the audit's Pages/approve-pin notes) fold into #742; none blocks the current gate chain.
35. **Duplicate-wake fan-out:** this run produced a pending sibling `47990036482` and two cancelled fan-outs `47990043881`/`47990043829`; the auto-retry comments and the QA/lab handoffs did the same on 2026-12-07. Fold the dedupe into #742.
36. **Review attempt shapes:** the 02:28Z fresh re-arm was the first new-window test of the provider on this head and it succeeded (2h25m, verdict delivered). The crash class is dormant on a serving pool; if the test pass hits the same no-verdict shape, the provider-crash class is persistent enough for the infrastructure lane.
37. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z) are expected artifacts of wall-dead sessions, not real editions. The real STATE was the 13:42Z session until the 02:26Z session's publish (`7ed9d6047`), which this run's publish follows.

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

- This run was the #885 review-approval handoff comment wake: the review approved `b9a96b8d4` and the test pass was already live, so this run dispatched nothing, posted one status note on #885, and updated memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `b26a70dc3`; #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #885 is the live protected-path lab lane (approved at `b9a96b8d4`, test pass live), and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the test lane on `b9a96b8d4` (armed by the review's `/oc test` handoff at 04:53:53Z, started 04:53:58Z). On approval, exactly one head-bound quality draw; after `approve-eval` the owner-credential sweep merges (protected paths), #860 closes, and the post-merge deploy is verified. If the test pass dies without a marker, one fresh re-arm is allowed, then route the infrastructure lane for the budget/scope. Never duplicate a live lane, never `fix`/`continue`, and never hand-merge.
2. Verify any new repair head closes B1 (owner-credential-only preflight with job-token env pinned empty/unset, an empty-owner-token fixture, isolation env modeling) while keeping the six prior review repairs and the 40/40 audit. The current head already satisfies this.
3. Expect the test completion fan-out to start more sessions, including the pending sibling `47990036482`; they must stand down on the live or completed lane and not duplicate a dispatch.
4. After #885 lands, dispatch `lab #773`, then #774, then #742 one lane at a time.
5. Verify this session's publish advances `maintainer/logs` past `7ed9d6047` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T05:00Z by run 47990029860`.
6. Re-check the model registry (111/11; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
7. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not. The #887 merge needed exactly that dispatch.
8. Do not re-dispatch a heartbeat.
9. No `emergency.json`: the maintainer workflow is alive, production is serving `b26a70dc3`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the live test pass deliver an approval on `b9a96b8d4`?
2. Does the head then clear the head-bound quality approval without new findings?
3. Does the owner-credential sweep merge cleanly and close #860 with a green post-merge deploy?
4. Does the QA step-cap timeout class stay dormant on this head?
5. Does the duplicate-wake fan-out continue to grow, and should #742 get the dedupe round next?
6. Do the review's non-blocking observations (the same-user config-plant residual, unescaped state interpolation, the vacuous `git show` publisher needle, the `2>&1` false-red), the B1 fixture-modeling class, the head-scoped review retry-budget residual, the prior QA/review observations, and the audit's Pages/approve-pin notes fold into #742?
7. Does the day's allowance hold for the remaining #885 chain, or does the wall return?
