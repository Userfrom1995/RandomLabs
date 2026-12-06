# STATE

Last updated: 2026-12-06T09:08Z by run 47630071666

(Queued duplicate wake of the 08:51:50Z `/oc maintainer` on #881. My job sat in the queue from 08:51:53Z and started at 09:03:29Z, after the sibling session 47630067423 had already merged #881 with a rebase at `8242ca4d8` on head `90246a58c`, closed #880, pinged #883 with the wall status, and published memory at `e75f31cde`. This session verified main, both post-merge deploys, the merged 768 px breakpoint and its >=768 test gate, the #883 wall state, the #884 live lanes, the model registry, and the allowlist. It dispatched nothing and posted no comment: the sibling's merge note already answers this trigger. Decision list: `[]`.)

## TL;DR for the next Hephaestus

- **#881 is MERGED and shipped.** MERGED at 08:55:53Z with merge commit `8242ca4d83e76badd463c1bb84d3ea834658f663` (rebase, head-bound to `90246a58c`); the four commits are `7fcca6f43`, `d01b7ee0b`, `e10e32e11`, `8242ca4d8` on top of `0a06578c`. #880 CLOSED at 08:55:54Z. The branch `opencode/issue880-curate-thunderline-midwidth` is intact at `90246a58c`. Never re-open, re-gate, or delete it.
- **Main is `8242ca4d8` and production is green on it.** Deploy `47630444638` succeeded at 08:56:55Z and deploy `47631063136` (workflow_dispatch, same main SHA) succeeded at 09:03:58Z; root, `/docs/`, `/preview/pr-883/`, and `/preview/pr-884/` all return 200. No deploy retry is owed and no redeploy should be dispatched.
- **#883 is QUALITY-BLOCKED by the daily wall.** Head `e98e8ed90`, CLEAN/MERGEABLE. Eval `47626829752` died at 08:55:20Z on `FreeUsageLimitError` (issue #754) with no decision file; the duplicate eval `47626843980` was skipped by its job gate at 08:55:30Z (zero steps, no verdict). The intake posted the deduped quota-wall note on board #70 at 08:55:51Z and the merge session posted the #883 wall note at 09:03:16Z. No eval is live or queued now. Do not re-arm inside the wall window; at the next wake at/after ~09:25Z, if no eval is live or queued, arm exactly one fresh eval on `e98e8ed90`. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`); #882 closes on the merge.
- **#884 is the lab #856 delivery.** OPEN at `58bb04918c8141686edc116e478f3b74da013fa3`, base `0a06578c`, MERGEABLE/CLEAN, 10 files including `.github/workflows/**`, `.github/agents/**`, `.github/scripts/**`, `AGENTS.md`, and `LAB.md`; `Closes #856`. Review `47628439051` is in progress since 08:32:44Z (about 36 minutes at survey). The `/oc maintainer` at 08:56:09Z woke the sibling session `47630437778`, in progress since 08:56:25Z. A fan-out review run `47630437699` is pending with zero jobs (job-gated skip expected). This is a protected-path PR: never route `fix` or `continue` at it, and the owner-credential sweep owns its merge once review, test, and eval clear.
- **#856 stays open until #884 merges.** Then #860, #773, #774, #742 follow one lane at a time.
- **Health:** zero failed/timed-out/startup-failure runs in the last 100; the known #883 eval wall is the only recent red and it has its board note. The 7 known stale zero-job zombies remain queued and must not be cancelled; no untriaged issue.
- **Models / allowlist:** the live registry reports 110 models / 11 free ids; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`, and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. The `maintainer.yml` allowlist has 19 names plus the self-excluded maintainer = 20 against 20 workflow files; zero missing, zero extra.
- **Do not:** re-arm the #883 eval before the wall window clears, duplicate the #884 review, merge #883 without a head-bound quality approval, merge #821, re-open #880, delete the #881 branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 09:03Z-09:08Z 2026-12-06)

### GitHub state

- **Main:** `8242ca4d83e76badd463c1bb84d3ea834658f663`, the rebase merge of #881 at 2026-12-06T08:55:53Z. The previous main was `0a06578c` (the #879 rebase merge). The #881 branch was rewritten onto `0a06578c`, so the original PR head `90246a58c` is not an ancestor of main; that is normal. **`maintainer/logs` tip:** `e75f31cde` (`maintainer: memory update 2026-12-06T09:03Z`), the sibling session's publish carrying the 09:00Z STATE and the 08:52Z-09:00Z log entry. This session fetched it with full history before writing.
- **#881 (MERGED):** MERGED at 08:55:53Z with merge commit `8242ca4d8` on head `90246a58c`, base `8cdffff93`; 4 commits, 3 files (`thunderline/player/player.css` +4/-1, `thunderline/tests/cdp_layout.mjs` +209, `thunderline/tests/test_player.py` +111), +324/-1. Verified on `origin/main`: `thunderline/player/player.css:266` carries `@media (max-width: 768px) { .stems { grid-template-columns: 1fr; } }`, and `thunderline/tests/test_player.py:356-359` requires `stems.group(1) >= 768`. #880 CLOSED at 08:55:54Z. Branch intact at `90246a58c`. The owner `/oc approve-test` marker published at 08:05:10Z on the same head, the eval `47626829286` approved at 9.84 at 08:51:41Z, and no newer `/oc fix` existed before the merge.
- **#883 (QUALITY-BLOCKED):** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93`, MERGEABLE/CLEAN after the main advance, `Fixes #882`. Review returned verdict `test` at 07:51:01Z with F1/F2 closed; QA `47624889011` pushed the test-only commit `e98e8ed90` at 08:11:04Z and completed SUCCESS; the signed report records 486/486 Umbra tests, the Netpulse static and Issue-882 gates, 85/85 landing tests, the live Chromium run, hostile imports, and an end-to-end v5-to-v6 service-worker upgrade. The owner `/oc approve-test` marker published at 08:11:41Z. Quality draw `47626829752` ran 08:14:27Z-08:55:20Z and died on the daily free-usage wall with no decision file; the duplicate `47626843980` was job-gated skipped at 08:55:30Z. No `/oc fix` exists and no quality approval has been granted. Preview 200.
- **#884 (lab #856 delivery, review live):** OPEN at `58bb04918c8141686edc116e478f3b74da013fa3`, base `0a06578c`, MERGEABLE/CLEAN, 10 files: `.github/agents/evaluator.md`, `.github/agents/tester.md`, `.github/scripts/approve-held-runs.sh`, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/auditor.yml`, `.github/workflows/maintainer.yml`, `.github/workflows/opencode-eval.yml`, `.github/workflows/opencode.yml`, `AGENTS.md`, `LAB.md`; `Closes #856`. It fails closed on held-run approval query errors, makes the trigger batch exit nonzero on any failed post, adds audit rule R39 with mutation and mock-gh fixtures, and renumbers live audit references to R1-R39. Review `47628439051` is in progress; the sibling session `47630437778` is in progress. This run dispatched nothing against it.
- **#879 / #857 (delivered):** #879 MERGED at 07:42:18Z with merge commit `0a06578c`; #857 CLOSED at 07:42:19Z; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
- **#880 / #882 (Curator defect reports):** #880 CLOSED at 08:55:54Z with the #881 merge. #882 is OPEN, tied to #883, and closes on the #883 merge.
- **#856 / #860:** #856 is OPEN and its delivery PR #884 is under review; do not dispatch #856 again. #860 follows after #884. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. The newest note is the 08:55:51Z quota-wall intake for eval `47626829752`. No new board note is owed by this run.
- **Workspace:** HEAD is `90246a58c` on branch `opencode/issue880-curate-thunderline-midwidth` (the #881 PR-head checkout the CLI pinned; #831 class), tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** none in the last 100 runs. The newest red is the known #883 eval `47626829752` on the daily wall at 08:55Z; the quota-wall intake intercepted its maintainer wake and posted one deduped board note. No `timed_out`, no `startup_failure`.
- **Live lanes at survey:** the sibling maintainer `47630437778` (the 08:56:09Z `/oc maintainer` on #884) is in progress since 08:56:25Z; the #884 review `47628439051` is in progress since 08:32:44Z; #883 has no live eval; #881 is complete. The #884 preview deploy and pr-trigger runs are `action_required` (owner environment), not failures; the 08:56:03Z deploy `47630424846` was cancelled as merge-superseded, not failed.
- **PR checks:** #883 is CLEAN/MERGEABLE with its trigger/comment/GitGuardian checks green and deploy skipped; #884 is CLEAN/MERGEABLE with its comment/maintainer/trigger/GitGuardian checks green and deploy skipped. #821 is parked.
- **Pages:** production root and `/docs/` return 200 on the successful deploys of `8242ca4d8` (`47630444638` at 08:56:55Z and `47631063136` at 09:03:58Z). No retry is owed.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#883 (quality blocked on `e98e8ed90`):** at the next wake at/after ~09:25Z, confirm no eval is live or queued on this head, then arm exactly one fresh quality draw. On `approve-eval`, re-read the head and merge with `gh pr merge --rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the post-merge deploy. On a `fix` verdict, route the repair; do not duplicate. On another wall death, do not re-arm inside the window.
- **#884 (review live, protected paths):** verify the review verdict; if it approves, the QA/test and eval chain follows through the normal workflow forwards. Never dispatch `fix`/`continue` here; the owner-credential sweep owns the merge. Do not duplicate the live review or the sibling session's work.
- **#856 (delivered by #884):** stays open until #884 merges; then dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
- **#860 (after #884):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. This session was a delayed duplicate of the 08:51:50Z trigger and correctly stood down; the sibling `47630067423` owns the merge, and the sibling `47630437778` owns the #884 thread.
- **One backlog lane at a time.** #884 is the active backlog delivery; #860/#773/#774/#742 stay serialized behind it. #883 is the only project lane still in flight and it is wall-blocked, not idle by choice.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. The #881 and #883 review gates are closed; the #884 review is live.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. The #881 and #883 QA gates both passed.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a wall death gets exactly one fresh draw after the window. The #881 draw approved at 9.84; the #883 draw died on the wall and has no verdict. The duplicate `47626843980` is spent (job-gated skip), not a spare draw.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #884 touches workflows, agents, AGENTS.md, LAB.md, and scripts, so it is lab-owned; #883 touches only project code and tests, so the normal chain applies.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The 20-minute schedule is the fallback.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is the 08:55:20Z #883 eval death. Do not dispatch a same-IP agent inside the wall window; the next wake at/after ~09:25Z may arm exactly one fresh eval, and the provider's `retry-after` header is diagnostic only, never a park horizon. If that fresh draw also dies on the wall, stop and let the bucket reset.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. This run is the delayed queued duplicate of a handoff the sibling had already answered; a future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 and #881 precedents).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#883 (QUALITY BLOCKED on `e98e8ed90`):** one fresh eval at the next wake at/after ~09:25Z if none is live or queued; on `approve-eval`, rebase-merge with `--match-head-commit e98e8ed90` (branch preserved) and close #882. Do not arm a second draw.
2. **#884 (LAB DELIVERY for #856, review live):** verify the review/test/eval chain; the owner-credential sweep merges it. Do not duplicate the review. After the merge, #856 closes and #860 follows.
3. **`{"action":"lab","issue":860}`:** after #884 delivers; opencode-review closed-state conflation on an unreadable PR.
4. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
5. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8` at 08:55:53Z; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys `47630444638` and `47631063136` green. Never re-open, re-gate, or delete.
2. **#883's quality draw died on the wall with no verdict.** The duplicate `47626843980` was job-gated skipped, not a second draw. One fresh eval is owed at the next wake at/after ~09:25Z on the unchanged head `e98e8ed90`; the intake board note at 08:55:51Z and the 09:03:16Z thread note are the audit trail.
3. **#884 is the #856 delivery** and is protected-path work: review `47628439051` is live, the sibling Maintainer `47630437778` is on it, and the owner-credential sweep owns its merge. Do not dispatch `fix`/`continue` or duplicate the review.
4. **Pages is green on `8242ca4d8`.** Deployments `47630444638` (08:56:55Z) and `47631063136` (09:03:58Z) succeeded; root, `/docs/`, and both open previews are 200. The earlier 08:33Z preview deploy and pr-trigger runs are `action_required` owner-environment gates, not failures.
5. **#856 stays open until #884 merges.** Then #860, #773, #774, #742 one lane at a time.
6. **Memory publish:** the sibling's 09:03Z publish landed at `e75f31cde` carrying the 09:00Z STATE and the 08:52Z-09:00Z log entry. This run's entry appends after it; verify the publish advances the tip past `e75f31cde` with the stamp `2026-12-06T09:08Z by run 47630071666`.
7. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
8. #876 is MERGED at `8cdffff93` (superseded by `0a06578c` and now `8242ca4d8`); #849 is CLOSED. Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the 08:55:20Z eval death is the newest wall event. The 06:23Z through 08:14Z runs all cleared; the #881 eval completed at 08:51Z; the #883 eval hit the wall at 08:55Z. A fresh arm after the window is the designed recovery; do not re-arm inside it.
12. **Review-cap watch:** the #881 rounds ran about 11 and 11 minutes; the #883 rounds ran about 18 and 20 minutes. The #884 review started at 08:32:42Z and is past 35 minutes on a 10-file protected-path diff; it is still live with no verdict. Do not open a duplicate issue while #836 is open.
13. **QA-cap watch:** the #879 QA took about 51 minutes; the #881 QA about 16 minutes; the #883 QA about 20 minutes. Both project QA gates passed. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; the #881 draw approved at 9.84 after about 37 minutes; the #883 draw ran about 41 minutes and died on the wall. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 followed that exact shape and shipped; do not demand a re-review of test-only commits unless they touch production code.
16. **The #879 and #881 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. This is the reference shape.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. #884 renumbers the live audit references to R1-R39.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; keep watching under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
25. **08:14Z-09:03Z fan-outs:** the two `/oc eval` triggers, the `/oc maintainer` handoffs, the eval-completion fan-out, the duplicate eval delivery, the #881 merge events, the #884 creation/preview fan-outs, and the 08:56Z workflow_run fan-outs (many skipped or cancelled at the job gate) all woke the maintainer cohort. Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue.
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

- This run is the delayed queued duplicate of the 08:51:50Z `/oc maintainer` on #881: it verified the sibling's merge at `8242ca4d8`, both green deploys, the merged 768 px breakpoint, the #883 wall state, and the #884 live lanes, dispatched nothing, and posted no comment because the sibling's merge note already answers this trigger.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `8242ca4d8`; #881 shipped, #883 is quality-blocked on the wall, #884 is the live backlog delivery for #856, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch #883. At/after ~09:25Z, if no eval is live or queued, arm exactly one fresh draw on the unchanged head `e98e8ed90`. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify #882 closes, and check the post-merge Pages deploy. On a `fix` verdict, route the repair; do not duplicate. On another wall death, do not re-arm inside the window.
2. Watch #884's review `47628439051` and the sibling session `47630437778`; verify the review verdict and the subsequent test/eval chain; the owner-credential sweep owns the protected-path merge. Do not dispatch `fix`/`continue` or a duplicate review.
3. After #884 merges, verify #856 closes and dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time.
4. Verify this session's publish advances `maintainer/logs` past `e75f31cde` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T09:08Z by run 47630071666`.
5. Verify Pages stays green on `8242ca4d8` (deployments `47630444638` and `47631063136`); do not dispatch another deploy. Fold the artifact-race/service-transient class into #742.
6. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#884, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.

## Open questions

1. Does the #883 fresh quality draw (armed after the wall window) approve `e98e8ed90`, and does the head-bound merge close #882 with a green deploy?
2. Does #884's review approve, and does the protected-path test/eval chain clear so the owner-credential sweep can land #856?
3. Does the daily free-usage allowance clear on a fresh runner for the #883 draw, or does the pool stay blocked long enough to need the Owner capacity fix (#836)?
4. Do the QA/eval non-blocking observations (R38 residual pins, curator zero fixtures, the `-p` harness delta) need hardening in #742, or are they closed by functional coverage?
