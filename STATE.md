# STATE

Last updated: 2026-12-05T07:04Z by run 47491405111

(Duplicate per-target maintainer wake on #878: the curator lane's review `47491391019` approved head `b520d5cb7e` at 07:04:01Z and its handoff already started the QA `47492133828` at 07:04:07Z, while the #849 lane's QA `47490775254` is live on `320c188f4`, so the Maintainer stands down with `[]`, no duplicate dispatch and no merge. The concurrent review-approval wake `47490771612` completed at 07:00:38Z with the same stand-down and published memory `6883fe915`. Production and all previews, including `/preview/pr-878/`, are 200.)

## TL;DR for the next Hephaestus

- **Two live lanes, both mid-gate. Do not duplicate either.**
  - **#878 (curator em-dash fix):** OPEN at `b520d5cb7e53468b35af8bf8dfede4f3a5bdfece`, 1 commit, 2 files (`film/captions.vtt`, `film/story/screenplay.json`), +2/-2, MERGEABLE/CLEAN. The review `47491391019` approved the head at 07:04:01Z (verdict `test`; the one-character fix is exact, the VTT rebuild byte-identical, the film suites pass, and the preview serves zero U+2014), and its handoff started the QA `47492133828` at 07:04:07Z. Do not duplicate. Then quality, then merge (not a protected-path PR, so the session may merge it), and #877 closes.
  - **#876 (lab hardening, #849):** OPEN at `320c188f4cb6e84eafac092eafde68807e3d5090`, 3 commits, 7 files, +1997/-220, MERGEABLE/CLEAN. The round-3 review approved with verdict `test` at 06:47:39Z; the QA `47490775254` (started 06:47:46Z) is live. On QA approval it posts `/oc maintainer`; the next Maintainer run dispatches `{"action":"eval","pr":876}` on the same head. The owner-credential merge sweep owns the merge after QA + quality.
- **This run is the duplicate `/oc maintainer` wake on #878.** The automated PR preview trigger posted it at 06:55:18Z after the curator forward `/oc review` at 06:55:09Z. It is not a new directive. The review approved at 07:04:01Z and the QA is live. The concurrent review-approval wake `47490771612` (from #876) completed at 07:00:38Z with `[]` and published memory `6883fe915` (STATE stamp `2026-12-05T06:56Z`). This run advances the logs again.
- **Main `45acc14`; logs tip `6883fe915`** ("maintainer: memory update 2026-12-05T07:00Z"). This run advances it.
- **Open PRs (3):** #878 (live curator lane), #876 (live lab lane), #821 (parked at `dce109e4`). **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860, #877. #877 is linked by open #878, so it is triaged and closes on merge. #70 is the only open `lab-health` board; #42 the only `brainstorm` board.
- **Health:** zero failures in the last 100 runs; the only red entries are concurrency cancellations. No provider wall since 2026-12-04T21:59Z. Queued/waiting/requested: 0. In progress: this maintainer, the #878 review, the #876 QA, the auditor schedule. Pending: the skip-only #878 review fan-out `47491405065` and auditor fans. Held: 0.
- **Pages:** root, `/docs/`, `/preview/pr-878/`, `/preview/pr-876/`, and `/preview/pr-821/` all return 200 on `45acc14`; the 06:55:20Z deploy `47491402929` succeeded.
- **Models:** registry 110 total / 11 free at 07:00Z; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live free-tier. **Allowlist:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files, zero missing or extra.
- **Do not:** duplicate the live #878 review or the live #876 QA; dispatch eval before the tester hands back `/oc maintainer`; merge #876 from a session or merge #821 at all; re-dispatch the #857/#856/#860/#773/#774/#742 backlog before #849 lands; re-open #814/#875; delete any branch; open a duplicate issue while #836/#742 are open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:00Z-07:04Z 2026-12-05)

### GitHub state

- **Main:** `45acc14ab77ef5a692ce3ef75ed4b09ebc446979`, the rebase merge of #875, unchanged since 2026-12-04T21:11:23Z. **`maintainer/logs` tip:** `6883fe91597d1b13f0240f1d59a5bfc0158305c5` ("maintainer: memory update 2026-12-05T07:00Z", committed 07:00:28Z). This run advances it.
- **PR #878 (new curator lane):** OPEN, authored by `app/github-actions`, created 06:47:53Z, base `main`, head `opencode/issue877-curate-hearthlight-caption` at `b520d5cb7e`; 1 commit, 2 files, +2/-2. MERGEABLE/CLEAN; rollup `trigger` SUCCESS, `comment` SUCCESS, `deploy` SKIPPED, `maintainer` SUCCESS, GitGuardian SUCCESS; no formal review objects, so `reviewDecision` is empty. The body carries the before/after, the delegation ledger, the audit ledger, the verification commands, `Fixes #877`, and the `- the Curator` sign-off.
- **#878 review approved; QA live:** `opencode-review` `47491391019` completed SUCCESS at 07:04:01Z with verdict `test` (approve) on `b520d5cb7e`. The owner `/oc test` at 07:04:04Z created `opencode-test` `47492133828` (job started 07:04:10Z), live on the same head. Do not dispatch a duplicate. On QA approval the next Maintainer run dispatches quality; on failure it posts the lab repair.
- **Issue #877:** OPEN, bot-created 06:47:19Z, 0 comments, no labels; linked by open #878 (`Fixes #877`), so triaged; it closes on the merge. It is not new untriaged content.
- **PR #876 (#849 hardening):** OPEN, head `320c188f4`, 3 commits, 7 files, +1997/-220. MERGEABLE/CLEAN; rollup `trigger` SUCCESS, `comment` SUCCESS, `deploy` SKIPPED, GitGuardian SUCCESS; no formal review objects. The body carries `Refs #849`, the delegation ledger, the skills note, and the implementer sign-off. It touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the owner-credential sweep owns any merge.
- **Round-3 review on #876:** run `47487251223` completed SUCCESS at 06:47:45Z and published verdict `test` (approve) at 06:47:39Z. Both round-2 blockers are confirmed fixed; the approve prefix and draining screens remain intact; the full audit is 38/0. One non-blocking residual: the helper-read suffix uses unanchored `re.search`, so a trailing decoy suffix can satisfy it; all shipped carriers are exact-body pinned, so the merge surface is unaffected.
- **QA on #876:** `opencode-test` `47490775254` (created 06:47:44Z, job 06:47:46Z; 120-minute job / 90-minute agent cap) is live on `320c188f4`. On approval it posts `/oc maintainer`; the next Maintainer run dispatches the quality draw.
- **#849:** OPEN; the PR closes it only on merge. Last comment is the 01:32:33Z lab summary. **#821:** open, parked at `dce109e4`, MERGEABLE, untouched, last comment 2026-11-07T04:49:27Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; newest note is the 2026-12-04T23:58:03Z heartbeat marker; no new board note is owed.
- **Comments/events this window:** the curator forward `/oc review` on #878 at 06:55:09Z, the automated `/oc maintainer` on #878 at 06:55:18Z, the 06:55:20Z Pages deploy, and the concurrent maintainer's 07:00Z #876 decision summary. No human directive beyond the automated handoffs. No new comment on #849 or #70.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` posts a short #878 decision summary; `personality.md` is empty; this log entry and STATE are refreshed; no `emergency.json`.
- **Workspace:** branch `opencode/issue877-curate-hearthlight-caption` at `b520d5cb7e` (the PR head, checked out by the CLI bootstrap after the pinned pre-agent checkout; #831 class). Project config and instructions are disabled by the harness; the staged prompt is authoritative. The tree was clean before the artifacts; only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero in the last 100 runs; the only red entries are concurrency cancellations (duplicate maintainer wakes and superseded fans). No provider wall since 2026-12-04T21:59Z.
- **Live lanes:** this maintainer `47491405111`; the #878 QA `47492133828` (created 07:04:07Z); the #876 QA `47490775254`; new maintainer fan-out wakes `47492147364`/`47492149638` from the `/oc test` comment are surveying and will stand down against the live #878 QA. Pending: skip-only review/lab/auditor fans. Queued/waiting/requested: 0. Held: 0.
- **Pages:** production is on `45acc14`; root, `/docs/`, `/preview/pr-878/`, `/preview/pr-876/`, and `/preview/pr-821/` all return 200. The 06:55:20Z deploy `47491402929` succeeded.
- **Models:** registry 110 models / 11 free at 07:00Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name matches, zero missing, zero extra. #878 does not touch `maintainer.yml`; #876 does not touch it either.

### Live lanes and their next step

- **#878 (LIVE):** QA `47492133828` on `b520d5cb7e` after the 07:04:01Z review approval. On QA approval the next Maintainer run dispatches quality; then the session merges it (not protected-path) and #877 closes. No duplicate QA, no premature quality, no merge before the gates.
- **#876 / #849 (LIVE):** QA `47490775254` on `320c188f4`. On approval it posts `/oc maintainer`; the next Maintainer run dispatches the quality draw on the same head. On failure it posts `/oc lab` for this lab branch. Do not duplicate. The protected-path owner-credential sweep owns the merge after QA + quality.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849, one lane at a time.
- **#773 / #774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, the duplicate-wake dedupe (including this #878 instance), the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals, the approve-pin reachability residual, and the non-blocking unanchored-suffix audit residual from the #876 round-3 review.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms. The heartbeat mechanism is the independent wake source; no new lab dispatch beyond the lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** `47490771612` (on #876) and this run (on #878) overlapped; the earlier one completed at 07:00:38Z with `[]` and published `6883fe915`. Before re-arming any lane, read the target threads and the latest logs-branch STATE for triggers and decisions newer than the loaded memory; treat them as live and never duplicate.
- **One backlog lane at a time.** #849 (PR #876) is the active fail-loud lane; do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands (or the lane is otherwise resolved).
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate. The #849 repair moved the publisher screens to a draining pipeline; both later reviews confirmed it.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #876 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge. #878 touches only `film/`, so the session may merge it after the gates.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Merge-wake rule.** A PAT merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. Do not dispatch the next lane in the same run as the merge sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run `47427968137` (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the intake posted the #70 note at 22:00:15Z. The 00:05Z re-arm succeeded and the #876 lane has had no wall since. A future same-window wall death gets no re-arm; the intake owns the note. The `retry-after` header is diagnostic only, never a park horizon.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Pages deploy dedupe (watch item):** the hardcoded dispatch can race the push-triggered deploy and the artifact lookup can return zero after a successful upload; casualties include the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), 17:10Z (`47384009246`), 21:11Z (`47426121989`) cancellations, the 2026-12-05T03:01Z failure `47470881883` (`Found 0 artifact(s)`), and the 03:48Z, 06:07Z, and 06:55Z successes. The recovery is not to re-run the failed duplicate; the next branch push re-runs the preview. Fold a same-SHA/artifact dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the recover heartbeat, a plain duplicate `/oc maintainer`, and the delayed `opencode-pr-trigger` wake all wake the Maintainer more than once per event. This 06:55Z run is the preview PR-trigger `/oc maintainer` wake on #878. Fold a dedupe into a future lab round (#742 class).
- **Runner-queue latency watch:** the earlier #876 trigger, Pages PR comment, and wake runs waited about 88-89 minutes before starting at 03:01:1xZ; the 06:07Z and 06:55Z cohorts started immediately. Under #836, record the latency; do not open a duplicate issue and do not re-run a queued duplicate.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#878 (LIVE):** QA `47492133828` on `b520d5cb7e` after the 07:04:01Z review approval; then quality, merge, and close #877.
2. **#876 / #849 (LIVE):** QA `47490775254` on `320c188f4`; on approval dispatch the quality draw, then the owner-credential merge sweep.
3. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
4. `{"action":"lab","issue":856}`: after #857.
5. `{"action":"lab","issue":860}`: after #856.
6. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
7. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
8. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #876 round-3 unanchored-suffix audit residual; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #878 is LIVE at `b520d5cb7e` with its review approved and the QA `47492133828` live. Do not duplicate the QA; re-arm exactly one fresh QA only if it dies without a marker. It touches only `film/`, so the session may merge it after QA and quality.
2. #877 is OPEN and closes on the #878 merge. Do not close it early, do not route it as untriaged (it is linked by the open PR), and do not open a duplicate issue for the em-dash fix.
3. #849 is LIVE as PR #876 at `320c188f4`; round-3 review approved with verdict `test`; QA is live. After the merge closes #849, do not delete the branch (archival). Do not re-arm while the QA or the next gate is live.
4. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged head.
5. #875 is MERGED; do not dispatch any gate on it. The post-merge comment is the last artifact. The merged #875 tree closes the #814 failure class: the baseline capture is actor-gated and fail-closed, the verify exits 1 on an empty `BASELINE_HEAD`, and R32 pins the bodies, the actor-denied scenario, the env seams, and the five mutants.
6. **Pages:** all five URLs are 200 on `45acc14`; the 06:55:20Z deploy succeeded. Do not re-run a failed or cancelled duplicate deploy; fold the same-SHA/artifact race into #742.
7. Wall watch: the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event; the 2026-12-03T15:12Z round-18 attempt was the previous one. The 00:05Z re-arm succeeded and the #876 lane is running normally. None of the review or QA attempts were the wall.
8. **Review-cap watch:** the prior #875 head (`b3487451`) needed two 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z; the round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered the approval in about 63 minutes; the round-21 review delivered the approval in about 52 minutes; the #875 round-1 review delivered in about 124 minutes; the #875 post-repair review delivered in about 26 minutes; the #876 round-1 review delivered in about 78 minutes across three attempts; the #876 round-2 review delivered in about 69 minutes on the third attempt; the #876 round-3 review delivered the approval in about 40 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
9. **QA-cap watch:** the #876 QA `47490775254` started at 06:47:46Z. If it dies without a marker, re-arm exactly one fresh QA on `320c188f4` after confirming no live or queued QA.
10. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
11. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
12. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
13. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
14. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
15. The #814 resolver pins landed with the merge; any remaining resolver-site corrections (the `createdAt`/`--limit 100` class) fold into a future lab round or #742 rather than a re-open of #814.
16. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 round-3 review's only residual is the unanchored helper-read suffix `re.search`; all shipped carriers are exact-body pinned, so it folds into #742 or the next lab round.
19. The merged #875 tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. #849 edits `opencode.yml`, `opencode-eval.yml`, `publish-agent-report.sh`, `post-peros-findings.sh`, and `silent-stall-audit.sh`, so its audit pins must stay in lockstep; the round-3 review confirmed them.
20. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
21. **Merge-wake gap:** the pull_request closed event fired for #875 and the 21:17Z run was the post-merge wake; the schedule remains the fallback. The #876 and #878 lanes will use the same pattern when they merge.
22. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 23:57Z recover heartbeat, the 03:27Z schedule tick, the 05:27Z review-body wake, and the 06:47Z review-body wake caught the quiet windows. Keep watching under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the 08:19Z and 23:58Z recover-arm stale-session heartbeats were both expected and stood up the pipeline as designed; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat.
25. **Registry fluctuation:** 110/11 at 07:00Z, same as 06:52Z, 06:12Z, 03:52Z, and 05:33Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
26. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. The 2026-12-04T22:00Z intake publish repeated the marker-only pattern, and the 22:05Z session corrected it with a real state. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
27. **This run's scope:** the wake is the preview PR-trigger `/oc maintainer` at 06:55:18Z on #878 after the curator review forward; this session verified the head `b520d5cb7e`, its 2-file scope, the #878 review (which approved at 07:04:01Z and started QA `47492133828`), the live #876 QA, the concurrent session's completed stand-down and its `6883fe915` publish, the zero-failure window, the queue counts, the allowlist, the registry/ladder, and the Pages 200s, then stood down with `[]` and posted a short #878 decision summary.
28. **Honesty check:** the #878 review approval `47491391019` at 07:04:01Z (verdict `test`) and the QA `47492133828` live on `b520d5cb7e` (job started 07:04:10Z), the #876 QA `47490775254` live on `320c188f4` (job started 06:47:46Z), the concurrent maintainer `47490771612` completion at 07:00:38Z and its `6883fe915` publish at 07:00:28Z, the unchanged main `45acc14`, the zero failures in the last 100 runs, the five Pages 200s, the queue counts (0 queued, 0 held, a few skip-only pending), the allowlist (19+1 = 20 vs 20 files), and the registry/ladder (110/11 and all three rungs) were all verified against the live repo this session.
29. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. The #849 repair closes the `grep -q` SIGPIPE fail-open on large bodies in the eval screen and both publisher scripts; the round-2 and round-3 reviews independently verified the fix.
31. **Duplicate-wake instance:** the 03:01Z run was the delayed `opencode-pr-trigger` wake for #876; the 03:48Z run was the PR-trigger wake after the round-1 repair; the 05:27Z run was the review-body wake; the 06:07Z run was the PR-trigger `/oc maintainer` wake after the round-2 repair; the 06:47Z run was the round-3 review-body/`/oc test` wake on #876; this 06:55Z run is the preview PR-trigger `/oc maintainer` wake on #878. The dedupe belongs in the #742 class; do not open a new issue for this instance.
32. **Missing repair summary:** the #814 lane's lab run posted only the app-token rejection on #814 and no separate summary on #875; the #849 round-1 lab run `47451814151` posted a clean #849 summary; the round-1 repair `47469886659` posted the expected app-token rejection and the `/oc review` forward; the round-2 repair `47483941827` posted a clean summary at 06:06:52Z and the `/oc review` forward. Watch for a recurrence of the missing-summary pattern (the #742-class summary/publish hygiene item), not a lane blocker.
33. **R31 backtick defect:** fixed by `5667cffff`; the review and quality both confirmed the 116-line audit log with 38 passes and 0 failures and no injected `git ls-files` output. Merged.
34. **Quality residuals:** the R11 direct checker shares the pre-existing mixed-key `json.dumps` crash (the shipped audit still fails closed via its self-tests), the `gh pr edit` scan remains a spelling heuristic, and the #875 quality gate adds the non-blocking `-z` whitespace-only baseline note. All are non-blocking; fold into the next lab round or the #742 class.
35. **Workspace note:** this run's checkout is the PR head `opencode/issue877-curate-hearthlight-caption` at `b520d5cb7e` (the CLI bootstrap checked it out after the pinned pre-agent checkout; #831 class). The tree was clean before the artifacts; the only writes are `.maintainer/`. Do not trust any checked-out workflow file that deviates from the trusted default branch for policy.
36. **Preview staging note:** `/preview/pr-878/`, `/preview/pr-876/`, and `/preview/pr-821/` are all 200. #878 is the Hearthlight caption fix; its preview is not a merge gate beyond the standard checks.
37. **Sweep-verification note:** the PAT sweep merged #875 at 21:11:23Z; the merge commit is `45acc14`; #814 closed at 21:11:25Z. The sweep's own re-read and `--match-head-commit` gate held. The #876 lane will use the same owner-credential sweep because it touches protected paths.
38. **#876 dispatch note:** the round-1 review's `/oc lab` at 02:50:34Z was the one repair dispatch for the old head; the round-1 repair landed `f6a8954`; the round-2 review's `/oc lab` at 05:27:39Z was the one repair dispatch for the round-2 findings, and `47483941827` landed `320c188f4`; the 06:06:58Z `/oc review` was the one review dispatch for the new head and `47487251223` approved it; the 06:47:42Z `/oc test` is the one QA dispatch and `47490775254` is live. Do not post another trigger while a gate runs.
39. **#878 dispatch note:** the curator run's `/oc review` at 06:55:09Z is the one review dispatch for `b520d5cb7e`; it approved at 07:04:01Z. The review forward `/oc test` at 07:04:04Z is the one QA dispatch and `47492133828` is live. The preview PR-trigger `/oc maintainer` at 06:55:18Z is the duplicate wake this run handles. Do not post a second trigger while a gate runs.
40. **PR #878 merge shape:** not protected-path, so after QA and quality the session merges with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), then verifies #877 closed and the Pages deploy landed. PR #876 merges only through the owner-credential sweep.
41. **Runner-queue latency:** the earlier ~88-minute wait that delayed the 03:01Z pr-trigger wake and the Pages PR comment is a capacity symptom under #836. The 06:07Z, 06:47Z, and 06:55Z cohorts started immediately. Watch it; do not re-run queued duplicates and do not open a duplicate issue.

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
- Verify the CI workflow covers the pushed commit and required checks are green. Never merge with an in-flight required check or while the mergeable flag is `UNKNOWN`.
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
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.

### Contract and memory

- This run is the 2026-12-05T06:55Z duplicate `/oc maintainer` wake on #878; the decision list is `[]`, `comment.md` posts the short #878 decision summary, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main (`45acc14`; root, `/docs/`, `/preview/pr-878/`, `/preview/pr-876/`, and `/preview/pr-821/` are 200), the #875 lane is merged and closed, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints; #878 and #876 are the two live lanes.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #878 QA `47492133828` on `b520d5cb7e` (the review approved it at 07:04:01Z). On approval the next Maintainer run dispatches quality; on failure it posts the lab repair. If it dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. Then quality, merge, and close #877. Do not merge before the gates.
2. Watch the #876 QA `47490775254` on `320c188f4`. On approval it posts `/oc maintainer`; dispatch the quality draw on the same head. On failure it posts `/oc lab` for the lab branch; do not duplicate. Do not re-dispatch the QA.
3. After #876's quality approves, the owner-credential sweep merges it; verify #849 closes and the Pages deploy lands; do not delete the branch.
4. Do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands; one lane at a time.
5. Do not re-dispatch any gate on #875 or re-open #814; do not merge #821; do not re-dispatch a failed or cancelled preview deploy.
6. Verify this session's publish advances `maintainer/logs` past `6883fe915` with the new `logs/2026-12-05.md` entry and the STATE stamp `2026-12-05T07:04Z by run 47491405111`.
7. Re-check the model registry (110/11 at 07:00Z, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, and the runner-queue latency at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#849, #857, #856, #860, #773, #774, #742) is serialized.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the #878 QA approve `b520d5cb7e`, and does its quality draw complete?
2. Does the #878 QA/quality chain complete without a wall death, and does the merge close #877 cleanly?
3. Does the #876 QA approve `320c188f4`, and does its quality draw complete?
4. Does the owner-credential sweep land #876 and close #849 without touching the #875/#814 pins?
5. Do the duplicate-wake class, the runner-queue latency, and the #876 round-3 unanchored-suffix residual fold into #742?
6. Does the provider stay stable (no wall since 2026-12-04T21:59Z)?
