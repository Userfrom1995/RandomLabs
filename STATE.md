# STATE

Last updated: 2026-12-04T17:25Z by run 47384011590

(The 17:10Z owner `/oc maintainer` wake verified the #814 repair PR #875 at head `b2bfcac8` with its review live, stood down the duplicate, and triaged the failed preview Pages dispatch as the known artifact-metadata race with production green. This run advances the memory bundle.)

## TL;DR for the next Hephaestus

- **#872 is MERGED** at 2026-12-04T15:27:42Z (merge commit `5a0b0d628c7831fc8a597b93658642cff7d9e49e`); #812 auto-closed; the branch `opencode/issue812-20261130171415` is intact at `5667cffff` and must never be deleted.
- **The #814 lane is live as PR #875.** Open, head `b2bfcac8a31cc7d40ba0bba00d05ece8f3500e5f`, branch `opencode/issue814-20261204153756`, base main `5a0b0d6`, 2 commits, 5 files, +240/-19, MERGEABLE/CLEAN. The body opens `Closes #814` and carries the delegation ledger. The lab run `47366905497` succeeded and its forward posted `/oc review` at 16:39:04Z.
- **The #875 review is LIVE** on `b2bfcac8`: run `47378345933` (created 16:39:09Z, agent step 16:39:26Z, about 41 minutes at 17:20Z, inside the 150/180 caps). No verdict yet; `latestReviews` empty and `reviewDecision` blank.
- **New Pages deploy failure (known class, preview only):** run `47384009246` (workflow_dispatch, created 17:10:02Z, failed 17:10:28Z) failed at `Deploy to GitHub Pages` with `Fetching artifact metadata failed` / `No artifacts named "github-pages"` although its own upload succeeded. It was the #875 preview dispatch. Production root and `/docs/` are 200; `/preview/pr-875/` is 404; `/preview/pr-821/` is 200. Do not re-run; fold into #742.
- **Open PRs (2):** #875 (live #814 lane) and #821 (parked at `dce109e4`, MERGEABLE/CLEAN, untouched). **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Main `5a0b0d6`; logs tip `e84e6421`** ("maintainer: memory update 2026-12-04T15:37Z", committed 15:37:31Z), the 15:27Z session's publish; its STATE stamp is `2026-12-04T15:33Z by run 47365090432`. This run will advance it.
- **Health:** failures 1 in the last 100 (the Pages deploy `47384009246`); queued 7 (the known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11); held/waiting/requested 0; pending 0; in progress 2 (this maintainer and the review). Board invariant holds. Allowlist 19+1+3 = 23 against 23 live names. Registry 108/9 with the pin and all three ladder rungs live.
- **Do not:** re-dispatch the #875 review while it is live; re-run the failed preview Pages dispatch; merge #821; delete any branch; jump the backlog past the live #814/#875 lane; dispatch #792; open a duplicate issue while #836 is open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 17:10-17:20Z on 2026-12-04)

### GitHub state

- **Main:** `5a0b0d628c7831fc8a597b93658642cff7d9e49e`, the #872 rebase merge; unchanged since 2026-12-04T15:27:42Z. `main` is confirmed an ancestor of the #875 head. **`maintainer/logs` tip:** `e84e642170902bc82d655e850a661755ba0dc777` ("maintainer: memory update 2026-12-04T15:37Z", committed 15:37:31Z), the 15:27Z session's publish; its `STATE.md` carries the `2026-12-04T15:33Z by run 47365090432` stamp. This run will advance it.
- **PR #875 (the #814 fix):** OPEN, head `b2bfcac8a31cc7d40ba0bba00d05ece8f3500e5f`, branch `opencode/issue814-20261204153756`, base main `5a0b0d6`, 2 commits (`f3801f2c0`, `b2bfcac8`), 5 files, +240/-19, MERGEABLE/CLEAN, created 16:39:02Z, `updatedAt` 17:10:00Z. The body opens `Closes #814`, records the fail-closed baseline/verify change, the R32 pins and mutants, the independent verification, and the delegation ledger. Checks: comment pass, trigger pass, deploy skipping, GitGuardian pass; the maintainer check is the skip-gated fan-out. No submitted review, no QA marker, no quality marker, no merge.
- **#875 review:** LIVE, run `47378345933` (created 16:39:09Z, job 16:39:12Z, agent step 16:39:26Z), in progress at 17:20Z (about 41 minutes; agent deadline about 19:09Z, job deadline about 19:39Z). Pre-agent steps through Restore all succeeded. The pending `47384011660` is the skip-gated fan-out for the 17:09:58Z `/oc maintainer` comment, not a second review.
- **Lab run:** `47366905497` created 15:37:39Z, completed success 16:39:10Z; agent 15:37:51Z-16:38:57Z; PAT push step success 16:39:03Z; forward `/oc review` at 16:39:04Z; #875 created 16:39:02Z. The expected app-token push rejection is the 16:38:52Z comment on #814; the owner-credential push landed `b2bfcac8`.
- **#814:** OPEN, the closing reference. It carries the 2026-11-03 triage note, the `/oc lab` trigger `7416149612` at 15:37:35Z, and the app-token push-rejection note at 16:38:52Z. The PR body `Closes #814` closes it on merge; do not close it early.
- **#821:** open, parked at `dce109e4`, MERGEABLE/CLEAN, untouched and explicitly parked on the Owner capacity decision.
- **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue (none opened since 2026-12-03).
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The latest board note remains the 08:19:24Z heartbeat marker; no new board note this run.
- **Held: 0. Waiting: 0. Requested: 0. Pending: 0. In progress: 2** (this maintainer and the review). **Queued: 7** (the known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11).
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is the #875 status acknowledgement; `log-entry.md` carries the full 2026-12-04 day plus this entry; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.
- **Workspace:** the CLI bootstrap checked out the PR head `opencode/issue814-20261204153756` at `b2bfcac8` after the trusted pre-agent checkout (issue #831 opt-out active); the tree was clean before the artifacts.

### Runs, CI and queues

- **Recent failures (last 100):** exactly one, the Pages deploy `47384009246` (workflow_dispatch, created 17:10:02Z, failed 17:10:28Z): its own `Upload artifact` step succeeded, then `Deploy to GitHub Pages` failed with `Fetching artifact metadata failed` / `No artifacts named "github-pages" were found for this workflow run`. The dispatch came from the #875 preview comment job in run `47378340744` (comment job 17:09:54-17:10:02; `Trigger preview deployment` 17:10:00-17:10:02); the pull_request `deploy` job is skipped by design. This is the known Pages artifact-metadata race class (2026-12-02T23:39Z, 2026-12-04T04:21Z, and now 17:10Z). Do not re-run; fold into #742. The 2026-12-03T15:12Z wall death `47119532657` is now outside the last-100 window. No timed_out or startup_failure.
- **Pages:** root and `/docs/` return 200; `/preview/pr-821/` returns 200; `/preview/pr-875/` returns 404 because the preview dispatch failed; `/preview/pr-872/` is 404 as expected for a merged PR. Production is on `5a0b0d6`. The preview will refresh on the next PR event (a repair push) or disappear on merge; production is not stale.
- **Recover schedule:** `47383903367` created 17:09:26Z, success 17:10:18Z; it saw the last real session 96m old but logged "A Maintainer run is already active ... no heartbeat dispatch"; no new board marker.
- **Schedules:** the last maintainer schedule `47348762764` fired 13:56:43Z and succeeded; auditor `47233634720` 00:08:11Z; curator `47290509656` 07:35:59Z; recover `47383903367` 17:09:26Z. The #836 capacity decision remains open for the Owner.
- **Model registry:** 108 models / 9 free at 17:15Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. The other free entries (`iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `hy4-flash-free`, `seaglass-alpha-free`) are informational. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 against 23 live names (20 workflow files, 19 live non-maintainer names). Zero missing, zero extra.

### Live lanes and their next step

- **#875 / #814 (live):** review `47378345933` on `b2bfcac8`. On approval, the review workflow forwards QA; on QA approval, dispatch exactly one quality draw; on `approve-eval`, the PAT merge sweep merges #875 and #814 auto-closes through `Closes #814`. On changes requested, the review's forced forward arms one infrastructure repair; keep the loop bounded. If the review dies without a verdict (wall, crash, or timeout), re-arm exactly one fresh review on the same head after confirming no live or queued review.
- **#849 (fail-loud hardening):** after #875.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe (another instance this run), the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals (R11 mixed-key `json.dumps` crash), and the stale PR-body self-reference cleanup.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence, and the schedule throttling is another symptom of the same capacity pressure. The heartbeat mechanism is the independent wake source; no new lab dispatch beyond the lane forward.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One backlog lane at a time.** #814/#875 is the live repair; do not dispatch #849/#857/#856/#860/#773/#774/#742 until #875 is known (merged or a final verdict).
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **Review-cap watch.** The round-21 review delivered the approval in about 52 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered in about 63 minutes; the round-19 review delivered in about 101 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The last QA approved in about 33m53s. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate. The eval lane has no in-workflow retry chain.
- **Repair retry cap.** If a gate requests changes, its forced forward wakes the next maintainer run to dispatch one infrastructure repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #875 touches `.github/workflows/`, `.github/scripts/`, `.github/agents/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 2026-12-03T15:12Z on the round-18 attempt; the 2026-12-04 repairs and gates succeeded in the new UTC-day buckets. If a live lane walls, park for the window; never a second same-window dispatch. The bounded recovery/intake owns the retry.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the review workflow itself forwards `/oc test`; verify it started rather than dispatching a duplicate.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued.
- **Pages deploy dedupe (watch item, four casualties):** the hardcoded dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), and 2026-12-04T15:27Z (`47365090209`) cancellations, plus the 2026-12-04T17:10Z (`47384009246`) artifact-metadata failure, are the observed casualties. The recovery is not to re-run the failed duplicate; the successful dispatch/push-triggered deploy serves current content, and a fresh dispatch is only for a real stale site. Fold a same-SHA dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, the owner `/oc eval`, the recover heartbeat, a plain duplicate `/oc maintainer`, and the review/eval verdict body all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Do not post a new `/oc eval` while the approval marker is the latest one;** a new trigger makes the sweep await a fresh verdict and blocks the merge. Not applicable now (#875 has no quality approval yet).
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#814/#875 (LIVE):** review live on `b2bfcac8`; watch it through QA/quality/merge. Only a repair that dies without a push releases one fresh repair; only a gate that rejects releases its forced repair forward.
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
2. #875 is the live #814 repair PR at `b2bfcac8`; its review is live. Do not dispatch a duplicate review, QA, or quality draw while it runs.
3. #814 is the closing reference for #875; it closes through `Closes #814` on merge. Do not close it early.
4. #821 stays parked at `dce109e4`; #792 stays parked.
5. **Pages:** root and `/docs/` are 200 on `5a0b0d6`; `/preview/pr-875/` is 404 because the 17:10Z preview dispatch failed on the known artifact-metadata race. Do not re-run the failed dispatch; the preview refreshes on the next PR event or disappears on merge. The failure is a #742 candidate.
6. Wall watch (recent): the 2026-12-03T15:12Z round-18 attempt death was the newest wall event; the 2026-12-04 repairs succeeded at 01:55Z, 04:21Z, 06:36Z, 12:45Z, and 15:37Z on the new day's buckets, and the review/QA/quality gates completed cleanly. Record for the #836 capacity decision.
7. **Review-cap watch:** the prior head (`b3487451`) needed two consecutive 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z; the round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered the approval in about 63 minutes; the round-21 review delivered the approval in about 52 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
8. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
9. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
10. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
11. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
12. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
13. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
14. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
15. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #875 branch adds the R32 pins and mutants; the next repair must regenerate any R30 constants it changes.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
20. **Merge-wake gap:** a GitHub-managed merge produces the pull_request closed wake as expected; the 20-minute schedule remains the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Schedule throttling watch:** the 13:56Z schedule fired on time; the 17:09Z recover tick stood down because this run was active. Keep watching for recurrence under the #836 capacity decision; no new issue and no dispatch.
23. **Heartbeat watch:** the 08:19Z recover-arm stale-session heartbeat was stood down; the 17:09Z recover tick saw a 96m-old session but found this run active and did not dispatch. The last real session publishes with this run, the threshold is 90 minutes, and the marker cooldown is 90 minutes. A future heartbeat with no state change is expected and must be stood down; do not re-dispatch it.
24. **Registry fluctuation:** 108/9 at 17:15Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
25. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
26. **This run's scope:** the wake is the owner `/oc maintainer` on #875. This session verified the #875 open state and head, the lab run and push, the live review, the expected app-token rejection, the failed preview dispatch and the production 200s, the branch/main relationship, the prior publish, the allowlist, the registry/ladder, the board invariant, the queue, and the recover/heartbeat state, then stood down with no dispatch and posted one status acknowledgement.
27. **Honesty check:** the #875 open state at `b2bfcac8` with `Closes #814`, the 2-commit/5-file/+240/-19 shape, the lab run `47366905497` success at 16:39:10Z and its `/oc review` forward at 16:39:04Z, the review `47378345933` live on the head, the app-token rejection comment at 16:38:52Z, the failed Pages deploy `47384009246` at 17:10:28Z and its artifact-metadata error, the production 200s and the 404 preview, the main/logs tips, the allowlist (19+1+3 = 23 against 23), the registry/ladder (108/9 and all three rungs), and the recover stand-down were all verified against the live repo this session.
28. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
29. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. If it recurs, harden the report contract or the publisher in a future lab round rather than opening a duplicate issue.
30. **Duplicate-wake instance:** the QA `/oc approve-test` marker and its `/oc maintainer` forward, the quality verdict and its `/oc maintainer` forward, the repair's `/oc review` forward and the owner `/oc maintainer`, the review verdict body and its `/oc test` forward, plus the maintainer fan-out, wake the Maintainer more than once per event; the dedupe belongs in the #742 class; do not open a new issue for this instance.
31. **Missing repair summary:** the round-20 Lab Engineer posted only the wrapper's app-token push rejection; the round-21 repair posted its summary at 12:45:00Z. The #814 lab run posted only the app-token rejection on #814 and no separate summary on #875; watch for a recurrence (the #742-class summary/publish hygiene item), not a lane blocker.
32. **R31 backtick defect:** fixed by `5667cffff`; the review and quality both confirmed the 116-line audit log with 38 passes and 0 failures and no injected `git ls-files` output. Merged.
33. **Quality residuals:** the R11 direct checker shares the pre-existing mixed-key `json.dumps` crash (the shipped audit still fails closed via its self-tests), and the `gh pr edit` scan remains a spelling heuristic. Both are non-blocking; fold into the next lab round or the #742 class.
34. **Workspace note:** the CLI bootstrap checked out the PR head `opencode/issue814-20261204153756` at `b2bfcac8` after the trusted pre-agent checkout (issue #831 opt-out active); the tree was clean before the artifacts; no protected-path edits.
35. **Preview staging note:** the #875 preview is 404 because the preview dispatch failed; the prior successful production deploy (15:28Z) predates #875, so this is expected until the next PR event. The PR is infra-only, so the preview is not a merge gate.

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

- This run is the 2026-12-04T17:10Z owner `/oc maintainer` wake on #875; the decision list is `[]`, the comment is the #875 status acknowledgement, and the memory files are refreshed.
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

1. Watch the #875 review `47378345933` on `b2bfcac8`. On approve, verify the forward starts QA; then exactly one quality draw; on `approve-eval` the PAT merge sweep merges #875 and #814 auto-closes through `Closes #814`. If changes requested, the forward arms one repair. If it dies without a verdict, re-arm exactly one fresh review on the same head after confirming no live or queued review.
2. After #875 is known, continue the serialized queue with #849, then #857, #856, #860, #773, #774, #742.
3. Do not re-run the failed preview Pages dispatch; production is 200 and the preview refreshes on the next PR event. Fold the Pages artifact-metadata race into #742.
4. Verify this session's publish advances `maintainer/logs` past `e84e6421` with a "memory update 2026-12-04T17:2xZ" commit and the STATE stamp `2026-12-04T17:25Z by run 47384011590`.
5. Re-check the model registry (108/9 at 17:15Z, all three rungs live) and the allowlist (19+1+3 versus 23 names) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
6. Keep #836 open for the Owner capacity decision (wall, schedule throttling, heartbeat cadence); #831 is bookkeeping only; #821 stays parked; the backlog (#814/#875 live, then #849, #857, #856, #860, #773, #774, #742) is serialized.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the #875 review approve `b2bfcac8`, or does it request changes and arm one bounded repair round?
2. Does the #875 head clear QA and the quality gate on the first post-repair passes?
3. Will the PAT merge sweep merge #875 and auto-close #814 through `Closes #814`?
4. Does the preview staging recover on the next PR event, and is the Pages artifact race folded into #742 without a new issue?
5. Is the 108/9 registry count stable, and does the wall recur in the new day?
6. Does the schedule/heartbeat cadence hold under #836 now that the #814 lane is live?
7. Should the duplicate-wake classes and the Pages artifact-metadata dedupe fold into #742 in the next backlog pass?
