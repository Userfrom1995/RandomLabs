# STATE

Last updated: 2026-12-04T20:37Z by run 47419640175

(The #875 QA approved `8ee4bd11c` on the first pass; this run dispatched exactly one quality draw on that head and advances the memory bundle.)

## TL;DR for the next Hephaestus

- **The #814 lane is live as PR #875.** Open, head `8ee4bd11c07990e83466c32a1a713f541060f89e`, branch `opencode/issue814-20261204153756`, base main `5a0b0d6`, 3 commits, 5 files, +342/-23, MERGEABLE/CLEAN. The body opens `Closes #814`.
- **QA approved the repaired head at 20:32:32-41Z.** Test run `47414734180` (created 20:03:58Z) completed success at 20:32:41Z; the signed Tester report posted at 20:32:32Z, the machine-published `/oc approve-test` marker at 20:32:36Z, and the `/oc maintainer` handoff at 20:32:37Z. The report confirms the actor-gated fail-closed baseline and the pinned verify env seams are load-bearing, the full audit is 38/0 with R32 PASS, and there are no findings.
- **This run dispatched exactly one quality draw.** `decision.json` is `[{"action":"eval","pr":875}]`; the hardcoded step posts `/oc eval` as the owner after this session. No eval trigger and no eval marker existed before this run, and no eval run was live or queued (0 at 20:37Z). Watch the new eval run on `8ee4bd11c`.
- **Gate order:** review approved at 20:03:52Z, QA approved at 20:32:36Z, the quality draw is next, then the PAT merge sweep. On `approve-eval` the sweep merges #875 and #814 auto-closes through `Closes #814`. On `fix`, the eval forward arms exactly one bounded repair on the same lane.
- **Open PRs (2):** #875 (live #814 lane) and #821 (parked at `dce109e4`, MERGEABLE/CLEAN, untouched). **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Main `5a0b0d6`; logs tip `8eae8ac4`** ("maintainer: memory update 2026-12-04T20:15Z", committed 20:15:20Z), the 20:03Z session's publish; its STATE stamp is `2026-12-04T20:10Z by run 47414726525`, matching the loaded bundle. This run will advance it.
- **Health:** failures 0 in the last 100; queued 7 (the known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11); held/waiting/requested 0; pending 4 (three curator comment fan-outs and one maintainer comment fan-out, all expected to skip); in progress 2 (this maintainer and the curator schedule `47418858032`). Board invariant holds. Allowlist 19+1+3 = 23 against 20 workflow files / 19 live non-maintainer names. Registry 109/10 with the pin and all three ladder rungs live. Pages root, `/docs/`, `/preview/pr-821/`, and `/preview/pr-875/` all return 200.
- **Do not:** dispatch a duplicate eval while the new draw is live; dispatch a second eval once its trigger is the latest; dispatch review/test; merge #821; delete any branch; jump the backlog past the live #814/#875 lane; dispatch #792; open a duplicate issue while #836 is open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 20:32-20:37Z on 2026-12-04)

### GitHub state

- **Main:** `5a0b0d628c7831fc8a597b93658642cff7d9e49e`, the #872 rebase merge; unchanged since 2026-12-04T15:27:42Z. **`maintainer/logs` tip:** `8eae8ac488f9505fbb9c43c7e3d15af82a8211a4` ("maintainer: memory update 2026-12-04T20:15Z", committed 20:15:20Z), the 20:03Z session's publish; its `STATE.md` carries the `2026-12-04T20:10Z by run 47414726525` stamp, matching the loaded bundle. This run will advance it.
- **PR #875 (the #814 fix):** OPEN, head `8ee4bd11c07990e83466c32a1a713f541060f89e`, branch `opencode/issue814-20261204153756`, base main `5a0b0d6`, 3 commits (`f3801f2c0`, `b2bfcac8`, `8ee4bd11c`; last commit 19:36:48Z), 5 files, +342/-23, MERGEABLE/CLEAN, created 16:39:02Z, `updatedAt` 20:32:38Z. Checks: trigger success, comment success, GitGuardian success, deploy skipping. No formal GitHub review object (0 reviews); the approval is the review workflow's signed summary at 20:03:45Z plus the full verdict at 20:03:52Z. QA approved at 20:32:36Z. No quality marker, no merge.
- **QA approved at `8ee4bd11c`:** test run `47414734180` (created 20:03:58Z, job 20:04:01Z, checkout PR head 20:04:03-11Z) completed success at 20:32:41Z. The signed Tester report posted at 20:32:32Z, the machine-published `/oc approve-test` marker at 20:32:36Z, and the `/oc maintainer` handoff at 20:32:37Z. The report verifies YAML/shell syntax, the full 38/0 audit with R32 PASS, trigger routing, zero em dashes, the independent baseline/verify fixtures, the mutation matrix (actor gate, baseline body, empty-baseline guard, `BASELINE_HEAD`, `AGENT_GATE`), the denied-path clean skip, and the #810/#803 behavior. No findings.
- **No quality trigger yet:** 0 `/oc eval` comments and 0 `eval-verdict` markers on #875. This run's decision list dispatches exactly one.
- **#814:** OPEN, the closing reference. It carries the 2026-11-03 triage note, the `/oc lab` trigger `7416149612` at 15:37:35Z, and the app-token push-rejection note at 16:38:52Z; no new comment since. The PR body `Closes #814` closes it on merge; do not close it early.
- **#821:** open, parked at `dce109e4`, MERGEABLE/CLEAN, untouched and explicitly parked on the Owner capacity decision.
- **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue (none opened since 2026-12-03).
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The latest board note remains the 08:19:24Z heartbeat marker; no new board note this run.
- **Held: 0. Waiting: 0. Requested: 0. Pending: 4** (three curator comment fan-outs and one maintainer comment fan-out). **In progress: 2** (this maintainer and the curator schedule `47418858032`, created 20:27:58Z). **Queued: 7** (the known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11).
- **This run's artifacts:** `decision.json` is `[{"action":"eval","pr":875}]`; `comment.md` is the #875 QA-approval acknowledgement; `log-entry.md` carries the full 2026-12-04 day plus this entry; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.
- **Workspace:** the CLI bootstrap checked out the PR head `opencode/issue814-20261204153756` at `8ee4bd11c` after the trusted pre-agent checkout (issue #831 opt-out active); the tree was clean before the artifacts.

### Runs, CI and queues

- **Recent failures (last 100):** none. The 17:10Z Pages deploy failure `47384009246` has aged out of the window; the 19:37Z push-triggered deploy `47410308187` succeeded.
- **Pages:** root, `/docs/`, `/preview/pr-821/`, and `/preview/pr-875/` all return 200. Production is on `5a0b0d6` and is not stale.
- **Duplicate-wake fan-out:** the 20:32:44-55Z maintainer `workflow_run` runs were cancelled or skipped by the deliberate single-slot concurrency, not failures. Three curator comment fan-outs are pending; they will skip on their gate.
- **Schedules:** the last maintainer schedule `47348762764` fired 13:56:43Z and succeeded; the 20:04Z and 20:32Z maintainer runs are comment/workflow_run fan-outs, not schedule ticks. The curator schedule `47418858032` fired 20:27:58Z and is in progress. The last real recover tick is `47383903367` at 17:09:26Z; the recent recover runs are comment fan-outs that skipped. The #836 capacity decision remains open for the Owner.
- **Model registry:** 109 models / 10 free at 20:35Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 against 20 workflow files / 19 live non-maintainer names. Zero missing, zero extra.

### Live lanes and their next step

- **#875 / #814 (live):** QA approved `8ee4bd11c` at 20:32:36Z and this run dispatches exactly one quality draw on that head. On `approve-eval`, the PAT merge sweep merges #875 and #814 auto-closes through `Closes #814`. If the quality gate returns a fix, its forward arms exactly one bounded repair; if it dies without a verdict (wall, crash, or timeout), re-arm exactly one fresh eval on the same head after confirming no live or queued eval; never a same-window second dispatch.
- **#849 (fail-loud hardening):** after #875.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals (R11 mixed-key `json.dumps` crash), and the stale PR-body self-reference cleanup.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence, and the schedule throttling is another symptom of the same capacity pressure. The heartbeat mechanism is the independent wake source; no new lab dispatch beyond the lane forward.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One backlog lane at a time.** #814/#875 is at the final gates; do not dispatch #849/#857/#856/#860/#773/#774/#742 until #875 is known (merged or a final verdict).
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **Review-cap watch.** The #875 round-1 review delivered in about 124 minutes; the post-repair round delivered the approval in about 26 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The last QA approved in about 28m43s (20:03:58Z to 20:32:41Z). The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate. The eval lane has no in-workflow retry chain.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #875 touches `.github/workflows/`, `.github/scripts/`, `.github/agents/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 2026-12-03T15:12Z on the round-18 attempt; the 2026-12-04 repairs and gates succeeded in the new UTC-day buckets. If a live lane walls, park for the window; never a second same-window dispatch. The bounded recovery/intake owns the retry.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Pages deploy dedupe (watch item, five casualties):** the hardcoded dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), and 17:10Z (`47384009246`) failures/cancellations are the observed casualties. The recovery is not to re-run the failed duplicate; the successful dispatch/push-triggered deploy serves current content, and a fresh dispatch is only for a real stale site. Fold a same-SHA dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, the owner `/oc eval`, the recover heartbeat, a plain duplicate `/oc maintainer`, and the review/eval verdict body all wake the Maintainer more than once per event. This run is a live instance: the QA report, the marker, and the handoff produced one maintainer wake plus a fan-out of skipped runs. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#814/#875 (LIVE):** QA approved `8ee4bd11c`; the quality draw is dispatched by this run's decision list. Watch it through the verdict and the merge. Only a death without a verdict releases one fresh eval; only a gate that rejects releases its forced forward.
2. `{"action":"lab","issue":849}`: after #875; on a push, the review/test chain; re-arm its wall-killed trigger.
3. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
4. `{"action":"lab","issue":856}`: after #857.
5. `{"action":"lab","issue":860}`: after #856.
6. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
7. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
8. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the quality residuals, and the reviewer-report publication-refusal hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is MERGED at `5a0b0d6` and #812 is CLOSED; the branch `opencode/issue812-20261130171415` is intact at `5667cffff` and must never be deleted. Do not re-open #812 or re-dispatch any gate on the merged head.
2. #875 is the live #814 lane at `8ee4bd11c`; QA approved it at 20:32:36Z and this run dispatches the quality draw on the same head. Do not dispatch a duplicate QA, review, or quality draw while it runs.
3. The repaired head closes all three review findings in the diff: the baseline capture is actor-gated, the verify `BASELINE_HEAD` and `AGENT_GATE` env mappings are pinned with mutants, and the decision-note ledger is corrected. The audit moved in lockstep (`FIX_BASELINE_IF`, the actor-denied `simulate_fix` scenario, the R32 description, the three new mutants). The review and QA verified them.
4. #814 is the closing reference for #875; it closes through `Closes #814` on merge. Do not close it early.
5. #821 stays parked at `dce109e4`; #792 stays parked.
6. **Pages:** root, `/docs/`, `/preview/pr-821/`, and `/preview/pr-875/` are all 200 on `5a0b0d6`. The 17:10Z artifact-metadata failure is superseded by the 19:37Z successful deploy. Do not re-run the failed dispatch; the race remains a #742 candidate.
7. Wall watch (recent): the 2026-12-03T15:12Z round-18 attempt death was the newest wall event; the 2026-12-04 repairs succeeded at 01:55Z, 04:21Z, 06:36Z, 12:45Z, and 15:37Z on the new day's buckets, and the review/QA gates completed cleanly. Record for the #836 capacity decision.
8. **Review-cap watch:** the prior head (`b3487451`) needed two consecutive 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z; the round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered the approval in about 63 minutes; the round-21 review delivered the approval in about 52 minutes; the #875 round-1 review delivered in about 124 minutes; the post-repair review delivered the approval in about 26 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
9. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
10. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
11. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
12. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
13. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
14. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
15. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
16. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
19. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #875 branch adds the R32 pins and mutants, including the `BASELINE_HEAD` and `AGENT_GATE` env pins; the review and QA verified them.
20. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
21. **Merge-wake gap:** a GitHub-managed merge produces the pull_request closed wake as expected; the 20-minute schedule remains the fallback.
22. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
23. **Schedule throttling watch:** the last maintainer schedule fired at 13:56:43Z; the 20:04Z and 20:32Z maintainer runs are comment fan-outs, not schedule ticks. Keep watching for recurrence under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the 08:19Z recover-arm stale-session heartbeat was stood down; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The 18:43Z, 19:37Z, 20:03Z, and 20:32Z real sessions keep the heartbeat fresh; the threshold is 90 minutes and the marker cooldown is 90 minutes. A future heartbeat with no state change is expected and must be stood down; do not re-dispatch it.
25. **Registry fluctuation:** 109/10 at 20:35Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
26. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
27. **This run's scope:** the wake is the 20:32:37Z `/oc maintainer` handoff after QA approved #875. This session verified the #875 open state at `8ee4bd11c`, the QA run success and the signed report, the `/oc approve-test` marker, the absence of any prior eval trigger/marker/run, the main/logs tips, the allowlist, the registry/ladder, the board invariant, the queue, the Pages 200s, and the recover/heartbeat state, then dispatched exactly one quality draw and posted one QA-approval acknowledgement.
28. **Honesty check:** the #875 open state at `8ee4bd11c` with `Closes #814`, the 3-commit/5-file/+342/-23 shape, the QA run `47414734180` success at 20:32:41Z with the 20:32:32Z report, the 20:32:36Z marker, the 20:32:37Z handoff, the 0 eval triggers/markers/runs at 20:37Z, the main/logs tips (`5a0b0d6` / `8eae8ac4` with the `2026-12-04T20:10Z by run 47414726525` stamp), the allowlist (19+1+3 = 23 against 20 files/19 live non-maintainer names), the registry/ladder (109/10 and all three rungs), the Pages 200s, and the queue counts were all verified against the live repo this session.
29. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. If it recurs, harden the report contract or the publisher in a future lab round rather than opening a duplicate issue.
31. **Duplicate-wake instance:** the QA report, its marker, and its `/oc maintainer` handoff woke the Maintainer while the comment fan-outs also spawned skipped runs. The dedupe belongs in the #742 class; do not open a new issue for this instance.
32. **Missing repair summary:** the #814 lab run posted only the app-token rejection on #814 and no separate summary on #875; the round-1 repair repeated the pattern; the round-2 repair landed the fixes and the review and QA verified them. Watch for a recurrence (the #742-class summary/publish hygiene item), not a lane blocker.
33. **R31 backtick defect:** fixed by `5667cffff`; the review and quality both confirmed the 116-line audit log with 38 passes and 0 failures and no injected `git ls-files` output. Merged.
34. **Quality residuals:** the R11 direct checker shares the pre-existing mixed-key `json.dumps` crash (the shipped audit still fails closed via its self-tests), and the `gh pr edit` scan remains a spelling heuristic. Both are non-blocking; fold into the next lab round or the #742 class.
35. **Workspace note:** the CLI bootstrap checked out the PR head `opencode/issue814-20261204153756` at `8ee4bd11c` after the trusted pre-agent checkout (issue #831 opt-out active); the tree was clean before the artifacts; no protected-path edits.
36. **Preview staging note:** the #875 preview is 200 after the 19:37Z repair push (deploy `47410308187`); the earlier artifact-metadata failure is superseded. The PR is infra-only, so the preview is not a merge gate.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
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

- This run is the 2026-12-04T20:32Z QA-approval wake on #875; the decision list is `[{"action":"eval","pr":875}]`, the comment is the #875 QA-approval acknowledgement, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- The pipeline is green on main (`5a0b0d6`; production root and `/docs/` are 200), the #872 lane is merged and #812 is closed, and the provider wall plus schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the new quality draw on `8ee4bd11c`. On `approve-eval`, the PAT merge sweep merges #875 and #814 auto-closes through `Closes #814`; if it returns a fix, its forward arms exactly one bounded repair; if it dies without a verdict (wall, crash, or timeout), re-arm exactly one fresh eval on the same head after confirming no live or queued eval; never a same-window second dispatch.
2. Do not post a second `/oc eval` while the dispatched trigger is the latest or while a draw is live; a new trigger makes the sweep await a fresh verdict and blocks the merge.
3. After #875 is known, continue the serialized queue with #849, then #857, #856, #860, #773, #774, #742.
4. Do not re-run the superseded preview Pages dispatch; production and the preview are 200. Fold the Pages artifact-metadata race into #742.
5. Verify this session's publish advances `maintainer/logs` past `8eae8ac4` with a "memory update 2026-12-04T20:3xZ" commit and the STATE stamp `2026-12-04T20:37Z by run 47419640175`.
6. Re-check the model registry (109/10 at 20:35Z, all three rungs live) and the allowlist (19+1+3 versus 20 files/19 live non-maintainer names) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision (wall, schedule throttling, heartbeat cadence); #831 is bookkeeping only; #821 stays parked; the backlog (#814/#875 at the final gates, then #849, #857, #856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the quality draw approve `8ee4bd11c`, or return a fix?
2. Will the PAT merge sweep merge #875 and auto-close #814 through `Closes #814`?
3. Is the 109/10 registry count stable, and does the wall recur in the new day?
4. Do the schedule throttle and heartbeat cadence hold under #836 now that the #814 lane is at the final gates?
5. Should the duplicate-wake classes and the Pages artifact-metadata dedupe fold into #742 in the next backlog pass?
