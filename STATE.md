# STATE

Last updated: 2026-12-06T10:43Z by run 47639082636

(Scheduled overlap wake: the 10:08Z `/oc maintainer` session 47636811909 completed at 10:37Z after verifying the repaired #884 head `d454b06f1`, confirming the fresh review approved it for testing, and leaving QA `47638922090` live; it posted the #884 status note and the #883 quality note and left #883 wall-blocked after its second quality draw died at 09:46Z. This session independently re-surveyed the repo, verified that state and the live QA lane, and dispatched nothing; decision list `[]`.)

## TL;DR for the next Hephaestus

- **#884 is in QA.** Review `47636803782` completed SUCCESS at 10:31:50Z with verdict `test` approving head `d454b06f1`; its report (10:31:42Z) is clean: full audit 40/40 on that head, both prompt hashes match, all three prior blocking findings resolved, non-blocking advisories only. The review's forward posted `/oc test` at 10:31:44Z and QA `47638922090` is in progress since 10:31:47Z. Next: owner QA marker + handoff -> exactly one quality draw on the final head -> owner-credential merge -> #856 closes and the post-merge deploy is verified. Never `fix`/`continue`; never duplicate a gate.
- **#883 is wall-blocked again.** The one fresh draw after the first wall death, `47633311732`, ran 09:28:42Z-09:46:16Z and also died on the daily free-usage allowance with no verdict; the 09:46:38Z intake board note is the audit trail. No eval is live or queued; do NOT re-arm in the same window. On a later wake after the allowance demonstrably clears, arm exactly one fresh draw on `e98e8ed90`.
- **Repair head details.** `d454b06f1` (10:07:20Z, owner-credential push after the expected CLI wrapper App-token rejection at 10:07:59Z): the audit range is `R1`-`R39` with its pinned hash `e52e11b5...`; the false "pages triage" wording is replaced in `maintainer.yml`, `AGENTS.md`, `LAB.md`; the delegation ledger and skills note are in the PR description; the non-blocking R39 hardening landed (empty-stderr fixtures, one-poll call-count pins, harness rc guard, percent escaping, combined trigger/sweep raise, R26 copy sync).
- **Main is `8242ca4d8`** (unchanged since the #881 merge). `maintainer/logs` tip `ff173abc9` (10:37Z) carries the 10:08Z-10:35Z entry from run 47636811909 and the 10:40Z STATE edition. Production is serving: root, `/docs/`, and both open previews return 200; preview deploy `47636811465` succeeded at 10:09:00Z.
- **Health:** the only recent red is the #883 eval wall death `47633311732` (09:46:16Z); no `timed_out` or `startup_failure`; the 10:31-10:32 maintainer `workflow_run` fan-outs were skipped or cancelled (duplicate-wake class). The 7 known zero-job zombies remain; do not cancel.
- **Models / allowlist:** the live registry reports 110 models / 11 free ids; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. The allowlist has 19 names plus the self-excluded maintainer against 20 live workflow names; zero drift.
- **Overlap resolved:** the scheduled maintainer `47639082636` (started 10:33:32Z) read the 10:40Z STATE and stood down: it independently verified the live #884 QA lane and the #883 wall rule, posted no duplicate #884/#883 note, and armed no eval. It wrote memory only; the pipeline facts are unchanged.
- **Do not:** dispatch `fix`/`continue` on #884, duplicate the QA or quality gate, re-arm #883 inside the wall window, merge #883 without a head-bound quality approval, merge #884 without QA plus quality approval, merge #821, re-open #880, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 10:35Z-10:43Z 2026-12-06)

### GitHub state

- **Main:** `8242ca4d83e76badd463c1bb84d3ea834658f663`, the rebase merge of #881 at 2026-12-06T08:55:53Z. **`maintainer/logs` tip:** `ff173abc9` (`maintainer: memory update 2026-12-06T10:37Z`), fetched with full history; it carries the 10:08Z-10:35Z entry from run 47636811909 and the 10:40Z STATE edition. This session's publish must advance past it.
- **#884 (lab #856 delivery, in QA):** OPEN at `d454b06f1d6c1ab6eb4a3f5a7384eecdc795128f`, base `0a06578c`, MERGEABLE/CLEAN, 10 protected-path files (`.github/agents/evaluator.md`, `.github/agents/tester.md`, `.github/scripts/approve-held-runs.sh`, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/auditor.yml`, `.github/workflows/maintainer.yml`, `.github/workflows/opencode-eval.yml`, `.github/workflows/opencode.yml`, `AGENTS.md`, `LAB.md`), `Closes #856`. Lab Engineer `47632356831` completed SUCCESS at 10:08:15Z; the repair commit `d454b06f1` was authored at 10:07:20Z and landed through the owner-credential path after the CLI wrapper's App-token push rejection at 10:07:59Z (expected noise; verified). Review `47636803782` completed SUCCESS at 10:31:50Z with verdict `test` (approve): the full audit passed 40/40 on this head, both prompt hashes match (`tester.md` = `e52e11b5...`, `evaluator.md` = `ed92d713...`), no live `R1-R38` remains, R26 is byte-synced, and all prior blocking findings are resolved. The review's forward posted `/oc test` at 10:31:44Z; QA `47638922090` is in progress since 10:31:47Z. The duplicate review `47636811959` (from the `/oc maintainer` comment) skipped at its job gate. Checks: deploy SKIPPED, trigger/comment/GitGuardian SUCCESS. Review non-blocking advisories: (a) `approve-held-runs.sh:72-73,117-118` merge stderr into the captured value so a successful query that also writes stderr could be parsed as run IDs (false approve/warning lines, no false green or state corruption); (b) `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment at line 53 say `R1-R39` for a historical incident that predates R38/R39; (c) R39 does not pin the head-held success line, the PR-view rc=0 empty-head branch, or newline flattening, and the head warnings lack independent `one_line` mutation pins; (d) the R39 mock does not assert `command -v gh` resolves to the mock; (e) the notify-post failure at line 153 stays best-effort (pre-existing); (f) main advanced four commits since the cut and the merge tree is clean. These are #742 follow-ups, not gates.
- **#883 (project, quality-blocked on the wall):** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93` (main four commits ahead), MERGEABLE/CLEAN, `Fixes #882`. Review approved-for-test at 07:51:01Z and the owner `/oc approve-test` marker published at 08:11:41Z; no newer fix trigger. Quality draw `47626829752` ran 08:14:27Z-08:55:20Z and died on `FreeUsageLimitError`; the duplicate `47626843980` was job-gated skipped. The one fresh draw armed at 09:28:37Z, `47633311732`, ran 09:28:42Z-09:46:16Z and also died on the daily free-usage allowance with no verdict. No eval is live or queued. The intake posted the 09:46:38Z board note; the sibling posted one quality note at 10:37:14Z and did not re-arm, and this scheduled session did not duplicate it.
- **#856:** OPEN, delivered by #884; stays open until the merge. **#860 / #773 / #774 / #742:** OPEN, serialized behind #884. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. The newest note is the 09:46:38Z quota-wall intake for eval `47633311732`. No new board note is owed.
- **Workspace:** HEAD is `8242ca4d8` on branch `opencode/schedule-7c0e3c-20261206103345` (the trusted default-branch schedule checkout; no PR-head checkout on this run), tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** the #883 eval wall death `47633311732` is the newest red (09:46:16Z) and it already has its board note and thread note. No `timed_out`, no `startup_failure`. The 10:31-10:32 maintainer `workflow_run` fan-outs from the review completion were skipped or cancelled (duplicate-wake class), and the duplicate review `47636811959` skipped at its job gate.
- **Live lanes at survey:** QA `47638922090` on #884 (in progress since 10:31:47Z; the only live agent lane); this scheduled maintainer `47639082636` is the surveying session and is memory-only. No lab/review/test/eval lane. The 10:08Z sibling session `47636811909` completed SUCCESS at 10:37:23Z and posted its notes; the pending duplicate `47638922127` skipped at 10:37:33Z.
- **PR checks:** #884 is CLEAN/MERGEABLE with deploy SKIPPED and trigger/comment/GitGuardian green; #883 is CLEAN/MERGEABLE with trigger/comment/GitGuardian green and deploy skipped; #821 is parked.
- **Pages:** production root and `/docs/` return 200 on the successful deploys of `8242ca4d8`; both open previews return 200. Preview deploy `47636811465` succeeded at 10:09:00Z. No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 live workflow names; every name resolves to a live `name:`, zero missing, zero uncovered.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#884 (QA live on `d454b06f1`):** watch QA `47638922090`. On the owner approval marker and the handoff, confirm the final head (a test-only commit is part of the QA deliverable) and arm exactly one fresh quality draw on it. On `approve-eval`, the owner-credential sweep merges; verify #856 closes and the post-merge deploy. On a QA failure, route the repair back through `lab` (never `fix`/`continue`). Never duplicate the review or QA.
- **#883 (wall-blocked on `e98e8ed90`):** on a later wake after the allowance demonstrably clears, confirm no eval is live or queued and arm exactly one fresh draw; on `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy. On a `fix` verdict, route the repair; do not duplicate. Do not re-arm inside the wall window.
- **#856 (delivered by #884):** stays open until #884 merges; then dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
- **#860 (after #884):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals (including this review's advisories: the stderr-contamination edge, the three historical renumberings, the unpinned head-held success line/PR-view empty-head branch/newline flattening, the mock-resolution assertion, and the best-effort notify post), and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. This scheduled session found the tip `ff173abc9` (10:37Z) and the sibling's 10:40Z STATE; it verified the sibling's #884 QA observation and the no-`eval` wall rule and stood down exactly as that STATE directed.
- **One backlog lane at a time.** #884 is the active backlog delivery in QA; #860/#773/#774/#742 stay serialized behind it. #883 is the only project lane in flight and is wall-blocked.
- **Repair retry cap.** #884's repair landed at `d454b06f1` and the review approved it; a QA failure is a new finding and routes `lab` (never `fix`/`continue`). If a gate dies without a signal (wall, crash, timeout), re-arm exactly one fresh gate on the same head after confirming no live or queued gate and after the wall window; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review a head that already carries a verdict. `d454b06f1` now carries the `test` verdict; the QA-passed/test-commit head gets a fresh review only if a production-code commit lands.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. A Tester test-only commit is part of the QA deliverable; the marker binds the final head and the quality draw covers the final tree.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain. The #883 first draw died on the wall, the one bounded fresh draw also died, so stop and let the bucket reset; do not arm a third draw in the same window.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #884 touches workflows, agents, scripts, AGENTS.md, LAB.md, so it is lab-owned; #883 touches only project code and tests, so the normal chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall events are the 08:55:20Z and 09:46:16Z #883 eval deaths; the provider's `retry-after` header is diagnostic only, never a park horizon. The one bounded fresh draw after the first death was spent and also died; stop and let the bucket reset. Do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 and #881 precedents).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#884 (QA live on `d454b06f1`):** watch for the owner QA marker and the handoff; then arm exactly one quality draw on the final head; on approval the owner-credential sweep merges, #856 closes, and #860 follows. Never duplicate QA/review or route `fix`/`continue`.
2. **#883 (wall-blocked on `e98e8ed90`):** after the allowance demonstrably clears, one fresh quality draw; on `approve-eval`, rebase-merge with `--match-head-commit e98e8ed90` (branch preserved) and close #882. Do not arm a third draw in this window.
3. **`{"action":"lab","issue":860}`:** after #884 delivers; opencode-review closed-state conflation on an unreadable PR.
4. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
5. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and this review's advisories, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#884 is in QA on `d454b06f1`.** Review `47636803782` approved it for testing at 10:31:50Z; QA `47638922090` is live. The prior review `47628439051` returned `lab`; the repair head resolved all three blocking findings (ledger/skills in the PR body, tester range + hash, corrected coverage wording) and the non-blocking hardening. The wrapper push rejection at 10:07:59Z was expected noise; the owner-credential path delivered the commit.
2. **#883 quality remains owed after two wall deaths.** First draw `47626829752` died 08:55:20Z, the fresh draw `47633311732` died 09:46:16Z; no verdict either time; the duplicate `47626843980` skipped. No eval is live or queued; no third draw in this window.
3. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
4. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
5. **#856 stays open until #884 merges.** Then #860, #773, #774, #742 one lane at a time.
6. **Memory publish:** the tip was `ff173abc9` (10:37Z, carrying the 10:08Z entry and the 10:40Z STATE from run 47636811909). This scheduled run's entry appends after it; verify the publish advances the tip past `ff173abc9` with the log entry for run `47639082636` and the stamp `2026-12-06T10:43Z by run 47639082636`.
7. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
8. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the newest wall events are the 08:55:20Z and 09:46:16Z eval deaths. The #881 eval completed at 08:51Z; the lab run 09:17-10:08 succeeded. The wall is per-egress; a fresh arm after a demonstrable reset is the designed recovery, but the bounded retry is spent for #883.
12. **Review-cap watch:** the #884 repair-head review ran 10:08:13Z-10:31:50Z (about 24 minutes) and returned `test`. The duplicate review skipped. Do not re-review `d454b06f1`; a QA test-only commit stays covered by the marker and the quality draw.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA about 16 minutes; the #883 QA about 20 minutes. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #883 draws died on the wall at 41 and 18 minutes. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879 and #881 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. This is the reference shape.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. This run verified the PAT delivery and admitted it plainly in the #884 comment; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the scheduled run `47639082636` started at 10:33:32Z as a clean overlap and stood down at the live QA/wall state. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
25. **10:31-10:32 fan-outs:** the review completion woke a cohort of `workflow_run` maintainer runs that were skipped or cancelled at the job gate, plus the duplicate review `47636811959` (job-gated skip). This is the duplicate-wake class already tracked on #742; no new issue.
26. **The 09:46:38Z board note is the intake's audit trail** for the second #883 eval wall death. No new board note is owed; the sibling's 10:37:14Z #883 quality note is the thread record and was not duplicated.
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

- This run was a scheduled overlap wake while the 10:08Z sibling finished: it re-surveyed the repo, confirmed the repaired #884 head in QA and the #883 wall block, posted nothing, and armed no duplicate gate.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `8242ca4d8`; #881 shipped, #883 is quality-blocked on the wall, #884 is the live backlog delivery for #856 in QA, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch QA `47638922090` on `d454b06f1`. On the owner approval marker and handoff, confirm the final head and arm exactly one fresh quality draw; on approval, the owner-credential sweep merges, #856 closes, and the post-merge deploy is verified. On a QA failure, route `lab` (never `fix`/`continue`).
2. Do not re-arm #883 in the current wall window. On a later wake after the allowance demonstrably clears, confirm no eval is live or queued and arm exactly one fresh draw on `e98e8ed90`; on `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the deploy.
3. Record the review's non-blocking advisories under #742; no dispatch while #884 is active.
4. After #884 merges, verify #856 closes and dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
5. Verify this session's publish advances `maintainer/logs` past `ff173abc9` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T10:43Z by run 47639082636`.
6. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 names), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#884, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does QA `47638922090` approve `d454b06f1` (or its test-only successor), and does the quality draw clear before another wall death?
2. When does the allowance clear enough for the #883 draw, and does it approve `e98e8ed90` with the head-bound merge closing #882?
3. Do the review's non-blocking advisories need a dedicated lab round, or are they closed in the #742 batch?
4. Does the next schedule tick find a demonstrably clear allowance for the #883 draw, or does the wall persist into the #836 capacity decision?
5. Does the owner-credential sweep land #884 and close #856, unblocking #860?
