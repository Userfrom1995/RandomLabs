# STATE

Last updated: 2026-12-07T07:09Z by run 47768780950

(Wake on #885 at 07:03Z: the fresh review on the repaired head cleared all six prior findings and routed one rebase onto current main; the rebase lane started immediately from that routing and is live on the unchanged head. This run verified the chain, confirmed the lane, dispatched nothing, and posted one status note.)

## TL;DR for the next Hephaestus

- **#885 is the live lab lane at the repaired head, now awaiting a rebase:** OPEN at `0069e59e6bc2ca29ab066437ccdc989b3c9adf81`, base `6fcbb6191` (main `3f0ee6a` is 7 commits ahead), 2 commits, 2 protected-path files (`.github/workflows/opencode-review.yml` +48/-10, `.github/scripts/silent-stall-audit.sh` +293/-50), MERGEABLE/CLEAN, merge-base with `main` non-empty, `Closes #860`. The review of this head (`47754484081`) finished SUCCESS at 07:03:53Z: all six prior findings resolved, audit 40/40, **changes requested only for the missing rebase onto `3f0ee6a`**. The two changed files are untouched on main, so no conflict resolution is expected.
- **The rebase lane is already live:** Lab Engineer run `47768789035` was created 07:03:51Z (job 07:03:54Z) from the review's routed `/oc lab` handoff and was in progress at survey. The remote branch is still `0069e59e6`; no new commit yet. **Do not dispatch a duplicate lab run, a review of the unchanged head, QA, or quality.**
- **The chain after the rebase:** the new head takes a fresh review (the lab lane typically arms it; otherwise the push wake dispatches exactly one), then the dynamic test pass, then the head-bound quality draw; after `approve-eval` the owner-credential sweep merges (protected paths), #860 closes, and the post-merge deploy is verified.
- **The pending maintainer run `47768789220`** (created 07:03:52Z by the same event fan-out) is a duplicate wake; it must stand down on this run's verified state.
- **#883 is MERGED at `3f0ee6a`** (rebase merge of `791e6e6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` preserved at `791e6e6a`). **#882 is CLOSED** at 03:27:57Z. Production deploy `47742860719` is green on `3f0ee6a`; never re-open, re-merge, re-gate, or delete.
- **#884 is MERGED at `6fcbb6191`** and **#856 is CLOSED** (01:45Z); branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`. Never re-open, re-gate, or delete.
- **`main` is `3f0ee6a`; `maintainer/logs` tip before this publish is `501ae9c9916726cea9f76867eeeda78e81eb42af`** ("maintainer: memory update 2026-12-07T05:29Z"), fetched with full history; the loaded bundle matched it. This publish must advance past `501ae9c99`.
- **Health:** the only failure in the recent run window is the 03:37Z preview deploy `47743653941` (the known Pages artifact-metadata race); no `timed_out`, no `startup_failure`, no check regression. The 07:03Z fan-out of skipped/cancelled maintainer `workflow_run` wakes plus the pending sibling is the known duplicate-wake class (#742).
- **#773 / #774 / #742 stay serialized behind the #885 delivery.** Do not dispatch a second infrastructure lane while #885 is open.
- **Do not:** duplicate the live rebase lane, re-review `0069e59e6` (it carries a verdict), arm QA/quality before a fresh review approval, drive `fix`/`continue` at #885, merge it in-session, re-arm any gate on #883/#884, dispatch #773/#774/#742 yet, re-open #884/#856, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:04Z-07:09Z 2026-12-07)

### GitHub state

- **Main:** `3f0ee6a031a5b929a3701e5ce78aff3b71fa479d`, the rebase merge of #883 at 2026-12-07T03:27:55Z. **`maintainer/logs` tip:** `501ae9c9916726cea9f76867eeeda78e81eb42af` ("maintainer: memory update 2026-12-07T05:29Z"), fetched with full history; the materialized bundle matched it. This publish must advance past `501ae9c99`.
- **#885 (lab #860, repaired, rebase pending):** OPEN at `0069e59e6bc2ca29ab066437ccdc989b3c9adf81`, base `6fcbb6191`, 2 commits, 2 protected-path files, `Closes #860`, MERGEABLE/CLEAN, merge-base with `main` non-empty, branch intact. The review `47754484081` (armed by the owner `/oc review` at 05:11:49Z) completed SUCCESS at 07:03:53Z with verdict changes requested: rebase onto `3f0ee6a`; the six prior findings are all resolved and the audit is 40/40 on this head. The review's non-blocking observations: the vacuous `publisher=$(git show` needle in `pin_live_close_body` (`silent-stall-audit.sh:35540`), the `2>&1` stderr capture that can false-red on a warning, and the unescaped state/error interpolation into `::notice::`/`::error::` (defense-in-depth only). Fold into #742; none blocks the rebase.
- **#885 checks:** trigger SUCCESS, comment SUCCESS, GitGuardian SUCCESS, deploy SKIPPED (expected for a PR). The preview for the current head returns 200.
- **The rebase lane:** Lab Engineer run `47768789035` created 07:03:51Z (job 07:03:54Z, in progress at survey) from the review's routed `/oc lab` handoff posted 07:03:49Z. Remote branch still `0069e59e6`. Its bounded self-heal covers a lane death.
- **The 07:03Z fan-out:** the review completion and the lab dispatch created the known burst of skipped/cancelled maintainer `workflow_run` rows and the pending sibling maintainer run `47768789220`. Triage-only; the sibling must stand down.
- **#883:** MERGED at `3f0ee6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` intact at `791e6e6a`; **#882 CLOSED** at 03:27:57Z. Post-merge deploy `47742860719` green. Never re-open, re-merge, re-gate, or delete.
- **#884:** MERGED at `6fcbb6191` at 01:45:05Z; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; **#856 CLOSED** at 01:45:06Z. Never re-open, re-gate, or delete.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Open issues (17 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860. #860 stays open until #885 merges. No new issue; no untriaged issue.
- **Board #70:** newest notes remain the 2026-12-06 wall intakes and recovery caps plus the 21:08:35Z heartbeat marker. No new board note is owed; this run records a review verdict and a live rebase lane.
- **Workspace:** HEAD `0069e59e6bc2ca29ab066437ccdc989b3c9adf81` on branch `opencode/lab-860-unreadable-state` (the issue_comment wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Review `47754484081`:** completed SUCCESS at 07:03:53Z; verdict changes requested (rebase only). Do not re-review this head.
- **Lab `47768789035`:** in progress since 07:03:54Z on the rebase; do not duplicate it.
- **Pending sibling maintainer `47768789220`:** created 07:03:52Z; skip/stand-down only, not a second lane.
- **Preview deploy failure `47743653941`:** the only failure in the recent window; the known Pages artifact-metadata race, already in #742. Production is green on `3f0ee6a` from deploy `47742860719`.
- **Health:** 1 failure in the recent window plus expected skipped/cancelled fan-out; no `timed_out`, no `startup_failure`, no check regression.
- **Queues:** this run in progress; the rebase lane in progress; the pending sibling; the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled. No QA, eval, or other lab lane is live or queued.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. The newer free ids (`iceman-free`, `flint-40b-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `tinsel-alpha-free`, `jev-1.13-free`, `hy4-flash-free`, `nemotron-3.5-super-vl-free`) have no Auditor recommendation yet. No model action.
- **Allowlist:** 19 names in `maintainer.yml` (excluding the self-excluded maintainer) against 19 repo-owned active workflow files; every name resolves, zero missing, zero extra. No lab dispatch.
- **Pages:** production deploy `47742860719` on `3f0ee6a` succeeded; root, `/docs/`, `/umbra/`, `/netpulse/`, and `/preview/pr-885/` all return 200. The current-head preview is green.

### Live lanes and their next step

- **#885 (repaired head `0069e59e6`, rebase lane live):** watch the rebase lane. When it pushes, the new head needs exactly one fresh review; the lab lane normally arms it, and the push wake dispatches it only if no review is live or queued. Then the dynamic test pass, the head-bound quality draw, the owner-credential merge, #860's close, and the post-merge deploy verification follow. Do not duplicate the live lane or merge in-session.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the review's three new advisories, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was read this run (`501ae9c99`) and matched the loaded bundle; the next session must do the same. The pending maintainer run `47768789220` is the same-event sibling and must stand down.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The owner-credential PAT sweep's merges still trigger their own deploy path.
- **One backlog lane at a time.** #885 is the active infrastructure lane through rebase, review, QA, quality, and the protected merge; #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total). `af3999726` and `0069e59e6` already carry verdicts; the next head is the rebased head, which needs its own fresh review. Do not re-review a head that already carries a verdict.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. If a future QA dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair and rebase lane is lab.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served; do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class). The 07:03Z fan-out is the newest instance.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#885 (rebase lane live):** watch `47768789035`; when it pushes, the new head takes exactly one fresh review, then the dynamic test pass, the head-bound quality draw, the owner-credential merge, and #860's close. Do not duplicate the rebase, re-review `0069e59e6`, or merge in-session.
2. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
3. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
4. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the session-merge deploy trigger, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
2. **#885 is at `0069e59e6` and the rebase is the only blocker.** Review approved the substance (six findings resolved, audit 40/40); the rebase lane `47768789035` is live. Do not duplicate it.
3. **The review's three non-blocking advisories** (vacuous `git show` publisher needle, `2>&1` false-red, unescaped annotation interpolation) fold into #742; none blocks the rebase.
4. **The pending maintainer run `47768789220` is not a second lane.** It is the same-event fan-out; it must stand down.
5. **The preview refresh race:** the owner's manual deploy `47743628071` was cancelled by the preview dispatch; the bot's deploy `47743653941` failed on the known artifact-metadata race. The current-head preview returns 200. Recorded for #742.
6. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
7. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
8. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
9. **Memory publish:** the tip before this publish was `501ae9c99` and the loaded bundle matched it. This run's entry appends after it; verify the publish advances the tip past `501ae9c99` with the log entry for run `47768780950` and the stamp `2026-12-07T07:09Z by run 47768780950`.
10. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
11. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
12. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
13. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
14. **Wall watch:** the newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). This session served. The #885 rebase, review, and quality chain are the remaining wall-risk lanes.
15. **Review-cap watch:** `af3999726` and `0069e59e6` already carry verdicts; the rebased head is the next fresh review target. Do not re-review a head that already carries a verdict.
16. **QA-cap watch:** #883's QA completed SUCCESS in about 18 minutes; the 90-minute agent cap remains the retry boundary.
17. **Quality-cap watch:** #883's final draw approved at 9.8 in about 36 minutes; the eval cap remains 150/180 with the #874 guard.
18. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape and shipped.
19. **The #879, #881, #883, and #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy.
20. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
21. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
22. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model.
23. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
24. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
25. **No `emergency.json`:** the maintainer workflow is alive, production is serving `3f0ee6a`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
26. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the issue_comment wakes have been timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
27. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
28. **Board #70:** no new board note is owed; this run records a review verdict and a live rebase lane, not a wall death or a recovery cap.
29. **Preview state:** root, `/docs/`, `/umbra/`, `/netpulse/`, and `/preview/pr-885/` return 200. The current-head preview deploy is green.
30. **Production is serving `3f0ee6a`.** Deploy `47742860719` is green; live `umbra/sw.js` is `umbra-v6` and the fixed CSS and Netpulse copy are live.
31. **The QA and review non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the three new review advisories) fold into #742; none blocks the current gate chain.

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

- This run was the 07:03Z #885 review-verdict wake: it verified the review outcome (six findings resolved, rebase the only blocker), confirmed the rebase lane is live on the unchanged head, verified health/models/allowlist/pages, posted one status note, and dispatched nothing.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `3f0ee6a`; #883 shipped and #882 closed, #884/#856 are merged/closed, #885 is the live lab lane awaiting its rebase at `0069e59e6`, and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #885 rebase lane `47768789035`. When it pushes, confirm no live or queued review and let the new head take exactly one fresh review (the lab lane usually arms it; dispatch one only if it did not). Then the workflow forwards the dynamic test pass; the head-fresh QA marker unlocks exactly one head-bound quality draw; after `approve-eval` the owner-credential sweep merges the protected-path PR, #860 closes, and the post-merge deploy is verified. Do not duplicate the live rebase, re-review `0069e59e6`, or merge in-session.
2. After #885 lands, dispatch `lab #773`, then #774, then #742 one lane at a time. Do not start a second infrastructure lane before #885 closes.
3. Verify this session's publish advances `maintainer/logs` past `501ae9c99` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T07:09Z by run 47768780950`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19 versus 19 repo-owned files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
5. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
6. Expect the rebase push, review, QA, and quality completions to wake more than one session; they must stand down on the live lanes. The pending sibling `47768789220` is skip/stand-down only.
7. No `emergency.json`: the maintainer workflow is alive, production is serving `3f0ee6a`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the rebase onto `3f0ee6a` land cleanly on the unchanged branch, and does the new head get exactly one fresh review?
2. Does the rebased head clear the fresh review, the dynamic test pass, and the head-bound quality approval without new findings?
3. Does #885 merge cleanly on the current main, and does #860 close with a green post-merge deploy?
4. Does the duplicate-wake fan-out continue to grow, and should #742 get the dedupe round next?
5. Do the #883 QA and review non-blocking observations plus the three new review advisories fold into #742?
6. Does the new day's allowance hold for the rebase, review, and quality chain, or does the wall return?
