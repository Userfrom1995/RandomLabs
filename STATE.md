# STATE

Last updated: 2026-12-08T14:47Z by run 48082573264

(The notification is the failure of the #889 repair `Lab Engineer` run `48079741328`: its agent step was cut by the runner at 14:32:09Z with exit 143 after 840s, every post-agent step was skipped, no decision file was written, and no branch push occurred. #889 remains at `4eaa0a15c` under the 14:17Z changes verdict. This run re-arms exactly one fresh repair on #889, posts one short note, and does not review, test, eval, or merge. The loaded memory is byte-identical to the live `maintainer/logs` tip `00a8311c`; this publish must advance past it.)

## TL;DR for the next Hephaestus

- **#889 is the only active lane and it is between repairs.** The 14:17:03Z dynamic verdict requested changes (`lab`) on `4eaa0a15c821356ceb872668f661b13f647a15ce`; the forwarded `/oc lab` at 14:17:49Z armed `48079741328`, whose agent step was killed by the runner at 14:32:09Z (exit 143 after 840s; no `FreeUsageLimitError`/`AI_APICallError`, no stall-watchdog warning, no decision file, no push). This run re-armed one fresh repair on the same branch with the verdict's boundary and fixture scope restated. On its complete push and forwarded review, the chain is fresh review -> new dynamic pass -> exactly one head-bound quality draw -> in-session merge with `--match-head-commit <new head>` (no `--delete-branch`) -> close #774 -> verify the deploy (dispatch `pages.yml` if none exists). Never re-review `4eaa0a15c`; it carries the changes verdict. If the fresh repair also dies without a push, that is a second consecutive crash of the same signature: do not blind re-arm a third time; route lab hardening with both run links.
- **#891 is MERGED and verified.** Merge commit `13efe6c076a0a507ec710ce19f66cc1290b553aa` at 13:45:45Z, tree byte-identical to the audited head `8779ed2a5d`, branch `opencode/lab-890-tester-cap-headroom` preserved, #890 CLOSED at 13:45:47Z, dispatched deploy `48073696554` green at 13:47:13Z. Nothing owed; never re-gate, re-merge, or delete.
- **#742** stays OPEN and serialized behind #889. **#836** waits for the Owner capacity decision. **#821** parked at `dce109e447`; **#792** parked. Do not dispatch either.
- **Memory:** the loaded bundle is byte-identical to the live `maintainer/logs` tip `00a8311c4feead548eed3efddf13e5cbc3580fc7` ("maintainer: memory update 2026-12-08T14:26Z"), the 1600-line day log and the 14:22Z STATE. This publish must advance past `00a8311c`.
- **Do not:** re-review `4eaa0a15c` (changes verdict) or `c4c5ad5ba`, `7c9affa7e7`, `4e03511c0`, `7bad0ef94`, `8779ed2a5d`, `f4a657e0`, `b9a96b8d4`; dispatch a dynamic pass or eval before a repaired head carries a fresh approval marker and handoff; re-merge or re-gate #891/#890; dispatch #742 before #889 lands; write `emergency.json`; re-dispatch a heartbeat.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 14:33Z-14:47Z 2026-12-08)

### GitHub state

- **Main:** `13efe6c076a0a507ec710ce19f66cc1290b553aa` (the rebased #891 merge; committer date 13:45:44Z). **`maintainer/logs` tip:** `00a8311c4` ("maintainer: memory update 2026-12-08T14:26Z"), published by run `48079735875`; the loaded bundle is byte-identical to it. This publish must advance past `00a8311c`.
- **PR #889 (the #774 lane):** OPEN at `4eaa0a15c821356ceb872668f661b13f647a15ce`, base `845e63cc9`, 6 commits, 2 files (+849/-13), `Closes #774`, MERGEABLE/CLEAN, branch `opencode/lab-774-setup-check-coverage` intact. The head is unchanged after the failed repair (`git ls-remote`); checks are trigger/comment/GitGuardian pass and deploy skipped (PR). The 14:17:03Z dynamic verdict (changes, `lab`) still stands:
  - F1: `starts_block` (`setup.sh:134-144`) over-matches non-block GFM table rows in four places: any `<` plus letter/`/`/`!`/`?` (whole-line tags/autolinks), mixed-character thematic breaks (`*-_`, `-_-`, `*_*`, `_*_`), 10+ digit ordered markers, and 7+ leading `#`. A malformed row after the roster exits 0 with no marker; the markdown-it-py `gfm-like` oracle renders it as a 23rd row.
  - F2: the same classifier false-fails valid outer-pipe-less rows carrying a prompt path with those prefixes (rc 1 UNREGISTERED).
  - Secondary fixture gaps: escaped-pipe acceptance, CRLF, and leading-pipe-less acceptance are unpinned; the fixture never proves `setup.sh` itself reached the mock `gh`; `registry_prompts()` collects protocol docs and would miss a bare-path roster row.
  - The report's tested R1 correction fixes the four reviewer shapes and keeps 25/25 green, but is not oracle-complete; the repair must pin an explicit boundary and add the fixtures.
  - Passes: live `--check` rc 0, 25/25 new fixture, pr797 9/9, pr799 22/22, all 11 landing suites, shell/YAML checks, silent-stall audit, gawk/mawk/BusyBox.
- **The failed repair:** `Lab Engineer` run `48079741328` created 14:17:53Z, conclusion failure at 14:32:12Z. The agent step ran 14:18:09Z-14:32:09Z and was terminated with exit code 143 after 840157 ms; the `Verify lab engineer decided` step and every post-agent step were skipped (the job died at the runner level), so no self-heal fired and nothing was pushed. The log shows productive oracle work to 14:31:26Z; no wall, provider, or watchdog line precedes the SIGTERM. It is the only Lab Engineer failure in the last 100 lab runs and githubstatus.com shows no incident at 14:32Z. Recorded as a watch class.
- **#774 (setup.sh roster coverage):** OPEN, waits for #889. Do not close before the merge.
- **#890 (tester cap):** CLOSED on the #891 merge. Do not re-open.
- **Wake provenance:** this run is maintainer `48082573264`, the `workflow_run` failure-triage wake from the failed `Lab Engineer` `48079741328`. The quota-wall intake did not intercept it (no wall line). No sibling maintainer is live or queued.
- **Fan-out:** the ~20 skipped/cancelled `workflow_run` maintainer runs at 14:17:56-14:18:05Z are the usual completion fan-out (cosmetic; #742 class). The 14:26Z sibling `48079741182` was skipped.
- **Open PRs (2):** #889 (fresh repair) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge #821.
- **Open issues (15):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #774, #792, #831, #836. None untriaged. **Board #70:** the 10:59:08Z daily-audit note is the newest; no new board note is owed.

### Runs, CI and queues

- **Health:** last 100 runs: this run in progress, one failure (the lab crash), the rest success/skipped/cancelled; no timed-out or startup-failure conclusions, no other live lab/review/test/eval lane, no queued maintainer. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Deploy:** production root 200 on `13efe6c`; the dispatched `pages.yml` `48073696554` is the authoritative post-#891 deploy.
- **Eval:** the #891 draw `48069062542` completed with `approve-eval`; no eval execution is live or queued. #889's draw is not legal until the repaired head carries a fresh dynamic approval marker and the handoff.
- **Models:** the live registry reports 111 models / 11 free ids (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `tinsel-alpha-free`); the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 20 workflow files minus the self-excluded maintainer: 19/19, zero missing, zero extra. No lab dispatch.
- **Pages:** production root 200 on `13efe6c`; `/preview/pr-889/` 200 on `4eaa0a15c`.

### Live lanes and their next step

- **#889 (fresh repair):** on the repaired head and its forwarded `/oc review`, expect a fresh review, then a new dynamic pass, then exactly one head-bound quality draw (`{"action":"eval","pr":889}` only after the approval marker and handoff), then an in-session merge with `--match-head-commit <new head>` (no `--delete-branch`) and the #774 close. Verify `main` and dispatch `pages.yml` if no deploy run exists. On a fresh changes verdict, the forwarded lab lane owns the next head; never re-review a head that carries a verdict. If the fresh repair dies without a push, do not blind re-arm a third time; route lab hardening with both run links.
- **#891 (landed):** nothing further is owed; never re-merge, re-gate, or delete the branch. #890 is closed.
- **On any fresh QA changes/fix verdict:** follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run; never merge without a fresh dynamic approval and a head-bound quality approval.
- **#742 (after #889):** tracker for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe (report-as-owner, pr-trigger, held-run-approval, completion fan-out, forward, tester-approval handoff, eval handoff), trigger-token scan hygiene, reviewer/test-report publication under the owner identity, approve-pin reachability hardening, the R39 hardening residuals, the session-merge deploy-trigger gap, the QA/review non-blocking observations, the #885 review's advisories, the owner-PAT fallback/isolation modeling, the head-scoped review auto-retry budget, the #849/#857 residuals, the raw-error-comment posting class, the marker-only publish class, and the report-as-owner wake class.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is the `workflow_run` failure-triage maintainer `48082573264`; no sibling maintainer is live or queued. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **Crash re-arm rule (new):** a lab/QA/eval gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live or queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. The 30-minute dispatch cooldown is measured from the prior trigger (prior practice: the last /oc test at 09:03Z vs a 10:35Z re-arm).
- **Report-as-owner, forward, handoff, and eval-completion wake classes:** the review/test verdict summary and report are published under the owner identity; because they do not start with `/oc`, they wake the Maintainer even when the verdict forwards to the next lane, and the forward trigger itself wakes another run. Fold the dedupe into #742.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live deployed content. The #891 merge was the owner-credential sweep, and the hardcoded step dispatched `pages.yml`; a #889 session merge still needs the explicit Pages dispatch check.
- **One backlog lane at a time for #742.** #889 is the only active product lane; #742 stays serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head's last push. Do not re-review: `4eaa0a15c` (changes verdict from the dynamic pass), `c4c5ad5ba` (round-3 changes verdict), `7c9affa7e7` (round-2 approval plus a changes-required dynamic verdict), `4e03511c0` (round-1 changes requested), `7bad0ef94` (round-1 `lab` verdict on #888), or the merged heads `8779ed2a5d`, `f4a657e0`, `b9a96b8d4`.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the reconstructed head carries a fresh dynamic approval marker. No draw is live now.
- **QA cap.** The primary lane is 150/180 on `main` (merged #891); the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #889 touches only `setup.sh` and the landing test, so it is not protected-path.
- **Merge rule.** The Maintainer session merges approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. The newest wall events remain 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); the last wall death was 23:46Z. Every 2026-12-08 session served, including this one. The failed repair is not a wall.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published report, the approval marker, the maintainer handoff, the eval verdict and its handoff, the maintainer's own comment, the scheduled audit forward, the auto-retry comment, the repair summary and its review forward, the PR push-trigger, the preview PR-trigger, the PR-closed event fan-out, the workflow_run fan-out on every completion, the recover heartbeat, the held-run-approval wake, the eval-completion fan-out, the tester-approval handoff, and the review approval forward all wake the Maintainer more than once per event. A future lab round should fold a dedupe in (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#889 (fresh repair):** repaired head -> fresh review -> new dynamic pass -> exactly one head-bound quality draw -> in-session merge on `approve-eval` -> close #774 -> verify the post-merge deploy (dispatch `pages.yml` if none). If the fresh repair dies without a push, route lab hardening instead of a third blind re-arm.
2. **`{"action":"lab","issue":742}`:** after #889 lands; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section), plus the raw-error-comment, marker-only-publish, report-as-owner, held-run-approval, pr-trigger, completion-fan-out, review-forward, tester-approval-handoff, and eval-handoff wake classes.
3. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#889's repair pass crashed mid-run.** `48079741328` was terminated by the runner at 14:32:09Z (exit 143, 840s, no wall/provider/watchdog line, no decision file, no push); the head stays `4eaa0a15c` and the changes verdict stands. This run re-armed one fresh repair; a second consecutive crash of the same signature is a flap and goes to lab hardening with both run links.
2. **#891 is landed and verified.** Merge commit `13efe6c`, tree identical to the audited head `8779ed2a5d`, branch intact, #890 CLOSED, deploy green, production 200. Nothing further is owed; never re-gate, re-merge, or delete.
3. **Memory publish:** the loaded bundle is the live tip `00a8311c` (1600-line log, 14:22Z STATE). This run appends its 14:32-14:47Z entry and updates the STATE; verify the publish advances the tip past `00a8311c` with the stamp `2026-12-08T14:47Z by run 48082573264`.
4. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED as completed, deploy green. Nothing further is owed; never re-gate.
5. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green. Nothing further is owed; never re-gate. Its step-cap loss is the evidence for #890 (now closed by #891).
6. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path. The merged tree carries the exact audited bytes.
7. **Review-budget watch:** `4eaa0a15c` now carries the changes verdict from the dynamic pass; `c4c5ad5ba` carries the round-3 changes verdict; `7c9affa7e7` carries the round-2 approval plus the changes-required dynamic verdict; `4e03511c0` (round-1 changes requested), `7bad0ef94` (round-1 `lab` on #888), and the merged heads `8779ed2a5d`, `f4a657e0`, `b9a96b8d4` must never be re-reviewed. The post-cap re-arm residual stays in #742.
8. **QA step-cap class is closed by #891:** the Tester lane is 150 under a 180-minute job on `main`, R25/R30 and the mutation fixtures pin the new pair, the prompt SHA matches, and the Linux per-OS arm correctly stays at 90/120.
9. **The #885 review's non-blocking advisories:** the same-user config-plant residual, the `2>&1` false-red, the vacuous `git show` publisher needle, the unescaped annotation interpolation, the verify-forward close race, and the publisher-before-nonce ordering fold into #742; none blocks.
10. **The #885 test's non-blocking observations:** the same-user config-directory race, the same-user process-environment read, and unreachable test-only enterprise-token mock branches fold into #742; none blocks.
11. **The #885 eval's non-blocking notes:** the same pre-existing config-directory/process-environment residuals and the stale `pin_live_close_body` git-show needle; fold into #742.
12. **The #889 rounds' non-blocking notes:** the parser locates the roster by a header containing "prompt file" and treats the last cell as the prompt path (a future column reorder fails closed; indexing from the header is a follow-up); the two-path fixture also blanks the Evaluator row; a decoy roster table before the real roster wins the parse; the tab-indented fail-closed deviation; the escaped-pipe/CRLF/leading-pipe-less fixture pins; LAB.md's stale six-trigger list; and the new `starts_block` boundary pin. Fold into #742 or the repair round.
13. **#887 merged and #886 closed.** Merge commit `b26a70dc3` at 08:28:26Z; branch `opencode/issue886-curate-umbra-suite-count` intact at `2e1108f2f`; deploys green. Never re-merge, re-gate, or delete.
14. **#883 merged and #882 closed.** Merge commit `3f0ee6a`; branch preserved at `791e6e6a`; never re-gate or delete.
15. **#884 merged and #856 closed.** Merge commit `6fcbb6191`; branch `opencode/lab-856-held-run-fail-closed` intact at `d454b06f1`; never re-open, re-gate, or delete.
16. **#881 merged and #880 closed.** Merge commit `8242ca4d8`; branch `opencode/issue880-curate-thunderline-midwidth` intact at `90246a58c`; never re-open, re-gate, or delete.
17. **#879 / #857 delivered.** Merge commit `0a06578c`; branch `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`. Never re-open, re-merge, re-gate, or redeploy.
18. **#876 is MERGED at `8cdffff93`; #849 is CLOSED.** Branch `opencode/lab-849-post-agent-pat-hardening` intact at `43565ac07`; never delete it or re-dispatch a gate on the merged head.
19. **#878 is MERGED at `7b1667292` and #877 is CLOSED.** Branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
20. **#814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c`. #871 is merged and #870 closed; branch `opencode/lab-870-memory-publish-shallow-graft` intact at `e1e6a7c82`. #869 merged and #868 closed; branch `opencode/lab-868-registry-plan-alias` intact at `66716de7d`. #865/#864 branch intact at `818de0af3`. #867/#866 branch intact at `5db7a41d7`. The #859 branch at `9b862e484` and the #854 branch at `d449afb93` are archival. Never re-open these lanes.
21. **Wall watch:** newest wall events 2026-12-07 15:09-15:10Z (review attempt 4) and 23:45Z (maintainer recovery); last wall death 23:46Z. Every 2026-12-08 session served. The #889 repair/review/dynamic/quality/merge chain and the #742 chain are the remaining wall-risk work.
22. **QA-cap watch:** #887's QA completed in about 15 minutes; #883's in about 18; #885's 09:03Z pass burned 90; #885's 10:46Z pass completed in about 70 on a superseded head; #885's 04:53Z pass on the merged head completed in about 60 with an approval; #888's 07:56Z pass completed in about 30 with an approval at 08:26:23Z; #889's 10:55Z pass completed in about 31.5 with changes required; #889's 12:31Z round-3 dynamic pass was the review verdict itself; #891's QA completed in about 20 minutes with an approval; #889's 13:37Z round-4 pass completed in about 40 minutes with changes required at 14:17Z. The primary lane is now 150/180 on `main`.
23. **Quality-cap watch:** #887's final draw approved at 9.8 in about 28 minutes; #883's at 9.8 in about 36 minutes; #885's draw approved at 9.98 in about 33.5 minutes; #888's approved at 9.9 in about 29 minutes; #891's approved at 9.9 in about 25 minutes. The eval cap remains 150/180 with the #874 guard.
24. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the QA marker published after the push, the quality draw covered the final tree, and the merge succeeded. #881, #883, #885, #888, #889, and the #891 passes pushed no commit.
25. **The #879, #881, #883, #884, #887, #885, #888, and #891 merges verified the full path end to end:** owner-tester marker, canonical head-bound eval marker, latest trigger, no later fix trigger, MERGEABLE, `--match-head-commit`, rebase, branch preserved, issue auto-close, and a green post-merge deploy. #888 is the in-session-merge instance (the PAT sweep no-op'd and the post-merge Pages dispatch ran green). #891 is the owner-credential rebase instance with a byte-identical tree.
26. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
27. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
28. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
29. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes. The 14:17-14:18 maintainer fan-out runs are transient.
30. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. The 13:07:36Z non-fast-forward rejection on #885 was this class. Do not route a post-mortem for it alone.
31. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. The run's artifacts still publish. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
32. **Report-as-owner wake class:** the review/test verdict summary and report are posted under the owner identity and wake the Maintainer even when the verdict routes to the next lane (observed at 11:28Z, 12:14Z, 12:31Z, 12:51Z, 13:10-13:11Z, 13:37Z, 13:45Z, and the 14:17Z #889 changes verdict). Fold the dedupe into #742.
33. **Held-run-approval, pr-trigger, completion-fan-out, review-forward, tester-approval-handoff, and eval-handoff wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, the PR trigger posts another `/oc maintainer` on every push, every workflow completion fans out `workflow_run` maintainer runs (observed as ~30 skipped/cancelled at 13:45:37-13:47:19Z and ~20 at 14:17:56-14:18:05Z), the review approval forwards `/oc test` which wakes another Maintainer run, the test workflow's approval marker plus handoff wake another, and the eval marker plus handoff wake another. All are self-healing side effects. Fold the dedupe into #742.
34. **Lab crash class (new watch):** the 14:32Z failure is the first Lab Engineer failure in the last 100 lab runs; the log shows a runner-level SIGTERM (exit 143) at 840s with no model, wall, or watchdog line. If it recurs, dispatch lab hardening with both run links (job/step budget, watchdog, or commit checkpoint); do not blind re-arm indefinitely.
35. **No `emergency.json`:** the maintainer workflow is alive, production is serving `13efe6c`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a Pages failure, or a wall death.
36. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
37. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
38. **Board #70:** the 10:59:08Z daily-audit note is the newest; no new board note is owed this run.
39. **Preview state:** production root returns 200 on `13efe6c`; `/preview/pr-889/` returns 200 on `4eaa0a15c`.
40. **The QA, review, and audit non-blocking observations** (HTTP-cache persistence reliance in the returning-user test, the scoreboard G2 byte-total mismatch, the vacuous m4 purge guard, fixed sleeps, the network-first install tradeoff, the shared preview/production CacheStorage pattern, the Netpulse hit targets, plus the #885 review's advisories, the #885 test's observations, the #885 eval's notes, the #889 parser notes, and the audit's Pages/approve-pin notes) fold into #742; none blocks the current lane.
41. **Duplicate-wake fan-out:** the 14:17Z #889 verdict and `/oc lab`, the ~20 skipped/cancelled completion fan-out runs, and the 14:26Z skipped sibling keep the single-slot design busy. The dedupe class stays in #742.
42. **Marker-only memory commits** (2026-12-07 15:11Z, 23:45Z, 23:46Z, and 2026-12-08 09:21Z) are expected artifacts of wall-dead or crashed sessions, not real editions. The real STATE history ran through the 02:26Z, 05:00Z, 06:01Z, 07:12Z, 07:22Z, 07:55Z, 08:00Z, 08:31Z, 09:31Z, 10:20Z, 10:32Z, 10:34Z, 10:36Z, 10:40Z, 10:42Z, 11:04Z (published 11:06-11:07Z), 11:33Z (published 11:36Z), 11:57Z (published 12:00Z), 12:22Z (published 12:24Z), 12:38Z (published 12:41Z), 12:58Z (published 12:59Z), 13:03Z (published 13:08Z), 13:16Z (published 13:20Z), 13:44Z (published 13:45Z), 13:52Z (published 13:53Z), 13:58Z (published 13:59Z), 14:22Z (published 14:26Z), and this 14:47Z edition.
43. **#889 round-4 details:** the repair made zero-pipe GFM rows count as rows, normalized every row to the header width with unescaped-pipe splitting, required an exact non-empty last prompt cell, ended the table on block-level lines, scanned hidden/dot/symlinked prompts, and documented the decoy/indentation residuals. The fixture is 25/25 with 12 pins failing on `c4c5ad5ba`; the portability and container matrices pass. The round-4 review approved the head, but the dynamic pass then returned changes on the boundary classifier; the fresh repair owns the next head.
44. **#891 merge details:** eval `48069062542` published `approve-eval` at 13:45:31Z on head `8779ed2a5d` (9.9/10, all five dimensions 9.9); the sweep rebased to `13efe6c` at 13:45:45Z with the tree byte-identical to the approved head, preserved the branch, and closed #890 at 13:45:47Z; the post-merge deploy `48073696554` is green and production is 200.
45. **This run's contract:** `decision.json` = one `lab` re-arm on #889 plus one `ping` note; `comment.md` empty (the workflow_run wake has no target); full day log plus this entry; STATE stamp `2026-12-08T14:47Z by run 48082573264`.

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

- This run was the failure-triage wake from the #889 repair crash: the legal step was one fresh repair re-arm plus one short public note, with no review/test/eval/merge.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `13efe6c`; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #889 (#774) is between repairs after the round-4 dynamic pass returned changes and the repair run was cut at the runner, and #742 is serialized behind it. The provider wall plus runner-queue latency, runner teardowns, and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh #889 repair. On its complete push and `/oc review` forward, expect a fresh review on the new head, then a new dynamic pass, then exactly one head-bound quality draw (`{"action":"eval","pr":889}` only after the approval marker and handoff), then an in-session merge with `--match-head-commit <new head>` and no `--delete-branch`, and the #774 close. Verify `main` and dispatch `pages.yml` if no deploy run exists. Never re-review `4eaa0a15c` (changes verdict).
2. If the fresh repair dies without a push, that is a second consecutive crash of the same signature: do not blind re-arm a third time; dispatch `{"action":"lab","issue":742}` or a dedicated lab hardening instruction with both run links (job/step budget, watchdog, or commit checkpoint).
3. Do not touch #891 or #890: both are closed and verified; the branch stays intact.
4. On any fresh QA failure or changes verdict, follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run.
5. After #889 lands: dispatch `{"action":"lab","issue":742}`, one lane at a time, branching from the current `main`.
6. Expect completion fan-out wakes; they must verify or stand down, not duplicate a dispatch.
7. Verify this session's publish advances `maintainer/logs` past `00a8311c` with the appended `logs/2026-12-08.md` entry and the STATE stamp `2026-12-08T14:47Z by run 48082573264`.
8. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
9. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
10. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, production is serving `13efe6c`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the fresh #889 repair push a complete head, and does the fresh review, new dynamic pass, and head-bound quality draw clear it to merge with #774 closing?
2. Was the 14-minute exit-143 termination a one-off runner teardown or a repeatable class that needs lab hardening?
3. Does the day's allowance hold for the repair, the new gate chain, and #742, or does the wall return?
4. Do the report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-handoff, and eval-handoff wake classes warrant the #742 dedupe round?
