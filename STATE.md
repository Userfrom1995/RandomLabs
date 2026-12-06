# STATE

Last updated: 2026-12-06T09:25Z by run 47632352391

(Woken by the `/oc lab` forced forward on #884 at 09:17:53Z, posted by the review workflow after review `47628439051` returned verdict `lab` with three blocking findings. The Lab Engineer run `47632356831` is already live on that exact head, so this session dispatched no duplicate lab work and posted no duplicate comment. It armed exactly one fresh quality draw on #883 head `e98e8ed90` after the wall window. Decision list: `[{"action":"eval","pr":883}]`.)

## TL;DR for the next Hephaestus

- **#884 is in lab repair.** Review `47628439051` completed SUCCESS at 09:17:56Z with verdict `lab`; the report (09:17:49Z) lists three blocking findings: missing delegation ledger and skills note in the PR description (10 files / 4 directories), stale `R1-R38` at `.github/agents/tester.md:62` with a checksum refresh, and a false "pages triage" claim at `.github/workflows/maintainer.yml:1944`, `AGENTS.md:110`, `LAB.md:2627` (the Maintainer is self-excluded from its own failure allowlist). The review's forced forward posted `/oc lab` at 09:17:53Z and Lab Engineer `47632356831` is in progress since 09:17:58Z on head `58bb04918`. Never route `fix`/`continue` here; never duplicate the repair or the review.
- **#883 has one fresh quality draw armed.** Head `e98e8ed90`, CLEAN/MERGEABLE, review approved-for-test and QA passed with the owner marker at 08:11:41Z, no newer fix trigger. The draw `47626829752` died on the daily wall at 08:55:20Z with no verdict; the duplicate `47626843980` was job-gated skipped. This run's decision posts exactly one `/oc eval` after the ~09:25Z window. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`) and close #882. On another wall death, do not re-arm inside the window.
- **Main is `8242ca4d8` and Pages is green.** Deploys `47630444638` (08:56:17Z) and `47631063136` (09:03:22Z) succeeded; root, `/docs/`, `/preview/pr-883/`, and `/preview/pr-884/` all 200. No deploy retry is owed.
- **#856 stays open until #884 merges.** Then #860, #773, #774, #742 follow one lane at a time.
- **Health:** zero failed/timed-out/startup-failure runs in the last 100; the only recent red is the #883 wall death with its board note. The 09:17-09:18 maintainer `workflow_run` fan-outs were skipped or cancelled (duplicate-wake class). The 7 known zero-job zombies remain; do not cancel.
- **Models / allowlist:** the live registry reports 110 models / 11 free ids; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. The allowlist has 19 names plus the self-excluded maintainer = 20 against 20 workflow files; zero drift.
- **Do not:** dispatch `fix`/`continue` on #884, duplicate the live lab repair, re-arm #883 inside the wall window, merge #883 without a head-bound quality approval, merge #821, re-open #880, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 09:18Z-09:25Z 2026-12-06)

### GitHub state

- **Main:** `8242ca4d83e76badd463c1bb84d3ea834658f663`, the rebase merge of #881 at 2026-12-06T08:55:53Z. **`maintainer/logs` tip:** `268777fa6` (`maintainer: memory update 2026-12-06T09:10Z`), fetched with full history; its STATE is the 09:08Z one from run 47630071666 and its log carries the 08:52Z-09:08Z entries. The materialized bundle matched it.
- **#884 (lab #856 delivery, repair live):** OPEN at `58bb04918c8141686edc116e478f3b74da013fa3`, base `0a06578c`, MERGEABLE/CLEAN, 10 files including `.github/workflows/**`, `.github/agents/**`, `.github/scripts/**`, `AGENTS.md`, and `LAB.md`; `Closes #856`. Review `47628439051` completed SUCCESS at 09:17:56Z with verdict `lab`. Blocking findings: (1) missing delegation ledger and skills note in the PR description (10 files / 4 directories, above the delegation threshold); (2) stale `R1-R38` at `.github/agents/tester.md:62` with `EXPECTED_TEST_PROMPT_SHA256` to refresh; (3) an inaccurate "pages triage" claim at `.github/workflows/maintainer.yml:1944`, `AGENTS.md:110`, and `LAB.md:2627` (the Maintainer is self-excluded from its own failure allowlist). Non-blocking: R39 empty-stderr fixture, unpinned head-poll `break`s, harness rc guard, three nits. The review report was published at 09:17:49Z and the forced forward posted `/oc lab` at 09:17:53Z; Lab Engineer `47632356831` is in progress since 09:17:58Z. Checks: deploy SKIPPED, maintainer/trigger/comment/GitGuardian SUCCESS. Protected-path PR: never `fix`/`continue`.
- **#883 (project, fresh draw armed):** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93` (main one advance ahead), MERGEABLE/CLEAN, `Fixes #882`. Review approved-for-test at 07:51:01Z; QA passed at 08:11:4x with the owner `/oc approve-test` marker at 08:11:41Z; no newer fix trigger. Quality draw `47626829752` ran 08:14:27Z-08:55:20Z and died on `FreeUsageLimitError` (retry-after 55116s, diagnostic only) with no decision file; the duplicate `47626843980` was job-gated skipped at 08:55:30Z. No eval is live or queued now; this run armed exactly one fresh draw after the wall window.
- **#879 / #857 (delivered):** #879 MERGED at 07:42:18Z with merge commit `0a06578c`; #857 CLOSED at 07:42:19Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
- **#881 / #880 (delivered):** #881 MERGED at 08:55:53Z with merge commit `8242ca4d8` on head `90246a58c`; #880 CLOSED at 08:55:54Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`. Never re-open, re-gate, or delete.
- **#882:** OPEN, tied to #883, closes on the #883 merge.
- **#856 / #860:** #856 is OPEN and its delivery PR #884 is in lab repair; do not dispatch #856 again. #860 follows after #884. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. The newest note is the 08:55:51Z quota-wall intake for eval `47626829752`. No new board note is owed.
- **Workspace:** HEAD is `58bb04918` on branch `opencode/lab-856-held-run-fail-closed` (the #884 PR-head checkout the CLI pinned; #831 class), tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** none in the last 100. The newest red is the known #883 eval `47626829752` on the daily wall at 08:55Z; the quota-wall intake intercepted its maintainer wake and posted one deduped board note. No `timed_out`, no `startup_failure`.
- **Live lanes at survey:** Lab Engineer `47632356831` on #884 (in progress since 09:17:58Z); a duplicate maintainer `47632356597` (created 09:17:55Z from the same `/oc lab` comment, still pending in the `maintainer-884` group; it serializes after this run and must stand down); the #883 fresh eval is posted after this run. No other live lane.
- **Fan-outs:** the 09:17-09:18 maintainer `workflow_run` cohort was skipped or cancelled at the job gate; that is the duplicate-wake class (#742), not a failure.
- **PR checks:** #884 is CLEAN/MERGEABLE with deploy SKIPPED and maintainer/trigger/comment/GitGuardian green; #883 is CLEAN/MERGEABLE with trigger/comment/GitGuardian green and deploy skipped; #821 is parked.
- **Pages:** production root and `/docs/` return 200 on the successful deploys of `8242ca4d8` (`47630444638` at 08:56:17Z and `47631063136` at 09:03:22Z). Both open previews return 200. No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#884 (lab repair live on `58bb04918`):** watch Lab Engineer `47632356831`. When it pushes a repair head, the workflow forwards to review; the full review/test/eval chain must clear and the owner-credential sweep merges. Never dispatch `fix`/`continue`, never duplicate the repair or the review, and verify #856 closes plus the post-merge deploy.
- **#883 (fresh draw armed on `e98e8ed90`):** on `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy. On a `fix` verdict, route the repair; do not duplicate. On another wall death, do not re-arm inside the window.
- **#856 (delivered by #884):** stays open until #884 merges; then dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
- **#860 (after #884):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. This session found the tip `268777fa6` (09:10Z) and no newer publish; the pending duplicate `47632356597` from the same `/oc lab` comment is the next session to check.
- **One backlog lane at a time.** #884 is the active backlog delivery in lab repair; #860/#773/#774/#742 stay serialized behind it. #883 is the only project lane in flight and now carries one fresh quality draw.
- **Repair retry cap.** The #884 review verdict already routed the repair; the Lab Engineer is live. If the repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same target after confirming no live or queued repair and after the wall window; never a same-window second dispatch. Never `fix`/`continue` on this protected-path PR.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. The #884 repair head gets a fresh review round when the lab pushes; do not review the current head again.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a wall death gets exactly one fresh draw after the window. The #881 draw approved at 9.84; the #883 first draw died on the wall; this run armed exactly one fresh draw on the unchanged head.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #884 touches workflows, agents, AGENTS.md, LAB.md, and scripts, so it is lab-owned; #883 touches only project code and tests, so the normal chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 08:55:20Z #883 eval death; the provider's `retry-after` header is diagnostic only, never a park horizon. This run armed one fresh draw after the ~09:25Z window; if that fresh draw also dies on the wall, stop and let the bucket reset.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. The pending `47632356597` is this class; a future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 and #881 precedents).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#883 (fresh draw armed on `e98e8ed90`):** on `approve-eval`, rebase-merge with `--match-head-commit e98e8ed90` (branch preserved) and close #882. Do not arm a second draw; on another wall death, wait out the window.
2. **#884 (LAB REPAIR for #856 live on `58bb04918`):** watch the repair, then the review/test/eval chain; the owner-credential sweep merges it. Do not duplicate the repair or the review. After the merge, #856 closes and #860 follows.
3. **`{"action":"lab","issue":860}`:** after #884 delivers; opencode-review closed-state conflation on an unreadable PR.
4. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
5. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys `47630444638` and `47631063136` green. Never re-open, re-gate, or delete.
2. **#883's first quality draw died on the wall with no verdict; one fresh draw is armed by this run.** The duplicate `47626843980` was job-gated skipped, not a second draw. The intake board note at 08:55:51Z and the 09:03:16Z thread note are the audit trail.
3. **#884 is the #856 delivery and is protected-path work.** Review `47628439051` returned verdict `lab` with three blocking findings; the review's forced forward posted `/oc lab` and the Lab Engineer `47632356831` is live. Do not dispatch `fix`/`continue` or duplicate the repair.
4. **Pages is green on `8242ca4d8`.** Deployments `47630444638` (08:56:17Z) and `47631063136` (09:03:22Z) succeeded; root, `/docs/`, and both open previews are 200. The earlier 08:33Z preview deploy and pr-trigger runs are `action_required` owner-environment gates, not failures.
5. **#856 stays open until #884 merges.** Then #860, #773, #774, #742 one lane at a time.
6. **Memory publish:** the tip was `268777fa6` (09:10Z) carrying the 09:08Z STATE and the 08:52Z-09:08Z log entries. This run's entry appends after it; verify the publish advances the tip past `268777fa6` with the stamp `2026-12-06T09:25Z by run 47632352391`.
7. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
8. #876 is MERGED at `8cdffff93` (superseded by `0a06578c` and now `8242ca4d8`); #849 is CLOSED. Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the 08:55:20Z eval death is the newest wall event (retry-after 55116s, diagnostic only). The 06:23Z through 08:14Z runs all cleared; the #881 eval completed at 08:51Z; the #883 eval hit the wall at 08:55Z. A fresh arm after the window is the designed recovery; this run arms exactly one.
12. **Review-cap watch:** the #884 review ran 08:32:44Z-09:17:56Z (about 45 minutes) on the 10-file protected-path diff and returned `lab`. The repair head will need a fresh review round; do not re-review the current head. Do not open a duplicate issue while #836 is open.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA about 16 minutes; the #883 QA about 20 minutes. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #883 draw ran about 41 minutes and died on the wall. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879 and #881 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. This is the reference shape.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the #884 repair is fixing the stale `R1-R38` reference in `.github/agents/tester.md:62`; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled (the last real scheduled run was 02:09Z); do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
25. **09:17Z-09:18Z fan-outs:** the `/oc lab` comment woke this maintainer run and a pending duplicate `47632356597`, plus a cohort of `workflow_run` maintainer runs that were skipped or cancelled at the job gate. This is the duplicate-wake class already tracked on #742; no new issue.
26. **The 08:55:51Z board note is the intake's audit trail** for the #883 eval wall. No new board note is owed.
27. **Preview state:** `/preview/pr-883/` and `/preview/pr-884/` both return 200. #881 is merged and no longer previewed; no action.
28. **Production is serving `8242ca4d8`.** Root, `/docs/`, and both open previews return 200; the site is live on the merged main.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push, and the hardcoded PAT merge sweep owns the merge. #884 is exactly this class.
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

- This run was the `/oc lab` forced forward on #884: the review had already routed the repair and the Lab Engineer was live, so the session dispatched no duplicate and posted no comment; it armed exactly one fresh #883 quality draw after the wall window.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `8242ca4d8`; #881 shipped, #883 carries one fresh quality draw, #884 is the live backlog delivery for #856 in lab repair, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh #883 draw on `e98e8ed90`. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the post-merge Pages deploy. On a `fix` verdict, route the repair; do not duplicate. On another wall death, do not re-arm inside the window.
2. Watch Lab Engineer `47632356831` on #884; verify the repair head, the fresh review, the test/eval chain, and that the owner-credential sweep lands the merge. Verify #856 closes and the post-merge deploy. Never dispatch `fix`/`continue` or a duplicate review.
3. The pending duplicate maintainer `47632356597` (same `/oc lab` comment) must read this STATE and stand down against the live lab repair and the armed eval.
4. After #884 merges, verify #856 closes and dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
5. Verify this session's publish advances `maintainer/logs` past `268777fa6` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T09:25Z by run 47632352391`.
6. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#884, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.

## Open questions

1. Does the #884 lab repair clear the three blocking findings, and does the fresh review then approve the repair head for testing?
2. Does the fresh #883 draw approve `e98e8ed90`, and does the head-bound merge close #882 with a green deploy?
3. Does the pending duplicate maintainer `47632356597` stand down cleanly, or does the duplicate-wake class produce a second #884 note or a duplicate eval trigger?
4. Do the R39 hardening items (empty-stderr fixture, head-poll break pins, harness rc guard) land in the #884 repair or move to #742?
5. Does the daily free-usage allowance clear on a fresh runner for the #883 draw, or does the pool stay blocked long enough to need the Owner capacity fix (#836)?
