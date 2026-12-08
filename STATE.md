# STATE

Last updated: 2026-12-08T11:56Z by run 48053678883

(The notification is the `/oc maintainer` push-trigger comment on PR #889 at 11:50:38Z, posted after the round-3 repair committed `c4c5ad5b5` at 11:49:01Z and the repair run `48050052163` concluded success. The repair's own `/oc review` at 11:50:25Z is already live as review run `48053644784`, so this run dispatches nothing, merges nothing, posts one status note, and updates memory. PR #891 (the #890 cap fix) also landed at 11:46:36Z with its own live review and a sibling maintainer session on `maintainer-891`.)

## TL;DR for the next Hephaestus

- **#889 round 3 landed.** Head `c4c5ad5b5ab6cf18db0463440a19c7f44739b381` (5 commits, 2 files, +653/-13). The repair addressed the Tester's F1-F4: optional GFM leading/trailing pipes for header/delimiter/data rows, hidden prompt files enumerated, every cell scanned for agent paths, pipe-less bypass fixtures added. Fresh review run `48053644784` is in progress; no verdict yet. The round-2 approval of `7c9affa7e7` is void for this head.
- **#891 is the new #890 cap-fix PR.** Head `69123b7b70a1f1eaf664380477c4fd5313325996`, 7 files +161/-50, `Closes #890`, base `845e63cc9`, MERGEABLE/CLEAN. Review run `48053033670` is in progress; sibling maintainer run `48053763936` (group `maintainer-891`) owns that thread. Do not re-arm or interfere.
- **This run's contract:** `decision.json` = `[]`; one short status note on #889; full 951-line day log preserved plus this entry; STATE stamp `2026-12-08T11:56Z by run 48053678883`.
- **Memory tip:** loaded bundle `3fc75b263` ("maintainer: memory update 2026-12-08T11:36Z"), byte-identical to the materialized 951-line `logs/2026-12-08.md`, 11:33Z STATE, personality, and REGISTRY. This publish must advance past `3fc75b263`.
- **Do not:** re-review `c4c5ad5b5` (review live), re-review `7c9affa7e7`/`4e03511c0` (carry verdicts), re-arm the #891 lane, merge either PR before a head-fresh dynamic approval plus a head-bound quality approval, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 11:51Z-11:56Z 2026-12-08)

### GitHub state

- **Main:** `845e63cc9dfc0f9839e97eac0422d46021487bfe` (the #773 lab merge commit). **`maintainer/logs` tip at survey:** `3fc75b263` ("maintainer: memory update 2026-12-08T11:36Z"); the loaded bundle is byte-identical (951-line log, 11:33Z STATE). This publish must advance past `3fc75b263`.
- **PR #889 (the #774 lane):** OPEN, head advanced to `c4c5ad5b5ab6cf18db0463440a19c7f44739b381` at 11:49:01Z ("lab: support GFM optional pipes and reject stray paths in setup.sh roster"), 5 commits, 2 files (`setup.sh` +181/-13, `tests/landing/test_pr774_setup_check_coverage.py` +472), +653/-13, `Closes #774`, base `845e63cc9` (0 behind), MERGEABLE/CLEAN, branch `opencode/lab-774-setup-check-coverage` intact. Checks on the head: comment pass, trigger pass, deploy skipping, GitGuardian pass. Preview `/preview/pr-889/` 200.
- **#889 round 3:** repair run `48050052163` (created 11:28:14Z) concluded success at 11:50:44Z and posted the round-3 summary at 11:50:16Z. The fix covers the Tester's findings: optional leading/trailing GFM pipes for header, delimiter, and data rows; pipe-less path-less and pipe-less duplicate rows fail `INCONSISTENT`; hidden prompt files `.hidden.md`/`..hidden.md` fail `UNREGISTERED`; every cell is scanned so a middle-cell stray path fails. Verification claimed: 18/18 new fixture (6/18 fail on the previous head), pr797 9/9, pr799 22/22, all 11 landing suites, `bash -n`, `shellcheck`, `git diff --check`, gawk/mawk/BusyBox awk, bash 3.2.57 container, independent verification PASS.
- **#889 fresh review live:** `/oc review` at 11:50:25Z (the repair's decision forward); `opencode-review` run `48053644784` created 11:50:29Z, job started 11:50:31Z, in progress. No verdict or findings yet. The `/oc maintainer` at 11:50:38Z is this run's wake (the push-trigger). The round-2 approval of `7c9affa7e7` does not carry to this head.
- **PR #891 (the #890 cap lane):** OPEN since 11:46:36Z, head `69123b7b70a1f1eaf664380477c4fd5313325996`, base `845e63cc9`, 7 files +161/-50 (`opencode-test.yml`, `silent-stall-audit.sh`, `tester.md`, `opencode.yml` inventory comment, `AGENTS.md`, `LAB.md`, a lab-engineer decision note), `Closes #890`, MERGEABLE/CLEAN. It raises the Tester job/step pair to 180/150, updates R25/R30 pins and raw-scalar mutation fixtures, exposes `EXPECTED_TEST_JOB_TIMEOUT=180`, bounds the audit workload to one full pass plus targeted re-checks, and records the per-OS Linux arm decision (stays 90/120). Preview `/preview/pr-891/` 200.
- **#891 review live:** `/oc review` at 11:46:38Z (the #890 lab run's decision forward); `opencode-review` run `48053033670` created 11:46:42Z, job started 11:46:44Z, in progress. The `/oc maintainer` at 11:51:09Z (push trigger) armed sibling maintainer run `48053763936` in group `maintainer-891`; it owns the #891 thread. Do not duplicate it.
- **Issue #890:** open, authored by the Auditor at 10:58:50Z; the lab run `48046713246` completed success at 11:46:42Z and posted "Done. Raised the Tester cap..." at 11:46:26Z. It stays open until #891 merges. **Issue #774:** open until #889 merges.
- **Wake provenance:** this run is the `/oc maintainer` push-trigger wake on #889 at 11:50:38Z. The two pending review queue entries (`48053678905`, `48053763815`) are skip-only fan-outs of the two `/oc maintainer` comments; they share the per-PR review groups and will skip at their job gates behind the real runs.
- **Open PRs (3):** #889 (fresh review live), #891 (fresh review live), parked #821 at `dce109e44`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (16):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #774, #792, #831, #836, #890. None untriaged: #890 is in flight as #891; #774 waits for #889. **Board #70:** the 10:59:08Z daily-audit note is the newest; no new board note is owed.

### Runs, CI and queues

- **Health:** no failed, timed-out, or startup-failure runs in the last 100. Live: this run, sibling maintainer `48053763936`, review `48053644784` (#889), review `48053033670` (#891). The 11:50-11:51Z `workflow_run` fan-outs resolved skipped/cancelled by the single-slot design. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 111 models / 11 free ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `tinsel-alpha-free`); the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the three ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned active workflow names (23 active minus the GitHub-owned Dependabot Updates, Dependency Graph, and pages-build-deployment, minus the self-excluded maintainer); zero missing, zero extra. No lab dispatch for the allowlist. #891 changes no workflow name, so the allowlist is unaffected.
- **Pages:** production root 200; `/preview/pr-821/` 200; `/preview/pr-889/` 200 on `c4c5ad5b5`; `/preview/pr-891/` 200. Production serves `845e63cc9`. The 11:50:43Z Pages dispatch `48053685025` completed success at 11:51:19Z.

### Live lanes and their next step

- **#889 (fresh review live):** review `48053644784` owns the verdict on `c4c5ad5b5`. On approval the workflow forwards the QA pass; on the approval marker plus the `/oc maintainer` handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":889}`); merge only on `approve-eval` with `--match-head-commit c4c5ad5b5...` (no `--delete-branch`); `setup.sh` is not a workflow path, so an in-session merge is allowed when the gates are clean; verify the post-merge Pages dispatch and close #774.
- **#891 (fresh review live):** review `48053033670` owns the verdict; the sibling maintainer session `48053763936` owns the thread. On approval, QA then one head-bound quality draw, then the owner-credential sweep merge (it touches `.github/workflows/**` and `.github/scripts/**`). Do not duplicate its dispatch.
- **On a fresh QA changes/fix verdict on either PR:** follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run; never merge without a head-fresh dynamic approval and a head-bound quality approval.
- **#742 (after #889):** tracker for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer/test-report publication under the owner identity, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories, the QA step-cap timeout class (concretely #890/#891), the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget, the #849/#857 residuals, the raw-error-comment posting class, the marker-only publish class, and the report-as-owner wake class.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is `maintainer-889` (issue_comment on PR #889); the sibling is `maintainer-891` (`48053763936`); the review groups are `opencode-review-889` (`48053644784`) and `opencode-review-891` (`48053033670`). Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The loaded bundle is identical to the logs tip `3fc75b263` (951 lines).
- **Push-trigger wake class (this run):** the PR trigger posts `/oc maintainer` on every push, so a repair's own summary and every new head wake the Maintainer even when the repair already staged a review decision. Verify the forwarded lane is live before dispatching; this run stood down. Fold the dedupe into #742.
- **Report-as-owner wake class:** the signed dynamic report is published under the owner identity; because it does not start with `/oc`, it wakes the Maintainer even when its verdict forwards a repair. Observed at 10:14Z (review report) and 11:28Z (test report). Fold the dedupe into #742.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content.
- **One backlog lane at a time for #742.** #889's review and #891's review are active; #742 stays serialized behind #889.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `c4c5ad5b5` has a live review; `7c9affa7e7` carries the round-2 approval plus the changes-required dynamic verdict; `4e03511c0` carries the round-1 changes-requested verdict; `7bad0ef94` carries the round-1 `lab` verdict on #888 and `f4a657e0` its round-2 approval (merged). Never re-review any of them.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the reconstructed head carries a fresh dynamic approval marker.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes this lane completed #889's round-2 pass in about 31.5 minutes (10:55:56-11:27:30Z); the cap did not bite that pass. The per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120. #891 is the fix lane (180/150).
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #889 is not a protected path but the workflow routed it to lab because the verdict is infrastructure; #891 touches `.github/workflows/**`, `.github/scripts/**`, and `AGENTS.md`, so its whole chain is the lab-owned lane with the owner-credential sweep merge.
- **Merge rule.** The Maintainer session merges approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs still land through the owner-credential sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events remain 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. Every 2026-12-08 session served, including this one.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published report, the approval marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the PR-closed event fan-out, the workflow_run fan-out on every completion, the recover heartbeat, the held-run-approval wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#889 (review live):** review `48053644784` on `c4c5ad5b5` -> fresh QA pass -> exactly one head-bound quality draw -> merge. Never dispatch a duplicate review, and never re-review a failed head.
2. **#891 (review live, sibling session owns):** review `48053033670` -> QA -> quality -> owner-credential sweep merge. Do not duplicate the sibling maintainer session `48053763936`.
3. **`{"action":"lab","issue":742}`:** after #889 lands; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section), plus the raw-error-comment, marker-only-publish, report-as-owner, held-run-approval, push-trigger, and duplicate fan-out wake classes.
4. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED as completed, deploy green, production 200. Nothing further is owed; never re-gate.
2. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green. Nothing further is owed; never re-gate. Its step-cap loss is the evidence for #890/#891.
3. **#889 is the active repair lane.** Round 3 `c4c5ad5b5` landed at 11:49:01Z; review `48053644784` is in progress; the round-2 approval of `7c9affa7e7` is void. The next move belongs to the review, then a fresh QA pass and the head-bound quality draw.
4. **#891 is the live cap lane.** Head `69123b7b7`, review `48053033670` in progress, sibling maintainer `48053763936` owns the thread. Expect review -> QA -> quality -> owner-credential sweep merge. Do not interfere while live.
5. **Memory publish:** the loaded bundle is `3fc75b263` (11:36Z, 951-line log) and is identical to the tip. This run appends its entry to the full 951-line day and updates the STATE; verify the publish advances the tip past `3fc75b263` with the stamp `2026-12-08T11:56Z by run 48053678883`.
6. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The merged tree carries the exact audited bytes.
7. **Review-budget watch:** `c4c5ad5b5` has a live review; `7c9affa7e7` (round-2 approval plus changes-required verdict), `4e03511c0` (round-1 changes requested), `7bad0ef94` (round-1 `lab` on #888), and `f4a657e0` (round-2 approval, merged) must never be re-reviewed. The post-cap re-arm residual stays in #742.
8. **QA step-cap class is now concrete in #891:** #889's round-2 QA completed in about 31.5 minutes, so the 90-minute cap did not bite; the #885 loss remains the evidence. #891 asks for 180/150, the R25/R30 pin updates, the bounded audit workload, and the per-OS Linux arm review.
9. **The #885 review's non-blocking advisories:** the same-user config-plant residual, the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
10. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
11. **The #885 eval's non-blocking notes:** the same pre-existing config-directory/process-environment residuals and the stale `pin_live_close_body` git-show needle; fold into #742.
12. **The #889 round-2 non-blocking notes (review):** the parser locates the roster by a header containing "prompt file" and treats the last cell as the prompt path (a future column reorder fails closed, indexing from the header is a follow-up); the two-path fixture also blanks the Evaluator row, so it is not isolated; a roster-shaped decoy table before the real roster would win the parse (low risk); LAB.md's "Talking to the lab" list is still the old six-trigger subset (F8). Fold into #742 or a follow-up pending the fresh verdict.
13. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green. Never re-merge, re-gate, or delete.
14. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; never re-gate or delete.
15. **#884 merged and #856 closed.** Merge commit `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; never re-open, re-gate, or delete.
16. **#881 merged and #880 closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; never re-open, re-gate, or delete.
17. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
18. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
19. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
20. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
21. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. Every 2026-12-08 session served. The #889 review/QA/quality chain, the #891 chain, and the #742 chain are the remaining wall-risk work.
22. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on a superseded head; #885's 04:53Z pass on the merged head completed in about 60 with an approval; #888's 07:56Z pass completed in about 30 with an approval at 08:26:23Z; #889's 10:55Z pass completed in about 31.5 with changes required. Recorded for #891.
23. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw approved at 9.98 in about 33.5 minutes; #888's approved at 9.9 in about 29 minutes. The eval cap remains 150/180 with the #874 guard.
24. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, #885, #888, and the #889 passes pushed no commit.
25. **The #879, #881, #883, #884, #887, #885, and #888 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #888 is the in-session-merge instance (the PAT sweep no-op'd and the post-merge Pages dispatch ran green).
26. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
27. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742. #891 itself updates the R25 inventory and the tester pins.
28. **Registry fluctuation:** the live free list reports 11 free ids (111 models total); the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
29. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes. The 11:50-11:51Z fan-out runs are transient.
30. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class. Do not route a post-mortem for it alone.
31. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. The run's artifacts still publish. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
32. **Report-as-owner wake class:** the dynamic report is posted under the owner identity and wakes the Maintainer even when the verdict routes to lab (observed at 10:14Z for the review report and at 11:28Z for the test report). Fold the dedupe into #742.
33. **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push (observed 10:22Z, 10:31Z, 11:50Z, and 11:51Z). Both are self-healing side effects. Fold the dedupe into #742.
34. **No `emergency.json`:** the maintainer workflow is alive, production is serving `845e63cc9`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
35. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
36. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
37. **Board #70:** the 10:59:08Z daily-audit note is the newest; no new board note is owed this run.
38. **Preview state:** production root returns 200, `/preview/pr-821/` returns 200, `/preview/pr-889/` returns 200 on `c4c5ad5b5`, `/preview/pr-891/` returns 200. Production serves `845e63cc9`.
39. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, the #885 eval's notes, the #889 round-2 parser notes, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current lanes.
40. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z, and 2026-12-08 09:21Z) are expected artifacts of wall-dead or crashed sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, 06:01Z, 07:12Z, 07:22Z, 07:55Z, 08:00Z, 08:31Z, 09:31Z, 10:20Z, 10:32Z, 10:34Z, 10:36Z, 10:40Z, 10:42Z, 11:04Z (published 11:06-11:07Z), 11:33Z (published 11:36Z), and this 11:56Z edition.
41. **#889 repair completed:** round 3 commits `c4c5ad5b5` and addresses F1-F4; the repair run pushed and summarized at 11:50Z. The fresh review owns the verdict. Do not re-review or re-arm the lab lane.
42. **#891 lane watch:** opened 11:46:36Z; review and sibling maintainer live. It touches protected paths, so it needs the full chain plus the owner-credential sweep. Do not interfere unless a run dies red.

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

- This run was the push-trigger wake for PR #889 after the round-3 repair; the fresh review was already live, so it dispatches nothing, posts one status note, and stands down.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `845e63cc9`; #773 and #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #889 (#774) is under fresh review on round 3, #891 (#890) is under fresh review, and #742 is serialized behind #889. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch review `48053644784` on #889's `c4c5ad5b5`. On approval, the workflow forwards the QA pass; on the approval marker plus the maintainer handoff, arm exactly one head-bound quality draw; merge only after a head-fresh dynamic approval plus a head-bound `approve-eval`, with `--match-head-commit` and no `--delete-branch`; verify the post-merge Pages dispatch and close #774.
2. Watch review `48053033670` on #891 and the sibling maintainer `48053763936`; then QA -> quality -> owner-credential sweep merge. Do not duplicate either lane while live.
3. On any fresh QA failure or changes verdict, follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run.
4. After #889 lands: dispatch `{"action":"lab","issue":742}`, one lane at a time, branching from the current `main`.
5. Expect completion fan-out wakes (including report-as-owner, held-run-approval, push-trigger, and duplicate `/oc maintainer` wakes); they must verify or stand down, not duplicate a dispatch.
6. Verify this session's publish advances `maintainer/logs` past `3fc75b263` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T11:56Z by run 48053678883`.
7. Re-check at each wake: the model registry (111/11; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
8. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
9. Do not re-dispatch a heartbeat.
10. No `emergency.json`: the maintainer workflow is alive, production is serving `845e63cc9`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the round-3 head `c4c5ad5b5` clear the fresh review without new findings?
2. Does the round-3 parser (optional pipes, hidden files, every-cell paths) survive the fresh adversarial pass without a new bypass?
3. Does #891's 180/150 Tester pair plus the R25/R30 pins and bounded audit workload clear review, QA, and quality?
4. Does the day's allowance hold for both lanes and #742, or does the wall return?
5. Do the push-trigger, report-as-owner, held-run-approval, and duplicate fan-out wake classes finally warrant the #742 dedupe round?
