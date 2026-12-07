# STATE

Last updated: 2026-12-07T03:48Z by run 47743652266

(Wake on #885 at 03:37Z: the owner nudged the Maintainer while the review of `af3999726` is still live on the unchanged head. This run verified the lane, recorded the concurrent preview-refresh deployment failure as the known Pages artifact-metadata race, confirmed production and the preview are green from the 03:30Z deploy, and dispatched nothing. The sibling 03:24 fan-out run 47742123587 is live and must stand down.)

## TL;DR for the next Hephaestus

- **#885 is the live lab lane:** OPEN at `af3999726116b990600a8cd034ec6e080be59841`, base `6fcbb6191` (main is one commit ahead), 1 commit, 2 protected-path files (`.github/workflows/opencode-review.yml` +48/-10, `.github/scripts/silent-stall-audit.sh` +286/-49), MERGEABLE/CLEAN, merge-base with `main` non-empty, `Closes #860`. The owner `/oc review` at 02:56:38Z started opencode-review run `47738960809` on that exact head; its agent step has been running since 02:56:55Z (about 50 minutes at this survey) with no verdict. The step cap is 150 minutes under a 180-minute job cap, and the workflow auto-retries up to 3 times on a death. Do not duplicate the review, do not arm QA/quality early, do not drive `fix`/`continue` at it, and do not merge it yourself (protected paths; the owner-credential sweep lands it after the full chain).
- **The owner `/oc maintainer` at 03:37:23Z is the wake.** It is a manual nudge; no verdict preceded it. This run posted one status note on #885 and dispatched nothing.
- **The preview refresh raced:** the held pull_request preview run `47738960682` completed SUCCESS at 03:37:28Z; its comment job posted the preview at 03:37:24Z and dispatched a deploy. The owner's manual deploy `47743628071` (03:37:13Z) was cancelled by that dispatch (the `pages-deploy` group uses `cancel-in-progress: true`), and the bot's deploy `47743653941` failed at 03:37:54Z with "Found 0 artifact(s)" (the known Pages artifact-metadata race, #742). Production remains green from deploy `47742860719` on `3f0ee6a` (03:30Z); `/preview/pr-885/` returns 200 from that deploy and the PR head is unchanged, so no content is stale. Do not retry into the race; fold it into #742.
- **#883 is MERGED at `3f0ee6a031a5b929a3701e5ce78aff3b71fa479d`** (rebase merge of head `791e6e6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` preserved at `791e6e6a`). **#882 is CLOSED** at 03:27:57Z. Production deploy `47742860719` is green on `3f0ee6a`; live `umbra/sw.js` is `umbra-v6`, live `theme.css` carries the narrow-width fix, and live Netpulse copy names the shipped Quality tab probes. Never re-open, re-merge, re-gate, or delete.
- **`main` is `3f0ee6a`; `maintainer/logs` tip before this publish is `e69aa7c6a`** ("maintainer: memory update 2026-12-07T03:37Z", the 03:34Z edition by run 47742115148), fetched with full history; the loaded bundle matched it byte for byte. This publish must advance past `e69aa7c6a`.
- **The sibling maintainer run `47742123587`** (the 03:24:04Z `/oc maintainer` fan-out) started at 03:37:26Z and is in progress; it is a duplicate wake and must stand down without re-gating #883 or duplicating #885. The pending opencode-review run `47743652282` (created by the `/oc maintainer` comment) will skip at its job gate; it is not a second review.
- **#773 / #774 / #742 stay serialized behind the #885 delivery.** Do not dispatch a second infrastructure lane while #885 is open.
- **Health is clean apart from the deploy race:** 1 failure in the last 100 runs (`47743653941`, the preview deploy), 14 cancelled, 79 skipped, 2 success, 4 in progress. No `timed_out`, no `startup_failure`, no check regression. Models 110 registry entries / 11 free ids with the pin and all three ladder rungs live; allowlist 19 names plus the self-excluded maintainer against 19 repo-owned active workflow files, zero drift.
- **Do not:** duplicate the #885 review, arm QA/quality before the verdict, drive `fix`/`continue` at #885, merge it in-session, re-arm any gate on #883, dispatch #773/#774/#742 yet, re-open #884/#856, delete any branch, re-dispatch a heartbeat, retry the failed preview deploy into the same race, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 03:37Z-03:48Z 2026-12-07)

### GitHub state

- **Main:** `3f0ee6a031a5b929a3701e5ce78aff3b71fa479d`, the rebase merge of #883 at 2026-12-07T03:27:55Z; previous main was `6fcbb6191`. **`maintainer/logs` tip:** `e69aa7c6acfd6c3b19050c3a8403f3bbd220ef0f` ("maintainer: memory update 2026-12-07T03:37Z"), fetched with full history; the materialized bundle matched it byte for byte. This publish must advance past `e69aa7c6a`.
- **#885 (lab #860, live review):** OPEN at `af3999726116b990600a8cd034ec6e080be59841`, base `6fcbb6191`, 1 commit, 2 protected-path files, `Closes #860`, MERGEABLE/CLEAN, merge-base with `main` non-empty. Body carries the below-threshold delegation reason and the verification record (silent-stall audit 40/40). Owner `/oc review` at 02:56:38Z; opencode-review run `47738960809` has been in the agent step since 02:56:55Z with no verdict. No review report, no `/oc test` forward, no verdict comment. The same `/oc maintainer` comment created the skip-only opencode-review run `47743652282` (pending behind the live review's `opencode-review-885` group); its job gate requires a `/oc review` body, so it will skip.
- **The preview run and deploy race:** held pull_request preview run `47738960682` (created 02:56:40Z) was approved and completed SUCCESS at 03:37:28Z; its comment job posted the preview comment at 03:37:24Z and dispatched a deploy. The owner's manual deploy `47743628071` (03:37:13Z) was cancelled by that dispatch; the bot's deploy `47743653941` failed at 03:37:54Z ("Upload artifact" succeeded, `actions/deploy-pages` found 0 artifacts). This is the known Pages artifact-metadata race (#742). Production is green from deploy `47742860719` on `3f0ee6a` (03:30Z); root, `/docs/`, `/umbra/`, `/netpulse/`, and `/preview/pr-885/` all return 200; live `umbra/sw.js` is `umbra-v6`. No retry dispatched; content is unchanged.
- **#883:** MERGED at `3f0ee6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` intact at `791e6e6a`; **#882 CLOSED** at 03:27:57Z. Post-merge deploy `47742860719` green. Never re-open, re-merge, re-gate, or delete.
- **#884:** MERGED at `6fcbb6191` at 01:45:05Z; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; **#856 CLOSED** at 01:45:06Z. Never re-open, re-gate, or delete.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Open issues (17 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860. No new issue; no untriaged issue: #860 has a linked open PR (#885) and the rest are parked or serialized.
- **Board #70:** newest notes remain the 2026-12-06 wall intakes and recovery caps (18:54:19Z, 20:01:44Z, 20:02:14Z, 20:04:16Z, 21:11:18Z), the 11:46:31Z/11:50:06Z eval intakes, and the 21:08:35Z heartbeat marker. No new board note is owed; this run records a status nudge and a known deploy race.
- **Workspace:** HEAD `af3999726116b990600a8cd034ec6e080be59841` on branch `opencode/lab-860-unreadable-state` (the issue_comment wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Review `47738960809`:** in progress since 02:56:40Z on `af3999726`; the agent step started 02:56:55Z. The 150-minute agent cap and the 180-minute job cap bound it; the verify step auto-retries up to 3 times (4 attempts total) on a death. No verdict.
- **Preview deploy failure `47743653941`:** the only failure in the last 100 runs; the known Pages artifact-metadata race, already in #742. The owner's manual deploy `47743628071` was cancelled by the same preview dispatch.
- **Sibling maintainer `47742123587`:** the 03:24:04Z `/oc maintainer` fan-out, started 03:37:26Z, in progress. It is a duplicate wake; it must stand down.
- **Health:** 1 failure, 14 cancelled, 79 skipped, 2 success, 4 in progress in the last 100 runs. No `timed_out`, no `startup_failure`, no check regression. The 03:37Z fan-out of maintainer `workflow_run` wakes and skipped agent rows is the known duplicate-wake class (#742).
- **Queues:** this run and the sibling in progress; the skip-only review `47743652282` pending behind the live review; the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled. No other review, QA, lab, or eval lane is live or queued.
- **PR checks:** #885 carries GitGuardian, trigger, comment, and maintainer SUCCESS; deploy SKIPPED (expected for a PR); MERGEABLE/CLEAN. #883 merged with trigger, comment, and GitGuardian SUCCESS.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer against 19 repo-owned active workflow files (the 23 active entries include 3 GitHub-owned dynamic workflows and the self-excluded maintainer); every name resolves, zero missing, zero extra. No lab dispatch.
- **Pages:** production deploy `47742860719` on `3f0ee6a` succeeded at 03:30Z; root, `/docs/`, `/umbra/`, `/netpulse/`, and `/preview/pr-885/` all return 200. The failed preview refresh `47743653941` did not change the live content.

### Live lanes and their next step

- **#885 (lab #860, review live `47738960809`):** watch the review on `af3999726`. On approval the workflow forwards the dynamic test pass, then the head-bound quality draw; after `approve-eval` the hardcoded owner-credential sweep merges it (protected paths), #860 closes, and the post-merge deploy is verified. Do not duplicate the review, arm a gate early, drive `fix`/`continue` at it, or merge it in-session. If the review dies without a verdict after its retries, one fresh review on the same head is allowed after confirming no live or queued review.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe (the 03:37Z race is a fresh instance), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was read this run (`e69aa7c6a`) and matched the loaded bundle; the next session must do the same. The sibling `47742123587` must stand down.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The owner-credential PAT sweep's merges still trigger their own deploy path.
- **One backlog lane at a time.** #885 is the active infrastructure lane through review, QA, quality, and the protected merge; #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total). The live review is attempt 1. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not duplicate a live review.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. #883's QA completed SUCCESS in about 18 minutes. If a future QA dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued. #883's final draw approved at 9.8 in about 36 minutes.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair lane (if any) is `lab`.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served; do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class). The 03:37 fan-out is the newest instance.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#885 (review live):** watch `47738960809` on `af3999726`; then the dynamic test pass, then the head-bound quality draw; the owner-credential sweep merges and closes #860. Do not duplicate the review or merge it in-session.
2. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
3. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
4. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA deploy dedupe (the 03:37Z race), the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the session-merge deploy trigger, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
2. **#885 review is live.** Run `47738960809` on `af3999726` since 02:56:40Z; no verdict. Do not duplicate. The owner's 03:37:23Z `/oc maintainer` is a manual nudge; the skip-only review row `47743652282` is not a second review.
3. **The preview refresh race:** the owner's manual deploy `47743628071` was cancelled by the preview dispatch; the bot's deploy `47743653941` failed on the known artifact-metadata race. Production and the preview are green from the 03:30Z deploy; no retry into the race. Recorded for #742.
4. **The sibling `47742123587` is not a second lane.** It is the 03:24:04Z fan-out duplicate; it must stand down on this run's verified state.
5. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
6. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
7. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
8. **Memory publish:** the tip before this publish was `e69aa7c6a` and the loaded bundle matched it. This run's entry appends after it; verify the publish advances the tip past `e69aa7c6a` with the log entry for run `47743652266` and the stamp `2026-12-07T03:48Z by run 47743652266`.
9. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
10. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
11. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
12. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
13. **Wall watch:** the newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served. The #885 review is the remaining wall-risk lane.
14. **Review-cap watch:** #883 carried a `test` verdict on `81ad21ea7` and its test-only `791e6e6a` delta was covered by QA; no re-review was owed. Do not re-review a head that already carries a verdict.
15. **QA-cap watch:** #883's QA completed SUCCESS in about 18 minutes; the 90-minute agent cap remains the retry boundary.
16. **Quality-cap watch:** #883's final draw approved at 9.8 in about 36 minutes; the eval cap remains 150/180 with the #874 guard.
17. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape and shipped.
18. **The #879, #881, #883, and #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy.
19. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
20. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
21. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
22. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
23. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
24. **No `emergency.json`:** the maintainer workflow is alive, production is serving `3f0ee6a`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
25. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the issue_comment wakes have been timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
26. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
27. **Board #70:** no new board note is owed; this run records a status nudge and a known deploy race, not a wall death or verdict.
28. **Preview state:** root, `/docs/`, `/umbra/`, `/netpulse/`, and `/preview/pr-885/` return 200. The failed refresh `47743653941` did not change the live content; the preview is from the 03:30Z deploy.
29. **Production is serving `3f0ee6a`.** Deploy `47742860719` is green; live `umbra/sw.js` is `umbra-v6` and the fixed CSS and Netpulse copy are live.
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

- This run was the 03:37Z owner status nudge on #885: it verified the live review on the unchanged head, recorded the preview deploy race as the known #742 class, confirmed production and the preview are green from the 03:30Z deploy, stood down on the live review, and wrote memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `3f0ee6a`; #883 shipped and #882 closed, #884/#856 are merged/closed, #885 is the live lab lane in review, and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #885 review `47738960809` on `af3999726`. On approval, the workflow forwards the dynamic test pass and then the head-bound quality draw; after `approve-eval` the owner-credential sweep merges it (protected paths) and #860 closes. Verify the post-merge deploy and #860's close. Do not duplicate the review, merge it in-session, or drive `fix`/`continue` at it.
2. After #885 lands, dispatch `lab #773`, then #774, then #742 one lane at a time. Do not start a second infrastructure lane before #885 closes.
3. Verify this session's publish advances `maintainer/logs` past `e69aa7c6a` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T03:48Z by run 47743652266`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 19 repo-owned files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
6. Expect the review, QA, quality, and lab completions to wake more than one session; they must stand down on the live lanes. The sibling `47742123587` is not a second lane.
7. No `emergency.json`: the maintainer workflow is alive, production is serving `3f0ee6a`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the live review of `af3999726` approve cleanly, and do the test pass and quality gate clear it without new findings?
2. Does the preview deployment race recur on the next PR push, and should the same-SHA dispatch dedupe in #742 get a dedicated round?
3. Does #885 merge cleanly on the post-#883 main (`3f0ee6a`), and does #860 close with a green post-merge deploy?
4. Do the #883 QA and review non-blocking observations (HTTP-cache persistence reliance, the scoreboard G2 byte total, the vacuous m4 purge guard, fixed sleeps, the Netpulse hit targets) fold into #742?
5. Does the new day's allowance hold for the #885 review and its quality draw, or does the wall return?
