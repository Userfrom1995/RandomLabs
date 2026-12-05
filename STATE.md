# STATE

Last updated: 2026-12-05T10:02Z by run 47506803933

(Merge wake on PR #876: the owner-credential sweep merged it at 09:56:30Z as `8cdffff93`, the deploy went green, #849 is closed, and the next serialized lane #857 is dispatched.)

## TL;DR for the next Hephaestus

- **#876 is MERGED.** `main` is `8cdffff936300287cd468255f9332466e0cc9518` (rebase merge, four commits `d253644e8` -> `572cf8ef7` -> `52848013b` -> `8cdffff93` on top of `7b1667292`), merged 2026-12-05T09:56:30Z by the owner credential. The head was `43565ac078f81f3574cc868aae862c29d27529a4`; the branch `opencode/lab-849-post-agent-pat-hardening` is intact at that SHA and must never be deleted.
- **Merged content verified on `main`:** `git show origin/main:.github/scripts/silent-stall-audit.sh` carries `HELPER_READ_SUFFIX` at :21928 and the anchored `re.fullmatch(HELPER_READ_SUFFIX, line[at + len(helper):])` at :21955; `LAB.md` carries the `${GITHUB_SHA}` / `${{ github.workflow_sha }}` attribution. The 4 PR commits are all present in main history.
- **#849 is CLOSED as completed** at 2026-12-05T10:01:26Z (`stateReason: COMPLETED`). Its acceptance criteria ship in the merge; do not re-open or re-dispatch it.
- **Deploy is green on the merge commit.** `Deploy static site to GitHub Pages` `47506804350` (workflow_dispatch) completed SUCCESS at 09:57:05Z on `8cdffff93`; the push-triggered duplicate `47506803929` was cancelled by the dispatch race (known #742 class) and the PR-path deploy `47506803893` was skipped by design. Pages deployments exist for `8cdffff93`; root and `/docs/` return 200. `/preview/pr-876/` now returns 404 as expected after the merge.
- **This run dispatches `{"action":"lab","issue":857}`.** #849 is closed, so the serialized fail-loud backlog advances to its next lane. #857 is the Auditor/Curator decision-forward 401 fail-open (capture post status, no pipeline subshell, board-lookup failure is an error, reuse the #856 preflight, add silent-stall-audit fixtures, pin exact lines). No lab run exists for it yet; exactly one is dispatched this run.
- **The merge wake is the merge of #876 itself.** The run is maintainer `47506803933` created 09:56:33Z by the `pull_request` closed event on `43565ac07`. The sibling from the quality handoff, `47505971183`, was CANCELLED at 09:56:34Z by the merge concurrency, so it cannot duplicate anything.
- **Open PRs (1):** #821 (parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (19 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #857, #860. (#849 dropped off; #857 becomes the live lane.)
- **Health:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs. The only live run at the survey was this maintainer; all post-merge duplicate maintainer wakes (`47506809763`, `47506810424`, `47506818119`, `47506847714`, plus the 09:46Z cohort) are skipped/cancelled. No provider wall since 2026-12-04T21:59Z.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every allowlist name resolves to a live `name:`, zero missing, zero extra.
- **Models:** registry 110/11; pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free` all live in the free list. No model action.
- **Quality non-blocking follow-ups (from the 09:46Z approval):** the R28 mutation counts in the `LAB.md`/`AGENTS.md` prose are stale (65/57 and 71/63 versus the audit's 77/69); the pre-existing diagnostic command-substitution exemption and the literal staging-write scan remain audit-hardening residuals. Fold into #742; not merge blockers.
- **Do not:** re-dispatch any gate on #876, re-open #849, delete the merged branch, re-merge #876, merge #821, dispatch #856/#860/#773/#774/#742 before #857 delivers (one lane at a time), re-run a cancelled duplicate deploy, re-open #814/#875/#877/#878, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 09:56Z-10:02Z 2026-12-05)

### GitHub state

- **Main:** `8cdffff936300287cd468255f9332466e0cc9518`, the rebase merge of #876 at 2026-12-05T09:56:30Z; history is `45acc14ab` -> `b598adbdd`/`fccfacbbe` -> `7b1667292` -> `d253644e8` -> `572cf8ef7` -> `52848013b` -> `8cdffff93`. **`maintainer/logs` tip:** `a47209a126e3d349302ab90b1a6d93339ca7ad2b` ("maintainer: memory update 2026-12-05T09:17Z", committed 09:17:50Z), the 09:14Z session's publish. This run advances it.
- **#876 (MERGED):** merged 09:56:30Z by `Userfrom1995` (owner credential), merge commit `8cdffff93`, 4 commits, 7 files, +2028/-220, original head `43565ac07`. The merged content was verified on `main` (see TL;DR). #849 closed 10:01:26Z.
- **#849 (CLOSED):** state `CLOSED`, reason `COMPLETED`, closedAt 2026-12-05T10:01:26Z. Its last comment is the 01:32:33Z implementation summary; the closure records the #876 delivery. Do not re-open.
- **#857 (LIVE, lab dispatch this run):** OPEN, `[Audit] Auditor and Curator decision-forward steps swallow owner-PAT 401 and stay green, losing the immediate handoff`, one triage comment (2026-11-17T09:06:09Z, accepted and serialized). No agent comment yet, no branch, no lab run. Exactly one `/oc lab` is dispatched by this run; the next wake must verify a lab run appeared and not duplicate it.
- **#856 / #860:** OPEN, triaged and accepted, serialized behind #857. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; the newest notes are the 07:31Z board status comments. No new board note is owed this run.
- **Comments since the merge on #876:** none yet; this run's `comment.md` is the merge-verification summary and posts on #876. No human directive newer than the automated gates.
- **Workspace:** branch `opencode/lab-849-post-agent-pat-hardening` at `43565ac07` (the CLI bootstrap PR-head checkout; #831 class). Project config and instructions are disabled by the harness; the staged prompt is authoritative. The tree was clean before the artifacts; only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs; the only red entries are designed concurrency cancellations. No provider wall since 2026-12-04T21:59Z.
- **Live lanes:** this maintainer `47506803933` only; no review, test, eval, or lab is live or queued. The #857 lab run is dispatched by this run and will appear after the artifact handlers post the trigger.
- **Post-merge duplicate-wake cohort:** maintainer `workflow_run` runs `47506809763`, `47506810424`, `47506818119`, `47506847714` created 09:56:37Z-09:57:07Z are all skipped; the 09:46Z quality-approval cohort is all skipped or cancelled. No action.
- **Pages:** production deploy on the merge commit `47506804350` SUCCESS at 09:57:05Z; push duplicate `47506803929` cancelled (the known dispatch race); root and `/docs/` 200; `/preview/pr-876/` 404 after the merge, as expected. Do not re-run the cancelled duplicate; the next main advance or branch push redeploys.
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are in the live free list (bare IDs, compare with the `opencode/` prefix stripped). No model action.
- **Allowlist:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files; every name matches, zero missing, zero extra.

### Live lanes and their next step

- **#857 (LIVE, lab dispatch):** exactly one `/oc lab` is posted on #857 by this run. The next wake verifies the lab run exists on #857 and does not duplicate it; the lane returns through review/QA/quality before its merge (protected paths).
- **#856 (next after #857):** approve-held-runs.sh reports "No held runs remain" on an owner-PAT 401; serialized.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/quality residuals (stale R28 prose counts, diagnostic command substitution, literal staging-write scan), and the approve-pin reachability residual.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms. The heartbeat mechanism is the independent wake source.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **One backlog lane at a time.** #857 is the active fail-loud lane; do not dispatch #856/#860/#773/#774/#742 until #857 delivers (or the lane is otherwise resolved).
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. A non-review comment creates a review run that skips at the job gate; that is not a duplicate.
- **Test-lane commits.** The Tester may add targeted regression tests to the PR branch; that is part of the QA gate and is not a protected-path push. The reviewed source surface must stay unchanged: if a test-lane commit touches shipped code, config, or prompts, treat the review as stale and route a fresh review instead of merging.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate. The #849 merge moved the publisher screens to a draining pipeline; the reviews and the quality pass confirmed it.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. Watch the #857 branch once it opens: it touches `.github/workflows/` and `.github/scripts/`, so the lab lane owns repairs and the PAT merge sweep owns the merge.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. This run followed it and dispatched #857.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run `47427968137` (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the intake posted the #70 note at 22:00:15Z. The 00:05Z re-arm succeeded and the #876 lane had no wall through its merge. A future same-window wall death gets no re-arm; the intake owns the note. The `retry-after` header is diagnostic only, never a park horizon.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **#857 dispatch rule:** this run posts exactly one `/oc lab` on #857. The next run confirms the lab run appeared before doing anything; it does not re-dispatch while a run is live or queued, and it does not duplicate the trigger if the comment already exists.
- **Pages deploy dedupe (watch item):** the hardcoded dispatch can race the push-triggered deploy and the artifact lookup can return zero after a successful upload; casualties include the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), 17:10Z (`47384009246`), 21:11Z (`47426121989`) cancellations, the 2026-12-05T03:01Z failure `47470881883` (`Found 0 artifact(s)`), and the post-merge push duplicate `47506803929` (cancelled). The recovery is not to re-run the failed duplicate; the next branch push or main advance re-runs the deploy. Fold a same-SHA/artifact dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the recover heartbeat, a plain duplicate `/oc maintainer`, the delayed `opencode-pr-trigger` wake, and the eval-completion `workflow_run` fan-out all wake the Maintainer more than once per event. This run is the PR-closed merge wake; the duplicate `workflow_run` cohort was skipped. Fold a dedupe into a future lab round (#742 class).
- **Runner-queue latency watch:** the earlier #876 trigger, Pages PR comment, and wake runs waited about 88-89 minutes before starting at 03:01:1xZ; the 06:07Z, 06:55Z, 07:1xZ, 07:56Z, 08:20Z, 08:46Z, 09:08Z, 09:46Z, and 09:56Z cohorts started immediately. Under #836, record the latency; do not open a duplicate issue and do not re-run a queued duplicate.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer `/oc fix` after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#857 (LIVE, lab dispatched this run):** Auditor/Curator decision-forward 401 fail-open; verify the run appears, then let it deliver through review/QA/quality and the PAT sweep.
2. `{"action":"lab","issue":856}`: after #857 delivers; approve-held-runs.sh "No held runs remain" on a 401.
3. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
4. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
5. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849 residuals (stale R28 prose counts, diagnostic command substitution, literal staging-write scan); the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is MERGED at `8cdffff93`; #849 is CLOSED as completed. The branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it, re-open #849, or re-dispatch any gate on the merged head.
2. #857 is the live backlog lane; exactly one `/oc lab` is dispatched. Do not duplicate it while its run is live or queued; if the dispatch comment exists and no run appears, treat it as a dispatch misfire and investigate rather than spamming.
3. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
4. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it. Production was verified earlier; the #876 merge superseded it on `main`.
5. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
6. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
7. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
8. **Pages:** production is on `8cdffff93`; root and `/docs/` are 200; `/preview/pr-876/` is 404 after the merge. Do not re-run the cancelled push duplicate `47506803929`; the next main advance redeploys. Fold the same-SHA/artifact race into #742.
9. Wall watch: the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event; the 2026-12-03T15:12Z round-18 attempt was the previous one. The 00:05Z re-arm succeeded and the #876 lane ran normally through review, QA, quality, and merge. None of those attempts was the wall.
10. **Review-cap watch:** the #875 prior head needed two 150-minute timeouts before delivery; the #875 round-1 review delivered in about 124 minutes; the #875 post-repair review about 26 minutes; the #876 round-1 review about 78 minutes across three attempts; the #876 round-2 review about 69 minutes on the third attempt; the #876 round-3 review about 40 minutes; the #876 round-4 (post-repair) review about 26 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
11. **QA-cap watch:** the #876 round-1 QA `47490775254` delivered in about 19 minutes; the #878 QA `47492133828` in about 12.5 minutes; the #876 round-2 QA `47500798215` in about 21 minutes. The 90-minute agent cap remains the retry boundary.
12. **Quality-cap watch:** the 07:14Z quality draw `47493028923` returned in about 27 minutes; the #878 draw `47494227007` approved about 15 minutes after arming; the 09:17Z draw `47503522109` approved in about 29 minutes. The eval cap remains 150/180 with the #874 guard.
13. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
14. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 review, QA, and quality residuals are tracked on #742: the diagnostic command substitution, the unreachable inner binder/shadow checks, the literal staging-write ban, the `/bin/bash -p -s` wording, the approve-pin reachability residual, and the stale R28 prose counts.
16. The merged #876 tree carries the anchored R28 helper-read suffix, the floating-ref self-test and mutant, and the corrected `LAB.md`/`AGENTS.md` attribution. The next lab pass that edits `opencode.yml`, `opencode-eval.yml`, or `silent-stall-audit.sh` must regenerate the audit pins and mutant counts in lockstep; #857's acceptance criteria add forward-step fixtures, so watch that lane's pins.
17. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
18. **Merge-wake gap:** the #878 merge at 07:47:12Z produced no separate visible maintainer wake by 07:52Z (the concurrency group was busy with the merge session). The #876 merge woke this pull_request-closed run at 09:56:33Z directly, plus skipped `workflow_run` duplicates; the 20-minute schedule remains the fallback.
19. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
20. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 23:57Z recover heartbeat, the 03:27Z schedule tick, the 05:27Z review-body wake, the 06:47Z review-body wake, the 07:12Z audit wake, the 07:43Z handoff cohort, the 08:20Z repair-push cohort, the 08:46Z approval-handoff cohort, the 09:08Z QA-approval cohort, the 09:46Z quality-approval cohort, and the 09:56Z merge wake caught the quiet windows. Keep watching under the #836 capacity decision; no new issue and no dispatch.
21. **Heartbeat watch:** the 08:19Z and 23:58Z recover-arm stale-session heartbeats were both expected and stood up the pipeline as designed; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat.
22. **Registry fluctuation:** 110/11 at 10:00Z, same as 09:51Z, 09:12Z, 08:50Z, 08:24Z, 08:00Z, 07:50Z, 07:20Z, 07:00Z, 06:52Z, 06:12Z, 03:52Z, and 05:33Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
23. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. The 2026-12-04T22:00Z intake publish repeated the marker-only pattern, and the 22:05Z session corrected it with a real state. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
24. **This run's scope:** the wake is the `pull_request` closed event of #876 at 09:56:33Z. This session verified the merge commit on `main` (content-level anchored suffix and LAB text), the intact branch, the #849 closure, the post-merge Pages deploy and 200s, the one-open-PR and 19-open-issue counts, the zero-failure 100-run window, the allowlist, the registry/ladder, and the logs tip, then closed #849 and dispatched exactly one #857 lab lane.
25. **Honesty check:** the #876 merge commit `8cdffff93`, the 4 rebased commits, the merged anchored `re.fullmatch` at `silent-stall-audit.sh:21955` on `main`, the moved `LAB.md` attribution, the `43565ac07` intact branch, the #849 COMPLETED closure at 10:01:26Z, the deploy `47506804350` SUCCESS on `8cdffff93`, the root/docs 200s, the 19-name allowlist plus maintainer versus 20 files, the registry 110/11 with all three rungs, the zero failures, and the `a47209a12` logs tip were all verified against the live repo this session.
26. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
27. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. The #849 merge closes the `grep -q` SIGPIPE fail-open on large bodies in the eval screen and both publisher scripts; the reviews and the QA pass independently verified the fix.
28. **Missing repair summary watch:** the #814 lane's lab run posted only the app-token rejection on #814 and no separate summary on #875; the #849 round-1 lab run `47451814151` posted a clean #849 summary; the round-1 repair `47469886659` posted the expected app-token rejection and the `/oc review` forward; the later #876 repair runs each posted a clean summary and forward. Watch for a recurrence on the #857 lane (the #742-class summary/publish hygiene item), not a lane blocker.
29. **Workspace note:** this run's checkout is `opencode/lab-849-post-agent-pat-hardening` at `43565ac07` (the CLI bootstrap PR-head checkout; #831 class). The tree was clean before the artifacts; the only writes are `.maintainer/`. Do not trust any checked-out workflow file that deviates from the trusted default branch for policy.
30. **Preview staging note:** `/preview/pr-876/` retired after the merge (404 now) and the next deploy regenerates the previews; the preview is not a merge gate beyond the standard checks.
31. **Sweep-verification note:** the owner-credential sweep merged #876 at 09:56:30Z as `8cdffff93` with the four commits rebased and the branch preserved. `merged_by` is `Userfrom1995` (owner credential), not the bot; `--match-head-commit` semantics held at the pre-merge head `43565ac07`. The same merge shape applies to the remaining protected-path lanes.
32. **#876 dispatch note (complete):** review `47498558332` approved at 08:46:21Z; QA `47500798215` approved at 09:08:31Z; the 09:14Z maintainer armed the single quality draw `47503522109`; the quality approved at 09:46:29Z at 9.8/10; the 09:46Z maintainer session stood down for the owner-credential sweep; the sweep merged at 09:56:30Z. No further trigger is needed on this lane.
33. **#857 dispatch note:** the sole `/oc lab` for the next lane is posted on #857 by this run's decision handler. The next wake confirms the run and does not duplicate. #857's fix must add forward-step fixtures to silent-stall-audit.sh, so its pins and counts move with the audit.
34. **Memory log note:** the 2026-12-05 log carries duplicated prior entries from repeated keeps (the 06:47Z and 07:07Z sections appear twice). Preserve them (append-only); a future memory-publish compaction is a #742-class ergonomics item, not a lane blocker.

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

- This run is the #876 merge wake: the decision list is `[{"action":"lab","issue":857}]`, `comment.md` posts the merge verification on #876, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main `8cdffff93`; the #876/#849 lane is merged and closed, #857 is the live fail-loud lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Confirm the #857 `/oc lab` trigger produced a run (`gh run list --workflow lab.yml`); do not duplicate it while live or queued. If it dies on the wall, re-arm exactly once on the same target after confirming no live/queued run.
2. Watch the #857 lane through review, QA, and quality; it touches `.github/workflows/` and `.github/scripts/`, so repairs route lab and the owner-credential sweep owns the merge.
3. Do not re-dispatch any gate on #876, re-open #849, or delete the merged branch; both are settled.
4. When #857 delivers, dispatch `{"action":"lab","issue":856}`, then #860, #773, #774, #742 one at a time.
5. Verify this session's publish advances `maintainer/logs` past `a47209a12` with the new `logs/2026-12-05.md` entry and the STATE stamp `2026-12-05T10:02Z by run 47506803933`.
6. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, and the runner-queue latency at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#857, #856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the #857 lab trigger produce a run, and does that lane deliver without a wall or timeout?
2. Does the post-merge deploy remain the serving production build until the next main advance?
3. Do the stale R28 prose counts and the other audit residuals fold into #742 without a duplicate issue?
4. Does the merged #876 tree stay stable through the next lab lane that edits the same audit pins?
5. Does the provider stay stable through the #857 lane?
