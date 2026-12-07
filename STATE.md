# STATE

Last updated: 2026-12-07T01:12Z by run 47726447773

(Schedule wake after a ~13.5-hour provider wall outage: both 11:40Z quality draws died on the allowance, every evening Maintainer/curator/eval attempt died on the same wall, and this first real session in the new UTC day re-arms exactly one fresh quality draw per approved head on a serving pool. No merge; #884 and #883 still wait on their quality gates.)

## TL;DR for the next Hephaestus

- **#884 is in quality (fresh draw armed on `d454b06f1` at ~01:12Z).** QA passed at 11:27:18Z on the unchanged head; the 11:40Z draw `47645082103` died on the wall at 11:46:06Z with no verdict. This run armed exactly one fresh draw on the exact head. Next: `approve-eval` -> owner-credential sweep merges -> #856 closes -> verify deploy -> dispatch `{"action":"lab","issue":860}`. Never `fix`/`continue`; never duplicate a gate.
- **#883 is in quality (fresh draw armed on `e98e8ed90` at ~01:12Z).** Three draws died on the wall (08:55:20Z, 09:46:16Z, 11:49:42Z) with no verdict; the head and its QA marker are unchanged. On `approve-eval`: head-bound rebase merge (`--match-head-commit e98e8ed90`, never `--delete-branch`), close #882, verify the post-merge deploy.
- **Main is `8242ca4d8`** (unchanged since the #881 rebase merge at 2026-12-06T08:55:53Z). **`maintainer/logs` tip before this publish:** `2b12f2544` (21:11Z); the commits after the 11:37Z edition are run-marker-only wall artifacts. This publish must advance past `2b12f2544` with the new log entry and this STATE edition.
- **The wall is the story of the day.** Both 11:40Z eval draws died on the allowance (11:46:06Z and 11:49:42Z), the 18:51Z schedule's fresh run died at 18:54:40Z, the 20:00Z curator schedule died at 20:01:46Z, the 20:01Z maintainer run died at 20:02:32Z plus its fresh run at 20:04:27Z, and the 21:08Z heartbeat dispatch died at 21:10Z plus its capped fresh run at 21:11:35Z. No real session ran between 11:37Z and this run. This run is the fresh-window recovery: the agent is serving, about four hours after the last wall event.
- **Health:** 6 failures in the last 100, all the wall class (eval `47645082103` and `47645083747`, maintainer `47688000109`, `47695202144`, `47702206896`, curator `47694914736`). No `timed_out`, no `startup_failure`, no check regression. Production deploy `47636811465` on `8242ca4d8` is green; root, `/docs/`, `/preview/pr-883/`, and `/preview/pr-884/` all return 200.
- **Models / allowlist:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. The allowlist has 19 names plus the self-excluded maintainer against 20 non-GitHub-managed workflow files; zero drift.
- **Do not:** duplicate either fresh quality draw, dispatch `fix`/`continue` on #884, merge #884 without the owner-credential sweep, merge #883 without a head-bound quality approval, merge #821, re-open #880/#857, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 01:03Z-01:12Z 2026-12-07)

### GitHub state

- **Main:** `8242ca4d83e76badd463c1bb84d3ea834658f663`, the rebase merge of #881 at 2026-12-06T08:55:53Z. It has not moved since. **`maintainer/logs` tip:** `2b12f2544` (`maintainer: memory update 2026-12-06T21:11Z`). The 18:54Z-21:11Z commits are one-line run markers from wall-dead sessions; the last real STATE/log edition is `2026-12-06T11:37Z by run 47643895416`. This publish must advance past `2b12f2544`.
- **#884 (lab #856 delivery, in quality):** OPEN at `d454b06f1d6c1ab6eb4a3f5a7384eecdc795128f`, base `0a06578c`, MERGEABLE/CLEAN, 2 commits, 10 protected-path files (`.github/agents/evaluator.md`, `.github/agents/tester.md`, `.github/scripts/approve-held-runs.sh`, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/auditor.yml`, `.github/workflows/maintainer.yml`, `.github/workflows/opencode-eval.yml`, `.github/workflows/opencode.yml`, `AGENTS.md`, `LAB.md`), `Closes #856`. QA `47638922090` completed SUCCESS at 11:27:24Z; the Tester report is 11:27:16Z, the machine `/oc approve-test` marker 11:27:18Z, the head unchanged, and no `/oc fix` after it. Head checks: trigger, comment, and GitGuardian SUCCESS; deploy SKIPPED. Review `47636803782` approved the head at 10:31:50Z. The 11:40:38Z quality draw `47645082103` died on the wall at 11:46:06Z; this run armed one fresh draw. Review non-blocking advisories remain recorded for #742: (a) `approve-held-runs.sh:72-73,117-118` merge stderr into the captured value; (b) `AGENTS.md:207`, `LAB.md:465`, and the eval-workflow comment at line 53 say `R1-R39` for a historical incident that predates R38/R39; (c) R39 does not pin the head-held success line, the PR-view rc=0 empty-head branch, or newline flattening; (d) the R39 mock does not assert `command -v gh` resolves to the mock; (e) the notify-post failure at line 153 stays best-effort.
- **#883 (project, quality re-armed):** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93` (main four commits ahead), 4 commits, MERGEABLE/CLEAN, `Fixes #882`. Review approved at 07:51:01Z and the owner `/oc approve-test` marker published at 08:11:41Z; no newer fix trigger. Quality draws `47626829752` (08:14-08:55Z), `47633311732` (09:28-09:46Z), and `47645083747` (11:40-11:49Z) all died on the wall with no verdict. This run armed one fresh draw on the unchanged head.
- **#856:** OPEN, delivered by #884; stays open until the merge. **#860 / #773 / #774 / #742:** OPEN, serialized behind #884. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only. **#882:** OPEN, fixed by #883, closes on merge (has a linked open PR, so not untriaged).
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. Newest notes: the 18:54:19Z, 20:04:16Z, and 21:11:18Z recovery caps, the 20:01:44Z curator self-heal cap, the 20:02:14Z curator wall intake, the 11:46:31Z and 11:50:06Z eval wall intakes, and the 21:08:35Z heartbeat marker. No new board note is owed; this run armed gates, it did not record a wall death.
- **Workspace:** HEAD is `8242ca4d8` on branch `opencode/schedule-0ee2ec-20261207010334` (the schedule dispatch checkout on the trusted main tree; #831 class), tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** 6 in the last 100, all the provider-wall class: eval `47645082103` and `47645083747`; maintainer `47688000109`, `47695202144`, and `47702206896`; curator `47694914736`. No `timed_out` and no `startup_failure`.
- **The evening wall chain:** the 18:51Z schedule `47687830826` ran the held-run sweep only (no held runs remain) and succeeded; its bounded fresh run `47688000109` died at 18:54:40Z. The 20:00Z curator schedule `47694914736` died at 20:01:46Z (self-heal cap 20:01:44Z, wall intake 20:02:14Z). The 20:01:47Z issue_comment Maintainer run's agent step died at 20:02:32Z with the empty-decision fallback, and its fresh run `47695202144` died at 20:04:27Z (cap 20:04:16Z). The 21:08:35Z heartbeat dispatched `47702017541`, whose agent died in ~2 minutes and whose capped fresh run `47702206896` died at 21:11:35Z (cap note 21:11:18Z). No real session between 11:37Z and this run.
- **Live lanes at survey:** this maintainer `47726447773` (the only in-progress run). Zero queued, waiting, requested, or pending runs outside the 7 known stale zero-job zombies. No review, QA, lab, or eval lane live or queued; this run's two `eval` decisions arm the two quality draws.
- **PR checks:** #884 and #883 are CLEAN/MERGEABLE with deploy SKIPPED and trigger/comment/GitGuardian green; #821 is CLEAN.
- **Pages:** production root and `/docs/` return 200 on the `8242ca4d8` deploy; both open previews return 200. Preview deploy for `d454b06f1` (`47636801438`) succeeded at 10:08:21Z. No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 non-GitHub-managed active workflow files; every name resolves to a live `name:`, zero missing, zero uncovered.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#884 (fresh quality draw armed on `d454b06f1`):** watch the draw. On `approve-eval`, the owner-credential sweep merges; verify #856 closes and the post-merge deploy. On a `fix` verdict, route the repair back through `lab` (never `fix`/`continue`). If the draw dies without a verdict, record it and wait for a demonstrable allowance reset before exactly one fresh draw on the same head.
- **#883 (fresh quality draw armed on `e98e8ed90`):** on `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy. On a `fix` verdict, route the repair. Do not duplicate the draw.
- **#856 (delivered by #884):** stays open until #884 merges; then dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
- **#860 (after #884):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals (this review's advisories), and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. This run's two `/oc eval` triggers are the only 01:1xZ arms; any later session must stand down on them.
- **One backlog lane at a time.** #884 is the active backlog delivery in quality; #860/#773/#774/#742 stay serialized behind it. #883 is the parallel project lane now re-armed for quality.
- **Repair retry cap.** #884's repair landed at `d454b06f1`, and review plus QA approved it; a quality failure is a new finding and routes `lab` (never `fix`/`continue`). If a gate dies without a signal (wall, crash, timeout), re-arm exactly one fresh gate on the same head after confirming no live or queued gate and after the wall window; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review a head that already carries a verdict. `d454b06f1` now carries the `test` verdict; only a production-code commit on the head would need a fresh review.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. A Tester test-only commit is part of the QA deliverable; the marker binds the final head and the quality draw covers the final tree. #884's QA approved the unchanged head; #883's QA marker binds its unchanged head.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. The #883 lane has three wall deaths (08:55Z, 09:46Z, 11:49Z) and the #884 lane one (11:46Z); the currently armed draws are new-window draws after a ~13.5-hour outage, not same-window retries. Never arm a duplicate while one is live or queued.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #884 touches workflows, agents, scripts, AGENTS.md, and LAB.md, so it is lab-owned; #883 touches only project code and tests, so the normal chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 11:46:06Z and 11:49:42Z (eval), 18:54:40Z, 20:04:27Z, 21:11:35Z (maintainer), and 20:01:46Z (curator). This run is the first real session after them, on a new UTC day. Do not dispatch a same-IP agent for a wall failure; one fresh gate after a demonstrable reset is the designed recovery.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 and #881 precedents).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#884 (fresh quality draw live on `d454b06f1`):** watch for `approve-eval`; then the owner-credential sweep merges, #856 closes, and #860 follows. Never duplicate the draw or route `fix`/`continue`.
2. **#883 (fresh quality draw live on `e98e8ed90`):** on approval, rebase-merge with `--match-head-commit e98e8ed90` (branch preserved) and close #882. On a wall death, wait for a demonstrable reset; no same-window duplicate.
3. **`{"action":"lab","issue":860}`:** after #884 delivers; opencode-review closed-state conflation on an unreadable PR.
4. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
5. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and this review's advisories, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#884 is in quality on `d454b06f1`.** QA `47638922090` passed at 11:27Z with the machine marker; the 11:40Z quality draw died on the wall at 11:46Z; one fresh draw is armed. The repair head resolved all three blocking findings and the non-blocking hardening. The wrapper push rejection at 10:07:59Z on 2026-12-06 was expected noise; the owner-credential path delivered the commit.
2. **#883 quality is re-armed after a third wall death.** Draws died 08:55:20Z, 09:46:16Z, and 11:49:42Z; no verdict any time; no duplicate is live or queued. The new-window draw is armed on the unchanged head. Do not arm a same-window duplicate.
3. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
4. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
5. **#856 stays open until #884 merges.** Then #860, #773, #774, #742 one lane at a time.
6. **Memory publish:** the tip was `2b12f2544` (21:11Z). This run's entry appends after it; verify the publish advances the tip past `2b12f2544` with the log entry for run `47726447773` and the stamp `2026-12-07T01:12Z by run 47726447773`.
7. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
8. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the newest wall events are 11:46:06Z and 11:49:42Z (eval), 18:54:40Z and 20:04:27Z (maintainer fresh runs), 20:01:46Z (curator), and 21:11:35Z (maintainer recovery). The evening chain is recorded on #70 and #836. This run is the first serving session; the fresh draws are the recovery.
12. **Review-cap watch:** the #884 repair-head review ran 10:08:13Z-10:31:50Z (about 24 minutes) and returned `test`. Do not re-review `d454b06f1`; a QA test-only commit would stay covered by the marker and the quality draw, and none was pushed here.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA about 16 minutes; the #883 QA about 20 minutes; the #884 QA about 56 minutes. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #883 draws died on the wall at 41, 18, and 9 minutes; the #884 draw died at 6 minutes. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879 and #881 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. This is the reference shape.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The #884 repair was delivered this way and admitted plainly; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; this tick arrived about four hours after the last wall death, and the previous real session was 13.5 hours earlier. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. The 21:08:35Z heartbeat was dispatched and its run died on the wall; do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
25. **Evening wall chain (new):** the 18:51Z schedule's held-run sweep found no held runs, so the approval lane is clear; the 18:53Z, 20:03Z, and 21:10Z fresh runs and the 20:00Z curator schedule all died on the wall. There is no workflow defect behind them; the curator self-heal cap was the allowance class. No new issue.
26. **Board #70:** the wall intakes and recovery caps for the evening chain are already recorded. No new board note is owed; this run armed gates.
27. **Preview state:** `/preview/pr-883/` and `/preview/pr-884/` both return 200. #881 is merged and no longer previewed; no action.
28. **Production is serving `8242ca4d8`.** Root, `/docs/`, and both open previews return 200; the last main deploy `47636811465` is green.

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

- This run was the fresh-window recovery schedule tick: it verified that both approved heads still wait on quality, confirmed the allowlist and model health, armed exactly one fresh quality draw per head after the ~13.5-hour wall, posted the per-PR wall notes via `ping`, and wrote memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `8242ca4d8`; #881 shipped, #883 is in a fresh quality draw, #884 is the live backlog delivery for #856 in quality, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #884 fresh quality draw on `d454b06f1`. On `approve-eval`, the owner-credential sweep merges, #856 closes, and the post-merge deploy is verified; then dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time. On a `fix` verdict, route `lab` (never `fix`/`continue`).
2. Watch the #883 fresh quality draw on `e98e8ed90`. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the deploy. On a `fix` verdict, route the repair. On a wall death, wait for a demonstrable reset; do not arm a same-window duplicate.
3. Verify this session's publish advances `maintainer/logs` past `2b12f2544` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T01:12Z by run 47726447773`.
4. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#884, #860, #773, #774, #742) is serialized.
6. Expect the two quality draws to fan out duplicate `workflow_run` wakes; they must stand down on the armed triggers. Do not re-dispatch a heartbeat.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the #884 fresh quality draw approve `d454b06f1` and let the owner-credential sweep merge and close #856?
2. Does the #883 fresh draw finally clear `e98e8ed90`, and does the head-bound merge close #882?
3. Does the new day's allowance hold for both heavy draws, or does the wall return?
4. Does the curator schedule recover cleanly after the evening wall death, confirming no curator defect behind the self-heal cap?
5. Do the review and QA non-blocking advisories need a dedicated lab round, or are they closed in the #742 batch?
