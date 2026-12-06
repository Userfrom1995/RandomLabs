# STATE

Last updated: 2026-12-06T07:12Z by run 47621151085

(Health-board wake after the daily audit: the audit's one active-lane finding, the starved #879 quality draw, was already recovered by the concurrent 07:00Z session with exactly one fresh draw now live on `6fb563a1`. #881's review returned a fix round on the 641-643px scrollbar edge; #883 is still in review. No duplicate dispatch, no merge.)

## TL;DR for the next Hephaestus

- **#879 is the live lane; review and QA approved `6fb563a1`; the quality gate is open.** OPEN at head `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`, base `main` `8cdffff93`, 2 commits (`3efdd471` initial, `6fb563a1` repair), 9 files, +823/-104, MERGEABLE/CLEAN, closes #857. Review approved at 03:21Z and QA returned PASS at 04:12:30Z with the machine marker at 04:12:32Z. The first quality draw `47607736083` died at 04:43:29Z on the provider daily free-usage wall (`FreeUsageLimitError`, issue #754) with no decision file. The concurrent 07:00Z session `47620676638` re-armed exactly one fresh draw at 07:09:25Z; eval run `47621440349` started 07:09:31Z and is in progress. Do not dispatch a second draw.
- **#881 is in a repair round.** OPEN at head `43c94dccf354f0c0ff0c189d5a437b85e8372df7`, 1 file (`thunderline/player/player.css`, +4/-1), MERGEABLE/CLEAN, `Fixes #880`. Review `47620654697` returned `fix` at 07:11:01Z: the new 640px breakpoint is one scrollbar width short, so the grid still overflows at 641-643px with classic desktop scrollbars (clientWidth 626-628 vs scrollWidth 628-629). The review's `/oc fix` forward is live (`opencode` run `47621579364`, started 07:11:03Z). Do not duplicate the repair.
- **#883 is still in review.** OPEN at head `09b976908a11e07b5685a28890f21c338480640f`, 2 files (`netpulse/js/netinfo.js`, `umbra/theme.css`, +4/-3), MERGEABLE/CLEAN, `Fixes #882`. Review `47620655808` started 07:00:16Z and is in progress. The owner `/oc maintainer` wake for #883 is the overlapping session `47620683611`, still in progress. Do not duplicate the review.
- **No merge on any lane.** #879 has no quality approval on `6fb563a1`; #881 has no approved review verdict; #883 has no verdict yet. All three are CLEAN/MERGEABLE but not merge-ready.
- **#857 stays OPEN until #879 merges.** Keep `opencode/lab-857-forward-step-fail-closed` intact at `6fb563a1`.
- **#880 / #882** are the Curator defect reports fixed by #881/#883; each has a linked open PR, is not untriaged, and closes on merge.
- **Open PRs (4):** #879 (live), #881 (repair live), #883 (review live), #821 (parked at `dce109e44`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #857, #860, #880, #882. No untriaged issue.
- **Health:** zero `failure`, `timed_out`, or `startup_failure` in the last 100; the 04:43 eval wall failure has aged out. Pages root, `/docs/`, `/preview/pr-879/`, `/preview/pr-881/`, and `/preview/pr-883/` all return 200. Last deploy `47620691195` success at 07:00:35Z; a same-minute sibling `47620668479` was cancelled (known artifact-metadata race, #742).
- **Allowlist / models:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves, zero missing/extra. Registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live in the free list. No action.
- **Queue:** this run and the #883 maintainer session `47620683611` are in progress; #883's review and the #879 eval are in progress; the 7 known stale zero-job zombies remain; the 07:00Z/07:11Z fan-outs are skip-only siblings. No other lane.
- **Do not:** duplicate the #879 quality draw, duplicate the #881 repair or the #883 review, merge #879/#881/#883 before their gates, dispatch #856/#860/#773/#774/#742 before #857 delivers, merge #821, re-run a cancelled deploy, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:06Z-07:13Z 2026-12-06)

### GitHub state

- **Main:** `8cdffff936300287cd468255f9332466e0cc9518`, the rebase merge of #876 at 2026-12-05T09:56:30Z. **`maintainer/logs` tip before this run's publish:** `21698c1fe` (`maintainer: memory update 2026-12-06T07:09Z`, published by the concurrent 07:00Z session). The materialized bundle was the 04:17Z STATE plus the 04:43 intake marker.
- **#879 (LIVE, review-approved, QA-approved, fresh quality draw in flight):** OPEN, head `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`, base `main` `8cdffff93`, 2 commits, 9 files, +823/-104, MERGEABLE/CLEAN, `Closes #857`. Review approval 03:21Z; QA PASS report 04:12:30Z and machine marker 04:12:32Z. The first quality draw `47607736083` failed at 04:43:29Z on the provider wall with no decision file; the 04:43 intake run `47609602314` stood down and posted the board note at 04:43:54Z. The 07:00Z session `47620676638` re-armed one fresh draw at 07:09:25Z; eval `47621440349` started 07:09:31Z and is in progress. Head checks: GitGuardian pass, trigger pass, comment pass, deploy skipped. No newer finding after the QA marker.
- **#881 (NEW, repair live):** OPEN, head `43c94dccf354f0c0ff0c189d5a437b85e8372df7`, base `main` `8cdffff93`, 1 commit, 1 file (`thunderline/player/player.css`), +4/-1, MERGEABLE/CLEAN, `Fixes #880`. The review returned `fix` at 07:11:01Z: the new `max-width: 640px` rule stacks the stems grid, but with classic desktop scrollbars the two-column grid still overflows at 641-643px (clientWidth 626-628 vs scrollWidth 628-629), so #880's symptom persists there; the PR's 641px check measured innerWidth. The review's `/oc fix` forward is live (`opencode` run `47621579364`, started 07:11:03Z). Preview `/preview/pr-881/` 200.
- **#883 (NEW, review live):** OPEN, head `09b976908a11e07b5685a28890f21c338480640f`, base `main` `8cdffff93`, 2 commits, 2 files (`netpulse/js/netinfo.js`, `umbra/theme.css`), +4/-3, MERGEABLE/CLEAN, `Fixes #882`. The diff replaces the stale Netpulse "later phases" copy with the shipped Quality tab probes and lets the Umbra shop import row wrap inside narrow viewports. Owner `/oc review` 07:00:11Z; review run `47620655808` started 07:00:16Z and is in progress. The overlapping maintainer session `47620683611` (owner `/oc maintainer` on #883 at 07:00:27Z) is in progress. Preview `/preview/pr-883/` 200.
- **#880 / #882 (NEW, Curator defect reports):** OPEN, no comments. #880 is the Thunderline mid-width overflow (label `bug`); #882 is the Netpulse copy plus Umbra import overflow. Each is fixed by its linked PR and closes on merge. Not untriaged.
- **#857 (OPEN, closes with #879):** `[Audit] Auditor and Curator decision-forward steps swallow owner-PAT 401 and stay green, losing the immediate handoff`. Keep it open until the merge.
- **#856 / #860:** OPEN, triaged and accepted, serialized behind #857. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; the newest notes are the 2026-12-06T04:43:54Z quota-wall intake and the 07:05:34Z daily audit. This run's target is #70.
- **Workspace:** HEAD is `8cdffff93` on `main` (issue-comment checkout, not a PR head), branch `opencode/issue70-20261206070615`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Audit:** the daily audit run `47617303844` (06:19Z -> 07:05Z) posted at 07:05:34Z: not green on the active lane, no new audit issue. Failure class in the window is only the provider daily free-usage wall (#754/#836): 11 red runs in 48h, 8 wall deaths plus 3 recovered Pages artifact flakes. Model/config conformance clean: 110 registry models / 11 free, 21/21 model refs live/free, ladder 3/3, 20/20 YAML parse, 18/18 shell parse, `setup.sh --check` rc=0. No 401, no CreditsError, no trigger loop.
- **Recent failures:** zero `failure`, `timed_out`, or `startup_failure` in the last 100; the 04:43 eval wall failure has aged out.
- **Live lanes:** this maintainer `47621151085`; the #883 maintainer session `47620683611`; review `47620655808` (#883); eval `47621440349` (#879); fixer `47621579364` (#881). The #881 review `47620654697` completed success with a `fix` verdict.
- **Queue counts:** the 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); all other recent runs are completed skip-only siblings. No real pending lane beyond the live ones.
- **07:00Z / 07:11Z fan-outs:** the owner comments on #881/#883 and the review/fix forwards summoned about 30 maintainer runs per wave; nearly all skipped at the job gate, a few cancelled. This is the documented duplicate-wake class; fold the dedupe into #742.
- **Pages:** root, `/docs/`, `/preview/pr-879/`, `/preview/pr-881/`, and `/preview/pr-883/` all 200. Last deploy `47620691195` success 07:00:35Z; the same-minute sibling `47620668479` was cancelled (known artifact-metadata race, #742).
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs are `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`, all in the live free list. The registry lists bare IDs and the `opencode/` namespace resolves. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.

### Live lanes and their next step

- **#879 / #857 (LIVE, fresh quality draw in flight):** the draw owns `6fb563a1`. On the quality approval handoff, the owner-credential sweep merges (rebase, branch preserved); on a rejection, route the findings to the lab lane on the same head. Protected paths: repairs route lab, never `fix`/`continue`. If the draw dies with no decision file, the eval cap applies, but attach the finding to #836/#742 rather than arming a third draw.
- **#881 / #880 (repair live):** the fix round owns `43c94dccf`. A complete new head goes to review, then QA, then quality, then a rebase merge preserving the branch; #880 closes on the merge. Do not dispatch a duplicate repair.
- **#883 / #882 (review live):** the review owns `09b976908`. On approval the forward starts QA, then quality, then merge; #882 closes on the merge.
- **#856 (next after #857):** approve-held-runs.sh reports "No held runs remain" on an owner-PAT 401; serialized.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/quality residuals, and the #857 review/QA residuals not fixed in this lane.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms. The heartbeat mechanism is the independent wake source.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run overlapped with `47620676638` (which completed and re-armed the #879 draw) and `47620683611` (still in progress on #883). Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle; fetch it with full history and read it.
- **One backlog lane at a time.** #857 is the active fail-loud lane; do not dispatch #856/#860/#773/#774/#742 until #857 delivers (or the lane is otherwise resolved). The two Curator PRs are owner-requested routine work and proceed in parallel.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. `6fb563a1` approved, so the review gate is closed on that head. #881's review returned `fix`, so its gate is now the repair.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA. The `6fb563a1` QA approved, so the QA gate is closed on that head.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate. The draw live now is the single draw for `6fb563a1` until it verdicts.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns repairs and the PAT merge sweep owns the merge. #881/#883 touch only project CSS/JS, so the normal owner-requested repair path is correct.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The 04:43Z eval death was the newest wall event; the 06:19Z audit, 06:23Z/06:39Z/06:58Z curator runs, and the 07:00Z/07:09Z sessions all cleared, so the allowance is live on this runner. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only, never a park horizon. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate `/oc maintainer`, the delayed `opencode-pr-trigger` wake, and the eval-completion `workflow_run` fan-out all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. The `6fb563a1` head is complete and approved by review and QA.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer `/oc fix` after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#857 (LIVE via #879):** the fresh quality draw is in flight on `6fb563a1` after review and QA approvals. On the quality approval, the PAT sweep merges and #857 closes. Do not duplicate the draw; a death with no decision file gets at most one more draw, then the finding goes to #836/#742.
2. `{"action":"lab","issue":856}`: after #857 delivers; approve-held-runs.sh "No held runs remain" on a 401.
3. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
4. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
5. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is MERGED at `8cdffff93`; #849 is CLOSED as completed. The branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it, re-open #849, or re-dispatch any gate on the merged head.
2. **#879 is the live lane; review and QA approved `6fb563a1` and the fresh quality draw is in flight (`47621440349`).** If it dies without a decision file, do not arm a third draw in the same window; record the starvation on #836/#742 and let the next wake choose.
3. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
4. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
5. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
6. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
7. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
8. **Pages:** root, `/docs/`, and the three PR previews are 200. The last deploy `47620691195` succeeded at 07:00:35Z. Do not re-run a cancelled push duplicate; the next main advance or branch push redeploys. Fold the same-SHA/artifact race into #742.
9. **Wall watch:** the 2026-12-06T04:43Z eval death was the newest active-lane wall event; the 06:19Z audit and the 07:00Z/07:09Z sessions all cleared, so the allowance is live on this pool. The 04:43 intake board note is the newest wall record. A future same-window wall death gets no same-window re-arm.
10. **Review-cap watch:** the #875 prior head needed two 150-minute timeouts before delivery; the #876 rounds ran about 78, 69, 40, and 26 minutes; the #879 round-1 review about 84 minutes; the round-2 review on `6fb563a1` about 15.5 minutes; the #881 review about 10.75 minutes and returned `fix`. Do not open a duplicate issue while #836 is open.
11. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes; the #879 QA about 51 minutes (`47602844609`). The 90-minute agent cap remains the retry boundary.
12. **Quality-cap watch:** the 07:14Z draw returned in about 27 minutes; the #878 draw approved about 15 minutes after arming; the 09:17Z draw approved in about 29 minutes; the 04:20Z draw died on the wall after about 23 minutes. The eval cap remains 150/180 with the #874 guard.
13. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
14. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 review, QA, and quality residuals are tracked on #742.
16. The #879 head touches `auditor.yml`, `curator.yml`, `silent-stall-audit.sh`, `opencode.yml`, `opencode-eval.yml`, `AGENTS.md`, `LAB.md`, and the evaluator/tester prompts, so its pins and mutant counts move in lockstep; review and QA confirmed the R38 matrix and prompt hashes on `6fb563a1`. Non-blocking observations: two secondary R38 successor pins are not covered structurally (functionally covered), the curator zero/leading-zero target fixtures are not individual cases, and the QA harness uses the production flags minus `-p`.
17. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
18. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 02:09Z tick caught a real window after the wall and the 03:05Z/03:21Z/04:12Z/07:00Z wakes followed. Keep watching under the #836 capacity decision; no new issue and no dispatch.
19. **Heartbeat watch:** the 16:28Z and 22:50Z recover-arm heartbeats were the independent wake source during the wall and both produced wall-intercepted runs. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
20. **Registry fluctuation:** 110/11, same as the prior samples; the pinned model and all three ladder rungs resolve, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
21. **Review findings F1-F4: CLOSED by the approval on `6fb563a1`.** F1 numeric-target validation before posting; F2 unknown/missing/non-string actions fail closed in both forward steps; F3 the R38 fixture matrix includes the auditor board post, curator maintainer-target post, curator trigger-issue post, trusted-empty branch, production-shell execution, and per-branch mutants; F4 the delegation ledger and skills note are in the PR body. Round-1 non-blocking items were also addressed.
22. **QA verdict on `6fb563a1`: PASS.** Report at 04:12:30Z: full R1-R38 audit 39/39, independent hostile harness 166/166, pre-fix controls reproduce the incident shape, static/pin checks and the changed workflows parse. No blocking finding.
23. **04:12Z fan-out:** the QA completion summoned about 25 `workflow_run` maintainer runs within 14 seconds; nearly all skipped at the job gate, three cancelled. The 07:00Z/07:11Z waves behaved the same. This is the duplicate-wake class already tracked on #742; no new issue, no board note.
24. **Sweep-verification note:** the owner-credential sweep merged #876 at 09:56:30Z as `8cdffff93` with the four commits rebased and the branch preserved; `merged_by` is `Userfrom1995` (owner credential), not the bot. The same merge shape applies to #879 once the quality approval binds.
25. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
26. **Wrapper-push class:** the 03:05:38Z public rejection on the #879 branch was the CLI wrapper's App-token push; the owner-credential step delivered `6fb563a1` immediately after. This is the documented expected noise on workflow-touching branches; verify the PAT push (branch ref or run log), admit it plainly, and do not route a post-mortem for it alone.
27. **#881's first review verdict is `fix`, not a stall.** The 07:11Z verdict names one blocking edge at `thunderline/player/player.css:266` (641-643px with classic scrollbars) plus a below-threshold delegation line; the repair is live on the same head. The review's measured clientWidth point is load-bearing: future stack breakpoints need scrollbar-aware verification.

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

- This run is the health-board audit wake: the decision list is empty; `comment.md` is the #70 board note; the event target is #70 itself, so no separate ping.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main `8cdffff93`; the #876/#849 lane is merged and closed, #879 is delivering #857 with review and QA approvals and a fresh quality draw, and the two new Curator PRs (#881/#883) are in their own gates. The provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Confirm the fresh quality draw `47621440349` returned a verdict on `6fb563a1`. On the approval handoff (`eval-verdict: approve-eval` plus `/oc maintainer`), the owner-credential sweep merges; verify the merge, the head binding, and that no newer finding landed after the marker. On a rejection, route the findings back to the lab lane on the same head. If it dies with no decision file, do not arm a third draw in the same window; record the starvation on #836/#742.
2. Watch #881's repair: a complete new head goes to review, then QA, then quality, then a rebase merge preserving `opencode/issue880-curate-thunderline-midwidth`; verify #880 closes on the merge and the 641-643px scrollbar edge is covered by the new verification.
3. Watch #883's review verdict: on approval the forward starts QA, then quality, then merge; verify #882 closes and `opencode/issue882-curate-netpulse-umbra` is preserved.
4. Watch #879 through the merge; it touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so repairs route lab and the owner-credential sweep owns the merge. Verify #857 closes and the branch `opencode/lab-857-forward-step-fail-closed` stays intact at `6fb563a1`.
5. When #857 merges and closes, dispatch `{"action":"lab","issue":856}`, then #860, #773, #774, #742 one at a time.
6. Verify this session's publish advances `maintainer/logs` past `21698c1fe` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T07:12Z by run 47621151085`.
7. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#857, #856, #860, #773, #774, #742) is serialized.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the fresh quality draw approve `6fb563a1` without a second wall death?
2. Does the #881 repair clear the 641-643px scrollbar edge and return a clean review?
3. Does the #883 review approve, and do both Curator PRs clear their QA and quality gates?
4. Does #857 close cleanly when #879 merges, with the branch preserved at `6fb563a1`?
5. Does the concurrent #883 maintainer session arm anything that duplicates the live lanes, and should the duplicate-wake dedupe move up the #742 priority list?
