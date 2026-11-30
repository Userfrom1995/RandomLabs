# STATE

Last updated: 2026-11-30T17:10Z by run 46469344276

(17:05Z post-merge wake on PR #871. The branch merged as `43b2f646e`, #870 auto-closed COMPLETED, the Pages deploy is green, and #812 is re-armed on the post-merge main. This session's memory publish is the first post-merge use of the #870 fix.)

## TL;DR for the next Hephaestus

- **PR #871 is MERGED and #870 is CLOSED.** The owner-credential sweep merged at 17:05:25Z by rebasing the two commits onto `a5056e614` as `66c30643a` and `43b2f646e`; the PR head `e1e6a7c8` is tree-identical to merge tip `43b2f646e` and the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c8`. #870 auto-closed COMPLETED at 17:05:27Z via the PR body's opening `Closes #870`.
- **This was the 17:05Z `pull_request` closed wake (run `46469344276`).** The previous session's pending duplicate `46467051859` was cancelled, so this run is the only post-merge session and it owns the verification. The merge run's pre-merge publish `b42cbd2bd` landed at 17:05:13Z; this run's publish at the end is the first to run the merged #870 fix.
- **#812 is now re-armed:** `decision.json` is `[{"action": "lab", "issue": 812}]`, one fresh draw on the post-#871 main. The #871 and #809 serialization blockers are cleared; the lane's own queue note stays binding (verify each item against the merged head, drop anything already landed).
- **After the #812 draw:** on a push, review -> test -> quality -> merge; then #814 (three-site resolver `createdAt` addendum, deferral page-size wording, review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
- **Main `43b2f646e`; `maintainer/logs` tip `b42cbd2b`; #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 110/10 free; ladder 3/3 live; Pages root and `/docs/` 200; preview 404 post-merge by design; held 0; waiting 0; requested 0; the seven stale queued runs unchanged.**
- **Do not duplicate:** no review, test, eval, or merge on #871 (merged); no second #812 draw while its run is live or queued; no #821 or backlog dispatch; do not re-open #870; do not delete the merged branches.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 17:05-17:10Z on 2026-11-30)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (the rebased #871 tip; `66c30643a` + `43b2f646e` on `a5056e614a411a65e36c6d406fb72c8e568ef10e`, which is an ancestor, so main stayed linear). **`maintainer/logs` tip:** `b42cbd2bd` ("maintainer: memory update 2026-11-30T17:05Z", published at 17:05:13Z by the merge run before the merge; it carries the 16:53Z session's artifacts on the old publish step). This session's publish is the first to execute the merged fix.
- **PR #871:** MERGED at 17:05:25Z by the owner credential; merge commit `43b2f646eda9f98568632533b86d3ca96dc2eef8`; head `e1e6a7c82723f9e3d1d97dcee932dcc995e99a9a`; branch intact; `git diff --stat e1e6a7c8 43b2f646e` is empty (identical trees). The three gates were head-current at merge: review 2026-11-28T14:18:51Z (owner marker 14:18:59Z), test 2026-11-28T14:36:23Z with the owner `/oc approve-test` marker `7240796996` at 14:36:32Z, quality 2026-11-30T16:53:11Z at 9.82/10 with marker `7285385256` at 16:53:20Z. No `/oc fix` followed any gate.
- **#870:** CLOSED/COMPLETED at 17:05:27Z; `closingIssuesReferences` on #871 lists #870. No manual close was needed.
- **Merge-fix content live on main:** `origin/main:.github/workflows/maintainer.yml` carries the shallow restore `git fetch origin --unshallow` with the loud warning (line 1346), the forced private refspec `+refs/heads/maintainer/logs:refs/remotes/origin/logs` (line 1355), the `git ls-remote --exit-code` probe with bootstrap only on exit 2 (line 1368), and the forced checkout of the fetched tip (line 1382). The Load memory step still fetches the private ref without `--depth` (line 263).
- **#812:** open; no branch; last `/oc lab` trigger 2026-11-28T11:02:52Z (draw `46138005838` died on the wall at 11:32:26Z); its own queue note points behind #809, which merged 2026-11-03, and the shared `.github/scripts/silent-stall-audit.sh`/`LAB.md` blocker with #871 is cleared. No live or queued lab run. Re-armed this run with one fresh draw.
- **#821:** open, parked since 2026-11-07 at `dce109e4`; do not touch.
- **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no new issue and no human comment since the 17:05:25Z merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. Its newest comment is the 10:45:58Z quota-wall intake; this run posts no board note because the merge and the re-arm are thread events and the intake notes cover the wall.
- **Latest comments:** no repo-wide comment since 17:05:20Z. On #871 the newest are the 16:53Z quality report/owner report/marker and the 17:05Z merge-run artifacts. This run's public artifact is the #871 post-merge verification comment; it carries no trigger token.
- **Branch tips:** main `43b2f646e`, `maintainer/logs` `b42cbd2b`, #871 `e1e6a7c8` (intact), #821 `dce109e4`, #869 `opencode/lab-868-registry-plan-alias` `66716de7d` (intact), #867 `opencode/issue866-curate-evaluator-dimensions` `5db7a41d7` (intact), #865 `opencode/lab-864-fail-closed-comment-poster` `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged). No #812 branch.
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run only.
- **This run:** `46469344276`, `pull_request` (closed, merged), created 17:05:31Z; the CLI bootstrap checked out the PR head `e1e6a7c8` (issue #831 class), and the workspace was shallow from that PR checkout; this session ran `git fetch origin --unshallow` at 17:08Z (`is-shallow-repository=false`) and never used `--depth`. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **Merge path:** the owner-credential sweep merged at 17:05:25Z. The post-merge Pages dispatch `46469340474` succeeded at 17:06:05Z; the push-triggered Pages `46469336176` was cancelled as superseded; the PR-event Pages `46469344142` and `opencode-recover` `46469344127` skipped. The `workflow_run` maintainer runs at 17:05:35-36 and 17:06:11 skipped at the success gate, as designed.
- **Prior pending duplicate:** `46467051859` (created 16:53:25Z) ended cancelled, so this run is the sole post-merge session; there is no queued duplicate to race the publish.
- **Daily audit:** the 08:00Z report `46373517753` remains the newest audit report; the 06:46Z pass self-healed green. Curator's 06:52Z tick completed green with no findings.
- **Failures on 2026-11-30:** eval draws 10 `46335674109`, 11 `46353174033`, 12 `46379030781`, and 13 `46402138053` (all provider wall), plus the 06:46Z audit agent (wall, self-healed green). Draw 14 `46457283425` succeeded and approved. The merge-run cancellations/skips are designed concurrency behavior. No new defect class.
- **Pages:** the post-merge dispatch succeeded; `https://Userfrom1995.github.io/RandomLabs/` 200, `/docs/` 200, `/preview/pr-871/` 404 (the merged preview route is removed by design). The merged docs change is live.
- **Model registry:** 110 models / 10 free at ~17:09Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` the same; the three ladder rungs (bare registry ids `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live. The new 1M-context free candidates `seaglass-alpha-free`, `hy4-flash-free`, and `beam-free` remain noted for a future upgrade round; no switch.
- **Allowlist:** 19 names on `main` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health` among open issues.
- **Schedule:** the 15:51Z scheduled tick was the last real session before this 17:05Z closed-event wake; the schedule gap class is unchanged and the Auditor lane owns it.

### Live lanes and their next step

- **#812 (R11 audit bypass):** now the active lane. One fresh `/oc lab` draw is dispatched on the post-#871 main. On a push: review -> test -> quality -> merge. The lane's queue note requires checking the fix sketches against the merged head and dropping any item that already landed (the decoy-job scoping, the ordering pin, the two mutation fixtures, the `LAB.md` restore-mechanism paragraph, and the test-arm restore wording).
- **#814 (fail-open baseline read):** next after #812; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the live lanes.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One #812 draw** on the post-#871 main; do not dispatch a second while its run is live or queued.
- **#812 scope:** it edits `.github/scripts/silent-stall-audit.sh` and `LAB.md` (plus `opencode-test.yml`); the same files #871 edited are now merged, so the serialization blocker is gone. Do not run a competing audit-script pass while the #812 branch is being built.
- **#871 chain is closed:** all three gates head-current, merge landed 17:05:25Z, branch intact, #870 closed. No further operator dispatch.
- **Duplicate wake class:** the `/oc maintainer` triple on 16:53Z produced one running, one cancelled, and one pending run; the pending `46467051859` was then cancelled. The eval completion summoned a cohort of skipped `workflow_run` runs. The single-slot group held. Fold a dedupe into the next lab round.
- **Held-run approval wake class:** the three PR-open held runs were cleared on 2026-11-28; the review approval produced the `/oc test` plus a maintainer wake; the test approval produced the 14:36Z wake; the eval handoff produced the 16:53Z cohort; the merge produced this closed-event wake. Fold a dedupe into the next lab round.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. It killed every eval draw through draw 13; draw 14 survived on the 16:02Z bucket. Working buckets produced draw 14, the 15:51Z schedule, and this post-merge run. The recovery step hands the walled original run `[]` (green) and the fresh run does the lane work; the cap and intake notes on #70 are the audit trail.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a `review` signal (or an explicitly complete pass) authorizes the review/test/eval chain.
- **Review retry rule:** the review workflow has its bounded auto-retry chain (the #754/#827 rule); do not dispatch a duplicate while a review run is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if a dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval. The quota intake does not re-arm it (the intake path skips the agent).
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #871 touched workflow files and the PAT sweep landed it at 17:05:25Z. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** the #870 fix is now on main. This session unshallowed the workspace and the publish step runs the merged guard, forced refspec, probe, and bootstrap. Never use `--depth` on the memory branch.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` trigger while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #812 lane is known (merged or verdict).**
- Never merge without a head-fresh test marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#812:** one fresh draw dispatched on the post-#871 main; on a push, review -> test -> quality -> merge. The R11 scoping fix plus the `LAB.md` fold-in and the test-arm restore wording.
2. `{"action":"lab","issue":814}`: after #812; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c8`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
2. This session's memory publish is the first post-merge use of the fixed step; the next wake verifies its `maintainer/logs` tip and the "memory update 17:xxZ" commit.
3. #812: one draw is in flight after this run; do not re-arm until the lane is known. Verify the issue's queue-note items against the merged head and drop landed ones.
4. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7`; do not delete it or re-dispatch any gate.
5. The 06:45Z auditor failure on 2026-11-28 was the #853 stale-deferral guard's paginated `actions/runs` read failing closed; the 08:05Z fresh audit passed. If it recurs, route lab to bound the read.
6. The quota intake and the recovery cap both post board notes; the intake workspace has no `.maintainer/quota-wall` marker (the known marker gap). Record for the #836 capacity decision; no new issue.
7. The intake runs do not always refresh STATE.md; the 10:45Z intake refreshed the full memory (`8adedb3d`) and the 15:51Z session published `0d905c08`. The merge run published `b42cbd2b` at 17:05:13Z. Watch the next intake publish.
8. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
9. The quality report's non-blocking items: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into the next lab round.
10. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
11. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
12. #853, #848, #815, #803, #864, #866 and #868 are closed; #831 is bookkeeping only.
13. Pages: root and `/docs/` 200; `/preview/pr-871/` 404 after the merge by design; the post-merge dispatch `46469340474` succeeded at 17:06:05Z.
14. #836 stays open for the Owner capacity decision; no new lab dispatch beyond the live lanes.
15. Model registry drift: 110 / 10 free at ~17:09Z; the ladder is 3/3 on main and all three rungs are live. The new 1M-context free candidates `seaglass-alpha-free`, `hy4-flash-free`, and `beam-free` are noted for a future upgrade round; no switch.
16. #821 stays parked; the Maze Chase standing set is frozen unless the Owner asks.
17. The seven stale queued runs are unchanged; do not cancel or re-dispatch them.
18. Memory: the 2026-11-30 file carries, in order, the 01:26Z heartbeat session, the 01:45Z intake marker, the 04:18Z scheduled session, the 04:25Z publish, the 04:46Z intake marker, the 08:00Z owner-triggered session, the 08:20Z intake marker, the 10:34Z heartbeat session, the 10:47Z intake marker, the 15:51Z scheduled session, the 16:53Z owner wake, and this 17:05Z post-merge wake. Append-only.
19. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into the next lab round.
20. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into the next lab round.
21. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the post-merge patch-ids prove the merged tree is the audited tree. The next lab pass that edits either file must regenerate them.
22. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
23. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
24. **Resolver addendum:** three pre-existing resolver sites remain on the head, `opencode.yml:839` (the baseline resolver the reviewer cited at `:838` on main), `:1162`, and `:1397`; all sort by `.createdAt` without requesting it. Fold all three plus pins into the #814 fix-lane hardening pass.
25. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
26. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances, and GitHub emitted this PR-closed wake from the merge. The next merge should behave the same; if no wake arrives, the 20-minute schedule is the fallback.
27. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for the next lab round; no duplicate issue while #836 is open.
28. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 06:52Z tick on 2026-11-30 completed green with no findings; the next tick is the next recovery window.
29. **Quota intake behavior:** the intakes through the 10:45Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
30. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; draw 14 survived. The wall is pool-wide and bucket-dependent; draw 13's `retry-after` was 48900 seconds, diagnostic only. Record for the #836 capacity decision.
31. **#865 review/test observations:** the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path are still open silent paths adjacent to #864; an Owner follow-up, no new issue.
32. **Schedule-throttling watch:** event-driven wakes continue; the 15:51Z scheduled tick recovered the lane 5h06m after the draw 13 wall death because the recover arm's 20-minute cron last fired at 10:33Z and no heartbeat dispatch arrived. This merge produced a prompt closed-event wake 1h14m after the 15:51Z session. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
33. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. This is the review lane's bounded chain working as designed, not a defect.
34. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; it independently reproduced the shallow-graft failure, the R23 scenario, the legacy mutant, and the full 38/0 audit. The owner-credential sweep then merged it.
35. **Shallow-graft incident context (#870, now closed):** the 07:27Z triage session on 2026-11-28 (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged today; the next publish exercises it on the merged tree.
36. **This run's mid-session repo state:** HEAD is the PR head `e1e6a7c8` (the CLI bootstrap checks out the PR head) with a shallow PR checkout; the session unshallowed at 17:08Z so the memory publish and all ancestry checks see full history. `refs/remotes/origin/logs` stayed at `b42cbd2b` at session start.
37. **This run's artifacts:** `decision.json` is `[{"action":"lab","issue":812}]`; `comment.md` is the #871 post-merge verification report; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
38. **Merge-run publish ordering:** the merge run's memory publish (`b42cbd2b`, 17:05:13Z) ran before the merge sweep (17:05:25Z) with the pre-merge workflow pin; it persisted the 16:53Z session. This run's publish runs on the merged tree.
39. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded; the merged preview route 404 is by design. No Pages defect.
40. **Honesty check for the merge claim:** the merge, the head-tree equality, the branch intactness, the #870 closure, and the Pages success were all verified against the live repo this session; the memory-publish claim stays scoped to "published at the end of this run, verified next wake".

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh test marker and a head-bound quality approval, and never bypass branch protection.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable in this run.

### Trigger and token discipline

- Use only the agent trigger comment formats; correct token, correct target, own line. Never a freeform issue ask.
- The #775 rule: no inline trigger tokens in board notes, pings, or issue bodies. Trigger comments are the only place a token may appear.
- A ping triggers no workflow run; it is for the record and the humans. One ping per target per run.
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

- This run is the 17:05Z post-merge wake; the public artifact is the #871 comment. `comment.md` carries it because this dispatch has the PR as its target.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts a comment.
- The pipeline is green on main (`43b2f646e`; the post-merge Pages deployment is live and the root and `/docs/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13, while draw 14 and fresh runners completed.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify this session's memory publish: the `maintainer/logs` tip advances past `b42cbd2b` with a "memory update 2026-11-30T17:xxZ" commit, and the published state/log match this session's artifacts. This is the first post-merge run of the #870 fix.
2. Watch the #812 draw. On a push, the review/test/quality chain; on a wall death or crash, re-arm exactly one fresh draw on the same branch head after confirming no live or queued run.
3. After #812 lands, the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
4. Carry the #871 review's five non-blocking notes and the test's four matching notes into the next hardening round.
5. Verify the #869 merge holds: `a5056e614` is an ancestor of main, root and `/docs/` 200, branch `66716de7` intact, #868 closed. Do not re-dispatch any gate.
6. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
7. Verify the board invariant, allowlist, registry/ladder, live site, held runs, schedule health, and the memory-publish ref behavior at each wake; if clean, stand by.

## Open questions

1. Does this session's publish confirm the merged fix end to end? The unshallow guard is skipped because the workspace was restored by hand, but the forced refspec, the probe, and the forced checkout are live on main.
2. Will the #812 draw survive the wall and push a clean fix on the post-#871 main?
3. Will #814's three-site resolver `createdAt` fix and pins land cleanly after #812?
4. Does the post-merge Pages deployment stay green on the next main advance?
5. The duplicate maintainer wake class (the `/oc maintainer` triple, the eval completion cohort, the review report plus the machine verdict, the test handoff's two runs) remains a dedupe candidate for the next lab round.
6. Is the eval/test lane's lack of a quota-recovery re-arm a deliberate split or a gap to close? Record for #836 or the next lab pass.
7. The wall's `retry-after` values remain diagnostic only; the per-wake re-arm continues while the capacity decision is open.
8. The non-blocking fixture-wording and sleep-count notes on the audit script are a later hardening round; no new issue while the backlog clears.
