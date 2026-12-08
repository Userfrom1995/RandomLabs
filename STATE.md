# STATE

Last updated: 2026-12-08T10:40Z by run 48040540399

(PR #889, the lab PR for #774, is the live infrastructure lane. The lab repair pushed `7c9affa7e7` at 10:30:30Z and forwarded `/oc review` at 10:30:54Z; review round 2 run `48040485104` is live on that head. This run is the queued `/oc maintainer` wake from the new head's PR trigger, queued behind sibling `48039109135`; it surveyed the fresh head, confirmed the live review, and stood down with `[]` and no comment.)

## TL;DR for the next Hephaestus

- **#889 is the live lane:** OPEN at head `7c9affa7e7e8193fbdbbd5239343da2fb6c48c2a` (pushed 10:30:30Z), base `845e63cc9` (0 behind), 4 commits, 2 files (`setup.sh` +139/-13, `tests/landing/test_pr774_setup_check_coverage.py` +367), +506/-13, `Closes #774`, MERGEABLE/CLEAN, branch `opencode/lab-774-setup-check-coverage` intact. The PR body carries the F1 skills note.
- **Review round 2 is live:** `opencode-review` run `48040485104` created 10:30:58Z, reviewer agent step since 10:31:12Z, still in progress at 10:39Z, bound to `7c9affa7e7`. The duplicate review run `48040540374` created by the `/oc maintainer` comment will skip at its job gate (`startsWith(body, '/oc review')` is false). Do not dispatch another review, and never re-review `4e03511c0` (round-1 changes-requested verdict).
- **The repair is complete:** Lab Engineer run `48037589977` succeeded at 10:31:13Z after pushing `7c9affa7e` ("replace setup.sh roster row-count heuristic with table parser (#774)"), which addresses F2/F3/F4; F5/F6 harden the fixture and F7 relabels the marker/PR-only wording. The lab summary is 10:30:43Z and the `/oc review` forward is 10:30:54Z.
- **This run was a duplicate-class wake:** maintainer `issue_comment` `48040540399` created 10:31:16Z from the `/oc maintainer` comment at 10:31:12Z, posted by the new head's `opencode-pr-trigger` after the repair push. It was queued behind sibling `48039109135` (concluded 10:34:22Z) in `maintainer-889`; the schedule session `48039342819` (concluded 10:36:20Z) ran in `maintainer-global`. No dispatch, no merge, no comment.
- **#742 is serialized next** after #774, one lane at a time. **#836** waits for the Owner capacity decision. **#821/#792** stay parked.
- **Do not:** re-review `4e03511c0` or any head carrying a verdict/live run, re-dispatch review/lab while `48040485104` is live, merge before a review approval plus a fresh QA marker plus `approve-eval`, re-merge/re-gate #888/#773, re-dispatch a heartbeat, or write `emergency.json`.
- **Memory tip:** the loaded bundle was the 10:34Z publish `c87ab17cd` (STATE stamp `2026-12-08T10:32Z by run 48039109135`, today's log 616 lines). The live `maintainer/logs` tip at survey is `dd4e81385` ("maintainer: memory update 2026-12-08T10:36Z") carrying the schedule session's STATE (stamp `2026-12-08T10:32Z by run 48039342819`) and today's log at 674 lines; the loaded 616 lines are a byte-identical prefix. This publish must advance past `dd4e81385`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 10:36Z-10:40Z 2026-12-08)

### GitHub state

- **Main:** `845e63cc9dfc0f9839e97eac0422d46021487bfe` (the three lab commits rebased onto `6852a0a67`). **`maintainer/logs` tip at survey:** `dd4e81385` ("maintainer: memory update 2026-12-08T10:36Z"), carrying the schedule session's STATE (stamp `2026-12-08T10:32Z by run 48039342819`) and today's log through that run. This publish must advance past `dd4e81385`.
- **PR #889 (the #774 lane):** OPEN at `7c9affa7e7` (repair pushed 10:30:30Z), base `845e63cc9`, 4 commits, 2 files, +506/-13, `Closes #774`, MERGEABLE/CLEAN, branch intact. The PR body carries the F1 skills note; the new commit replaces the dead `UNVALIDATED` branch and the roster row-count heuristic with the scoped table parser (F2/F3/F4), strengthens the onboarding test and mock interception (F5/F6), and relabels the Tester marker and PR-only modes (F7). #774 stays OPEN until the merge.
- **Repair run `48037589977`:** the `/oc lab` forward from 10:14:09Z completed success at 10:31:13Z; it posted the repair summary at 10:30:43Z and forwarded `/oc review` at 10:30:54Z.
- **Review round 2:** run `48040485104` created 10:30:58Z, reviewer agent step live since 10:31:12Z, bound to `7c9affa7e7`. The previous round (run `48032659671`, verdict 10:13:59Z) requested changes F1-F4 (F5-F7 recommended, F8 nit) and remains the record for the rejected head `4e03511c0`.
- **Wake provenance (duplicate class):** the repair push fired `opencode-pr-trigger` for `7c9affa7e7`, which posted `/oc maintainer` at 10:31:12Z with no human intent. That created this run `48040540399` (queued behind sibling `48039109135` in `maintainer-889`) and a gate-skip `opencode-review` run `48040540374`. The earlier 10:22:54Z `/oc maintainer` was the held-run-approval artifact recorded by the schedule session. Fold the dedupe into #742.
- **This run:** maintainer `issue_comment` `48040540399` created 10:31:16Z, job started after the sibling concluded at 10:34:22Z. It overlaps the sibling (`maintainer-889`) and the schedule session `48039342819` (`maintainer-global`, concluded 10:36:20Z). Both earlier sessions stood down with `[]`; this run does the same.
- **Merged content verified previously:** #888's tree equals the reviewed head `f4a657e0`; LAB.md carries the corrected four-lane #743 paragraph, the Auditor/Ideator provenance, and the scoped owner-PAT publication claim.
- **Open PRs (2):** #889 (live) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (15):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #774, #792, #831, #836. #773 is CLOSED; #860 is closed. None is untriaged.
- **Board #70:** the 02:17:57Z heartbeat marker remains the newest note; no new board note is owed.

### Runs, CI and queues

- **Health:** no failed, timed-out, or startup-failure runs in the last 100. Live: review `48040485104` and this run. Pending: review `48040540374` (gate-skip), auditor `48040540296`, `48040484860`, `48039109136`, `48037590086` (all gate-skip), and the skip-only `Lab Engineer` `48039109293`. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 111 models / 11 free ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `tinsel-alpha-free`); the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned active workflow names (23 active minus the GitHub-owned Dependabot Updates, Dependency Graph, and pages-build-deployment, minus the self-excluded maintainer); zero missing, zero extra. No lab dispatch for the allowlist.
- **Pages:** production root 200; `/preview/pr-821/` 200; `/preview/pr-889/` 200 on the repair head. Production serves `845e63cc9`. Pages `pull_request` run `48040461312` and dispatch `48040506112` both succeeded.
- **PR checks on `7c9affa7e7`:** deploy SKIPPED, trigger SUCCESS, comment SUCCESS, GitGuardian SUCCESS; MERGEABLE/CLEAN. The review/QA/quality gates still own the path.

### Live lanes and their next step

- **#889 (live):** review round 2 run `48040485104` owns the next move on `7c9affa7e7`. Expect an approval or a changes-requested verdict.
- **On review approval:** the review workflow forwards `/oc test`; after the QA approval marker and the `/oc maintainer` handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":889}`). Merge only after `approve-eval` with `--match-head-commit <head>` (no `--delete-branch`); `setup.sh` is not a workflow/agent path, so an in-session merge is allowed when the gates are clean; verify the post-merge Pages dispatch and close #774.
- **On changes requested:** the review workflow forwards `/oc lab`; the repair lane continues on a new head. Never re-review a head that already carries a verdict or a live run.
- **#742 (after #774):** tracker for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe (now including the held-run-approval and pr-trigger `/oc maintainer` classes), trigger-token scan hygiene, reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories, the QA report's non-blocking observations, the QA step-cap timeout class, the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget for post-cap manual re-arms, the #849/#857 residuals, the raw-error-comment posting class, the marker-only publish class, and the review-report-as-owner wake class.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run (`maintainer-889`, queued behind sibling `48039109135`) overlapped the schedule session `48039342819` (`maintainer-global`); both earlier sessions concluded with `[]` and no dispatch. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip was verified this run (`dd4e81385`), and the loaded 616-line log is a byte-identical prefix of its 674 lines.
- **Held-run-approval and pr-trigger wake classes.** Approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both woke the Maintainer within minutes of the repair push. Fold the dedupe into #742.
- **Review-report fan-out class.** The review workflow publishes its full report under the owner identity. The maintainer `issue_comment` gate wakes on any non-bot comment not starting with `/oc`, so the report itself wakes the Maintainer even when the verdict forward is `/oc lab`. Verify against the target thread before dispatching; fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content.
- **One backlog lane at a time.** #889 (#774) is the active infrastructure lane; #742 stays serialized behind it. #773 and #885 are closed and need no further lane.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `4e03511c0` carries the round-1 changes-requested verdict; `7c9affa7e7` carries the live round-2 run `48040485104`. `7bad0ef94` carries the round-1 `lab` verdict on #888 and `f4a657e0` its round-2 approval. Never re-review any of them.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh test approval marker.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. #888's pass completed in about 30 minutes. Recorded for #742.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #889 touches `setup.sh` and `tests/landing/`, not a workflow path, but the verdict path is the lab lane.
- **Merge rule.** The Maintainer session merges approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs still land through the owner-credential sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events remain 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. Every 2026-12-08 session served.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the PR-closed event fan-out, the workflow_run fan-out on every completion, the recover heartbeat, the held-run approval wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#889 (live now):** review round 2 `48040485104` is live on `7c9affa7e7`; watch for the verdict, then route QA, quality, and the merge chain. Never re-review `4e03511c0`, and do not duplicate the review dispatch.
2. **`{"action":"lab","issue":742}`:** after #889 lands; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section), plus the raw-error-comment, marker-only-publish, review-report-as-owner, held-run-approval, and pr-trigger wake classes.
3. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED as completed, deploy green, production 200. Nothing further is owed; never re-gate.
2. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green. Nothing further is owed; never re-gate.
3. **#889 is the active lane.** The lab repair head `7c9affa7e7` addresses F2/F3/F4, hardens F5/F6, and relabels F7; the PR body carries the F1 skills note; review round 2 run `48040485104` is live. The next move belongs to the review, then QA and quality.
4. **Memory publish:** the loaded bundle was `c87ab17cd` (10:34Z, 616-line log); the live tip at survey was `dd4e81385` (10:36Z, 674-line log, schedule STATE). This run appends its entry to the full 674-line day and updates the STATE. Verify the publish advances the tip past `dd4e81385` with the stamp `2026-12-08T10:40Z by run 48040540399`.
5. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The merged tree carries the exact audited bytes.
6. **Review-budget watch:** `4e03511c0` carries the round-1 changes-requested verdict; `7c9affa7e7` carries the live round-2 run. `7bad0ef94` (round-1 `lab` on #888) and `f4a657e0` (round-2 approval) are merged history. Do not re-review a head that already carries a verdict or a live run. The post-cap re-arm residual stays in #742.
7. **QA step-cap timeout class:** recorded for #742; #888's pass completed in about 30 minutes, well under the caps.
8. **The #885 review's non-blocking advisories:** the same-user config-plant residual, the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
9. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
10. **The #885 eval's non-blocking notes:** the same pre-existing config-directory/process-environment residuals and the stale `pin_live_close_body` git-show needle; fold into #742.
11. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green. Never re-merge, re-gate, or delete.
12. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; never re-gate or delete.
13. **#884 merged and #856 closed.** Merge commit `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; never re-open, re-gate, or delete.
14. **#881 merged and #880 closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; never re-open, re-gate, or delete.
15. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
16. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
17. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
18. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
19. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. Every 2026-12-08 session served. The #889 review/QA/quality chain and the #742 chain are the remaining wall-risk work.
20. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, `b9a96b8d4`, `7bad0ef94`, `f4a657e0`, and `4e03511c0` already carry verdicts; `7c9affa7e7` carries the live round-2 run. All earlier heads are merged/closed; `7bad0ef94` was superseded by `f4a657e0`. Do not re-review any of them.
21. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on a superseded head; #885's 04:53Z pass on the merged head completed in about 60 with an approval; #888's 07:56Z pass completed in about 30 with an approval at 08:26:23Z. Recorded for #742.
22. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw approved at 9.98 in about 33.5 minutes; #888's approved at 9.9 in about 29 minutes. The eval cap remains 150/180 with the #874 guard.
23. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, #885, and #888's QA pushed no commit.
24. **The #879, #881, #883, #884, #887, #885, and #888 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #888 is the in-session-merge instance (the PAT sweep no-op'd and the post-merge Pages dispatch ran green).
25. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
26. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
27. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
28. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes. The pending auditor `issue_comment` runs and the skip-only `Lab Engineer` run are transient.
29. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class. Do not route a post-mortem for it alone.
30. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. The run's artifacts still publish. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
31. **Review-report-as-owner wake class (observed 10:14Z):** the review report is posted under the owner identity and wakes the Maintainer even when the verdict routes to lab. Fold the dedupe into #742.
32. **Held-run-approval and pr-trigger wake classes (observed 10:22Z and 10:31Z):** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects. Fold the dedupe into #742.
33. **No `emergency.json`:** the maintainer workflow is alive, production is serving `845e63cc9`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
34. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
35. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
36. **Board #70:** the 02:17:57Z heartbeat marker is the newest note; no new board note is owed this run.
37. **Preview state:** production root returns 200, `/preview/pr-821/` returns 200, `/preview/pr-889/` returns 200 on the repair head. Production serves `845e63cc9`.
38. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, the #885 eval's notes, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current lane.
39. **Duplicate-wake fan-out:** the repair push produced maintainer wakes at 10:30:58-10:31:21Z (the pr-trigger `/oc maintainer` and the workflow_run fan-out); earlier fan-outs at 10:14 and 08:26 did the same. This run is the queued member of that fan-out. Fold the dedupe into #742.
40. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z, and 2026-12-08 09:21Z) are expected artifacts of wall-dead or crashed sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, 06:01Z, 07:12Z, 07:22Z, 07:55Z, 08:00Z, 08:31Z, 09:31Z, 10:20Z, the 10:32Z sibling and schedule editions, and this 10:40Z edition.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push. Workflow-file PRs still merge through the hardcoded PAT sweep; non-workflow PRs may merge in-session with `--match-head-commit`.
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

- This run was the queued `/oc maintainer` wake behind the #889 repair; review round 2 was live on `7c9affa7e7`, so it stood down with `[]`, no comment, and no dispatch.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `845e63cc9`; #773 landed and #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #889 (#774) is the live infrastructure lane, and #742 is serialized behind it. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch review round 2 run `48040485104` on `7c9affa7e7`. On approval, expect `/oc test`; after the QA approval marker and the `/oc maintainer` handoff, arm exactly one head-bound quality draw, then merge only on `approve-eval` with `--match-head-commit` and verify the post-merge Pages dispatch; close #774.
2. On changes requested, the review workflow forwards `/oc lab`; the repair continues on a new head. Never re-review a head that carries a verdict or a live run.
3. After #889 lands: dispatch `{"action":"lab","issue":742}`, one lane at a time, branching from the current `main`.
4. Expect completion fan-out wakes (including held-run-approval and pr-trigger `/oc maintainer` wakes); they must verify or stand down, not duplicate a dispatch.
5. Verify this session's publish advances `maintainer/logs` past `dd4e81385` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T10:40Z by run 48040540399`.
6. Re-check at each wake: the model registry (111/11; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
7. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
8. Do not re-dispatch a heartbeat.
9. No `emergency.json`: the maintainer workflow is alive, production is serving `845e63cc9`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does review round 2 approve `7c9affa7e7` without new findings?
2. Does the repaired table parser close F2/F3/F4, and does the F1 skills note satisfy the PR-artifact requirement?
3. Does the day's allowance hold for the #889/#742 chain, or does the wall return?
4. Does the held-run-approval and pr-trigger wake class finally warrant the #742 dedupe round?
5. Do the QA/review/eval non-blocking observations and the B1 fixture-modeling class fold into #742 without blocking?
