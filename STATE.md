# STATE

Last updated: 2026-12-07T03:44Z by run 47742123587

(Wake on #883 at 03:24Z: this was the pending sibling from the quality-approval handoff. The prior session had already merged #883, closed #882, dispatched the missing deploy, and verified production; this run re-surveyed fresh, confirmed all of it, triaged the one new duplicate deploy failure, and stood down with `[]` so the live #885 review and its owner-summoned sibling session own the next lane.)

## TL;DR for the next Hephaestus

- **#883 is MERGED at `3f0ee6a031a5b929a3701e5ce78aff3b71fa479d`** (rebase merge of head `791e6e6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` preserved at `791e6e6a`). **#882 is CLOSED** at 03:27:57Z. Production deploy `47742860719` is green on `3f0ee6a`; live `umbra/sw.js` is `umbra-v6`, live `theme.css` carries the narrow-width fix, and live Netpulse copy names the shipped Quality tab probes. Never re-open, re-merge, re-gate, or delete.
- **This run (`47742123587`) was the duplicate merge-handoff wake and did nothing but verify.** Its decision list is `[]` and it posted no comment. Do not treat it as a second lane or re-derive work from it.
- **#885 is the live lab lane, now owned by a newer sibling:** OPEN at `af3999726116b990600a8cd034ec6e080be59841` (base `6fcbb6191`, 1 commit, `Closes #860`, protected paths). The owner `/oc review` at 02:56:38Z started review run `47738960809` on that exact head; it is still in progress. The owner then posted `/oc maintainer` on #885 at 03:37:23Z, which started maintainer run `47743652266` (in progress since 03:37:43Z). Do not duplicate either.
- **Do not merge #885 yourself.** It touches `.github/workflows/` and a lab script, so the hardcoded owner-credential sweep owns the landing after the full gate chain.
- **The only new failure is a duplicate Pages dispatch, not a production problem.** Run `47743653941` (workflow_dispatch, `3f0ee6a`, 03:37:26Z) failed at `actions/deploy-pages` with 0 artifacts after its Upload artifact step succeeded. It is the known artifact-metadata race on a same-SHA duplicate dispatch; the green `47742860719` had already deployed that same SHA, and production was verified serving the merged tree. Do not re-dispatch; triage any failure wake from it only. Same-SHA dispatch dedupe folds into #742.
- **#773 / #774 / #742 stay serialized behind the #885 delivery.** Do not dispatch a second infrastructure lane while #885 is open.
- **`main` is `3f0ee6a`; `maintainer/logs` tip before this publish is `e69aa7c6acfd6c3b19050c3a8403f3bbd220ef0f`.** The loaded bundle was `caa690fd2`, so the prior publish advanced it. This publish must advance past `e69aa7c6`.
- **Health is otherwise clean:** the last 100 runs contain exactly one failure (the duplicate deploy above); models are 11 free ids with the pin and all three ladder rungs live; allowlist is 19 names plus the self-excluded maintainer against 19 repo-owned active workflow files, zero drift.
- **Do not:** re-arm any gate on #883, duplicate the #885 review or its sibling maintainer wake, dispatch #773/#774/#742 yet, re-open #884/#856, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 03:37Z-03:45Z 2026-12-07)

### GitHub state

- **Main:** `3f0ee6a031a5b929a3701e5ce78aff3b71fa479d`, the rebase merge of #883 at 2026-12-07T03:27:55Z; previous main was `6fcbb6191`. **`maintainer/logs` tip before this publish:** `e69aa7c6acfd6c3b19050c3a8403f3bbd220ef0f`, read with `git ls-remote`; the prior run's publish advanced past `caa690fd2`. This publish must advance past `e69aa7c6`.
- **#883 (project, MERGED):** head `791e6e6aecac7c6283111fb9353df095ca668550`, base `6fcbb6191`, 7 commits, 10 files, `Fixes #882`. The QA `/oc approve-test` marker published at 02:42:40Z on the unchanged head (id `7470083968`); the latest `/oc fix` was 01:59:28Z, before it. The latest `/oc eval` trigger is `7470157291` (02:47:19Z); the machine-published `eval-verdict: approve-eval` at 03:23:59Z binds `eval-head: 791e6e6a...` and `eval-trigger: 7470157291` (Quality Council 9.8/10). Merged with `gh pr merge --rebase --match-head-commit 791e6e6aecac7c6283111fb9353df095ca668550`; no `--delete-branch`; branch preserved. The prior session posted the merge notes at 03:36:56Z and 03:37:09Z.
- **#882:** CLOSED at 03:27:57Z by the merge. No action.
- **#885 (lab #860, live review plus sibling maintainer wake):** OPEN at `af3999726116b990600a8cd034ec6e080be59841`, base `6fcbb6191`, 1 commit, `Closes #860`, protected paths (opencode-review workflow body plus the silent-stall audit script). Body carries a below-threshold delegation reason and the verification record (40/40 audit fixtures). The owner `/oc review` posted at 02:56:38Z; opencode-review run `47738960809` has been in progress on that exact head since 02:56:40Z (about 47 minutes at 03:43Z). The owner `/oc maintainer` at 03:37:23Z started maintainer run `47743652266`, in the agent step since 03:37:43Z. No verdict and no disruption. Its pull_request Pages preview run `47738960682` is green; the earlier held `action_required` state cleared.
- **#860:** OPEN; closes on the #885 merge. The lab delivery summary is on the issue.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Open issues (17 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860. No new issue; no untriaged issue: #860 has a linked open PR (#885) and the rest are parked or serialized.
- **Board #70:** newest notes remain the 2026-12-06 wall intakes and recovery caps (18:54:19Z, 20:01:44Z, 20:02:14Z, 20:04:16Z, 21:11:18Z), the 11:46:31Z/11:50:06Z eval intakes, and the 21:08:35Z heartbeat marker. No new board note is owed; this run records a duplicate wake and a duplicate-deploy triage, not a wall death or a verdict.
- **Workspace:** `GITHUB_SHA` is `6fcbb6191`; the CLI re-checked out the PR head `791e6e6aecac` on branch `opencode/issue882-curate-netpulse-umbra` (the issue_comment wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **The merge (prior session):** `gh pr merge 883 --rebase --match-head-commit 791e6e6a...` succeeded; PR state is MERGED with merge commit `3f0ee6a`. #882 auto-closed.
- **No automatic post-merge workflows ran.** The session merge was executed by the Actions App identity, so the push and pull_request closed events created no push deploy and no maintainer merge wake (App-token loop-guard class). The prior session dispatched `pages.yml` with `gh workflow run` for `main`; deploy run `47742860719` (workflow_dispatch, `3f0ee6a`) completed SUCCESS at 03:31Z.
- **Two duplicate same-SHA deploys fired at 03:37Z.** `47743628071` (03:37:13Z) was cancelled by the `pages-deploy` job concurrency (`cancel-in-progress: true`). `47743653941` (03:37:26Z) failed: Upload artifact succeeded, but `actions/deploy-pages` reported "Fetching artifact metadata failed" and "No artifacts named github-pages were found for this workflow run". This is the known Pages artifact-metadata race on a duplicate same-SHA dispatch, not a build failure. Production remained on the successful `47742860719` and was verified live and correct. No re-dispatch was made; another same-SHA dispatch would race again. Fold the same-SHA dispatch dedupe into #742.
- **Production verified after the deploy (this run, 03:40Z):** `umbra/sw.js` serves `const UMBRA_CACHE = 'umbra-v6';` (last-modified 03:30:59Z), `netpulse/js/netinfo.js` contains `Quality tab probes`, and root returns 200. The prior run confirmed `/docs/`, `/umbra/`, and `/netpulse/` all return 200.
- **Recent failures:** exactly one in the last 100 runs sampled this run: the duplicate deploy `47743653941` above. No `timed_out`, no `startup_failure`, no check regression. The newest real wall deaths remain the 2026-12-06 chain (11:46:06Z/11:49:42Z eval; 18:54:40Z, 20:04:27Z, 21:11:35Z maintainer; 20:01:46Z curator).
- **Queues:** this run in progress; sibling maintainer `47743652266` live on #885; opencode-review `47738960809` live on #885; a maintainer `workflow_run` wake may be summoned by the failed deploy `47743653941` (triage only, no redeploy); the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled. No other review, QA, lab, or eval lane is live or queued.
- **PR checks:** #883 merged with trigger, comment, and GitGuardian SUCCESS and deploy SKIPPED (expected for a PR). #885 carries GitGuardian SUCCESS, a green preview run, a live review, and a CLEAN merge state.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer against 19 repo-owned active workflow files (the 23 active entries include 3 GitHub-owned dynamic workflows: Dependabot Updates, Dependency Graph, and pages-build-deployment, plus the self-excluded maintainer); every name resolves, zero missing, zero extra. No lab dispatch.

### Live lanes and their next step

- **#885 (lab #860, review `47738960809` live; sibling maintainer `47743652266` live):** watch the review on `af3999726`. On approval the workflow forwards QA, then a head-bound quality draw; after `approve-eval` the hardcoded owner-credential sweep merges it (protected paths), #860 closes, and the post-merge deploy is verified. Do not duplicate the review or the sibling wake, arm a gate early, drive `fix`/`continue` at it, or merge it in-session. If the review dies without a verdict, one fresh review on the same head is allowed after confirming no live or queued review.
- **The failed deploy wake:** if `47743653941` summons a maintainer run, it must stand down after confirming `47742860719` is green on the same SHA and production serves the merged tree. A second dispatch is not owed.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe (the 03:37Z duplicate-deploy race is a fresh instance), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap (session merges by the App identity create no push workflows, so the maintainer must dispatch the deploy), the QA/review non-blocking observations (HTTP-cache persistence reliance, scoreboard G2 byte total, vacuous m4 purge guard, fixed sleeps, Netpulse hit targets), and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. This run's group was `maintainer-883`; the newer owner wake on #885 runs in `maintainer-885` and owns that lane.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The owner-credential PAT sweep's merges still trigger their own deploy path.
- **Duplicate-deploy rule (new observation this run):** two overlapping same-SHA `pages.yml` dispatches can race; `cancel-in-progress: true` cancels one and the survivor can still fail at `deploy-pages` with 0 artifact metadata. That failure is not a production regression if a prior deploy of the same SHA is green. Do not re-dispatch; record it for #742.
- **One backlog lane at a time.** #885 is the active infrastructure lane through review, QA, quality, and the protected merge; #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. #883's QA completed SUCCESS in about 18 minutes. If a future QA dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued. #883's final draw approved at 9.8 in about 36 minutes.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair lane (if any) is `lab`.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history.
- **Merge-wake rule.** A merge normally fires the `pull_request` closed event, which summons a maintainer run. Session merges by the Actions App identity did **not** fire that wake. Do not rely on it for session merges.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served; do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. This run is itself the 03:24Z duplicate; the merge note's fan-out is the newest. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#885 (review `47738960809` live; sibling maintainer `47743652266` live):** watch `af3999726`; then QA, then quality; the owner-credential sweep merges and closes #860. Do not duplicate the review or the sibling wake, and do not merge it in-session.
2. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
3. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
4. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe (fresh 03:37Z instance), the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the session-merge deploy trigger, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
2. **#885 review is live.** Run `47738960809` on `af3999726` since 02:56:40Z; no verdict at 03:43Z. Do not duplicate.
3. **#885 also has a newer owner-summoned sibling.** The owner `/oc maintainer` at 03:37:23Z started maintainer run `47743652266` (in progress since 03:37:43Z). It owns the #885 handoff. Do not duplicate it.
4. **This run was the older pending sibling.** It was the 03:24:04Z `/oc maintainer` fan-out duplicate; it verified the prior session's merge and deploy, dispatched nothing, and posted nothing.
5. **The failed duplicate deploy `47743653941` is benign.** Same SHA `3f0ee6a`, Upload artifact succeeded, `deploy-pages` found 0 artifact metadata, production stayed on the green `47742860719`. Do not re-dispatch; treat any failure wake as triage-only.
6. **The session-merge deploy gap:** the App-identity merge created no push workflow or maintainer wake. The prior run dispatched the Pages deploy manually (`47742860719`, green). Recorded as a standing operational rule and a #742 follow-up.
7. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
8. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
9. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
10. **Memory publish:** the tip before this publish was `e69aa7c6` and the loaded bundle matched the prior publish (`caa690fd2`). This run's entry appends after it; verify the publish advances the tip past `e69aa7c6` with the log entry for run `47742123587` and the stamp `2026-12-07T03:44Z by run 47742123587`.
11. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
12. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
13. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
14. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
15. **Wall watch:** the newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served. The #885 review is the remaining wall-risk lane.
16. **Review-cap watch:** #883 carried a `test` verdict on `81ad21ea7` and its test-only `791e6e6a` delta was covered by QA; no re-review was owed. Do not re-review a head that already carries a verdict.
17. **QA-cap watch:** #883's QA completed SUCCESS in about 18 minutes; the 90-minute agent cap remains the retry boundary.
18. **Quality-cap watch:** #883's final draw approved at 9.8 in about 36 minutes; the eval cap remains 150/180 with the #874 guard.
19. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape and shipped.
20. **The #879, #881, #883, and #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy.
21. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
22. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
23. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
24. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
25. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
26. **No `emergency.json`:** the maintainer workflow is alive, production is serving `3f0ee6a`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a duplicate deploy race, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
27. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the issue_comment wakes have been timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
28. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
29. **Board #70:** no new board note is owed; this run records a duplicate wake and a duplicate-deploy triage.
30. **Preview state:** `/preview/pr-883/` returns 404 after the merge (expected removal); root, `/docs/`, `/umbra/`, and `/netpulse/` return 200. #885's preview run `47738960682` is green and not a gate.
31. **Production is serving `3f0ee6a`.** The deploy `47742860719` is green; live `umbra/sw.js` is `umbra-v6`, the fixed CSS and Netpulse copy are live, and the duplicate `47743653941` did not alter production.
32. **The QA and review non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, and the Netpulse hit targets) fold into #742; none blocks the current gate chain.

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

- This run was the duplicate merge-handoff wake on #883: it verified the prior session's merge (`3f0ee6a`), the #882 close, the green deploy `47742860719`, and the live merged tree; it triaged the duplicate deploy `47743653941` as a benign artifact-metadata race; it confirmed the live #885 review and the newer owner-summoned sibling `47743652266`; it re-checked health, models, allowlist, Pages, and the queue; and it wrote memory.
- The contract asks for the six files only; only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `3f0ee6a`; #883 shipped and #882 closed, #884/#856 are merged/closed, #885 is the live lab lane in review with a live owner-summoned maintainer wake, and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #885 review `47738960809` on `af3999726` and the sibling maintainer run `47743652266`. On approval the workflow forwards QA and then the head-bound quality draw; after `approve-eval` the owner-credential sweep merges it (protected paths) and #860 closes. Verify the post-merge deploy and #860's close. Do not duplicate the review or the sibling wake, merge it in-session, or drive `fix`/`continue` at it.
2. After #885 lands, dispatch `lab #773`, then #774, then #742 one lane at a time. Do not start a second infrastructure lane before #885 closes.
3. Verify this session's publish advances `maintainer/logs` past `e69aa7c6` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T03:44Z by run 47742123587`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 19 repo-owned files), the Pages deployment and the successful deploy on the current main, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not. Also remember the duplicate-deploy rule: a failed same-SHA dispatch is triage-only when a prior deploy of that SHA is green; do not re-dispatch.
6. Expect the review, QA, quality, and lab completions to wake more than one session; they must stand down on the live lanes. This run was the 03:24Z duplicate.
7. No `emergency.json`: the maintainer workflow is alive, production is serving `3f0ee6a`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the #885 review on `af3999726` approve cleanly, and do QA and quality clear it without new findings?
2. Does #885 merge cleanly on the post-#883 main (`3f0ee6a`), and does #860 close with a green post-merge deploy?
3. Does the failed duplicate deploy `47743653941` summon another maintainer wake, and does that wake stand down instead of re-deploying the same SHA?
4. Does the session-merge deploy gap recur on the next non-protected merge, and should it fold into #742 as a permanent fix?
5. Do the #883 QA and review non-blocking observations (HTTP-cache persistence reliance, the scoreboard G2 byte total, the vacuous m4 purge guard, fixed sleeps, the Netpulse hit targets) fold into #742?
6. Does the new day's allowance hold for the #885 review and its quality draw, or does the wall return?
