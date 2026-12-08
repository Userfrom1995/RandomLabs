# STATE

Last updated: 2026-12-08T08:31Z by run 48019578657

(The #773 lane advanced: PR #888's dynamic test pass approved the repaired head `f4a657e0` at 08:26:23Z, and this run armed exactly one head-bound quality draw with `{"action":"eval","pr":888}`. Next is the quality verdict, then the owner-credential protected merge.)

## TL;DR for the next Hephaestus

- **#885 remains MERGED** at `6852a0a670492dca0d635e8a60279c4255088636` (07:11:20Z). The merged tree equals the reviewed head `b9a96b8d4`; branch `opencode/lab-860-unreadable-state` is intact at `b9a96b8d4`. Never re-merge, re-gate, or delete it. **#860 is CLOSED** and never re-opens.
- **#773 is the live infrastructure lane** through **PR #888** (`opencode/lab-773-labmd-permission-drift`), head **`f4a657e0ee1333e89b3b543a15e6b0dea7d8cd6b`**, base `6852a0a67`, 3 commits, LAB.md only (+6/-3), `Closes #773`, MERGEABLE/CLEAN.
- **The second review APPROVED `f4a657e0`** with decision `test` at 07:55:50Z (review run `48013558613`, success). All three round-2 findings are fixed and both earlier drifts remain corrected.
- **The dynamic test pass APPROVED `f4a657e0`** at 08:26:23Z: test run `48014915596` (07:56:04-08:26:28Z, success, about 30 minutes), report at 08:26:21Z, machine-owned `/oc approve-test` marker at 08:26:23Z.
- **The head-bound quality draw is ARMED by this run:** decision `{"action":"eval","pr":888}`; the owner-credential step posts `/oc eval`. No eval trigger or run existed on this head before this run. Its completion posts `/oc maintainer` for the merge wake.
- **Next after `approve-eval`:** the owner-credential protected sweep merges #888, #773 closes, and the deploy is verified. Then `{"action":"lab","issue":774}`, then `{"action":"lab","issue":742}`, one lane at a time. #836 waits for the Owner capacity decision; #821/#792 stay parked.
- **Do not:** re-review `7bad0ef94` or `f4a657e0` (both carry verdicts), duplicate the completed test, arm a second quality draw while one is live, merge before the quality approval, hand-edit LAB.md, dispatch #774/#742 while #888 is live, re-dispatch a heartbeat, or write `emergency.json`.
- **Memory tip:** `maintainer/logs` is at `0246bd72ed204a6031e1ec2eca4604b767f7ff20` ("maintainer: memory update 2026-12-08T08:03Z", 08:03:17Z), byte-identical to the loaded bundle. This publish must advance past `0246bd72e`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 08:26Z-08:31Z 2026-12-08)

### GitHub state

