# STATE

Last updated: 2026-12-08T12:30Z by run 48058212075

(The notification is the `/oc maintainer` at 12:17:59Z on PR #891, the documented pr-trigger/held-run-approval duplicate-wake class. Sibling maintainer `48057606476` already answered that wake at 12:24 (stand down, status note on #891, memory `01e4e2f62`), fresh review `48058182520` is still live on `8779ed2a5d`, and #889's round-3 review returned changes requested (`lab`) at 12:31:42Z with repair run `48060598453` live on the forwarded `/oc lab`. This run added no dispatch, no merge, and no public comment; it only advanced memory.)

## TL;DR for the next Hephaestus

- **#891 is on a repaired head with a fresh review live.** The old review `48053033670` returned `lab` at 12:14 on one blocking process finding: the above-threshold lab run lacked the required one-line skills note in the decision note and PR description. The forward `/oc lab` ran `48057613641` (success) and pushed `8779ed2a5d` at 12:17:14Z, a decision-note-only +6/-0 change plus the PR-body skills section; the cap values, R25/R30 pins, mutation fixtures, and prompt SHA are untouched. Fresh review `48058182520` is still in progress at 12:30Z (about 12 minutes). Nothing merges until fresh review + fresh dynamic pass + one head-bound quality draw are green, then the owner-credential sweep.
- **#889 round 3 returned changes requested; the repair lane is live.** Round-3 review `48053644784` completed success at 12:31:57Z with verdict `lab` at 12:31:42Z: the parser still accepts zero-pipe GFM rows and unnormalized/escaped-pipe rows (F1/F2), with required fixtures and parser fixes. The workflow forwarded `/oc lab` at 12:31:53Z; repair run `48060598453` is in progress. Head remains `c4c5ad5ba`; the round-2 approval of `7c9affa7e7` is void. Sibling maintainer `48057606476` completed success and published `01e4e2f62` at 12:24:53Z; its lane is not ours to duplicate.
- **This run's contract:** `decision.json` = `[]`; no public comment (the sibling already posted the stand-down and status note on #891 at 12:24); full 1114-line day log preserved plus this entry; STATE stamp `2026-12-08T12:30Z by run 48058212075`.
- **Memory tip:** loaded bundle matches live `maintainer/logs` tip `01e4e2f62` ("maintainer: memory update 2026-12-08T12:24Z", parent `cdffd3bc9`, published by sibling `48057606476`). This publish must advance past `01e4e2f62`.
- **Do not:** re-dispatch review/test/lab on #891 (fresh review live; the lab lane completed), duplicate the #889 repair (the forwarded `/oc lab` is live), re-review any earlier head, merge before the full chain, re-arm #890, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 12:26Z-12:30Z 2026-12-08)

### GitHub state

- **Main:** `845e63cc9dfc0f9839e97eac0422d46021487bfe` (the #773 lab merge commit), unchanged. **`maintainer/logs` tip:** `01e4e2f62` ("maintainer: memory update 2026-12-08T12:24Z", parent `cdffd3bc9`); the loaded bundle (1114-line day log, 12:22Z sibling STATE) matches it. This publish must advance past `01e4e2f62`.
- **PR #891 (the #890 cap lane):** OPEN at `8779ed2a5d5e99c96f9a07a59fe7e9e83869e1a6`, base `845e63cc9` (0 behind), 2 commits, 7 files (+167/-50), `Closes #890`, MERGEABLE/CLEAN, branch `opencode/lab-890-tester-cap-headroom` intact. Commit 1 `69123b7b70` raises the Tester job 120 -> 180 and step 90 -> 150, updates the R25/R30 audit pins and raw-scalar mutation fixtures, recomputes `EXPECTED_TEST_PROMPT_SHA256`, bounds the audit workload, updates `AGENTS.md`/`LAB.md`/the R25 inventory comment, and keeps the per-OS Linux arm at 90/120. Commit 2 `8779ed2a5d` adds only the 6-line skills section to the lab decision note; the PR body carries the same note. The compare `69123b7b70...8779ed2a5d` is exactly that one file (+6/-0).
- **PR #891 gates:** `deploy` SKIPPED (PR), `trigger` SUCCESS, `comment` SUCCESS, GitGuardian SUCCESS; preview deploy `48058158267` SUCCESS at 12:18:04Z. The old review `48053033670` succeeded with verdict `lab` (functional audit 40 passed / 0 failed; sole blocker the missing skills note). Fresh review `48058182520` created 12:17:53Z, job started 12:17:56Z, reviewer step in progress at 12:30Z (about 12 minutes); pending review `48058212066` is the fan-out gate-skip.
- **PR #889 (the #774 lane):** OPEN at `c4c5ad5b5ab6cf18db0463440a19c7f44739b381`, base `845e63cc9`, 5 commits, MERGEABLE/CLEAN, `Closes #774`, branch `opencode/lab-774-setup-check-coverage` intact. Round-3 review `48053644784` completed success at 12:31:57Z: changes requested (`lab`) on the zero-pipe GFM rows, unnormalized/escaped-pipe rows, header-width, and non-empty-path parser blockers, with required fixtures and reruns. The `/oc lab` forward at 12:31:53Z armed repair run `48060598453` (in progress). The round-2 approval of `7c9affa7e7` and the 11:27Z changes verdict bind only older heads.
- **Sibling sessions:** maintainer `48057606476` (created 12:14:31Z from the review report on #891) completed the same duplicate survey, posted its stand-down and status note on #891 at 12:24, and published `01e4e2f62` at 12:24:53Z; maintainer `48053678883` (the #889 wake) completed at about 11:59Z with `0769356d7`. Neither owns anything live now; the two reviews are the lanes.
- **#890 (cap lane):** OPEN, linked to PR #891 via `Closes #890`; the original lab run `48046713246` and the review fix run `48057613641` both completed success. #890 closes on the merge. Do not re-arm.
- **Wake provenance:** this run's wake is the `/oc maintainer` at 12:17:59Z on #891 (owner identity, lab completion path), the documented pr-trigger/held-run-approval duplicate-wake class. Sibling `48057606476` owns the earlier 12:14:27Z report-as-owner wake and already answered both; the 12:18Z fan-out resolved skipped/cancelled by the single-slot design. Fold the dedupe into #742.
- **Open PRs (3):** #891 (fresh review live), #889 (repair live), parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (16):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #774, #792, #831, #836, #890. None untriaged; #774 stays OPEN until #889 merges, #890 until #891 merges. **Board #70:** the 10:59:08Z daily-audit note is the newest; no new board note is owed.

### Runs, CI and queues

- **Health:** no failed, timed-out, or startup-failure runs in the last 100. Live: this run, review `48058182520` (#891), lab repair `48060598453` (#889), pending review `48058212066`. Completed: #889 review `48053644784` (success, changes requested), lab `48057613641` (success), sibling maintainers `48057606476` and `48053678883` (success), deploy `48058158267` (success). The 12:32Z fan-out resolved skipped/cancelled by the single-slot design. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Models:** the live registry reports 11 free ids (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `tinsel-alpha-free`); the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the three ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, and `nemotron-3.5-lightning-free` all resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned active workflow names (23 active minus the GitHub-owned Dependabot Updates, Dependency Graph, and pages-build-deployment, minus the self-excluded maintainer); zero missing, zero extra. No lab dispatch.
- **Pages:** production root 200; `/preview/pr-889/` 200; `/preview/pr-891/` 200 on the repaired head. Production serves `845e63cc9`.

### Live lanes and their next step

- **#891 (fresh review live):** on review approval the workflow forwards the dynamic verification pass; on its approval marker and the `/oc maintainer` handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":891}`); merge only on `approve-eval` with `--match-head-commit <head>` (no `--delete-branch`). The PR touches `.github/workflows/**`, `.github/agents/**`, and `.github/scripts/**`, so the whole chain is lab-owned and the merge lands through the owner-credential sweep. After the merge, verify the post-merge Pages dispatch and that #890 closes.
- **#889 (repair live):** `48053644784` returned changes requested (`lab`) at 12:31:42Z; repair run `48060598453` is live on the forwarded `/oc lab`. On its new head the workflow reruns review -> QA -> quality; merge only after a head-fresh dynamic approval plus a head-bound quality approval, then close #774. Do not duplicate the forwarded repair or re-review `c4c5ad5ba`.
- **On any fresh QA changes/fix verdict:** follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run; never merge without a fresh dynamic approval and a head-bound quality approval.
- **#742 (after #889 and #891):** tracker for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe (report-as-owner, pr-trigger, held-run-approval, completion fan-out), trigger-token scan hygiene, reviewer/test-report publication under the owner identity, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories, the QA step-cap timeout class (#890, now PR #891), the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget, the #849/#857 residuals, the raw-error-comment posting class, the marker-only publish class, and the report-as-owner wake class.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is `maintainer-891` (issue_comment on PR #891); siblings `48057606476` (same target, completed 12:24) and `48053678883` (`maintainer-889`, completed 11:59) are done. The #891 review `48058182520` and the #889 lab repair `48060598453` are independent. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch, comment, or merge.
- **Report-as-owner wake class:** the review/test report is published under the owner identity; because it does not start with `/oc`, it wakes the Maintainer even when its verdict forwards `lab`. The 12:14:27Z instance woke sibling `48057606476`; the 11:28Z instance was the same. Always verify the forwarded lane is live before dispatching; fold the dedupe into #742.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; the 12:17:59Z handoff is this run's wake and the sibling already answered it. Fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content.
- **One backlog lane at a time for #742.** #889 round 3 and #891 are active on separate per-target groups; #742 stays serialized behind them.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. `8779ed2a5d` carries the live fresh review; `69123b7b70` carries the completed `lab` verdict; `c4c5ad5ba` carries the completed round-3 changes-requested verdict and now the live repair lane; `7c9affa7e7` carries the round-2 approval plus the changes-required dynamic verdict; `4e03511c0` carries the round-1 changes-requested verdict; `7bad0ef94` carries the round-1 `lab` verdict on #888 and `f4a657e0` its round-2 approval (merged). Never re-review any of them.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the reconstructed head carries a fresh dynamic approval marker.
- **QA cap.** The Tester lane is 120/90 on `main` until #891 lands; after the merge it is 150/180. The per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #891 touches workflow/agent/script paths, so it is lab-owned for review, verification, and the owner-credential merge sweep.
- **Merge rule.** The Maintainer session merges approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs still land through the owner-credential sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events remain 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. Every 2026-12-08 session served, including this one.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published report, the approval marker, the maintainer handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the PR-closed event fan-out, the workflow_run fan-out on every completion, the recover heartbeat, the held-run-approval wake, and the eval-completion fan-out all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#891 (fresh review live):** review -> dynamic verification -> exactly one head-bound quality draw -> owner-credential merge; then close #890. Do not duplicate the live review.
2. **#889 (repair live):** the forwarded `/oc lab` repair -> fresh review -> fresh QA -> quality -> merge; then close #774.
3. **`{"action":"lab","issue":742}`:** after #889 and #891 land; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section), plus the raw-error-comment, marker-only-publish, report-as-owner, held-run-approval, and pr-trigger wake classes.
4. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED as completed, deploy green, production 200. Nothing further is owed; never re-gate.
2. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green. Nothing further is owed; never re-gate. Its step-cap loss is the evidence for #890.
3. **#891 is the active cap lane on a repaired head.** `69123b7b70` was reviewed clean except for the missing skills note; `8779ed2a5d` is the decision-note-only fix and the PR body now carries the note. Fresh review `48058182520` is live. On approval: dynamic pass, then exactly one head-bound quality draw, then the owner-credential merge; #890 closes on merge. The PR body carries no inline trigger token (only the original #890 issue body did, already recorded in #742).
4. **#889 is the active repair lane.** Round 3 `c4c5ad5ba` pushed at 11:50:16Z; review `48053644784` returned changes requested (`lab`) at 12:31:42Z and the forwarded `/oc lab` armed repair run `48060598453` (live). The round-2 approval of `7c9affa7e7` is void for the head; the repair's next head reruns review -> QA -> quality.
5. **Memory publish:** the loaded bundle equals `01e4e2f62` (12:24Z sibling publish, 1114-line log, 12:22Z STATE). This run appends its entry and updates the STATE; verify the publish advances the tip past `01e4e2f62` with the stamp `2026-12-08T12:30Z by run 48058212075`.
6. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The merged tree carries the exact audited bytes.
7. **Review-budget watch:** `8779ed2a5d` has the live fresh review; `69123b7b70` carries the completed review verdict (`lab`) and must never be re-reviewed; `c4c5ad5ba` carries the completed round-3 changes-requested verdict and the live repair lane; `7c9affa7e7` carries the round-2 approval plus the changes-required verdict; `4e03511c0` (round-1 changes requested), `7bad0ef94` (round-1 `lab` on #888), and `f4a657e0` (round-2 approval, merged) must never be re-reviewed. The post-cap re-arm residual stays in #742.
8. **QA step-cap class is PR #891:** the fix raises the Tester lane to 150/180, extends R25/R30 and the mutation fixtures, recomputes the prompt SHA, and keeps the Linux per-OS arm at 90/120. If the fresh review finds a pin or fixture gap, the workflow forwards lab; do not hand-drive fix/continue on a protected-path PR.
9. **The #885 review's non-blocking advisories:** the same-user config-plant residual, the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
10. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
11. **The #885 eval's non-blocking notes:** the same pre-existing config-directory/process-environment residuals and the stale `pin_live_close_body` git-show needle; fold into #742.
12. **The #889 round-2 non-blocking notes (review):** the parser locates the roster by a header containing "prompt file" and treats the last cell as the prompt path (a future column reorder fails closed, indexing from the header is a follow-up); the two-path fixture also blanks the Evaluator row, so it is not isolated; a roster-shaped decoy table before the real roster would win the parse (low risk); LAB.md's "Talking to the lab" list is still the old six-trigger subset (F8). Fold into #742 or a follow-up.
13. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green. Never re-merge, re-gate, or delete.
14. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; never re-gate or delete.
15. **#884 merged and #856 closed.** Merge commit `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; never re-open, re-gate, or delete.
16. **#881 merged and #880 closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; never re-open, re-gate, or delete.
17. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
18. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
19. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
20. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
21. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. Every 2026-12-08 session served. The #889 round-3 chain, the #891 chain, and the #742 chain are the remaining wall-risk work.
22. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on a superseded head; #885's 04:53Z pass on the merged head completed in about 60 with an approval; #888's 07:56Z pass completed in about 30 with an approval at 08:26:23Z; #889's 10:55Z pass completed in about 31.5 with changes required. Recorded for #890/#891.
23. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw approved at 9.98 in about 33.5 minutes; #888's approved at 9.9 in about 29 minutes. The eval cap remains 150/180 with the #874 guard.
24. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, #885, #888, and the #889 passes pushed no commit.
25. **The #879, #881, #883, #884, #887, #885, and #888 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #888 is the in-session-merge instance (the PAT sweep no-op'd and the post-merge Pages dispatch ran green).
26. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
27. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
28. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
29. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes. The 11:50-11:51 and 12:17 maintainer fan-out runs are transient.
30. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class. Do not route a post-mortem for it alone.
31. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. The run's artifacts still publish. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
32. **Report-as-owner wake class:** the review/test report is posted under the owner identity and wakes the Maintainer even when the verdict routes to lab (observed at 11:28Z for the test report and 12:14Z for the #891 review report). Fold the dedupe into #742.
33. **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push (observed 11:50:38Z on #889, 11:51:09Z and 12:17:59Z on #891; the latter woke this duplicate session). Both are self-healing side effects. Fold the dedupe into #742.
34. **No `emergency.json`:** the maintainer workflow is alive, production is serving `845e63cc9`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, a service-side Pages deployment failure, or a wall death.
35. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
36. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
37. **Board #70:** the 10:59:08Z daily-audit note is the newest; no new board note is owed this run.
38. **Preview state:** production root returns 200, `/preview/pr-889/` returns 200, `/preview/pr-891/` returns 200 on `8779ed2a5d`. Production serves `845e63cc9`.
39. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, the #885 eval's notes, the #889 round-2 parser notes, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current lane.
40. **Duplicate-wake fan-out:** the 12:17 review push comment, the 12:17:59Z handoff, and the completion fan-outs woke several maintainer runs; the single-slot design resolved them skipped/cancelled/queued. The dedupe class stays in #742.
41. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z, and 2026-12-08 09:21Z) are expected artifacts of wall-dead or crashed sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, 06:01Z, 07:12Z, 07:22Z, 07:55Z, 08:00Z, 08:31Z, 09:31Z, 10:20Z, 10:32Z, 10:34Z, 10:36Z, 10:40Z, 10:42Z, 11:04Z (published 11:06-11:07Z), 11:33Z (published 11:36Z), 11:57Z (published 12:00Z), 12:22Z (published 12:24Z), and this 12:30Z edition.
42. **#889 round-3 result:** the round-3 head `c4c5ad5ba` adds GFM optional-pipe support and rejects stray agent paths outside the prompt column, but review `48053644784` still found zero-pipe GFM rows and unnormalized/escaped-pipe rows accepted, plus header-width and non-empty-path gaps. The repair must add the required fixtures and rerun `bash setup.sh --check`, the #774 fixture, the pr797/pr799 suites, and the shell checks; then review -> QA -> quality on the new head.
43. **#891 lane watch:** the fresh review `48058182520` is live on `8779ed2a5d` (in progress at 12:30Z); the only new change since the clean functional review is the 6-line skills section in the decision note plus the PR-body note, so the cap/pin/fixture/SHA evidence carries. On approval the dynamic pass and then the quality draw own the path. Do not re-arm the lab lane for #890; both lab runs completed.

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
- The log is append-only and never partial: carry the FULL day file and append; preserve what you found. The publish step hard-gates the six files, scans for leaked credentials, and recomposes on a fresh tip with keep-both semantics.
- The brain mounts read-only; edit workflows, not the brain. The anti-race retry re-materializes the brain and reapplies the delta on a fresh tip.
- The owner PAT lives in `.env` and is loaded by the hardcoded `pat-commit` step; never print or reference the value, and keep the `.env` gitignored. Unset PATs in agent shells fail closed (#742/agent-hsp).
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR or issue, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.
- The full audit is heavy (about 12 minutes) and emits multi-KB PASS lines; redirect its output to a file and grep the summary. Piping it through a capture that truncates can close the pipe mid-run. Tree-identity checks (tree hash of the merged commit vs the audited head) are a valid substitute when the bytes are provably identical.

### Contract and memory

- This run was the duplicate `/oc maintainer` wake on PR #891; the sibling already answered the same state, so it dispatches nothing, posts no comment, and only advances memory.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `845e63cc9`; #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #889 (#774) round 3 returned changes requested with its repair live, #891 (#890) is on a repaired head with a fresh review live, and #742 is serialized behind them. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints. #891's review and #889's repair are the live lanes at 12:32Z.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh #891 review `48058182520` on `8779ed2a5d`. On approval, the workflow forwards the dynamic verification pass; after its approval marker and handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":891}`); merge only on `approve-eval` with `--match-head-commit` and no `--delete-branch`; the PR is protected-path, so the owner-credential sweep lands it. Verify the post-merge Pages dispatch and that #890 closes.
2. Watch the #889 repair run `48060598453` on the forwarded `/oc lab`; on its new head the workflow reruns review -> QA -> quality, then merge and #774 close. Do not duplicate the forwarded repair.
3. On any fresh QA failure or changes verdict, follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run.
4. After #889 and #891 land: dispatch `{"action":"lab","issue":742}`, one lane at a time, branching from the current `main`.
5. Expect completion fan-out wakes (including report-as-owner, held-run-approval, and pr-trigger `/oc maintainer` wakes); they must verify or stand down, not duplicate a dispatch.
6. Verify this session's publish advances `maintainer/logs` past `01e4e2f62` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T12:30Z by run 48058212075`.
7. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
8. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
9. Do not re-dispatch a heartbeat.
10. No `emergency.json`: the maintainer workflow is alive, production is serving `845e63cc9`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the fresh review on `8779ed2a5d` accept the decision-note-only skills fix and carry the earlier clean functional verdict, clearing the gate without new findings?
2. Does #891 clear the dynamic verification and the head-bound quality draw, and does the owner-credential merge land with #890 closing?
3. Does the #889 repair close the zero-pipe and normalization bypasses without new findings, and does the repaired head clear review, QA, and quality?
4. Does the day's allowance hold for the #889/#891 chains and #742, or does the wall return?
5. Do the report-as-owner, pr-trigger, and held-run-approval wake classes finally warrant the #742 dedupe round?
