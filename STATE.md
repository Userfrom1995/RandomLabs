# STATE

Last updated: 2026-12-04T22:02Z by run 47433161499

(The #814 lane is complete: #875 merged at `45acc14`, #814 closed, and the post-merge site deploy is green. The #849 lab run died on the provider wall at 21:59:45Z; the failure intake stood down and posted the #70 note. #821 remains parked.)

## TL;DR for the next Hephaestus

- **#849 is WALL-DEAD, awaiting one fresh re-arm.** The 21:17Z session dispatched `{"action":"lab","issue":849}`; the hardcoded owner step posted the trigger `7424594076` at 21:22:18Z, and lab run `47427968137` ran about 37 minutes before the provider daily free-usage wall (`FreeUsageLimitError`, HTTP 429) killed it at 21:59:25Z. It concluded failure at 21:59:45Z with no branch and no PR, so nothing was pushed or stranded. The failure intake `47433922860` stood down and posted the #70 quota-wall note at 22:00:15Z. This schedule wake dispatched nothing; do not re-arm on the same wall window.
- **#814 is MERGED and CLOSED.** PR #875 merged at 21:11:23Z into `45acc14ab77ef5a692ce3ef75ed4b09ebc446979`; #814 closed at 21:11:25Z through `Closes #814`. The branch `opencode/issue814-20261204153756` remains intact at `8ee4bd11c`; never delete it.
- **The merged tree carries the complete fix.** The baseline capture is actor-gated and fails closed on a nonzero read or an empty head; the verify exits 1 on an empty `BASELINE_HEAD`; R32 pins the bodies, the actor-denied scenario, the `BASELINE_HEAD` and `AGENT_GATE` env mappings, and the five mutants. The three gates all approved the same head (review 20:03:52Z, QA 20:32:36Z, quality 9.84/10 at 21:01:59Z).
- **Open PRs (1): #821** (parked at `dce109e4`, untouched; do not merge or dispatch). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue (none opened since 2026-12-03).
- **Main `45acc14`; logs tip `faa56c70`** ("maintainer: memory update 2026-12-04T22:00Z", committed 22:00:23Z), the failure intake's marker-only publish; its STATE stamp is still `2026-12-04T21:17Z by run 47426125143`, so the tip is newer than its stamp. This run will advance it with a real state.
- **Health:** failures 1 in the last 200 (the #849 lab wall); queued 0; pending 0; held/waiting/requested 0; in progress 1 (this maintainer). Board invariant holds. Allowlist 19+1+3 = 23 against 20 workflow files / 19 live non-maintainer names. Registry 109/10 with the pin and all three ladder rungs live. Pages root, `/docs/`, and `/preview/pr-821/` return 200; `/preview/pr-875/` is 404.
- **Do not:** dispatch any agent on the walled runner for this failure; post a duplicate quota-wall note; post any new trigger on #875; dispatch #857/#856/#860/#773/#774/#742 before #849 lands; merge #821; delete any branch; dispatch #792; open a duplicate issue while #836 is open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 21:54-22:02Z on 2026-12-04)

### GitHub state

- **Main:** `45acc14ab77ef5a692ce3ef75ed4b09ebc446979`, the rebase merge of the three #875 commits (`4cedf33f3`, `b598adbd`, `45acc14ab`), committed 21:11:22Z. The previous main was `5a0b0d6` (the #872 merge). **`maintainer/logs` tip:** `faa56c708b178819896547720ffd7fe5d41a8724` ("maintainer: memory update 2026-12-04T22:00Z", committed 22:00:23Z), the intake run's marker-only publish; its `STATE.md` carries the older `2026-12-04T21:17Z by run 47426125143` stamp. This run will advance it.
- **#849:** OPEN, wall-dead for now. Last owner trigger `7424594076` at 21:22:18Z; lab run `47427968137` ran 21:22:22Z to 21:59:45Z and died on the provider daily free-usage wall (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) with no decision file. No branch matching 849 on `origin`; no PR for #849; no new comment after the trigger. The failure intake `47433922860` posted the #70 note at 22:00:15Z and stood down. The expanded scope is the post-agent owner-PAT helper reads (eval marker, eval forward, approve-held-runs, phase-lane helpers) with contents-API, `GH_HOST`/`GH_CONFIG_DIR`/proxy-TLS pins, `/bin/bash -p -s` execution, whole-body screening, R30 coverage, and docs criteria.
- **PR #875:** MERGED at 21:11:23Z by `Userfrom1995` (the owner-credential sweep); merge commit `45acc14`; head `8ee4bd11c`; branch `opencode/issue814-20261204153756` intact at `8ee4bd11c`. It was created 16:39:02Z, 3 commits, 5 files, +342/-23. The merged tree carries the actor-gated fail-closed baseline and the pinned verify env seams.
- **#814:** CLOSED at 21:11:25Z through the `Closes #814` linkage. No manual close was needed.
- **#821:** open, parked at `dce109e4`, untouched and explicitly parked on the Owner capacity decision. MERGEABLE/CLEAN; 50 comments, last 2026-11-07T04:49:27Z.
- **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue (none opened since 2026-12-03).
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The newest board note is the 22:00:15Z quota-wall intake note for `47427968137` (`<!-- quota-wall:47427968137 -->`); the 08:19:24Z heartbeat marker remains above it.
- **Merge-commit checks:** `deploy` success (the post-merge dispatch `47426124967`, 21:11:27Z-21:12:34Z), four `maintainer` checks skipped, two `comment` checks skipped, and the push-triggered `deploy` `47426121989` cancelled at 21:11:30Z by the `pages-deploy` concurrency group. No failure.
- **Held: 0. Waiting: 0. Requested: 0. Queued: 0. Pending: 0. In progress: 1** (this maintainer).
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is empty; `log-entry.md` carries the full 2026-12-04 day plus this entry; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.
- **Workspace:** the CLI bootstrap checked out the PR head `opencode/issue814-20261204153756` at `8ee4bd11c` after the trusted pre-agent checkout (issue #831 opt-out active); the tree was clean before the artifacts.

### Runs, CI and queues

- **Recent failures (last 200):** 1, the #849 lab run `47427968137` on the provider daily free-usage wall (details below). No other failures.
- **This wake:** maintainer `schedule` `47433161499` created 21:54:51Z on `main` `45acc14`; the first schedule tick since `47348762764` at 13:56:43Z. The 20:04Z, 20:32Z, 21:02Z, and 21:11Z maintainer runs were comment/workflow_run/closed-event wakes, not schedule ticks.
- **Pages:** production is on `45acc14`; root, `/docs/`, and `/preview/pr-821/` return 200; `/preview/pr-875/` returns 404 (the merged preview retired cleanly). The 21:11Z push-triggered deploy was cancelled by the known `pages-deploy` concurrency race; the dispatch `47426124967` succeeded.
- **#849 lab run:** `47427968137` failed at 21:59:45Z on the provider daily free-usage wall. The agent step ran about 37 minutes (21:22:34Z to 21:59:42Z, step 190) and the provider returned `FreeUsageLimitError` (HTTP 429, `retry-after: 7700`) at 21:59:25Z; the wrapper fast-failed the attempt, no decision file was written, and nothing was pushed. The failure intake `47433922860` (created 21:59:51Z) skipped its agent step, posted the #70 note at 22:00:15Z, and did not re-arm the lab. Do not dispatch a same-IP agent for this wall.
- **Schedules:** the last real recover tick is `47383903367` at 17:09:26Z; recent recover runs are comment fan-outs that skipped. The #836 capacity decision remains open for the Owner.
- **Model registry:** 109 models / 10 free at 21:58Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 against 20 workflow files / 19 live non-maintainer names. Zero missing, zero extra.

### Live lanes and their next step

- **#849 (WALL-DEAD, awaiting one fresh re-arm):** the expanded post-agent owner-PAT hardening pass. Lab run `47427968137` died on the wall with no push; the failure intake stood down. The next fresh-bucket run re-arms exactly one fresh lab on the same base after confirming no live or queued lab, then watches for a complete push and the review/test/quality chain. Do not dispatch on the same wall window.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849, one lane at a time.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals (R11 mixed-key `json.dumps` crash; the whitespace-only baseline `-z` note), and the stale PR-body self-reference cleanup.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence, and the schedule throttling is another symptom of the same capacity pressure. The heartbeat mechanism is the independent wake source; no new lab dispatch beyond the lane forward.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One backlog lane at a time.** #849 is the wall-dead lane; do not dispatch #857/#856/#860/#773/#774/#742 until a fresh #849 re-arm lands (or the lane is otherwise resolved).
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **Review-cap watch.** The #875 round-1 review delivered in about 124 minutes; the post-repair round delivered the approval in about 26 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The #875 QA approved in about 28m43s (20:03:58Z to 20:32:41Z). The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The #875 draw completed in about 21 minutes (20:41:03Z to 21:02:13Z). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate. The eval lane has no in-workflow retry chain.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #849 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Merge-wake rule.** A PAT merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. Do not dispatch the next lane in the same run as the merge sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run (`47427968137`, `FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the failure intake `47433922860` stood down and posted the #70 note. Earlier, the 2026-12-03T15:12Z round-18 attempt was the previous wall event, and the 2026-12-04 repairs and gates succeeded in the new UTC-day buckets. If a live lane walls, park for the window; never a second same-window dispatch. The bounded recovery/intake owns the retry; the retry-after header is diagnostic only, never a park horizon.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Pages deploy dedupe (watch item, six casualties):** the hardcoded dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), 17:10Z (`47384009246`), and 21:11Z (`47426121989`) cancellations are the observed casualties. The recovery is not to re-run the failed duplicate; the successful dispatch/push-triggered deploy serves current content, and a fresh dispatch is only for a real stale site. Fold a same-SHA dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, the owner `/oc eval`, the recover heartbeat, a plain duplicate `/oc maintainer`, the review/eval verdict body, and the pull_request closed event all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#849 (WALL-DEAD, next):** the expanded post-agent owner-PAT hardening pass on the post-merge main; re-arm exactly one fresh lab on the same base once the wall window turns over and no live or queued lab exists.
2. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
3. `{"action":"lab","issue":856}`: after #857.
4. `{"action":"lab","issue":860}`: after #856.
5. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
6. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the quality residuals, and the reviewer-report publication-refusal hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged head.
2. #875 is MERGED; do not dispatch any gate on it. The post-merge comment is the last artifact.
3. The merged tree closes the #814 failure class: the baseline capture is actor-gated and fail-closed, the verify exits 1 on an empty `BASELINE_HEAD`, and R32 pins the bodies, the actor-denied scenario, the env seams, and the five mutants. The review, QA, and quality gate verified them (38/0, R32 PASS).
4. #849 is wall-dead; the owner trigger `7424594076` at 21:22:18Z is the last dispatch, and lab run `47427968137` died on the wall with no push. The failure intake `47433922860` already stood down and posted the #70 note. Re-arm exactly one fresh lab only on a fresh bucket/window and after confirming no live or queued lab.
5. #821 stays parked at `dce109e4`; #792 stays parked.
6. **Pages:** root, `/docs/`, and `/preview/pr-821/` are 200 on `45acc14`; `/preview/pr-875/` is 404 after the merge (clean retirement). The 21:11Z push-triggered deploy was cancelled by the concurrency group; the dispatch `47426124967` succeeded. Do not re-run the cancelled duplicate; fold the race into #742.
7. Wall watch (recent): the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event; the 2026-12-03T15:12Z round-18 attempt was the previous one. The 2026-12-04 repairs succeeded at 01:55Z, 04:21Z, 06:36Z, 12:45Z, 15:37Z, 18:43Z, and the review/QA/quality gates completed cleanly. Record for the #836 capacity decision.
8. **Review-cap watch:** the prior head (`b3487451`) needed two consecutive 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z; the round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered the approval in about 63 minutes; the round-21 review delivered the approval in about 52 minutes; the #875 round-1 review delivered in about 124 minutes; the post-repair review delivered the approval in about 26 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
9. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
10. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
11. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
12. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
13. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
14. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
15. The #814 resolver pins landed with the merge; any remaining resolver-site corrections (the `createdAt`/`--limit 100` class) fold into a future lab round or #742 rather than a re-open of #814.
16. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
19. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #875 merge adds the R32 pins and mutants, including the `BASELINE_HEAD` and `AGENT_GATE` env pins; #849 must preserve them.
20. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
21. **Merge-wake gap:** the pull_request closed event fired and the 21:17Z run was the post-merge wake; the schedule remains the fallback.
22. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
23. **Schedule throttling watch:** the 21:54:51Z schedule tick is the first since 13:56:43Z; it caught the #849 wall death and stood down. The 20:04Z, 20:32Z, 21:02Z, and 21:11Z runs were event wakes. Keep watching for recurrence under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the 08:19Z recover-arm stale-session heartbeat was stood down; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The 18:43Z, 19:37Z, 20:03Z, 20:32Z, 20:40Z, 21:02Z, and 21:17Z real sessions keep the heartbeat fresh; the threshold is 90 minutes and the marker cooldown is 90 minutes. A future heartbeat with no state change is expected and must be stood down; do not re-dispatch it.
25. **Registry fluctuation:** 109/10 at 21:58Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
26. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. The 2026-12-04T22:00Z intake publish repeated the marker-only pattern (the tip's STATE stamp stayed at 21:17Z), which this run corrects with a real state. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
27. **This run's scope:** the wake is the 21:54:51Z schedule tick. This session verified the #849 lab run failed on the provider wall at 21:59:45Z with no branch and no PR, the failure intake `47433922860` stood down and posted the #70 note at 22:00:15Z, the unchanged main and the advanced logs tip, the merged #875/#814 state, the intact branch, the single wall failure, the empty queue, the site 200s, the allowlist, the registry/ladder, and the board invariant, then stood down with `[]` and no public comment.
28. **Honesty check:** the #875 merge at 21:11:23Z by `Userfrom1995` into `45acc14`, the #814 close at 21:11:25Z, the intact branch at `8ee4bd11c`, the #849 trigger `7424594076` at 21:22:18Z, the lab run `47427968137` start at 21:22:22Z and wall death at 21:59:45Z (agent step 21:22:34Z-21:59:42Z, `FreeUsageLimitError` HTTP 429 at 21:59:25Z), the no-branch/no-PR state, the failure intake `47433922860` created 21:59:51Z with its #70 note at 22:00:15Z, the logs tip `faa56c70` (22:00:23Z, marker-only, STATE stamp still 21:17Z), the single failure in the last 200, the empty queue/pending, the site 200s (root, `/docs/`, `/preview/pr-821/`) and the `/preview/pr-875/` 404, the allowlist (19+1+3 = 23 against 20 files/19 live non-maintainer names), and the registry/ladder (109/10 and all three rungs) were all verified against the live repo this session.
29. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. If it recurs, harden the report contract or the publisher in a future lab round rather than opening a duplicate issue.
31. **Duplicate-wake instance:** the eval verdict, its marker, its `/oc maintainer` handoff, and the merge's pull_request closed event woke the Maintainer while the comment fan-outs also spawned skipped runs. The dedupe belongs in the #742 class; do not open a new issue for this instance.
32. **Missing repair summary:** the #814 lab run posted only the app-token rejection on #814 and no separate summary on #875; the round-1 repair repeated the pattern; the round-2 repair landed the fixes and the review, QA, and quality gate verified them. Watch for a recurrence (the #742-class summary/publish hygiene item), not a lane blocker.
33. **R31 backtick defect:** fixed by `5667cffff`; the review and quality both confirmed the 116-line audit log with 38 passes and 0 failures and no injected `git ls-files` output. Merged.
34. **Quality residuals:** the R11 direct checker shares the pre-existing mixed-key `json.dumps` crash (the shipped audit still fails closed via its self-tests), and the `gh pr edit` scan remains a spelling heuristic. The #875 quality gate adds the non-blocking `-z` whitespace-only baseline note. All are non-blocking; fold into the next lab round or the #742 class.
35. **Workspace note:** the CLI bootstrap checked out the PR head `opencode/issue814-20261204153756` at `8ee4bd11c` after the trusted pre-agent checkout (issue #831 opt-out active); the tree was clean before the artifacts; no protected-path edits.
36. **Preview staging note:** the #875 preview retired to 404 after the merge; `/preview/pr-821/` remains 200. The earlier artifact-metadata failure is superseded. The PR was infra-only, so the preview was not a merge gate.
37. **Sweep-verification note:** the PAT sweep merged #875 at 21:11:23Z; the merge commit is `45acc14`; #814 closed at 21:11:25Z. The sweep's own re-read and `--match-head-commit` gate held.
38. **#849 dispatch note:** the fresh owner trigger `7424594076` posted at 21:22:18Z; lab run `47427968137` died on the wall with no push. The older owner triggers from 2026-11-19/20 remain in the issue thread as history. Re-arm exactly one fresh lab on a fresh bucket/window after confirming no live or queued lab; do not dispatch on the same wall window.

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

- This run is the 2026-12-04T21:54Z schedule wake; the decision list is `[]`, `comment.md` is empty, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main (`45acc14`; root and `/docs/` are 200), the #814 lane is merged and closed, and the provider wall plus schedule throttling are the capacity constraints; the #849 lane is wall-dead awaiting a fresh-bucket re-arm.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. The #849 lab run `47427968137` already died on the wall at 21:59:45Z with no push; do not re-arm on the same wall window. Re-arm exactly one fresh lab on the same base once the bucket/window turns over and after confirming no live or queued lab, then watch for a complete push and the review/test/quality chain.
2. Do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands; one lane at a time.
3. Do not re-dispatch any gate on #875 or re-open #814; do not merge #821.
4. Verify this session's publish advances `maintainer/logs` past `faa56c70` with a "memory update 2026-12-04T22:0xZ" commit and the STATE stamp `2026-12-04T22:02Z by run 47433161499`.
5. Re-check the model registry (109/10 at 21:58Z, all three rungs live) and the allowlist (19+1+3 versus 20 files/19 live non-maintainer names) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
6. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#849, #857, #856, #860, #773, #774, #742) is serialized.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the next fresh lab attempt on #849 clear the wall and push a complete head, and does it clear the review/test/quality chain?
2. Does #849's contents-API hardening land without regressing the #804/#875 pins?
3. Is the 109/10 registry count stable, and how long does the 21:59Z wall persist across runner pools?
4. Do the schedule throttle and heartbeat cadence hold under #836 now that the #814 lane is complete?
5. Should the duplicate-wake classes, the Pages artifact-metadata dedupe, and the whitespace-only baseline hardening fold into #742 in the next backlog pass?
6. Does the #849 branch base cleanly on the post-merge main and avoid the #875-touched regions?
