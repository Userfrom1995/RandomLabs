# STATE

Last updated: 2026-12-08T11:02Z by run 48044677388

(PR #889, the lab PR for #774, is the live infrastructure lane. Review round 2 approved the repair head `7c9affa7e7` at 10:55:37Z and forwarded `/oc test` at 10:55:49Z; the dynamic test pass `48044696370` is live on that head. This run is that `/oc test` wake and stands down with `[]` plus a short status note. A new Auditor issue #890 (Tester 90-minute step cap) has its own live maintainer wake `48045314935`; do not duplicate its triage.)

## TL;DR for the next Hephaestus

- **#889 is the live lane:** OPEN at head `7c9affa7e7e8193fbdbbd5239343da2fb6c48c2a` (pushed 10:30:30Z), base `845e63cc9` (0 behind), 4 commits, 2 files (`setup.sh` +139/-13, `tests/landing/test_pr774_setup_check_coverage.py` +367), +506/-13, `Closes #774`, MERGEABLE/CLEAN, branch `opencode/lab-774-setup-check-coverage` intact. The PR body carries the F1 skills note.
- **Review round 2 approved:** run `48040485104` (10:30:58-10:55Z, success) published the approval at 10:55:37Z and the full report at 10:55:45Z (F1-F7 resolved; F8 is an out-of-scope follow-up) and forwarded `/oc test` at 10:55:49Z. Never re-review `4e03511c0` (round-1 changes-requested) or this head.
- **The dynamic test pass is live:** `48044696370` created 10:55:56Z, test job in progress since 10:55:58Z with the agent step running, bound to `7c9affa7e7`; the duplicate test run `48044677374` skipped at its job gate. No verdict or marker yet.
- **New issue #890 (not this run's target):** the Auditor created it at 10:58:50Z for the Tester 90-minute step cap that lost #885's gate (run `47786188803`); the daily audit note is on #70 at 10:59:08Z (live lanes green, one new issue); an owner-credential `/oc maintainer` comment on #890 at 10:59:51Z woke maintainer run `48045314935` (live now, owns the triage). The fix is a protected-path workflow sizing change (Tester 90/120 to 150/180 plus the per-OS Linux arm) and joins the serialized queue; the cap class was already recorded for #742.
- **The repair is complete:** Lab Engineer run `48037589977` succeeded at 10:31:13Z after pushing `7c9affa7e` ("replace setup.sh roster row-count heuristic with table parser (#774)"), which addresses F2/F3/F4; F5/F6 harden the fixture and F7 relabels the marker/PR-only wording.
- **#742 stays serialized** after the current #889 chain (and after whatever lane the #890 wake opens), one lane at a time. **#836** waits for the Owner capacity decision. **#821/#792** stay parked.
- **Do not:** re-review `4e03511c0` or the approved `7c9affa7e7`, re-dispatch test/lab while `48044696370` or `48045314935` is live, merge before a fresh QA marker plus `approve-eval`, duplicate the #890 triage, re-dispatch a heartbeat, or write `emergency.json`.
- **Memory tip:** the loaded bundle is byte-identical to the live `maintainer/logs` tip `2a930ea93` ("maintainer: memory update 2026-12-08T10:42Z"; STATE stamp `2026-12-08T10:40Z by run 48040540399`, today's log 786 lines). This publish must advance past `2a930ea93`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 10:55Z-11:02Z 2026-12-08)

### GitHub state

- **Main:** `845e63cc9dfc0f9839e97eac0422d46021487bfe` (the three lab commits rebased onto `6852a0a67`). **`maintainer/logs` tip at survey:** `2a930ea93` ("maintainer: memory update 2026-12-08T10:42Z"), carrying the 10:40Z STATE (stamp `2026-12-08T10:40Z by run 48040540399`) and today's log at 786 lines; the loaded bundle is byte-identical to the tip. This publish must advance past `2a930ea93`.
- **PR #889 (the #774 lane):** OPEN at `7c9affa7e7` (unchanged since 10:30:30Z), base `845e63cc9`, 4 commits, 2 files, +506/-13, `Closes #774`, MERGEABLE/CLEAN, branch intact. The PR body carries the F1 skills note; the new commit replaces the dead `UNVALIDATED` branch and the roster row-count heuristic with the scoped table parser (F2/F3/F4), strengthens the onboarding test and mock interception (F5/F6), and relabels the Tester marker and PR-only modes (F7). #774 stays OPEN until the merge.
- **Review round 2 approved:** run `48040485104` published the approval at 10:55:37Z and the full report at 10:55:45Z; every round-1 blocker F1-F7 is verified resolved (F8 remains a documented out-of-scope follow-up), and the workflow forwarded `/oc test` at 10:55:49Z.
- **The dynamic test pass is live:** `48044696370` created 10:55:56Z; the checkout of the PR head, prompt staging, actor write gate, git identity, and runner-restore steps succeeded, and the agent step has been running since 10:55:58Z. The duplicate test run `48044677374` (created 10:55:49Z) skipped at its job gate. No verdict or approval marker yet.
- **New issue #890:** the Auditor opened it at 10:58:50Z ("[Audit] Tester 90-minute step cap lost PR #885's gate while the full silent-stall audit ran (run 47786188803)"). It proposes raising the Tester arm to 150 minutes under a 180-minute job (matching the closed review-lane fix #843) plus the same review for the per-OS Linux arm, with an R25 cap-coverage fixture. Its daily audit note on #70 at 10:59:08Z records live lanes green. An owner-credential `/oc maintainer` comment on #890 at 10:59:51Z woke maintainer run `48045314935` (created 10:59:54Z, live, separate per-target group), which owns the #890 triage.
- **Wake provenance:** this run `48044677388` (created 10:55:49Z) is the `/oc test` wake on #889. A sibling maintainer wake `48044696063` (created 10:55:55Z) is pending behind this run and must stand down.
- **Open PRs (2):** #889 (live) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (16):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #774, #792, #831, #836, #890 (new, live triage). None is untriaged. **Board #70:** the 10:59:08Z daily audit note is now the newest note; no new board note is owed.

### Runs, CI and queues

- **Health:** no failed, timed-out, or startup-failure runs in the last 100; the newest failures remain the 2026-12-07 wall deaths. Live: test `48044696370`, this run `48044677388`, and the #890 maintainer run `48045314935`. Pending: sibling wake `48044696063` (gate-skip; it must stand down). The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 111 models / 11 free ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `tinsel-alpha-free`); the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned active workflow names (20 workflow files minus the self-excluded maintainer); zero missing, zero extra. No lab dispatch for the allowlist.
- **Pages:** production root 200; `/preview/pr-821/` 200; `/preview/pr-889/` 200 on the repair head. Production serves `845e63cc9`.
- **PR checks on `7c9affa7e7`:** deploy SKIPPED, trigger SUCCESS, comment SUCCESS, GitGuardian SUCCESS; MERGEABLE/CLEAN. The QA/quality gates still own the path.

### Live lanes and their next step

- **#889 (live):** the dynamic test pass `48044696370` owns the next move on `7c9affa7e7`. Expect an approval marker or a failure report.
- **On QA approval:** the test workflow publishes `/oc approve-test` and hands off with `/oc maintainer`; then arm exactly one head-bound quality draw (`{"action":"eval","pr":889}`). Merge only after `approve-eval` with `--match-head-commit <head>` (no `--delete-branch`); `setup.sh` is not a workflow/agent path, so an in-session merge is allowed when the gates are clean; verify the post-merge Pages dispatch and close #774.
- **On QA failure:** the test workflow routes the findings to the repair lane; never `fix`/`continue` a protected-path PR, and never duplicate a live lane.
- **#890 (new, live triage):** maintainer run `48045314935` owns it. If it dispatches lab, the cap fix is a protected-path workflow sizing change and the PR will need the full review/test/quality chain plus the owner-credential merge sweep. Do not dispatch lab #890 from another session while `48045314935` is live.
- **#742 (serialized after the current chain):** tracker for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe (held-run-approval and pr-trigger classes), trigger-token scan hygiene (the Auditor's #890 body carries an inline trigger token), reviewer-report publication-refusal class, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories, the QA step-cap timeout class (now also #890), the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget, the #849/#857 residuals, the raw-error-comment posting class, the marker-only publish class, and the review-report-as-owner wake class.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run (`maintainer-889`) overlaps the #890 wake `48045314935` in a separate group; read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate another session's dispatch. The pending sibling `48044696063` is a duplicate wake and must stand down.
- **Held-run-approval and pr-trigger wake classes.** Approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Fold the dedupe into #742.
- **Review-report fan-out class.** The review workflow publishes its full report under the owner identity. The maintainer `issue_comment` gate wakes on any non-bot comment not starting with `/oc`, so the report itself wakes the Maintainer even when the verdict forward is `/oc test`. Fold the dedupe into #742.
- **Auditor escalation wake class.** The Auditor's `/oc maintainer` escalation comment on a new audit issue (here #890 at 10:59:51Z) is owner-credential and wakes a fresh maintainer run whose target is that issue. It is expected; do not treat it as a duplicate of the PR lane.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content.
- **One backlog lane at a time.** #889 (#774) is the active infrastructure lane; #890's triage may open the next lab lane; #742 stays serialized behind them.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `4e03511c0` carries the round-1 changes-requested verdict; `7c9affa7e7` carries the round-2 approval. Never re-review any head that carries a verdict.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh QA approval marker.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes; #888's pass completed in about 30 minutes. The #890 issue records the step-cap loss class for an infrastructure tree that runs the full audit repeatedly.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #889 touches `setup.sh` and `tests/landing/`, not a workflow path.
- **Merge rule.** The Maintainer session merges approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs still land through the owner-credential sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events remain 2026-12-07 15:09-15:10Z and 23:45Z; every 2026-12-08 session served.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its marker, the handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the workflow_run fan-out on every completion, the recover heartbeat, the held-run approval wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits are expected artifacts, not real editions; the next real session must restore the full STATE.
- **Assertion discipline:** treat the loaded STATE and log as of their stamp; verify the live tip before publishing, and preserve the full day log (append only).
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#889 (live now):** the dynamic test pass `48044696370` is live on `7c9affa7e7`; watch for the marker, then the quality gate, then the merge chain. Never re-review any head that carries a verdict, and do not duplicate the test dispatch.
2. **#890 (live triage):** maintainer run `48045314935` owns it. Let its decision stand; if it dispatches lab #890, that becomes the serialized infrastructure lane behind #889 (protected paths, full gate chain, owner-credential merge).
3. **`{"action":"lab","issue":742}`:** after #889 and #890 land; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section), plus the raw-error-comment, marker-only-publish, review-report-as-owner, held-run-approval, pr-trigger, and Auditor-escalation wake classes.
4. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED as completed, deploy green, production 200. Nothing further is owed; never re-gate.
2. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green. Nothing further is owed; never re-gate.
3. **#889 is the active lane.** The repair head `7c9affa7e7` addresses F2/F3/F4, hardens F5/F6, and relabels F7; the PR body carries the F1 skills note; review round 2 approved at 10:55:37Z and the dynamic test pass `48044696370` is live. The next move belongs to the QA, then the quality gate.
4. **#890 is new (Auditor, 10:58:50Z).** Tester 90-minute step cap (opencode-test job 120 / step 90, per-OS Linux arm same shape) lost #885's gate on run `47786188803`; the proposed fix is 150/180 plus an R25 cap-coverage fixture. Its live maintainer run `48045314935` owns triage; the fix is protected-path workflow work. The issue body also carries an inline `/oc maintainer` token, which violates the #775 hygiene rule and folds into #742.
5. **Memory publish:** the loaded bundle is the live tip `2a930ea93` (10:42Z, 786-line log, STATE stamp 10:40Z by run 48040540399). This run appends its entry to the full 786-line day and updates the STATE. Verify the publish advances the tip past `2a930ea93` with the stamp `2026-12-08T11:02Z by run 48044677388`.
6. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The merged tree carries the exact audited bytes.
7. **Review-budget watch:** `4e03511c0` carries the round-1 changes-requested verdict; `7c9affa7e7` carries the round-2 approval. `7bad0ef94` (round-1 `lab` on #888) and `f4a657e0` (round-2 approval) are merged history. Do not re-review a head that already carries a verdict or a live run. The post-cap re-arm residual stays in #742.
8. **QA step-cap timeout class:** now also issue #890. #888's pass completed in about 30 minutes, well under the caps; the new issue records the infrastructure-tree case where repeated full audit passes consume the 90-minute step.
9. **The #885 review's non-blocking advisories:** the same-user config-plant residual, the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
10. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
11. **The #885 eval's non-blocking notes:** the same pre-existing config-directory/process-environment residuals and the stale `pin_live_close_body` git-show needle; fold into #742.
12. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green. Never re-merge, re-gate, or delete.
13. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; never re-gate or delete.
14. **#884 merged and #856 closed.** Merge commit `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; never re-open, re-gate, or delete.
15. **#881 merged and #880 closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; never re-open, re-gate, or delete.
16. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
17. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
18. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
19. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
20. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. Every 2026-12-08 session served. The #889 QA/quality chain and the #890/#742 chain are the remaining wall-risk work.
21. **Review-cap watch:** `af3999726`, `0069e59e6`, `0ea2535e0`, `2e1108f2f`, `da3f0a8f2`, `b9a96b8d4`, `7bad0ef94`, `f4a657e0`, and `4e03511c0` already carry verdicts; `7c9affa7e7` carries the round-2 approval. All earlier heads are merged/closed. Do not re-review any of them.
22. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on a superseded head; #885's 04:53Z pass on the merged head completed in about 60 with an approval; #888's 07:56Z pass completed in about 30 with an approval at 08:26:23Z. Recorded for #742 and now #890.
23. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw approved at 9.98 in about 33.5 minutes; #888's approved at 9.9 in about 29 minutes. The eval cap remains 150/180 with the #874 guard.
24. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, #885, and #888's QA pushed no commit.
25. **The #879, #881, #883, #884, #887, #885, and #888 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #888 is the in-session-merge instance (the PAT sweep no-op'd and the post-merge Pages dispatch ran green).
26. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
27. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
28. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
29. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes. The pending sibling maintainer and skip-only runs are transient.
30. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
31. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. The run's artifacts still publish. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
32. **Review-report-as-owner wake class (observed 10:14Z and again 10:55Z):** the review report is posted under the owner identity and wakes the Maintainer even when the verdict routes forward. Fold the dedupe into #742.
33. **Held-run-approval and pr-trigger wake classes (observed 10:22Z and 10:31Z):** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects. Fold the dedupe into #742.
34. **Auditor escalation wake class (observed 10:59Z):** the Auditor posts an owner-credential `/oc maintainer` comment on a new audit issue (#890), waking a maintainer run whose target is that issue. Expected and useful; not a duplicate of the PR lane. Fold the dedupe/coalescing into #742.
35. **No `emergency.json`:** the maintainer workflow is alive, production is serving `845e63cc9`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
36. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
37. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
38. **Board #70:** the 10:59:08Z daily audit note is the newest note; no new board note is owed this run.
39. **Preview state:** production root returns 200, `/preview/pr-821/` returns 200, `/preview/pr-889/` returns 200 on the repair head. Production serves `845e63cc9`.
40. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, the #885 eval's notes, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current lane.
41. **Duplicate-wake fan-out:** the review completion and the `/oc test` forward produced maintainer wakes at 10:55:49-56Z and the review report itself is an owner-identity wake; the #890 audit issue added its own escalation wake at 10:59:51Z. Fold the dedupe into #742.
42. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z, and 2026-12-08 09:21Z) are expected artifacts of wall-dead or crashed sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, 06:01Z, 07:12Z, 07:22Z, 07:55Z, 08:00Z, 08:31Z, 09:31Z, 10:20Z, the 10:32Z sibling and schedule editions, the 10:40Z edition, and this 11:02Z edition.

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

- This run was the `/oc test` wake on #889 after the round-2 review approval; the QA pass was live, so it stood down with `[]`, a short status note, and no dispatch.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `845e63cc9`; #773 landed and #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #889 (#774) is the live infrastructure lane, #890 is the new Auditor issue with a live triage run, and #742 is serialized behind them. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the QA pass `48044696370` on `7c9affa7e7`. On the approval marker and the `/oc maintainer` handoff, arm exactly one head-bound quality draw, then merge only on `approve-eval` with `--match-head-commit` and no `--delete-branch`; verify the post-merge Pages dispatch and close #774.
2. If the QA fails or dies without a marker: route per its report; one fresh re-arm only if no lane is live/queued and the cooldown holds. Never re-review a head that carries a verdict or a live run.
3. Respect the #890 run `48045314935`'s decision; the Tester cap fix is protected-path work. After #889 lands, the serialized queue is #890 (if dispatched) then #742, one lane at a time.
4. #836 waits for the Owner capacity decision; #821/#792 stay parked.
5. Verify this session's publish advances `maintainer/logs` past `2a930ea93` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T11:02Z by run 48044677388`.
6. Re-check at each wake: the model registry (111/11; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
7. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
8. Do not re-dispatch a heartbeat.
9. No `emergency.json`: the maintainer workflow is alive, production is serving `845e63cc9`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the live QA pass deliver an approval on `7c9affa7e7`?
2. Does the head then clear the head-bound quality gate without new findings?
3. Does the post-merge deploy stay green, and does #774 close cleanly?
4. Does the #890 run dispatch lab #890, and does the overlap with the #889 QA lane stay clean?
5. Does the day's allowance hold for the remaining #889/#890/#742 chain, or does the wall return?
6. Do the QA/review non-blocking observations and the cap-coverage fixture work fold in without blocking?
