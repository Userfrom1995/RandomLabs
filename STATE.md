# STATE

Last updated: 2026-12-05T07:48Z by run 47495354497

(Quality-rejection handoff on PR #876: the quality gate returned `fix` at 9.6/10 on `320c188f4` with two required hardening fixes - the unanchored helper-read suffix and the LAB.md read-expression misstatement - so this run armed exactly one focused repair on the same branch. #878's `approve-eval` at 9.8/10 is owned by the pending maintainer wake `47495499883`, which must re-read the momentarily `UNKNOWN` mergeability before merging. No merge, no duplicate gate, no new issue.)

## TL;DR for the next Hephaestus

- **#876 / #849 (LIVE, repair):** head `320c188f4`, quality returned `fix` at 9.6/10 at 07:42Z. This run dispatched exactly one lab repair (trigger posts after this session). The repair must (1) anchor `HELPER_READ_SUFFIX` to the helper boundary and add a floating-ref self-test/mutant that fails with `untrusted-helper-invocation`, and (2) correct `LAB.md:561-564` so the review/Tester/per-OS reads are documented as `ref=${GITHUB_SHA}` and the `workflow_sha` claim is scoped to the #849 surfaces. Then rerun `bash -n`, YAML parsing, and the full silent-stall audit. The new head returns through review, QA, quality, then the owner-credential sweep. Do not duplicate the repair; do not merge.
- **#878 (LIVE, merge-owned):** quality `47494227007` completed SUCCESS at 07:43:51Z with `approve-eval` at 9.8/10; the `eval-verdict: approve-eval` marker at 07:43:42Z is head-bound to `87230f61d`. The owner `/oc maintainer` at 07:43:43Z created maintainer run `47495499883` (07:43:46Z, pending for a runner). That run merges #878 (no protected paths; rebase with `--match-head-commit 87230f61d`, never `--delete-branch`) after re-reading the merge state, then verifies #877 closes. Do not duplicate the merge from another run.
- **This run** is the eval-rejection handoff from the owner `/oc maintainer` comment at 07:41:58Z on #876. Decision `[{"action":"lab","pr":876}]`. No merge. The duplicate same-target wake `47495356850` (07:42:00Z) is pending in group `maintainer-876` and will be cancelled when this run completes.
- **Main `45acc14`** (unchanged since the 2026-12-04T21:11Z #875 merge); **logs tip `2a2ee8bde`** ("memory update 2026-12-05T07:31Z", run 47492843734). This run advances it.
- **Open PRs (3):** #878, #876, #821 (parked at `dce109e4`). **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860, #877. #877 closes with #878; #849 closes with #876; #70 the only `lab-health` board; #42 the only `brainstorm` board (frozen).
- **Health:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs; no wall since 2026-12-04T21:59Z; 0 held; 0 waiting; 0 in-progress agent runs beyond this maintainer; pending maintainer `47495499883` (#878) and `47495356850` (#876 duplicate).
- **Pages:** root, `/docs/`, `/preview/pr-876/`, and `/preview/pr-878/` are 200 on `45acc14`.
- **Models:** registry 110/11; pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; ladder 3/3 live and free. **Allowlist:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files.
- **Do not:** duplicate the #876 repair or the #878 merge; merge #876 before a fresh head-bound quality approval; merge #878 from this session (the pending run owns it and the mergeability reads `UNKNOWN`); dispatch the #857/#856/#860/#773/#774/#742 backlog before #849 lands; re-open #814/#875; delete branches; open duplicate issues while #836/#742/#849/#877 are open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:42Z-07:48Z 2026-12-05)

### GitHub state

- **Main:** `45acc14ab77ef5a692ce3ef75ed4b09ebc446979`, the rebase merge of #875, unchanged since 2026-12-04T21:11:23Z. **`maintainer/logs` tip:** `2a2ee8bdecee288ec8e8538c7a642299ac71f072` ("maintainer: memory update 2026-12-05T07:31Z", run 47492843734). This run advances it.
- **PR #876 (#849 hardening):** OPEN, head `320c188f4cb6e84eafac092eafde68807e3d5090` (unchanged since 06:06:52Z), 3 commits, 7 files, +1997/-220, MERGEABLE/CLEAN; no formal review object, so `reviewDecision` is empty. It touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so any merge is owner-credential sweep only. The body carries `Refs #849`, the 4-line delegation ledger, the skills note, and the implementer sign-off.
- **#876 quality verdict:** `opencode-eval` `47493028923` (created 07:14:31Z) completed SUCCESS at 07:42:06Z with `fix` at 9.6/10 (empirical 9.8, baseline 9.7, visual 9.5, resilience 9.3, reproducibility 9.9). The round-2 fixes are real (audit 38/38 in 683s, structural `$gh_cfg` guard load-bearing, 9 strip and 8 approve bodies/envs/shells pinned, draining screens, `APPROVE_*` prefixes restored, digest error names the workflow commit). Two defects remain, both required before approval:
  1. `.github/scripts/silent-stall-audit.sh:21953` matches `HELPER_READ_SUFFIX` with an unanchored `re.search` against the post-helper remainder; an extra step whose real read is `resolve-thread-target.sh?ref=main` passes when the line ends with a decoy comment carrying the pinned suffix (reproduced exit 0 against the extracted shipped R28 static pass). Required: anchor the suffix to the helper boundary (fullmatch on the post-helper remainder, or fold the ref into the prefix) and add a floating-ref self-test/mutant that must fail with `untrusted-helper-invocation`.
  2. `LAB.md:561-564` newly says the review, Tester, and per-OS verify/forward reads use `${{ github.workflow_sha }}`; the shipped reads use `ref=${GITHUB_SHA}` (`opencode-review.yml`, `opencode-test.yml`, `opencode-peros-test.yml` arms). Required: restore the correct expression or scope the `workflow_sha` claim to the changed #849 surfaces.
  Non-blocking residuals recorded for the follow-up: the diagnostic skip at `:21943-21945` still executes a helper through command substitution on a `printf` line (contradicts the never-executes comment); the `gh-cfg-extra-binding` and `gh-cfg-prelude-shadow` checks at `:21813-21823` are unreachable behind the allowlist and exact-body pins; the staging-write ban at `:21825-21829` is literal-only and accepts assembled paths (pre-existing at base).
- **PR #878 (curator caption fix plus tester regression suite):** OPEN, head `87230f61d5e556f746ee56cf89baf75a848badb5`, 2 commits, 3 files (`film/captions.vtt`, `film/story/screenplay.json`, `film/tests/tester-caption-typography.mjs`), +70/-2. Quality `47494227007` completed SUCCESS at 07:43:51Z with `approve-eval` at 9.8/10; the machine marker at 07:43:42Z is head-bound to `87230f61d`. The owner `/oc maintainer` at 07:43:43Z created maintainer run `47495499883` at 07:43:46Z, pending for a runner. Mergeability reads `UNKNOWN` at 07:47Z (recompute after the approval comment); the pending run must re-read the head and merge state, merge rebase with `--match-head-commit 87230f61d`, never `--delete-branch`, then verify #877 closes.
- **#849:** OPEN; the PR closes it only on merge. Last comment is the 01:32:33Z lab summary. **#877:** OPEN, linked by #878 (`Fixes #877`), closes on merge. **#821:** open, parked at `dce109e4`, MERGEABLE, untouched, last comment 2026-11-07T04:49:27Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; newest note before this run is the 2026-12-05T07:31:44Z status. No new board note is owed from this PR lane.
- **Workspace:** the CLI bootstrap checked out the PR #876 head branch `opencode/lab-849-post-agent-pat-hardening` at `320c188f4` (issue #831 class for PR wakes). Project config and instructions are disabled by the harness; the staged prompt and the memory bundle are authoritative. The tree was clean before the artifacts; only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.
- **This run's artifacts:** `decision.json` is `[{"action":"lab","pr":876}]`; `comment.md` posts the decision summary on #876; `personality.md` is empty; no `emergency.json`.

### Runs, CI and queues

- **Recent failures:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs; the only red entries are designed concurrency cancellations. No provider wall since 2026-12-04T21:59Z.
- **Live lanes:** this maintainer `47495354497` (in progress); maintainer `47495499883` (#878, pending 07:43:46Z); maintainer `47495356850` (#876 duplicate, pending 07:42:00Z, will be cancelled when this run ends). Zero held, zero waiting.
- **Pages:** production is on `45acc14`; root, `/docs/`, `/preview/pr-878/`, and `/preview/pr-876/` all return 200.
- **Models:** registry 110 models / 11 free; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name matches, zero missing, zero extra. Neither live PR touches `maintainer.yml`.

### Live lanes and their next step

- **#876 / #849 (LIVE, repair):** this run's single lab dispatch repairs the two quality findings on `320c188f4`; on a complete push the new head returns through review, QA, quality, then the owner-credential sweep. If the repair dies without a push (wall/crash/timeout), re-arm exactly one fresh repair on the same head after confirming none is live or queued. Never `fix`/`continue` on this protected-path PR.
- **#878 (LIVE, merge-owned):** pending maintainer `47495499883` merges after re-reading the head/merge state; verify #877 closes and the Pages deploy lands; never delete the branch. If that run dies without merging, re-arm the merge decision on the same head after confirming it still carries `approve-eval` and the head-bound QA marker.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849, one lane at a time.
- **#773 / #774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, the duplicate-wake dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals, the approve-pin reachability residual, and the new non-blocking audit residuals from the #876 quality rejection (diagnostic command substitution, unreachable inner binder/shadow checks, literal staging-write ban).
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** The maintainer concurrency group is `maintainer-<target>` with a single pending slot: this run (target #876) supersedes the duplicate `47495356850`; the #878 wake `47495499883` is a separate group and owns the merge. Before re-arming any lane, read the target threads and the latest logs-branch STATE for triggers and decisions newer than the loaded memory; treat them as live and never duplicate.
- **One backlog lane at a time.** #849 (PR #876) is the active fail-loud lane; do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands (or the lane is otherwise resolved).
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict.
- **Test-lane commits.** The Tester may add targeted regression tests to the PR branch; that is part of the QA gate and is not a protected-path push. The reviewed source surface must stay unchanged: if a test-lane commit touches shipped code, config, or prompts, treat the review as stale and route a fresh review instead of merging.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate. The #849 repair moved the publisher screens to a draining pipeline; the round-2 and round-3 reviews and the #876 quality gate confirmed it.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #876 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge. #878 touches `film/` plus a test file, so the session may merge it after the gates.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Merge-wake rule.** A PAT merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. Do not dispatch the next lane in the same run as the merge sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run `47427968137` (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the intake posted the #70 note at 22:00:15Z. The 00:05Z re-arm succeeded and the #876 lane has had no wall since. A future same-window wall death gets no re-arm; the intake owns the note. The `retry-after` header is diagnostic only, never a park horizon.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Pages deploy dedupe (watch item):** the hardcoded dispatch can race the push-triggered deploy and the artifact lookup can return zero after a successful upload; casualties include the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), 17:10Z (`47384009246`), 21:11Z (`47426121989`) cancellations, the 2026-12-05T03:01Z failure `47470881883` (`Found 0 artifact(s)`), and the 03:48Z, 06:07Z, and 06:55Z successes. The recovery is not to re-run the failed duplicate; the next branch push re-runs the preview. Fold a same-SHA/artifact dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the recover heartbeat, a plain duplicate `/oc maintainer`, and the delayed `opencode-pr-trigger` wake all wake the Maintainer more than once per event. The 07:42Z runs are the #876 eval-rejection cohort (`47495354497` in progress and `47495356850` pending in the same group); the 07:43Z #878 wake is `47495499883`. Fold a dedupe into a future lab round (#742 class).
- **Runner-queue latency watch:** the earlier #876 trigger, Pages PR comment, and wake runs waited about 88-89 minutes before starting at 03:01:1xZ; the 06:07Z, 06:55Z, and 07:1xZ cohorts started immediately; the #878 merge wake `47495499883` is pending at 07:47Z. Under #836, record the latency; do not open a duplicate issue and do not re-run a queued duplicate.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer `/oc fix` after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#876 / #849 (LIVE, repair):** the single repair dispatched by this run; on a complete head the review, QA, quality, and owner-credential sweep follow.
2. **#878 (LIVE, merge-owned):** pending maintainer `47495499883` merges and closes #877.
3. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
4. `{"action":"lab","issue":856}`: after #857.
5. `{"action":"lab","issue":860}`: after #856.
6. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
7. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
8. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #876 quality residuals (diagnostic command substitution, unreachable inner checks, literal staging-write ban); the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is LIVE at `320c188f4` with the single repair dispatched. The new head must clear review, QA, and quality; the merge is owner-credential sweep only. If the repair dies without a push, re-arm exactly one fresh repair.
2. #849 is OPEN and closes on the #876 merge. Do not close it early and do not delete the branch (archival).
3. #878 is LIVE at `87230f61d` with `approve-eval`; its pending maintainer wake owns the merge. Do not duplicate the merge from another run; re-read the head and merge state first because it momentarily reads `UNKNOWN`.
4. #877 is OPEN and closes on the #878 merge. Do not close it early, do not route it as untriaged (it is linked by the open PR), and do not open a duplicate issue.
5. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged head.
6. #875 is MERGED; do not dispatch any gate on it. The merged tree closes the #814 failure class; R32 pins the bodies, the actor-denied scenario, the env seams, and the five mutants.
7. **Pages:** root, `/docs/`, `/preview/pr-878/`, and `/preview/pr-876/` are 200 on `45acc14`. Do not re-run a failed or cancelled duplicate deploy; fold the same-SHA/artifact race into #742.
8. Wall watch: the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event; the 00:05Z re-arm succeeded and the #876 lane has had no wall since. None of the review, QA, or quality attempts were the wall.
9. **Review-cap watch:** the #876 round-1 review delivered in about 78 minutes across three attempts; round 2 in about 69 minutes on the third attempt; round 3 approved in about 40 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
10. **QA-cap watch:** the #876 QA `47490775254` delivered its approval in about 19 minutes; the #878 QA `47492133828` approved in about 12.5 minutes after adding the regression suite. The 90-minute agent cap remains the retry boundary.
11. **Quality-cap watch:** the #876 round-1 draw `47493028923` ran about 27.5 minutes (07:14:31Z-07:42:06Z) and delivered a rejection; the #878 draw `47494227007` ran about 15 minutes (07:28:34Z-07:43:51Z) and approved. The 150/180 envelope and the #874 advisory guard remain the boundary.
12. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
13. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
14. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
15. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
16. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
17. The #814 resolver pins landed with the merge; any remaining resolver-site corrections (the `createdAt`/`--limit 100` class) fold into a future lab round or #742 rather than a re-open of #814.
18. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
19. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
20. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 quality findings are the live repair scope; the non-blocking residuals fold into #742 or the repair round.
21. The merged #875 tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. #849 edits `opencode.yml`, `opencode-eval.yml`, `publish-agent-report.sh`, `post-peros-findings.sh`, and `silent-stall-audit.sh`, so its audit pins must stay in lockstep; the round-3 review confirmed them and the quality gate confirmed the round-1/2 fixes.
22. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
23. **Merge-wake gap:** the pull_request closed event fired for #875 and the 21:17Z run was the post-merge wake; the schedule remains the fallback. #878 and #876 will use the same pattern when they merge.
24. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
25. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 23:57Z recover heartbeat, the 03:27Z schedule tick, the 05:27Z review-body wake, and the 06:47Z review-body wake caught the quiet windows. Keep watching under the #836 capacity decision; no new issue and no dispatch.
26. **Heartbeat watch:** the 08:19Z and 23:58Z recover-arm stale-session heartbeats were both expected and stood up the pipeline as designed; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat.
27. **Registry fluctuation:** 110/11 at 07:46Z, same as 07:20Z, 07:00Z, 06:52Z, 06:12Z, 03:52Z, and 05:33Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
28. **Wall recovery integrity:** the 2026-12-04T22:00Z intake publish repeated the marker-only pattern, and the 22:05Z session corrected it with a real state. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
29. **This run's scope:** the wake is the eval-rejection `/oc maintainer` on #876 at 07:41:58Z. This session verified the quality verdict and its two required fixes, the #878 approve-eval and its pending merge wake, both maintainer wakes, the unchanged #876 head, the zero-failure window, the queue/held counts, the allowlist, the registry/ladder, and the Pages 200s, then armed exactly one lab repair.
30. **Honesty check:** the #876 quality run `47493028923` SUCCESS at 07:42:06Z with `fix` at 9.6/10, the `/oc maintainer` handoff at 07:41:58Z, the #878 quality run `47494227007` SUCCESS at 07:43:51Z with `approve-eval` at 9.8/10 and its 07:43:42Z head-bound marker, the pending #878 merge wake `47495499883` (07:43:46Z) and the duplicate #876 wake `47495356850` (07:42:00Z), the unchanged #876 head `320c188f4`, main `45acc14`, the logs tip `2a2ee8bde`, zero failures in the last 100 runs, zero held, the four Pages 200s, the allowlist (19+1 = 20 vs 20 files), and the registry/ladder (110/11 and all three rungs) were all verified against the live repo this session.
31. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
32. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. The #849 repair closes the `grep -q` SIGPIPE fail-open on large bodies in the eval screen and both publisher scripts; the round-2 and round-3 reviews and the quality gate independently verified the fix.
33. **Duplicate-wake instances:** the 03:01Z run was the delayed `opencode-pr-trigger` wake for #876; the 03:48Z run was the PR-trigger wake after the round-1 repair; the 05:27Z run was the review-body wake; the 06:07Z run was the PR-trigger wake after the round-2 repair; the 06:47Z run was the round-3 review-body/`/oc test` wake on #876; the 06:55Z run was the preview PR-trigger wake on #878; the 07:07Z run was the tester-approval handoff on #876; the 07:12Z run was the daily-audit wake on #70; the 07:16Z/07:20Z runs were the #878 tone; the 07:28Z run was the #878 quality handoff; the 07:42Z pair is this #876 quality-rejection cohort; the 07:43Z run is the #878 approval handoff. The dedupe belongs to #742; do not open a new issue for these instances.
34. **Missing repair summary:** the #814 lane's lab run posted only the app-token rejection on #814 and no separate summary on #875; the #849 round-1 lab run `47451814151` posted a clean #849 summary; the round-1 repair `47469886659` posted the expected app-token rejection and the `/oc review` forward; the round-2 repair `47483941827` posted a clean summary at 06:06:52Z and the `/oc review` forward. Watch for a recurrence of the missing-summary pattern (the #742-class summary/publish hygiene item), not a lane blocker.
35. **Quality residuals (new from this run):** the unanchored helper-read suffix and the LAB.md read-expression misstatement are the repair scope; the diagnostic command substitution, the unreachable inner binder/shadow checks, and the literal staging-write ban are non-blocking residuals for #742 or the repair round.
36. **Workspace note:** this run's checkout is the #876 PR head `320c188f4` (issue #831 class; the CLI bootstrap re-checks out the PR branch). The memory bundle and staged prompt are authoritative. The tree was clean before the artifacts; the only writes are `.maintainer/`. Do not trust any checked-out workflow file that deviates from the trusted default branch for policy.
37. **Preview staging note:** `/preview/pr-878/` and `/preview/pr-876/` are 200; the previews are not merge gates beyond the standard checks and refresh on the next push.
38. **Sweep-verification note:** the PAT sweep merged #875 at 21:11:23Z; the merge commit is `45acc14`; #814 closed at 21:11:25Z. The #876 lane will use the same owner-credential sweep because it touches protected paths.
39. **#876 dispatch note:** the round-1 review's `/oc lab` at 02:50:34Z was the one repair dispatch for the old head; the round-1 repair landed `f6a8954`; the round-2 review's `/oc lab` at 05:27:39Z landed `320c188f4`; the 06:06:58Z `/oc review` approved it; the 06:47:42Z `/oc test` approved; the 07:07Z maintainer armed the quality draw `47493028923`; the quality gate rejected at 07:42Z. This run's `lab` decision is the one repair dispatch for the rejected head. Do not add another.
40. **#878 dispatch note:** the curator run's `/oc review` at 06:55:09Z approved `b520d5cb7e`; the review forward `/oc test` at 07:04:04Z led to the QA approval on `87230f61d` at 07:16:37Z; the 07:28:14Z maintainer armed the one quality draw `47494227007`; it approved at 07:43:34Z (marker 07:43:42Z) and the 07:43:46Z maintainer wake owns the merge. Do not add another trigger.
41. **PR #878 merge shape:** not protected-path, so after the head-bound quality approval the session merges with `gh pr merge --rebase --match-head-commit 87230f61d` (never `--delete-branch`), then verifies #877 closed and the Pages deploy landed. PR #876 merges only through the owner-credential sweep.
42. **Runner-queue latency:** the earlier ~88-minute wait that delayed the 03:01Z pr-trigger wake and the Pages PR comment is a capacity symptom under #836. The 06:07Z, 06:47Z, 06:55Z, and 07:1xZ cohorts started immediately; the #878 merge wake is pending at 07:47Z. Watch it; do not re-run queued duplicates and do not open a duplicate issue.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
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

- This run is the 2026-12-05T07:41Z eval-rejection `/oc maintainer` wake on #876; the decision list is `[{"action":"lab","pr":876}]`, `comment.md` posts the decision summary on #876, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main (`45acc14`; root, `/docs/`, `/preview/pr-878/`, and `/preview/pr-876/` are 200), the #875 lane is merged and closed, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints; #878 and #876 are the two live lanes.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #876 repair. On a complete push, the new head must clear review, QA, and quality; then the owner-credential sweep merges #876, #849 closes, and the Pages deploy lands. If the repair dies without a push, re-arm exactly one fresh repair on the same head after confirming none is live or queued.
2. Watch the pending #878 merge wake `47495499883`. On merge, verify #877 closes, main advances, and the Pages deploy lands; do not delete the branch. If it dies without merging, re-arm one merge decision on the same head after confirming the `approve-eval` and QA marker still bind.
3. Do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands; one lane at a time.
4. Do not re-dispatch any gate on #875 or re-open #814; do not merge #821; do not re-dispatch a failed or cancelled preview deploy.
5. Verify this session's publish advances `maintainer/logs` past `2a2ee8bde` with the new `logs/2026-12-05.md` entry and the STATE stamp `2026-12-05T07:48Z by run 47495354497`.
6. Re-check the model registry (110/11 at 07:46Z, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, and the runner-queue latency at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#849, #857, #856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the single repair land the suffix anchor, the floating-ref self-test, and the LAB.md correction in one complete head?
2. Does the repaired head pass review, QA, and quality, and does the owner-credential sweep merge #876 and close #849 in one pass?
3. Does the pending #878 wake merge cleanly and close #877 now that mergeability momentarily reads `UNKNOWN`?
4. Does the provider stay stable (no wall since 2026-12-04T21:59Z) through the repair and the #878 merge?
5. Do the non-blocking audit residuals (diagnostic command substitution, unreachable inner binder/shadow checks, literal staging-write ban) fold into #742 or the next lab round?
