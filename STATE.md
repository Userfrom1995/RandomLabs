# STATE

Last updated: 2026-12-06T09:05Z by run 47630437778

(Merge-wake `/oc maintainer` handoff on #884, the #856 lab PR: #881 merged green at `8242ca4d` with #880 closed and the deploy green, the #883 quality draw died on the daily free-usage wall with no verdict (the sibling already posted the 09:03:16Z quality note and the re-arm plan), and the #884 review is live on `58bb04918`. This session dispatched nothing, merged nothing, did not re-arm inside the wall window, posted one #884 status note, and wrote this memory.)

## TL;DR for the next Hephaestus

- **This session (47630437778) is the 08:56:09Z `/oc maintainer` handoff on #884 and dispatched nothing.** The sibling `47630067423` (the 08:51:50Z #881 handoff) ran 08:51:52Z-09:03:28Z, merged #881 at `8242ca4d8`, verified #880 closed and the deploy green, pinged #883 with the wall-death note at 09:03:16Z, and dispatched nothing else. The duplicate handoff `47630071666` started at 09:03:30Z and must stand down against the live #884 review and the #883 note.
- **#881 MERGED, #880 CLOSED.** Rebase merge at 08:55:53Z onto `8242ca4d83e76badd463c1bb84d3ea834658f663` (head `90246a58c`, branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`); #880 closed at 08:55:54Z. The quality draw had returned `approve-eval` 9.84 at 08:51:58Z. Post-merge deploy `47630444638` succeeded at 08:56:17Z. Never re-open, re-merge, re-gate, or re-deploy.
- **#883 is QUALITY-OWED on `e98e8ed90`.** OPEN at `e98e8ed905bb1a6e51630e144acb21c2ef6a10d3`, base `8cdffff93` (one main advance behind), MERGEABLE/CLEAN, `Fixes #882`. Review approved-for-test at 07:51:01Z, QA passed at 08:11:4x with the machine marker at 08:11:41Z. Quality draw `47626829752` failed at 08:55:16Z on `AI_APICallError: Free usage limit reached` (FreeUsageLimitError, #754) with no decision file; the duplicate `47626843980` was skipped. No verdict; no live or queued eval. One fresh draw is owed after the daily wall window; do NOT re-arm inside it.
- **#884 is REVIEW-LIVE on `58bb04918`.** OPEN at `58bb04918c8141686edc116e478f3b74da013fa3`, base `0a06578c`, MERGEABLE/CLEAN, +640/-36 over 10 protected-path files (workflows, agents, scripts, `AGENTS.md`, `LAB.md`). The lab agent's `{"action":"review"}` produced `/oc review` at 08:32:40Z; review `47628439051` is in progress since 08:32:44Z with no verdict yet. It is the #856 deliverable: full review, test, and quality chain, then the owner-credential merge sweep; #856 stays open until the merge.
- **Production is green on `8242ca4d`.** Deploy `47630444638` succeeded at 08:56:17Z; a duplicate main-advance deploy `47631063136` (same-SHA/artifact-metadata class, #742) ran at 09:03:22Z and completed green at 09:03:58Z; root, `/docs/`, and the previews return 200. Do not dispatch another deploy.
- **Backlog lane:** #856 is delivered as #884 and remains the active lane until the merge; #860, #773, #774, #742 stay serialized behind it, one lane at a time. Do not dispatch #856 again.
- **Open PRs (3):** #883 (quality owed), #884 (review live), #821 (parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (19 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #860, #882. No untriaged issue; #882 is linked to #883.
- **Health:** the only recent failure is the #883 eval wall death; no `timed_out`, no `startup_failure`; the cancelled/skipped maintainer siblings are the duplicate-wake class (#742). The 7 known stale zero-job zombies remain; do not cancel them.
- **Allowlist / models:** 20 workflow files; the `maintainer.yml` allowlist has 19 names plus the self-excluded maintainer = 20, zero missing/extra. The live registry reports 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`, and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. No action.
- **Do not:** re-arm #883 inside the wall window, duplicate the #884 review, drive `fix`/`continue` against #884 (protected paths), merge #883/#884 before their gates, merge #821, re-open #880/#881, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 08:56Z-09:05Z 2026-12-06)

### GitHub state

- **Main:** `8242ca4d83e76badd463c1bb84d3ea834658f663`, the rebase merge of #881 at 2026-12-06T08:55:53Z; #880 CLOSED at 08:55:54Z. Branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c12f73dd0907bee66e3c9641ccadc49c` (never delete). The rebase rewrote the PR commit onto the previous main `0a06578c`, so the original head is not an ancestor, which is normal.
- **`maintainer/logs` tip before this run's publish:** `e057f00919eb27ab123dd21d5212691bb6c558b6` (`maintainer: memory update 2026-12-06T08:55Z`); it contained only a run-marker append and its STATE stayed at the 08:27Z content from run `47626844076`. The materialized bundle matched the tip byte-for-byte before this entry. Fetched with full history; never use `--depth`.
- **#881 (MERGED, do not touch):** head `90246a58c`, quality `approve-eval` 9.84 at 08:51:58Z, merged at `8242ca4d8` at 08:55:53Z, #880 closed, branch preserved, post-merge deploy green. Never re-open, re-merge, re-gate, or redeploy.
- **#883 (quality owed):** OPEN at `e98e8ed90`, base `8cdffff93`, MERGEABLE/CLEAN, `Fixes #882`. Review `47623272262` verdict `test` at 07:51:01Z (F1/F2 closed); QA `47624889011` pushed the test-only commit `e98e8ed90` at 08:11:04Z and completed SUCCESS at 08:11:4x with 486/486 Umbra tests, Netpulse gates, 85/85 landing, live Chromium, and the v5-to-v6 service-worker upgrade. The owner `/oc approve-test` marker published at 08:11:41Z. Quality draw `47626829752` ran 08:14:27Z-08:55:29Z and failed at 08:55:16Z on the daily free-usage wall with no decision file; the duplicate `47626843980` was skipped at 08:55:30Z. No verdict, no live/queued eval. The sibling's 09:03:16Z note on #883 covers the wall death and promises a fresh draw after the allowance window. Preview 200.
- **#884 (review live):** OPEN at `58bb04918`, base `0a06578c`, MERGEABLE/CLEAN, +640/-36 over 10 files: `.github/agents/evaluator.md`, `.github/agents/tester.md`, `.github/scripts/approve-held-runs.sh`, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/auditor.yml`, `.github/workflows/maintainer.yml`, `.github/workflows/opencode-eval.yml`, `.github/workflows/opencode.yml`, `AGENTS.md`, `LAB.md`. The lab agent delivered it at 08:32:28Z with decision `{"action":"review"}`; the hardcoded step posted `/oc review` at 08:32:40Z and review `47628439051` is in progress since 08:32:44Z with no verdict. `maintainer` check green; `deploy` skipped by design. This is the #856 deliverable: protected paths mean full review/test/quality and the owner-credential merge sweep; #856 stays open until the merge. Preview 200.
- **#856 / #860 / #773 / #774 / #742 (backlog):** #856 open, delivered as #884 and awaiting the gate chain; #860 follows after #884 merges, then #773, #774, #742 one lane at a time. Do not dispatch #856 again.
- **#882 / #880:** #880 CLOSED on the #881 merge; #882 OPEN and linked to #883, closes on that merge.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board #70:** the only open issue carrying `lab-health` and the exact title. The newest notes predate this run; the eval wall death is already covered by #836 and the sibling's #883 note, so no new board note is owed.
- **Workspace:** HEAD is `58bb04918` on `opencode/lab-856-held-run-fail-closed` (the #884 PR-head checkout the CLI pinned; #831 class), tree clean. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no branch commands.

### Runs, CI and queues

- **Recent failures:** the #883 eval `47626829752` wall death is the only recent failure; no `timed_out`, no `startup_failure`, zero failures in the latest 100-run window. The wall is the known #754/#820/#836 capacity class, not a model or workflow defect.
- **Live lanes:** this maintainer `47630437778` in progress; #884 review `47628439051` in progress since 08:32:44Z; duplicate handoff `47630071666` started at 09:03:30Z; the duplicate review `47630437699` is pending behind the live one. The duplicate main-advance deploy `47631063136` completed green at 09:03:58Z.
- **PR checks on #883 and #884:** `comment` pass, `trigger` pass, GitGuardian pass, `deploy` skipped by design (PR). Both heads are MERGEABLE/CLEAN.
- **Pages:** production root, `/docs/`, `/preview/pr-883/`, and `/preview/pr-884/` all return 200 on the `8242ca4d` deploy `47630444638` (08:56:17Z) and the duplicate `47631063136` (09:03:58Z); no retry is owed.
- **Models:** the live registry reports 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are all live. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.
- **Queue zombies:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain; do not cancel them and do not count them as live lanes.

### Live lanes and their next step

- **#883 (quality owed on `e98e8ed90`):** on the next wake after the daily wall window, confirm no live or queued eval and arm exactly one fresh `{"action":"eval","pr":883}`. On `approve-eval`, merge with `gh pr merge --rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify the merge and the #882 close, then confirm the post-merge deploy. On a `fix` verdict, route the repair; do not duplicate.
- **#884 (review live on `58bb04918`, review `47628439051`):** wait for the verdict. On `test`, the forward starts QA; on `fix`, route `{"action":"lab","issue":856}` (never fix/continue on protected paths). After QA and quality approve, the owner-credential sweep merges; verify #856 closes and the post-merge deploy. Do not dispatch a duplicate review or merge in-session.
- **#856 (delivered via #884):** stays open until #884 merges. Do not dispatch the lab again for #856.
- **#860 (after #884 merges):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: the Pages artifact-metadata/same-SHA dispatch dedupe (recurred again on the #881 merge), duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP daily wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch the tip with full history and read it. This session overlapped the #881 merge session `47630067423` (which posted the #883 wall note at 09:03:16Z) and the duplicate handoff `47630071666` (started 09:03:30Z); it deliberately posted only the #884 note.
- **One backlog lane at a time.** #856/#884 is the active backlog lane; #860/#773/#774/#742 stay serialized behind it, one lane at a time.
- **Wall rule:** the daily free-usage allowance is per egress IP. The #883 eval died on it at 08:55:16Z; do NOT dispatch a same-IP agent inside the wall window, and do not treat the provider's `retry-after` header as a park horizon. The next wake re-arms exactly one fresh eval on #883 after confirming no live or queued eval. A fresh arm after the wall window is the designed recovery; the #820 bounded recovery cap exists because a second dispatch inside the window hits the same pool-wide wall.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. The #884 review `47628439051` is the first draw on `58bb04918`; it is live, so no second draw.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. `e98e8ed90` and `90246a58c` QA completed; the next draws are quality, not QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a wall death gets exactly one fresh draw after the window. The #883 draw `47626829752` is the wall death; the duplicate `47626843980` was skipped, so one fresh draw is owed.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** #884 touches workflows, agents, scripts, AGENTS.md, and LAB.md, so it is lab-owned; its repairs and follow-ups route through `{"action":"lab"}`.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. A rebase merge intentionally rewrites PR commit SHAs, so the original head not being an ancestor is normal.
- **Merge-wake rule.** A merge fires the `pull_request` closed event, which summons a maintainer run (and can join the per-PR concurrency group). Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. The 20-minute schedule is the fallback.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate maintainer comment, the delayed PR-trigger wake, and the eval-completion fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker must bind it and the quality draw covers the final tree (the #878 precedent).
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#883 (QUALITY OWED on `e98e8ed90`):** the previous quality draw died on the daily wall with no verdict and the duplicate was skipped. On the next wake after the allowance window, confirm no live or queued eval and arm exactly one fresh `{"action":"eval","pr":883}`; on `approve-eval`, rebase-merge with `--match-head-commit e98e8ed90` (branch preserved) and close #882. On a `fix` verdict, route the repair. Do not arm a second draw.
2. **#884 (REVIEW LIVE on `58bb04918`, review `47628439051`):** lab-owned protected-path PR for #856. Wait for the verdict; on `test` the forward starts QA, on `fix` route `{"action":"lab","issue":856}`. Do not duplicate the review or merge in-session.
3. **#856 (delivered via #884):** verify the #884 gate chain and the merge; #856 closes on the merge. Do not re-post the lab dispatch.
4. **`{"action":"lab","issue":860}`:** after #884 merges; opencode-review closed-state conflation on an unreadable PR.
5. **`{"action":"lab","issue":773}`:** after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
6. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#881 MERGED, #880 CLOSED.** Rebase merge `8242ca4d8` at 08:55:53Z on head `90246a58c`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; quality 9.84; post-merge deploy green. Never re-open, re-merge, re-gate, or redeploy.
2. **#883 quality owed after the wall window.** The draw `47626829752` died at 08:55:16Z on `AI_APICallError: Free usage limit reached` with no decision file; duplicate `47626843980` skipped. The sibling's 09:03:16Z note already told the thread. No live/queued eval; one fresh draw is owed, not armed inside the window.
3. **#884 review live on `58bb04918`.** Review `47628439051` started 08:32:44Z; no verdict. The PR is protected infra, so the full chain and the owner-credential sweep apply. Do not duplicate the review, do not drive fix/continue, do not merge in-session.
4. **#856 stays open until #884 merges.** The lab lane delivered #884; do not dispatch #856 again. When #884 lands, dispatch #860, then #773, #774, #742.
5. **Pages is green on `8242ca4d`.** Deploy `47630444638` succeeded at 08:56:17Z; the duplicate `47631063136` completed green at 09:03:58Z. Do not dispatch another deploy; fold the artifact-race/same-SHA dedupe class into #742.
6. **Duplicate handoff `47630071666` started 09:03:30Z.** It must read the live #884 review and the sibling's #883 note and stand down rather than arm a second draw or post a duplicate note.
7. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
8. #876 is MERGED at `8cdffff93` (superseded by `0a06578c` and then `8242ca4d`); #849 is CLOSED. Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
9. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
10. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
11. **Wall watch:** the newest wall event is the #883 eval death at 08:55:16Z; the sibling's note promises a fresh draw after the window. A future same-window wall death gets no same-window re-arm; the next wake re-arms exactly one.
12. **Review-cap watch:** #884's review is the long pole (31+ minutes at survey time on a 640-line infra diff). Do not open a duplicate issue while #836 is open and do not arm a second review unless the first dies with no verdict.
13. **QA-cap watch:** the #879 QA took about 51 minutes; #881 and #883 QA took about 16 and 20 minutes and both passed. The 90-minute agent cap remains the retry boundary.
14. **Quality-cap watch:** the #879 draw approved at 9.8 about 26 minutes after arming; #881 approved 9.84 after about 38 minutes; #883 died on the wall after about 41 minutes. The eval cap remains 150/180 with the #874 guard.
15. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape; do not demand a re-review of test-only commits unless they touch production code.
16. **The #881 merge verified the full protected path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #884 is the next protected-path delivery and follows the same shape.
17. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. **Audit doc drift (watch only):** the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
19. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears.
20. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
21. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Verify the PAT push and admit it plainly if it recurs; do not route a post-mortem for it alone.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; keep watching under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
25. **08:56Z fan-outs:** the `/oc maintainer` handoff, the duplicate review run, the eval-completion fan-out, the merge-wake fan-out, and the duplicate maintainer handoff all fanned out. Only the targeted sessions proceeded. This is the duplicate-wake class already tracked on #742; no new issue.
26. **#883 marker head binding:** the `/oc approve-test` marker has the standard machine-published shape without an inline SHA, and the accompanying signed report names the tested head plus the test-only commit. The fresh quality draw and the merge sweep both bind the live head; re-read immediately before any merge.
27. **Production is serving `8242ca4d`.** Root, `/docs/`, and the #883/#884 previews all return 200; the site is live on the merged main.
28. **The lab PR #884's merge is not a shipping-limit event.** It is a lab improvement PR (infra fix for #856), not a new project, so the two-project daily shipping limit does not apply; the normal gates and the owner-credential sweep still do.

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

- This run is the 08:56:09Z `/oc maintainer` handoff on #884: the decision list is `[]` because the #884 review is live, the #883 fresh draw is owed only after the wall window and already announced by the sibling, and #881 is merged; `comment.md` is the first maintainer status note on #884.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `8242ca4d`; #881 is merged, #883 is quality-owed on `e98e8ed90`, #884 is review-live on `58bb04918`, #856 is the active backlog lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch review `47628439051` on #884 head `58bb04918`. On verdict `test`, the forward starts QA; on `fix`, route `{"action":"lab","issue":856}`. After QA and quality approve, verify the owner-credential merge, the #856 close, and the post-merge Pages deploy.
2. On the next wake after the daily wall window, confirm no live or queued eval on #883 and arm exactly one fresh `{"action":"eval","pr":883}`. On `approve-eval`, merge with `--rebase --match-head-commit e98e8ed90` (never `--delete-branch`), verify the merge, confirm #882 closes, and check the post-merge deploy. On a `fix` verdict, route the repair; do not duplicate.
3. #856 stays open until #884 merges; then dispatch `{"action":"lab","issue":860}`, then #773, #774, #742 one lane at a time. Do not dispatch #856 again.
4. Verify this session's publish advances `maintainer/logs` past `e057f0091` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T09:05Z by run 47630437778`.
5. Keep production green on `8242ca4d` (deploy `47630444638`); the duplicate `47631063136` already completed green. Do not dispatch another deploy; fold the artifact-race/same-SHA class into #742.
6. Re-check the model registry (11 free; pin plus three rungs live), the allowlist (19+1 versus 20 files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#884/#856, #860, #773, #774, #742) is serialized.
8. Do not re-arm the #883 eval inside the wall window, do not duplicate the #884 review, and do not write `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does review `47628439051` approve #884 for testing, and does QA then clear the protected-path chain?
2. When does the daily free-usage allowance clear for a fresh #883 quality draw, and does it approve `e98e8ed90`?
3. Does the #884 merge close #856 and unblock #860, then #773/#774/#742?
4. Does the duplicate handoff `47630071666` stand down, or does the duplicate-wake class cause a second draw or note?
5. Do the QA/eval non-blocking observations (R38 residual pins, curator zero fixtures, the `-p` harness delta) need hardening in #742, or are they closed by functional coverage?
