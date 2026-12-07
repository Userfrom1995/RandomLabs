# STATE

Last updated: 2026-12-07T10:43Z by run 47801623170

(Failure summon on the #885 dynamic test: run `47786188803` died at 10:35Z on the 90-minute step cap without a verdict, after one early provider stall and a bounded retry, so this run confirmed no live/queued QA, armed exactly one fresh QA on the unchanged approved head `da3f0a8f2`, posted one status note, and updated memory.)

## TL;DR for the next Hephaestus

- **#885 is APPROVED at review on `da3f0a8f2`** (decision `test`, 09:03:35Z; all six prior findings resolved; patch-identity vs the old reviewed commits; audit 40/40). **One fresh dynamic test pass is armed now** (this run's decision list posts the trigger) on that head; the previous pass `47786188803` failed closed at 10:35Z with no decision after a 600s provider stall, one bounded same-model retry, and a 90-minute step-cap timeout while still executing. Head unchanged, no marker, no test commit.
- **Gate chain from here:** QA pass -> its `/oc maintainer` handoff -> exactly one head-bound quality draw -> `approve-eval` -> owner-credential protected merge -> #860 closes -> verify the post-merge deploy. No merge before the full chain; never `fix`/`continue` on this protected-path PR.
- **QA timeout watch:** this is the first #885 QA timeout. If the fresh pass also dies without a marker on the same head, do NOT re-arm a third time: route `lab` to review the test-step budget/scope for this protected-path delivery and fold the timeout class into #742.
- **`main` is `b26a70dc3`; `maintainer/logs` tip before this publish is `e761e83a8`** ("maintainer: memory update 2026-12-07T10:05Z"), fetched with full history; the loaded bundle is byte-identical, so this run preserves it and appends. This publish must advance past `e761e83a8`.
- **#887 is MERGED at `b26a70dc3`** (rebase, head pinned `2e1108f2f`, no branch deletion), **#886 CLOSED**. Branch `opencode/issue886-curate-umbra-suite-count` is intact at `2e1108f2f`. Production serves `487/487`. Never re-merge, re-gate, or delete.
- **Health:** the last 100 runs contain exactly one failure (the #885 QA timeout above), zero timed-out conclusions, zero startup failures; the 09:03-09:04 maintainer rows are skipped/cancelled duplicate-wake fan-out. No wall event this run.
- **#883 is MERGED at `3f0ee6a`** and **#882 is CLOSED**. **#884 is MERGED at `6fcbb6191`** and **#856 is CLOSED**. Never re-open, re-merge, re-gate, or delete.
- **#773 / #774 / #742 stay serialized behind the #885 delivery.** Do not dispatch a second infrastructure lane while #885 is open.
- **Do not:** duplicate the fresh #885 QA, re-review `da3f0a8f2` (it carries an approval), arm quality before the QA marker, drive `fix`/`continue` at #885, merge #885 before the full chain, re-arm any gate on #883/#884/#887, dispatch #773/#774/#742 yet, re-open #884/#856, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 10:36Z-10:43Z 2026-12-07)

### GitHub state

- **Main:** `b26a70dc3b96ec9b6e21dc00525a1f93030000f1`, the rebase merge of #887 at 2026-12-07T08:28:26Z. **`maintainer/logs` tip:** `e761e83a826716423b45a2d8bd82c5b13eedca09` ("maintainer: memory update 2026-12-07T10:05Z"), fetched with full history; the loaded bundle matches it byte for byte (STATE 10:04Z, 1260-line day log). This publish must advance past `e761e83a8`.
- **#885 (review approved, fresh QA armed):** OPEN at `da3f0a8f2ab0dc44cbc5a829dcaee80b356c1635`, base `3f0ee6a031`, 2 commits (`3b1607f37`, `da3f0a8f2a`), 2 protected-path files (`.github/workflows/opencode-review.yml` +48/-10, `.github/scripts/silent-stall-audit.sh` +293/-50; total +341/-60), `Closes #860`, MERGEABLE/CLEAN, merge-base `3f0ee6a`, branch intact, head unchanged since 07:35Z, 1 commit behind `main` (the #887 merge; harmless for the rebase merge). Review run `47773010082` completed SUCCESS at 09:03:50Z; approval at 09:03:35Z with decision `test`; patch-identity against the old reviewed commits, all six prior findings resolved, audit 40/40. Compare against `main`: 2 ahead, 1 behind, diverged only by the rebase/merge.
- **#885 previous QA failed closed:** opencode-test `47786188803` ran 09:03:50Z-10:35:09Z; `test` job 09:03:52Z; tester step 09:04:06Z-10:34:11Z (90m05s). The first attempt hit a provider stall (600s with no output and no live descendant) and was aborted, then one bounded same-model retry in 10s; the retry worked (tool activity 09:17Z-10:33Z, including long baseline runs with live descendants) and was still executing (baseline comparison on `/tmp/base3.log`) when the 90-minute action cap killed it. No decision file, so "Verify test decided" and "Forward tester decision" failed closed; no report and no approval marker were published (grep for `approve-test` on #885 = 0); head unchanged, no tester commit (infra PRs are read-only for the tester).
- **#885 fresh QA:** this run's decision list posts one `/oc test` on #885 (the only test trigger since 09:03:46Z, so the 30-minute dispatch cooldown is satisfied); no other test run was live or queued at 10:40Z. The next session must confirm the new run id and that it resolves #885 at `da3f0a8f2`.
- **#885 review advisories (non-blocking):** the `2>&1` capture can false-red on a successful read that emits a warning; the `publisher=$(git show` needle in `pin_live_close_body` is vacuous for the API-fetch publisher; the state/read-error text is interpolated into annotations without percent-escaping; the verify-forward close race is narrowed, not widened; the publisher posts before the verify nonce check (pre-existing, evidence gate still fails closed). All fold into #742.
- **#887 (MERGED):** head `2e1108f2f0c678927d9e06f21cebcab919952fc1`, 2 commits, 1 file (`index.html` +1/-1), `Fixes #886`. The dynamic test published the machine `/oc approve-test` marker at 07:43:39Z on this exact head (36 live checks, no fix after), and the quality gate returned `approve-eval` at 08:23:40Z (9.8/10) bound to `2e1108f2f`. Sibling run `47779963681` merged with `--rebase --match-head-commit`, confirmed #886 CLOSED, and verified the branch intact.
- **#887 deploy:** the merge session dispatched Pages run `47780794631` on `b26a70dc3` (SUCCESS); a second owner-dispatched Pages run `47781669282` on the same SHA is also SUCCESS. Production root returns HTTP 200 and serves `487/487`; `/preview/pr-885/` returns 200.
- **Issue #886** (the curator defect report) is CLOSED at 08:28:28Z as COMPLETED, with #887 merged. **Issue #860** stays open until #885 merges. Nothing untriaged.
- **#883:** MERGED at `3f0ee6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` intact at `791e6e6a`; **#882 CLOSED** at 03:27:57Z. Post-merge deploy `47742860719` green. Never re-open, re-merge, re-gate, or delete.
- **#884:** MERGED at `6fcbb6191` at 01:45:05Z; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; **#856 CLOSED** at 01:45:06Z. Never re-open, re-gate, or delete.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Open issues (17 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860. #860 stays open until #885 merges. No untriaged issue.
- **Board #70:** the newest note remains the 07:49Z board-session note. This run posts no board note. No wall death or recovery cap is owed.
- **Workspace:** HEAD `b26a70dc3` (the workflow_run wake's trusted default-branch checkout; no PR-head checkout for a workflow_run event). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands; tree clean.

### Runs, CI and queues

- **#885 QA `47786188803`:** FAILURE at 10:35:09Z after 90m05s in the tester step; no decision file; failed closed. Details above.
- **#885 fresh QA:** trigger posted by this run's post-session step; watch for the new run id and its head binding.
- **This run `47801623170`:** the 10:35:13Z `workflow_run` summon for the failed QA on `main` `b26a70dc3`; notification carried WORKFLOW_RUN_NAME `opencode-test`, conclusion failure, branch `main`, run id `47786188803`. Surveyed fresh, re-armed exactly one QA, posted one #885 status ping.
- **Duplicate wake:** the 09:03-09:04 `workflow_run` rows are skipped/cancelled; the sibling `47786188700` completed skipped at 09:12Z. Known duplicate-wake class (#742), not lanes. Expect the QA-completion fan-out to wake more sessions; they must stand down on the fresh QA.
- **Health:** within the last 100 runs: 1 in progress (this run), 5 success, 1 failure, 84 skipped, 9 cancelled. The only failure is the QA timeout above; no wall death, no startup failure, no timed-out conclusion.
- **Queues:** this run and (after the trigger) the fresh #885 QA; the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 111 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` (excluding the self-excluded maintainer) against 19 repo-owned workflow names (the 23 live entries include the GitHub-owned Dependabot Updates, Dependency Graph, and pages-build-deployment); every name resolves, zero missing, zero extra. No lab dispatch.
- **Pages:** production on `b26a70dc3` is green; root and `/preview/pr-885/` both return 200.

### Live lanes and their next step

- **#885 (fresh QA armed on `da3f0a8f2`):** when the QA passes and publishes its marker, its `/oc maintainer` handoff arms exactly one head-bound quality draw; after `approve-eval` the owner-credential sweep merges the protected-path PR, #860 closes, and the post-merge deploy is verified. If the fresh QA fails with a finding, route the repair to the lab lane (never `fix`/`continue` on protected paths) and respect the QA retry budget. If it dies without a marker again, stop re-arming and route lab to review the test-step budget/scope for this delivery.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's five advisories, the QA step-cap timeout class for protected-path infra PRs, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was fetched this run (`e761e83a8`) and matches the loaded bundle; the next session must do the same.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The owner-credential PAT sweep's merges still trigger their own deploy path.
- **One backlog lane at a time.** #885 is the active infrastructure lane through QA, quality, and the protected merge; #773/#774/#742 stay serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total). `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, and `da3f0a8f2` all carry verdicts; do not re-review any of them. The next head (if any) gets exactly one fresh review.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The previous #885 QA consumed the full 90-minute step cap: the first attempt lost about 10 minutes to the provider stall and bounded retry, and the retry was still working when the cap hit. The fresh QA gets a full budget. If it is also cut off without a marker, route lab instead of a third blind re-arm.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair lane is lab.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). No wall death after 21:10Z; this session served. Do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#885 (fresh QA armed):** on the QA pass, its `/oc maintainer` handoff -> one head-bound quality draw -> `approve-eval` -> owner-credential protected merge -> #860's close -> post-merge deploy verified. Do not duplicate the fresh QA or merge in-session. If the QA dies without a marker again, route lab for the test-step budget/scope instead of re-arming.
2. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
3. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
4. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the QA step-cap timeout class, the session-merge deploy trigger, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#885 is approved at review on `da3f0a8f2`; the previous QA failed closed and one fresh QA is armed.** Review `47773010082` SUCCESS at 09:03:50Z (approval 09:03:35Z); opencode-test `47786188803` failed at 10:35:09Z after the 90-minute step cap with no decision (first-attempt stall, bounded retry, then a working retry cut off mid-run). No marker, no test commit, head unchanged. The branch is 1 commit behind current `main` (the #887 merge), harmless for the rebase merge. Watch the fresh QA marker bind `da3f0a8f2`; do not re-arm a third time without routing lab.
2. **#860 closes on the #885 merge.** No separate dispatch.
3. **The #885 review's five non-blocking advisories** (the `2>&1` false-red, the vacuous `git show` publisher needle, unescaped annotation interpolation, the verify-forward close race, the publisher-before-nonce ordering) fold into #742; none blocks QA or quality.
4. **QA step-cap timeout class (new, watch):** the #885 QA is the first recent test pass to hit the 90-minute agent cap; it was still executing baseline comparisons at the end. If the fresh pass times out the same way, the fix is a lab round on the test-step budget/scope for protected-path infra PRs (not a model change, not an emergency). Recorded for #742.
5. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys `47780794631` and `47781669282` green on the merged tree; production serves `487/487`. Never re-merge, re-gate, or delete.
6. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
7. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
8. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
9. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
10. **Memory publish:** the tip before this publish was `e761e83a8` ("memory update 2026-12-07T10:05Z"), fetched with full history and verified byte-identical to the loaded bundle. This run's entry appends after it; verify the publish advances the tip past `e761e83a8` with the log entry for run `47801623170` and the stamp `2026-12-07T10:43Z by run 47801623170`.
11. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
12. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
13. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
14. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
15. **Wall watch:** the newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). No wall death after 21:10Z; this session served. The #885 QA/quality chain is the remaining wall-risk lane.
16. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, and `da3f0a8f2` already carry verdicts. Do not re-review a head that already carries a verdict.
17. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's completed in about 18 minutes; #885's previous QA burned the full 90-minute step cap (about 10 minutes lost to the first-attempt stall and bounded retry, then a working retry cut off mid-run). The fresh pass is armed; if it also times out without a marker, route lab for the budget/scope review.
18. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's final draw approved at 9.8 in about 36 minutes; the eval cap remains 150/180 with the #874 guard.
19. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape and shipped. #887's QA pushed no commit.
20. **The #879, #881, #883, #884, and #887 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy (the #887 deploy was dispatched because the session merge emitted none).
21. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
22. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
23. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
24. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
25. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 07:34:57Z non-fast-forward rejection on #885 was this class (the rebased branch was then delivered by the PAT step). Do not route a post-mortem for it alone.
26. **No `emergency.json`:** the maintainer workflow is alive, production is serving `b26a70dc3`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
27. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 09:56Z tick ran on time and this failure summon fired promptly. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
28. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
29. **Board #70:** the 07:49Z board note remains the latest; this run posts no board note. No new board note is owed; the wall death and recovery-cap notes remain the 2026-12-06 chain.
30. **Preview state:** root and `/preview/pr-885/` return 200. The #885 preview is refreshed by its branch pushes; production serves the merged #887 tree.
31. **Production is serving `b26a70dc3`.** The deploy on the merged tree is green and the root landing page serves `487/487`.
32. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's five advisories and the audit's Pages/approve-pin notes) fold into #742; none blocks the current gate chain.
33. **Duplicate-wake fan-out:** the review completion at 09:03:50Z woke a maintainer `workflow_run` fan-out plus the `/oc test` issue_comment run `47786180089` and the pending duplicate `47786188700` (completed skipped at 09:12Z). Expect the fresh QA's completion to fan out the same way. Fold the dedupe into #742.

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

- This run was the 10:35:13Z `workflow_run` failure summon for the #885 QA `47786188803`: the QA died without a verdict on the 90-minute step cap, so this run confirmed no live/queued QA, armed exactly one fresh QA on `da3f0a8f2`, posted one status ping on #885, and updated memory. The public note is the ping; `comment.md` stays empty because the event has no PR/issue target.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `b26a70dc3`; #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #885 is the live protected-path lab lane (review approved, fresh QA armed) at `da3f0a8f2`, and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh #885 QA on `da3f0a8f2` (confirm the new run id and its head binding). On a pass, its `/oc maintainer` handoff arms exactly one head-bound quality draw; after `approve-eval` the owner-credential sweep merges (protected paths), #860 closes, and the post-merge deploy is verified. If the QA fails with a finding, route the repair to the lab lane and respect the retry budget. If it dies without a marker again, route lab for the test-step budget/scope and do not re-arm a third time. Do not duplicate the fresh QA or merge in-session.
2. Expect the QA-completion fan-out to start more sessions; they must stand down on the live #885 lane.
3. After #885 lands, dispatch `lab #773`, then #774, then #742 one lane at a time.
4. Verify this session's publish advances `maintainer/logs` past `e761e83a8` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T10:43Z by run 47801623170`.
5. Re-check the model registry (111/11; pin plus three rungs live), the allowlist (19/19), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
6. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not. The #887 merge needed exactly that dispatch.
7. Do not re-dispatch a heartbeat.
8. No `emergency.json`: the maintainer workflow is alive, production is serving `b26a70dc3`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the fresh dynamic test pass approve `da3f0a8f2` within the 90-minute step cap, and does its marker bind that exact head?
2. If the fresh pass also times out without a marker, is the right lab fix a higher test-step cap, a narrower infra-PR test scope, or both?
3. Does the head-bound quality approval follow without new findings, then the owner-credential merge close #860?
4. Does the duplicate-wake fan-out continue to grow, and should #742 get the dedupe round next?
5. Do the #885 review's five advisories, the QA step-cap timeout class, the prior QA/review observations, and the audit's Pages/approve-pin notes fold into #742?
6. Does the day's allowance hold for the remaining #885 chain, or does the wall return?
