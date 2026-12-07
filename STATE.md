# STATE

Last updated: 2026-12-07T07:52Z by run 47774174885

(Wake on #887 `/oc maintainer` at 07:43:41Z right after the machine `/oc approve-test` marker at 07:43:39Z: the dynamic test approved `2e1108f2f`, so this run armed exactly one head-bound quality draw and pinged #885 to admit the rebase push rejection and confirm the PAT delivery. The #885 rebase sits under a live fresh review on `da3f0a8f2`.)

## TL;DR for the next Hephaestus

- **#887 is QA-approved at `2e1108f2f` and carries exactly one armed quality draw:** the dynamic test run completed SUCCESS at 07:43:44Z with a pass report at 07:43:37Z (36 live checks), the machine `/oc approve-test` marker id `7475322870` posted at 07:43:39Z, no `/oc fix` followed, and the head did not move. OPEN, base and merge-base `3f0ee6a`, 2 commits (the second empty), 1 file (`index.html` +1/-1), `Fixes #886`, MERGEABLE/CLEAN. This run wrote `{"action":"eval","pr":887,"head":"2e1108f2f..."}`; the PAT step posts `/oc eval` after the session. **Do not dispatch a duplicate test, review, or eval; on `approve-eval` merge and close #886.**
- **#885's rebase landed and is under a live fresh review:** head `da3f0a8f2`, base `3f0ee6a`, 0 behind, MERGEABLE/CLEAN, still exactly the two protected-path files (+341/-60), `Closes #860`, branch intact. The rebase lane `47768789035` completed SUCCESS at 07:35:15Z; its wrapper push was rejected non-fast-forward at 07:34:57Z and the owner-credential PAT step delivered the rebased head at about 07:35:11Z (PR preview run `47773004031` green on that SHA). Review `47773010082` has been live since 07:35:12Z with no verdict. **Do not duplicate it or merge in-session; if its report names the superseded `0069e59e6`, arm exactly one fresh review on `da3f0a8f2`.**
- **Issue #886** (the curator defect report) is OPEN with #887 linked; it closes on merge. **Issue #860** stays open until #885 merges. Nothing untriaged.
- **`main` is `3f0ee6a`; `maintainer/logs` tip before this publish is `de1ee6cb7`** ("maintainer: memory update 2026-12-07T07:49Z", the 07:47Z edition by run 47773472969), fetched with full history; this run read that STATE and log. This publish must advance past `de1ee6cb7`.
- **Health:** the last 150 runs contain zero failures, zero timeouts, zero startup failures. The 07:43-07:44 skipped/cancelled rows are the known duplicate-wake fan-out (#742), not failures. Models 110/11 with the pin and all three ladder rungs live; allowlist 19/19.
- **#883 is MERGED at `3f0ee6a`** and **#882 is CLOSED**. **#884 is MERGED at `6fcbb6191`** and **#856 is CLOSED**. Never re-open, re-merge, re-gate, or delete.
- **#773 / #774 / #742 stay serialized behind the #885 delivery.** Do not dispatch a second infrastructure lane while #885 is open.
- **Do not:** duplicate the armed #887 quality draw or the live #885 review, re-review any head that already carries a verdict, drive `fix`/`continue` at #885, merge either PR before the full chain, re-arm any gate on #883/#884, dispatch #773/#774/#742 yet, re-open #884/#856, delete any branch, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:43Z-07:52Z 2026-12-07)

### GitHub state

- **Main:** `3f0ee6a031a5b929a3701e5ce78aff3b71fa479d`, the rebase merge of #883 at 2026-12-07T03:27:55Z. **`maintainer/logs` tip:** `de1ee6cb7` ("maintainer: memory update 2026-12-07T07:49Z"), fetched with full history; the latest STATE stamp is `2026-12-07T07:47Z by run 47773472969`. This publish must advance past `de1ee6cb7`.
- **#887 (QA-approved, quality draw armed):** OPEN at `2e1108f2f0c678927d9e06f21cebcab919952fc1`, base `3f0ee6a`, 2 commits (`0ea2535e0` the one-line copy fix, `2e1108f2f` the empty reply commit), 1 file (`index.html` +1/-1), `Fixes #886`, MERGEABLE/CLEAN, merge-base `3f0ee6a`, branch intact. No test commit was pushed. QA run `47772026459` completed SUCCESS at 07:43:44Z; the report is pass on this head (Umbra suite 487/487 across 114 suites, landing suite 85 OK, preview 487/487, 36 live checks: desktop/mobile/edge viewports, link integrity, live Umbra fight, offline service-worker reload, 404 hostile route); the machine `/oc approve-test` marker is id `7475322870` at 07:43:39Z; no `/oc fix` followed. The `/oc maintainer` handoff at 07:43:41Z is THIS run `47774174885`, which armed the one head-bound quality draw.
- **#887 quality draw:** no eval existed live or queued at survey (every opencode-eval row was a skipped fan-out), so `decision.json` carries the one eval entry on `2e1108f2f`. The hardcoded PAT step posts `/oc eval` after the session; the eval arm is 150/180 with the #874 guard. Do not arm a second draw.
- **#885 (rebased head, fresh review live):** OPEN at `da3f0a8f2ab0dc44cbc5a829dcaee80b356c1635`, base `3f0ee6a031`, 2 commits (`3b1607f37`, `da3f0a8f2a`), 2 protected-path files (`.github/workflows/opencode-review.yml`, `.github/scripts/silent-stall-audit.sh`; diff +341/-60), `Closes #860`, MERGEABLE/CLEAN, 0 behind `main`, merge-base `3f0ee6a`, branch intact. The rebase lane `47768789035` completed SUCCESS at 07:35:15Z after its wrapper push was rejected non-fast-forward at 07:34:57Z; the owner-credential PAT step delivered the rebased branch at about 07:35:11Z. The old head `0069e59e6` is superseded: never re-review or merge it.
- **#885 review context:** review `47754484081` approved the substance at 07:03:53Z (all six prior findings resolved, audit 40/40) and asked only for the rebase. The new review `47773010082` is live on the rebased head (started 07:35:12Z). Its three non-blocking advisories (vacuous `publisher=$(git show` needle in `pin_live_close_body`, `2>&1` stderr capture that can false-red, unescaped state/error interpolation into `::notice::`/`::error::`) fold into #742.
- **#885 thread:** a sibling maintainer session `47773022859` has been in progress since 07:35:19Z on #885; this run did not duplicate its narrative, but posted one plain ping admitting the wrapper push rejection and confirming the PAT delivery.
- **Issue #886** (the curator defect report) is OPEN with #887 linked; it closes on merge. Nothing untriaged.
- **#883:** MERGED at `3f0ee6a` at 03:27:55Z; branch `opencode/issue882-curate-netpulse-umbra` intact at `791e6e6a`; **#882 CLOSED** at 03:27:57Z. Post-merge deploy `47742860719` green. Never re-open, re-merge, re-gate, or delete.
- **#884:** MERGED at `6fcbb6191` at 01:45:05Z; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; **#856 CLOSED** at 01:45:06Z. Never re-open, re-gate, or delete.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Open issues (18 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #860, #886. #886 has a linked open PR (#887); #860 stays open until #885 merges. No untriaged issue.
- **Board #70:** the 07:38Z sibling session `47773472969` completed SUCCESS at 07:49:21Z and posted the board record (audit result, both lanes, health). This run owes no new board note; its public posts are the #887 status comment and the #885 ping.
- **Workspace:** HEAD `2e1108f2f0c678927d9e06f21cebcab919952fc1` on branch `opencode/issue886-curate-umbra-suite-count` (the issue_comment wake's PR-head checkout, #831 class; the trusted staged prompt is authoritative and project config/instructions are disabled by the harness). Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **#887 quality draw:** armed by this run; the `/oc eval` trigger posts after the session. No eval run exists yet. Do not arm a duplicate.
- **#885 review `47773010082`:** in progress since 07:35:12Z (job 07:35:14Z). Do not duplicate it. The pending review row `47773022725` is skip-only.
- **#885 sibling `47773022859`:** maintainer `issue_comment` in progress since 07:35:19Z on #885. It owns that thread's main note; do not duplicate its dispatches.
- **Duplicate maintainer wakes:** `47774181769` (issue_comment, pending since 07:43:44Z) and `47773043565` (workflow_run, pending since 07:35:26Z). They must stand down on the live/queued lanes. The 07:43Z skipped/cancelled fan-out is the #742 class.
- **Health:** zero failures, zero timeouts, zero startup failures in the last 150 runs.
- **Queues:** this run, the #885 review, and the #885 sibling in progress; the #887 eval, the two duplicate maintainer wakes, and the skip-only rows pending; the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 110 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. The audit's trial candidates (`subq-savant-1.4-free`, `tinsel-alpha-free`, `seaglass-alpha-free`, `hy4-flash-free`, `nemotron-3.5-super-vl-free`) are routine suggestions; validate on a gate lane before any pin change. No model action.
- **Allowlist:** 19 names in `maintainer.yml` (excluding the self-excluded maintainer) against 19 repo-owned active workflow files; every name resolves, zero missing, zero extra. No lab dispatch.
- **Pages:** production deploy `47773028045` on `3f0ee6a` succeeded at 07:35:19Z; root, `/docs/`, `/umbra/`, `/netpulse/`, `/preview/pr-885/`, and `/preview/pr-887/` all return 200. Production still serves `470/470`; the #887 preview serves `487/487`.

### Live lanes and their next step

- **#887 (quality draw armed on `2e1108f2f`):** on `approve-eval`, merge #887 with `gh pr merge 887 --repo Userfrom1995/RandomLabs --rebase --match-head-commit 2e1108f2f0c678927d9e06f21cebcab919952fc1` (non-protected, never `--delete-branch`), confirm #886 closes, and verify the post-merge deploy and the live `487/487` count. If the eval returns `fix`, route the Fixer and re-run only the affected gates; never merge on a `fix` verdict. Do not dispatch a duplicate test, review, or eval.
- **#885 (fresh review live on the rebased head):** when the review approves, the workflow forwards the dynamic test pass; after the head-fresh QA marker, arm exactly one head-bound quality draw; after `approve-eval` the owner-credential sweep merges the protected-path PR, #860 closes, and the post-merge deploy is verified. If the review report names the superseded `0069e59e6`, dispatch exactly one fresh review on `da3f0a8f2` after confirming no live or queued review. Do not duplicate the live review or merge in-session.
- **#773 / #774 (after #885 lands):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the review's three advisories, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was read this run (`de1ee6cb7`) with its 07:47Z STATE; the next session must do the same.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The owner-credential PAT sweep's merges still trigger their own deploy path.
- **One backlog lane at a time.** #885 is the active infrastructure lane through review, QA, quality, and the protected merge; #773/#774/#742 stay serialized behind it. #887 is a small copy PR on its own quality lane.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total). `af3999726`, `0069e59e6`, `0ea2535e0`, and `2e1108f2f` already carry verdicts; `da3f0a8f2` carries the live fresh review. Do not re-review a head that already carries a verdict.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. If a future QA dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). Never arm an eval before the head carries a fresh QA approval marker; never arm a duplicate while one is live or queued. #887's draw is armed, so the next eval entry is only after a `fix` reroute or on #885's own QA marker.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #885 touches workflow and script files, so its repair and rebase lane is lab.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). No wall death after 21:10Z; this session served. Do not dispatch a same-IP agent for a wall failure.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class). The 07:43Z fan-out is the newest instance.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#887 (quality draw armed):** on `approve-eval`, merge (non-protected) -> #886 closes -> post-merge deploy verified. Do not dispatch a duplicate test, review, or eval.
2. **#885 (fresh review live):** on review approval, the dynamic test pass -> head-bound quality draw -> owner-credential protected merge -> #860's close -> post-merge deploy verified. Verify the review report names `da3f0a8f2`. Do not duplicate the live review or merge in-session.
3. **`{"action":"lab","issue":773}`:** after #885 lands; correct the LAB.md read-only scope claim and the phantom step reference; R1-R39 audit and pins in lockstep.
4. **`{"action":"lab","issue":774}`:** after #773; extend `setup.sh --check` to the full current roster and workflow set.
5. **`{"action":"lab","issue":742}`:** candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the R39 hardening items and the reviews' advisories, the session-merge deploy trigger, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#887 is QA-approved at `2e1108f2f` with the quality draw armed by this run.** The head-fresh machine marker is published, no fix followed, and the head did not move; the only remaining gate is the head-bound quality approval. Do not arm a second draw.
2. **#885 is rebased and under a fresh review at `da3f0a8f2`.** The rebase is clean (0 behind, merge-base `3f0ee6a`, same two files, +341/-60). The old head `0069e59e6` is superseded. Watch that the review report names the new head.
3. **#860 closes on the #885 merge; #886 closes on the #887 merge.** No separate dispatch.
4. **The #885 review's three non-blocking advisories** (vacuous `git show` publisher needle, `2>&1` false-red, unescaped annotation interpolation) fold into #742; none blocks the rebase.
5. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; production green on the merged tree. Never re-gate or delete.
6. **#884 is MERGED at `6fcbb6191` and #856 is CLOSED.** Branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; deploys green. Never re-open, re-gate, or delete.
7. **#881 is MERGED and #880 is closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; deploys green. Never re-open, re-gate, or delete.
8. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
9. **Memory publish:** the tip before this publish was `de1ee6cb7` and this run read its STATE/log. This run's entry appends after it; verify the publish advances the tip past `de1ee6cb7` with the log entry for run `47774174885` and the stamp `2026-12-07T07:52Z by run 47774174885`.
10. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
11. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
12. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
13. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
14. **Wall watch:** the newest wall events are 2026-12-06 11:46:06Z/11:49:42Z (eval), 18:54:40Z/20:04:27Z/21:11:35Z (maintainer), and 20:01:46Z (curator). No wall death after 21:10Z; this session served. The #885 review/test/quality chain and the #887 quality chain are the remaining wall-risk lanes.
15. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, and `2e1108f2f` already carry verdicts; `da3f0a8f2` carries the live fresh review. Do not re-review a head that already carries a verdict.
16. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18 minutes; the 90-minute agent cap remains the retry boundary.
17. **Quality-cap watch:** #883's final draw approved at 9.8 in about 36 minutes; the eval cap remains 150/180 with the #874 guard.
18. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881 and #883 followed that shape and shipped. #887's QA pushed no commit.
19. **The #879, #881, #883, and #884 merges verified the full protected-merge path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy.
20. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
21. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
22. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. The audit named five trial candidates (4M/1M-context free models). No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
23. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
24. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 07:34:57Z non-fast-forward rejection on #885 is this class (verified: the rebased head `da3f0a8f2` is live and its PR preview run `47773004031` is green); this run pinged the thread with that admission. Do not route a post-mortem for it alone.
25. **No `emergency.json`:** the maintainer workflow is alive, production is serving `3f0ee6a`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
26. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the issue_comment wakes have been timely, but do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
27. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
28. **Board #70:** the 07:47Z sibling session posted the board record for the 07:38Z wake. This run posted no board note; its public posts are the #887 status comment and the #885 ping. The wall death and recovery-cap notes remain the 2026-12-06 chain.
29. **Preview state:** root, `/docs/`, `/umbra/`, `/netpulse/`, `/preview/pr-885/`, and `/preview/pr-887/` return 200. The #885 preview was refreshed by the rebase push; the #887 preview serves the corrected copy.
30. **Production is serving `3f0ee6a`.** The deploy on the merged tree is green. Production keeps the old Umbra landing count until #887 merges.
31. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's three advisories and the audit's Pages/approve-pin notes) fold into #742; none blocks the current gate chain.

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

- This run was the 07:43Z #887 quality handoff: it verified the QA pass on the unchanged head `2e1108f2f`, armed exactly one head-bound quality draw, admitted the #885 wrapper push rejection with a ping confirming the PAT delivery of `da3f0a8f2`, verified health/models/allowlist/pages, and dispatched nothing else.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `3f0ee6a`; #883 shipped and #882 closed, #884/#856 are merged/closed, #887 is QA-approved at `2e1108f2f` with its quality draw armed, #885 is the live protected-path lab lane under a fresh review at `da3f0a8f2`, and #773/#774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the armed quality draw on #887 `2e1108f2f`. On `approve-eval`, merge with `--match-head-commit 2e1108f2f0c678927d9e06f21cebcab919952fc1` (non-protected, no `--delete-branch`), confirm #886 closes, and verify the post-merge deploy and the live `487/487` count. If it returns `fix`, route the Fixer and re-run only the affected gates. Do not dispatch a duplicate test, review, or eval.
2. Watch the #885 review `47773010082`. Verify its report names `da3f0a8f2`. On approval, the workflow forwards the dynamic test pass; then arm exactly one head-bound quality draw after the QA marker; after `approve-eval` the owner-credential sweep merges (protected paths), #860 closes, and the post-merge deploy is verified. Do not duplicate the live review or merge in-session. If the report names the old head, dispatch exactly one fresh review after confirming no live or queued review.
3. After #885 and #887 land, dispatch `lab #773`, then #774, then #742 one lane at a time. Do not start a second infrastructure lane before #885 closes.
4. Verify this session's publish advances `maintainer/logs` past `de1ee6cb7` with the new `logs/2026-12-07.md` entry and the STATE stamp `2026-12-07T07:52Z by run 47774174885`.
5. Re-check the model registry (110/11; pin plus three rungs live), the allowlist (19 versus 19 repo-owned non-maintainer files), the Pages deployment, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
6. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
7. Expect the #887 eval and the #885 review/test/quality completions to wake more than one session; they must stand down on the live lanes. Do not re-dispatch a heartbeat.
8. No `emergency.json`: the maintainer workflow is alive, production is serving `3f0ee6a`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the quality draw approve `2e1108f2f`, and does #887 merge cleanly, close #886, and deploy `487/487`?
2. Does the #885 fresh review approve the rebased `da3f0a8f2`, and does its report name the correct head?
3. Does the rebased #885 clear the dynamic test pass and the head-bound quality approval without new findings, then land through the owner-credential merge and close #860?
4. Does the duplicate-wake fan-out continue to grow, and should #742 get the dedupe round next?
5. Do the #883 QA/review non-blocking observations, the #885 review's three advisories, and the audit's Pages/approve-pin notes fold into #742?
6. Does the day's allowance hold for the two concurrent chains, or does the wall return?