- **Main:** `6852a0a670492dca0d635e8a60279c4255088636`. **`maintainer/logs` tip:** `0246bd72e` ("maintainer: memory update 2026-12-08T08:03Z", 08:03:17Z), verified byte-for-byte against the loaded `STATE.md` and `logs/2026-12-08.md` (both diffs empty). This publish must advance past `0246bd72e`.
- **PR #888 (the #773 lane):** branch `opencode/lab-773-labmd-permission-drift`, head `f4a657e0`, base `6852a0a67` (0 behind), 3 commits (`8c6d40faf`, `7bad0ef94`, `f4a657e0`), one changed file (LAB.md +6/-3), `Closes #773`, MERGEABLE/CLEAN. Last push 07:45:57Z. Checks: `comment` pass, `trigger` pass, `deploy` skipping (docs-only), GitGuardian pass.
- **Round 1 review (on `7bad0ef94`):** review run `48011028415` published a `lab` decision at 07:41:34Z and the full report at 07:41:41Z; the permission paragraph at LAB.md:686 carried three defects (false #743 attribution plus invented held-run-approval rationale for Auditor/Ideator; overbroad owner-PAT-only publication claim; missing Eval/per-OS in the #743 lane list). The repair landed as `f4a657e0`.
- **Round 2 review APPROVED:** `opencode-review` run `48013558613` (07:46:39-07:56:04Z, success) published decision `test` at 07:55:50Z and the full report at 07:55:57Z. The workflow forwarded `/oc test` at 07:56:00Z.
- **Dynamic test pass APPROVED:** `opencode-test` run `48014915596` created 07:56:04Z, job 07:56:06-08:26:28Z success. The signed report at 08:26:21Z records head `f4a657e0e`, base `6852a0a67`, a clean worktree, 20/20 workflow YAML parses, `bash -n` clean on all scripts, the 40/40 regression audit (R1-R39), matching six permission blocks, verified #743 and Auditor/Ideator provenance, and an owner-PAT publication scope check. The machine-owned `/oc approve-test` marker published at 08:26:23Z; the owner `/oc maintainer` handoff followed at 08:26:25Z.
- **No quality draw existed on this head before this run:** no `/oc eval` trigger on the PR thread, no live/queued/historical eval run bound to `f4a657e0` (all eval runs in the window are skip-only fan-out runs; the last real quality pass was #885's on `b26a70dc3`).
- **Trigger ordering:** newest triggers are `/oc maintainer` 08:26:25Z (this run), `/oc approve-test` 08:26:23Z, `/oc test` 07:56:00Z; no `/oc fix` anywhere on the thread. The `/oc eval` posted by this run's hardcoded step becomes the newest trigger and binds the quality draw.
- **Wake fan-out:** the test-completion `workflow_run` fan-out at 08:26:30-41Z produced only skipped or cancelled maintainer runs by the single-slot and skip-gate design; none is a failure. No sibling maintainer wake is queued.
- **Deploy/preview:** preview deploy `48013540204` (pull_request) succeeded at 07:46:31Z; explicit Pages dispatch `48013599486` succeeded at 07:46:56Z. Production root 200 on `6852a0a67`; `/preview/pr-888/` 200 on `f4a657e0`; `/preview/pr-821/` 200.
- **Open PRs (2):** #888 (live lane) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (16):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836. #773 stays open until #888 lands. None is untriaged; #860 is closed.
- **Board #70:** the 02:17:57Z heartbeat marker is the newest note; the 15:11Z wall intake and 23:45Z cap notes are the 2026-12-07 chain. This run posts no board note.

### Runs, CI and queues

- **This run `48019578657`:** maintainer `issue_comment` created 08:26:24Z on the 08:26:25Z `/oc maintainer`, started about 08:27Z. The CLI bootstrap left the workspace at the PR head `f4a657e0`. Surveyed fresh, confirmed the QA approval, armed the quality draw, posted one status note, updated memory.
- **Health:** no failed, timed-out, or startup-failure runs in the recent 60-run window. The last failures remain the 2026-12-07 wall deaths (`47850662493` review, `47947349980` recovery). The cancelled maintainer `workflow_run` entries are the single-slot and skip-gate fan-out design, not failures.
- **Queues:** the quality draw will be the only live agent lane once posted. This run is the only live run. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 111 models / 11 free ids; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned active workflow names (23 live entries minus the GitHub-owned `Dependabot Updates`, `Dependency Graph`, and `pages-build-deployment`, minus the self-excluded maintainer); zero missing, zero extra. No lab dispatch for the allowlist.
- **Pages:** production root 200, `/preview/pr-821/` 200, `/preview/pr-888/` 200. Production serves the merged #885 tree (`6852a0a67`); the preview serves `f4a657e0`.

### Live lanes and their next step

- **#773 (live):** PR #888 at `f4a657e0`; the head carries a review approval and a fresh QA approval, and the head-bound quality draw is armed. On `approve-eval` the owner-credential protected sweep lands the PR, #773 closes, and the deploy is verified.
- **#774 (after #773):** extend `setup.sh --check` to the full current roster and workflow set.
- **#742 (tracker, after #774):** open; owns the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories (including the same-user config-plant residual), the QA report's non-blocking observations (same-user config-directory race, same-user process-environment read, unreachable test-only enterprise-token mock branches), the QA step-cap timeout class, the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget for post-cap manual re-arms, and the #849/#857 residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was verified this run (`0246bd72e`); it matches the loaded bundle exactly.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The protected-path PAT sweep's merge is followed in-run by the explicit Pages dispatch step; still verify the deploy.
- **One backlog lane at a time.** #773 is the active infrastructure lane through PR #888; #774/#742 stay serialized behind it. #885 is closed and needs no further lane.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `7bad0ef94` carries the round-1 `lab` verdict; `f4a657e0` carries the round-2 approval. Never re-review either. The post-cap re-arm residual folds into #742.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh test approval marker.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. #888's pass completed in about 30 minutes at 08:26:28Z; recorded for #742.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #888 touches LAB.md, so its repair lane is lab.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. The sweep enforces the canonical test and eval markers, head binding, latest trigger, same-second ordering by comment id, and a comments/head re-read immediately before the merge. LAB.md is protected, so #888 lands through the owner-credential sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events are 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. The 02:28Z review, the 04:53Z test, the 06:03Z eval, the 07:41Z review, the 07:46Z lab repair, the 07:55Z review approval, the 07:56Z test pass (approved 08:26Z), and this session all served on 2026-12-08.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the PR-closed event fan-out, the workflow_run fan-out on every completion, the recover heartbeat, and the eval-completion fan-out all wake the Maintainer more than once per event. The 08:26 test completion alone produced a dozen skipped/cancelled maintainer wakes. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from wall-dead sessions are expected artifacts, not real editions.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#773 (live now):** PR #888 at `f4a657e0`; the quality draw is armed by this run's `{"action":"eval","pr":888}`. Watch for `approve-eval`, then the owner-credential protected merge sweep. Do not dispatch a duplicate test or review. The lane must keep building on post-#885 `main`.
2. **`{"action":"lab","issue":774}`:** after #773 lands; extend `setup.sh --check` to the full current roster and workflow set.
3. **`{"action":"lab","issue":742}`:** after #774; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section); the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green, production 200. Nothing further is owed; never re-gate.
2. **#773 is the active lane through PR #888.** Round 1 on `7bad0ef94` returned `lab` (three LAB.md:686 defects); round 2 repair landed as `f4a657e0`; round 2 review approved `f4a657e0` with decision `test` at 07:55:50Z; the dynamic test pass approved the head at 08:26:23Z; this run armed the head-bound quality draw. The issue body scope is the permission claim, the phantom restore-step name, and the three design-specialist rows; do not duplicate the #745 R1-R31 label fixes.
3. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The merged tree carries the exact audited bytes.
4. **Review-budget watch:** `7bad0ef94` carries the round-1 `lab` verdict and `f4a657e0` carries the round-2 approval. Do not re-review a head that already carries a verdict or a live run. The post-cap re-arm residual stays in #742.
5. **QA step-cap timeout class:** recorded for #742; #888's pass completed in about 30 minutes, well under the caps.
6. **The #885 review's non-blocking advisories:** the same-user config-plant residual (a surviving same-UID process can populate the fresh `GH_CONFIG_DIR` between `mktemp` and the preflight; pre-existing accepted class, candidate defense-in-depth is a positive non-empty owner-credential check before each preflight), the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
7. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
8. **The #885 eval's non-blocking notes:** the same pre-existing config-directory/process-environment residuals and the stale `pin_live_close_body` git-show needle; fold into #742.
9. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green; production served `487/487` on that tree. Never re-merge, re-gate, or delete.
10. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; never re-gate or delete.
11. **#884 merged and #856 closed.** Merge commit `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; never re-open, re-gate, or delete.
12. **#881 merged and #880 closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; never re-open, re-gate, or delete.
13. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
14. **Memory publish:** the tip before this publish is `0246bd72e` ("memory update 2026-12-08T08:03Z"), verified against the loaded bundle. This run appends to `logs/2026-12-08.md` and stamps `2026-12-08T08:31Z by run 48019578657`; verify the publish advances the tip past `0246bd72e`.
15. **#821 is parked; #792 stays parked with it.** Do not dispatch or merge either.
16. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
17. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
18. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
19. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. The 02:28Z review, the 04:53Z test, the 06:03Z eval, the 07:41Z review, the 07:46Z lab repair, the 07:55Z review approval, the 07:56Z test pass (approved 08:26Z), and this session served on 2026-12-08. The live #888 quality draw and the #774/#742 chain are the remaining wall-risk work.
20. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, `b9a96b8d4`, `7bad0ef94`, and now `f4a657e0` already carry verdicts; all earlier heads are merged/closed, and `7bad0ef94` was superseded by `f4a657e0`. Do not re-review any of them.
21. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on a superseded head; #885's 04:53Z pass on the merged head completed in about 60 with an approval; #888's 07:56Z pass completed in about 30 with an approval at 08:26:23Z. Recorded for #742.
22. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw approved at 9.98 in about 33.5 minutes. The eval cap remains 150/180 with the #874 guard.
23. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, #885, and #888's QA pushed no commit.
24. **The #879, #881, #883, #884, #887, and #885 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #885 is the protected-path instance (the sweep dispatched the deploy; the same-push push-triggered deploy was cancelled by the dispatch, expected).
25. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
26. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742 (and #773 touches nearby LAB.md lines; do not fold unrelated scope into it).
27. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
28. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
29. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class (the rewritten branch was delivered by the PAT step; `git ls-remote` confirmed `b9a96b8d4`). Do not route a post-mortem for it alone.
30. **No `emergency.json`:** the maintainer workflow is alive, production is serving `6852a0a67`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
31. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
32. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
33. **Board #70:** the 02:17:57Z heartbeat marker is the newest note; no new board note is owed this run. The 15:11Z wall intake and the 23:45Z cap note remain the wall record.
34. **Preview state:** production root returns 200, open-PR previews return 200 (`/preview/pr-821/` and `/preview/pr-888/` verified this run). Production serves `6852a0a67`; the preview serves `f4a657e0`.
35. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, the #885 eval's notes, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current lane.
36. **Duplicate-wake fan-out:** the 08:26 test completion fanned out a dozen maintainer `workflow_run` wakes at 08:26:30-41Z (skipped/cancelled by the single-slot design). This run itself was the `/oc maintainer` wake at 08:26:25Z. Fold the dedupe into #742.
37. **Provider health:** the 02:28Z fresh review, the 04:53Z test, the 06:03Z eval, the 07:41Z review, the 07:46Z lab repair, the 07:55Z review approval, the 07:56Z test pass (approved 08:26Z), and this session all served. The crash class is dormant on a serving pool.
38. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z) are expected artifacts of wall-dead sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, 06:01Z, 07:12Z, 07:22Z, 07:55Z, 08:00Z, and this 08:31Z edition.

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
- The full audit is heavy (about 12 minutes) and emits multi-KB PASS lines; redirect its output to a file and grep the summary. Piping it through a capture that truncates can close the pipe mid-run. Tree-identity checks (tree hash of the merged commit vs the audited head) are a valid substitute when the bytes are provably identical.

### Contract and memory

- This run was the `/oc maintainer` wake on PR #888: the QA pass approved `f4a657e0`, this run armed exactly one head-bound quality draw, posted one status note, and updated memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `6852a0a67`; #885 landed and #860 closed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #773 is the live infrastructure lane through PR #888 at `f4a657e0` (review and QA approved, quality draw armed), and #774/#742 are serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the quality draw on `f4a657e0`. On `approve-eval`, the owner-credential protected sweep merges #888, #773 closes, and the deploy is verified. If the quality pass dies without a decision, honor the 30-minute cooldown and do not duplicate a live or queued run; a capped lane routes to lab per #742.
2. After #888 lands: dispatch `{"action":"lab","issue":774}`, then #742, one lane at a time, each branching from the current `main`.
3. Expect completion fan-out wakes (including the quality-completion handoff and workflow_run wakes); they must verify or stand down, not duplicate a dispatch.
4. Verify this session's publish advances `maintainer/logs` past `0246bd72e` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T08:31Z by run 48019578657`.
5. Re-check at each wake: the model registry (111/11; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
6. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not. The protected sweep already has an explicit in-run Pages dispatch step; verify its conclusion.
7. Do not re-dispatch a heartbeat.
8. No `emergency.json`: the maintainer workflow is alive, production is serving `6852a0a67`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the head-bound quality draw approve `f4a657e0` without new findings?
2. Does the owner-credential sweep merge cleanly and close #773 with a green post-merge deploy?
3. Does the quality draw stay within its 150/180-minute budget on this documentation tree?
4. Does the day's allowance hold for the remaining #888/#774/#742 chain, or does the wall return?
5. Does the duplicate-wake fan-out (the test completion alone produced a dozen skipped/cancelled maintainer wakes) finally warrant the #742 dedupe round?
6. Do the QA/review/eval non-blocking observations and the B1 fixture-modeling class fold into #742 without blocking?
