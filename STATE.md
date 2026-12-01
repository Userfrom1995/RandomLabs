# STATE

Last updated: 2026-12-01T17:47Z by run 46705031573

(17:36Z review-verdict duplicate wake on #872. The round-7 review on head `53b4a6e1b` published changes requested at 17:35:57Z (route lab: the test job `if` is unpinned). Its signed handoff already posted `/oc lab` at 17:36:01Z, arming the round-8 infrastructure repair `46705041786`, so this session stood down with an empty decision list, posted a #872 acknowledgement, and refreshed STATE/log memory.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `53b4a6e1b8dbc405cf3ff076807ae9c50954f0c0` (the round-7 repair pushed at 15:58:51Z), branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, eight commits, 11 files (+2921/-70), MERGEABLE with `mergeStateStatus` UNSTABLE while the new-head checks are held. `main...head` is 8 ahead, 0 behind. Body starts `Closes #812.` and still ends with the stale self-referential `Closes #872`.
- **The round-8 repair is live.** Lab `46705041786` (created 17:36:05Z) entered its agent step at 17:36:08Z on `53b4a6e1b`; the head has not moved. Do not dispatch a duplicate lab, review, QA, quality, or merge while it runs.
- **The open finding:** the round-7 review returned changes requested. The new R22 verify-test step pin is sound, but the enclosing test job is not pinned: `jobs.test.if` at `opencode-test.yml:19`, plus `runs-on` and `timeout-minutes`, are only key-set checked by `check_arm_surface`. Setting the test job `if: false` makes the verify-test step unreachable and still passes the full audit at 38 passed, 0 failed. Fix: pin those three job scalars in `validate_test`, add `if: false`/runs-on/timeout mutants, and correct the stale body line and the round-7 note wording where the contract allows.
- **No gate approves the current head.** The round-4 review and QA approvals are stale on `8fb3a5bb0`; quality rejected `8fb3a5bb0`; reviews on `3c6b9444`, `b6d4cf221`, `604bfc288`, and `53b4a6e1b` all requested changes.
- **The round-7 review chain:** the first pass `46685668783` (15:59 to 16:44Z) ended without a verdict; the in-workflow auto-retry `46694804957` published changes requested at 17:35:57Z. The auto-retry worked; no Maintainer re-arm was needed.
- **Held runs:** two new-head runs are action_required (Pages `46685642799`, opencode-pr-trigger `46685642759`, both on `53b4a6e1b` at 15:59:00Z). This run's hardcoded approve-held-runs step clears them; the lab run also has an approve step.
- **Main `43b2f646e`; logs `a8295979c` ("memory update 2026-12-01T15:44Z", STATE stamp `2026-12-01T15:44Z by run 46680624278`); #821 `dce109e4` (parked); board `70`; allowlist 19 names (23 live, only the three non-repo-managed extras beyond the 20 repo-managed); models 109/10 free; ladder 3/3 live; setup rc 0; waiting/requested 0; the seven known stale queued runs unchanged.**
- **Do not duplicate:** no review/QA/quality/merge while the repair is live and the head has no fresh approval; no `fix`/`continue` on this protected-path PR; no duplicate lab; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 17:36-17:47Z on 2026-12-01)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:25Z). **`maintainer/logs` tip:** `a8295979c5be3b6c84e7151eb634901544e75ab3` ("maintainer: memory update 2026-12-01T15:44Z"), the 15:34Z session's publish; its STATE stamp is `2026-12-01T15:44Z by run 46680624278` and the 15:34Z log section is present. This session publishes the next memory update and bases its log entry on that tip.
- **PR #872:** OPEN, MERGEABLE, `mergeStateStatus` UNSTABLE (held checks), head `53b4a6e1b8dbc405cf3ff076807ae9c50954f0c0`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, eight commits, 11 files (+2921/-70): seven lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-review.yml`, `.github/workflows/opencode-test.yml`, `LAB.md`. The body starts `Closes #812.` and still ends with the self-referential `Closes #872`. Checks on the head: only GitGuardian SUCCESS; the PR-triggered Pages `46685642799` and opencode-pr-trigger `46685642759` are held (action_required).
- **Round-7 repair landed:** lab `46676621223` pushed `53b4a6e1b` at 15:58:51Z. It pinned the whole verify-test step mapping (exact key set, `id: verify-test`, `if: always()`, exact env map, privileged shell, normalized run SHA-256), added the `verify-if` and `verify-wrap` mutants, extended the decoy with a fake verify step inside a run scalar, and reported the full audit 38/0 plus a full-audit negative proof (`FAIL R22`). Its sign-off posted `/oc review` at 15:59:03Z.
- **Round-7 review chain:** first pass `46685668783` (created 15:59:08Z) ran about 45 minutes and ended SUCCESS at 16:44:22Z without publishing a verdict, so the workflow auto-posted `/oc review (auto-retry 1)` at 16:44:15Z. Auto-retry `46694804957` completed 17:36:07Z and published at 17:35:57Z: changes requested, route lab. Verified good: the round-7 step pin, the recomputed normalized run hash `17cbad2e...`, the step-level mutants, the decoy inert under the structural parse, the exact 15-step sequence, both changed workflows parse (PyYAML and strict duplicate-key), `bash -n` clean, zero em dashes, no secrets, branch ancestry. **Blocking B1:** the test job is unpinned. `validate_test` delegates to `check_arm_surface`, which pins `TEST_JOB_KEYS` but never compares the job `if` (nor `runs-on` or `timeout-minutes`). With `if: false` on `jobs.test`, the verify-test step is unreachable and the full audit still reports 38 passed, 0 failed (reproduced on a disposable copy). **Non-blocking:** the stale trailing `Closes #872`, and the round-7 note's "changed, added, skipped, or unreachable step" wording is broader than the pin (comment and blank lines are intentionally inert).
- **Round-8 repair live:** the review's forward `/oc lab` at 17:36:01Z created lab `46705041786` at 17:36:05Z; its agent step has been running since 17:36:08Z. Scope: pin the test job `if`, `runs-on`, and `timeout-minutes` in `validate_test`, add the corresponding mutants, and correct the body/note items where the contract allows.
- **#872 comments (newest):** 17:35:49Z bot review summary, 17:35:57Z owner-signed review verdict (changes requested), 17:36:01Z `/oc lab`; this session posts the acknowledgement.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`, MERGEABLE; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No new issue since 2026-11-30T17:05Z; no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts no board note.
- **Branch tips:** main `43b2f646e`, logs `a8295979c`, #872 `53b4a6e1b` (intact), #821 `dce109e4`, #871 `e1e6a7c82` (intact), #869 `66716de7d` (intact), #867 `5db7a41d7` (intact), #865 `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (all verified this session).
- **Held (action_required):** 2, the new-head Pages `46685642799` and opencode-pr-trigger `46685642759` (created 15:59:00Z on `53b4a6e1b`); the Maintainer's hardcoded approve step clears them this run, and the lab run also carries an approve step. The older 14:25 held pair cleared earlier. **Waiting:** 0. **Requested:** 0. **Queued:** the seven known stale runs unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **Pending:** maintainer `46705042074` (the `/oc lab` comment-burst run; it shares `maintainer-872` and will evaluate its gate after this session). **In progress:** this run `46705031573` and the round-8 repair `46705041786`.
- **This run:** `46705031573`, `issue_comment` on #872 created 17:36:02Z (the review-verdict comment wake); workspace HEAD is main `43b2f646e`; `git status --porcelain` clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **The repair chain:** the round-7 repair `46676621223` completed and pushed `53b4a6e1b`; the review auto-retry returned changes requested, and the verdict forward armed the round-8 repair `46705041786`. If that run walls, one bounded fresh recovery applies; a second wall death parks the lane until the next bucket window.
- **No live or queued QA or eval run.** The last completed quality draw remains the 07:51:56Z `fix` on the stale `8fb3a5bb0`; nothing approves the current head.
- **The 17:36Z comment burst:** the signed verdict and the `/oc lab` forward woke the Maintainer twice; this run is the verdict wake and the pending `46705042074` is the other. The usual fan-out cohort (test, review, eval, per-OS, curate, ideate, opencode, recover, lab) skipped or was cancelled by the single-slot concurrency, as designed; only the Lab Engineer arm is live.
- **Failures in the recent window:** the round-7 review first pass ended SUCCESS without a verdict (the auto-retry chain recovered it); there are no failed or timed-out workflow runs in the recent list. The cancelled entries are the expected Maintainer concurrency supersessions.
- **Memory publish:** the 15:34Z session's publish landed as `a8295979c` at about 15:44Z with the 15:44Z STATE stamp and the 15:34Z log section. This session's publish is verified next wake.
- **Daily audit / curator:** the scheduled audit `46672078356` completed SUCCESS 15:33:08Z and posted its report; the newest completed real curator tick remains `46552804413` (2026-12-01T01:22:23Z, success 01:39:24Z).
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. Production remains on main `43b2f646e`; the new-head PR-triggered Pages run is held for approval and deploys only as a preview build.
- **Model registry:** 109 models / 10 free at about 17:41Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` is the same; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are present in the live registry.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health`.
- **Schedule and heartbeat:** the maintainer schedule last ran `46591475555` at 2026-12-01T06:34:17Z; the recover schedule last ran `46644143263` at 2026-12-01T12:14:22Z (success). This run is an event wake, not a schedule tick. The cron-throttle class stays with the Auditor and #836.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-7 review returned changes requested on `53b4a6e1b` and the round-8 repair is live. Next: the repair push, a fresh review on the new head, then QA, then the quality gate, then the owner-credential merge. If the review returns changes requested again, the verdict forward arms the next repair (one bounded fresh recovery if that run walls).
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard (the `Closes #872` re-append) and the `gh pr edit` spelling-scan hardening.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond gate forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No trigger this run.** The review verdict's forward already armed the round-8 repair on the current head; every other lane is ahead of its gate. Empty decision list is correct; do not invent work.
- **No review, test, eval, or merge now.** The current head has no fresh approval; lab `46705041786` is the live repair, and the fresh review/QA/quality follow it.
- **No `fix`/`continue` ever on this PR.** It touches `.github/workflows/**`, `.github/scripts/**`, and `LAB.md`; the app token cannot push workflow files. All repairs route lab.
- **Lab retry rule:** the round-7 verdict's forward armed lab `46705041786` at 17:36:05Z; it is live. If that run walls, one bounded fresh recovery applies; a second wall death parks the lane until the next bucket window. A second failure with proof is the only path to the emergency contract, and only if production is fully halted. It is not halted.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. The round-7 first pass died without a verdict and auto-retry 1 published; a Maintainer re-arm is due only if the retry chain is exhausted or a job-level loss skips it, and only when no review is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall or crash death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while the review or QA is live.
- **Duplicate-wake class:** the signed verdict, the approval marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, and now the plain signed verdict comment all wake the Maintainer more than once per event; this 17:36Z wake is that class. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. The 13:22Z repair survived 63 minutes; the post-round-6 review survived 48 minutes; the round-7 review first pass survived 45 minutes without a verdict; the round-8 repair is on the model now. The one fresh-run recovery is the designed response; `retry-after` is never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. `53b4a6e1b` is the head under repair; the round-8 repair will sign off with `/oc review` before any fresh review is due.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** lab `46705041786` is the live round-8 repair on `53b4a6e1b`; on its push a fresh review, then QA, quality, and the owner-credential merge. If that repair walls, one bounded fresh recovery, then wait for the next bucket window. If the fresh review returns changes requested, its forward arms the next repair.
2. `{"action":"lab","issue":814}`: after #872; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard and the `gh pr edit` spelling-scan hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `53b4a6e1b`; the round-8 repair is live. Do not merge before a head-fresh review approval, a head-fresh QA marker, and a head-bound quality approval; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The PR body starts with `Closes #812.` and still ends with `Closes #872`; the trigger-issue linkage guard in `lab.yml` re-appends it when the body omits `#872`, so a body-only removal will not stick until #742 lands or the body mentions `#872` outside a closing keyword. Both the round-7 review and this session classify it non-blocking; the round-8 repair should correct it where the contract allows.
4. The round-8 live repair scope: pin `jobs.test.if`, `runs-on`, and `timeout-minutes` in `validate_test` (exact scalars), add the `if: false`, changed-runs-on, and timeout:1 mutants, and re-run the full R1-R37 audit with exact counts. Correct the round-7 note wording and the stale body line while addressing B1.
5. Review/QA/quality wall watch: the 18:06Z review loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes; the 01:58Z QA approved in 18 minutes; quality draw 1 walled at 02:58Z after 35 minutes; draw 2 ran 64 minutes and returned `fix` at 07:51:56Z; the 08:04Z repair run completed in 34 minutes; the 08:38Z review used auto-retry 1 and returned changes requested at 11:25:32Z; the 11:25Z lab forward walled at 11:25:55Z and the 11:38Z fresh recovery succeeded at 12:08:35Z; the 13:22Z repair completed in 63 minutes at 14:25:30Z; the post-round-6 review completed in 48 minutes at 15:14:03Z; the 15:14Z round-7 repair completed and pushed at 15:58:51Z; the round-7 review first pass ended without a verdict at 16:44:22Z and auto-retry 1 published changes requested at 17:35:57Z; the round-8 repair is live. This session dispatched nothing.
6. The duplicate-wake class now includes the signed verdict comment, the approval marker, the forward, the maintainer's own comment, the `/oc maintainer` handoff, the scheduled audit's `/oc maintainer` forward, and the plain signed verdict comment; the pending `46705042074` is the second half of this burst. Fold a dedupe into a future lab round (watch item).
7. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
8. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
9. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
10. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
11. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
12. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
13. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
14. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
15. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
16. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repairs regenerate the R30 lane-guard body pin and the R11 run-scalar SHA; verify the merged audit's pins match the merged workflow on the next lab pass.
18. No `emergency.json`: the maintainer workflow is alive, production is serving, and the repair is live. Do not use the revival contract for a failed gate or a wall death.
19. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
20. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-12-01T01:22Z curator tick completed green with no findings; the next tick is the next recovery window.
23. **Quota intake behavior:** the 11:26Z intake stood down, posted the board note, and chained no fresh draw; its recovery step is a no-op after a stand-down (known gap). The 11:33Z session's manual fresh-run recovery succeeded. Record for the #836 capacity decision; no new issue.
24. **Wall-duration variance:** draw 9 walled after about 35 seconds, draws 10-13 after 5-20 minutes; draw 14 survived. The 02:23Z quality draw walled after about 35 minutes; the 06:47Z draw survived 64 minutes; the 11:25Z lab forward walled after about 17 seconds; the 11:38Z repair survived 30 minutes; the 13:22Z repair survived 63 minutes; the round-7 review first pass survived 45 minutes. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
25. **Schedule-throttling watch:** the maintainer schedule gap was about 14h43m (2026-11-30T15:51Z to 2026-12-01T06:34Z), and the recover schedule last ran 2026-12-01T12:14:22Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
26. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1 and published; the 08:38Z round-5 review also used auto-retry 1 and published; the round-7 first pass ended without a verdict and auto-retry 1 published changes requested at 17:35:57Z.
27. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
28. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
29. **Round-7 review detail:** auto-retry `46694804957` completed SUCCESS at 17:36:07Z; verdict changes requested, action `lab`, B1 test-job reachability plus the body self-reference and note wording. Its forward posted `/oc lab` at 17:36:01Z; lab `46705041786` is live on `53b4a6e1b`.
30. **This run's mid-session repo state:** HEAD is main `43b2f646e` (no PR-head checkout this time; the memory/notification bundle is materialized from the logs branch); `git status --porcelain` clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
31. **This run's artifacts:** `decision.json` is `[]`; `comment.md` is the #872 verdict acknowledgement; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
32. **Expected wrapper-push noise on #872:** the earlier app-token rejections on the workflow files were the documented expected block; the owner-credential push landed each head, including `53b4a6e1b`. No post-mortem for it alone.
33. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
34. **Preview deployment verified:** `/preview/pr-872/` returns 200; the newest successful production deploy remains `46679430154` at 15:28:12Z.
35. **Curator correction:** the 2026-12-01T01:22:23Z tick `46552804413` completed green at 01:39:24Z with no findings; today's curator entries after that are skip fan-outs.
36. **Held-run record:** the 14:25 held pair cleared; the new 15:59 held pair (Pages `46685642799`, opencode-pr-trigger `46685642759`) is cleared by this run's approve step and the lab run's approve step. Record the positive result; no #856/#860 finding from this push.
37. **Honesty check:** the head/branch/mergeability/checks, the live repair and its running agent step, the review verdict, the memory tip and stamp, the branch tips, the site 200s, the allowlist/setup facts, the held/queued runs, and the registry/ladder were all verified against the live repo this session. The round-8 repair outcome is not claimed; the next wake verifies it.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh QA marker and a head-bound quality approval, and never bypass branch protection.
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

- This run is the review-verdict duplicate wake on #872; the public artifact is the verdict acknowledgement, and the decision list is empty because the repair is already live.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 verdict acknowledgement.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the 11:25Z lab forward died after about 17 seconds, the 11:38Z repair survived 30 minutes, the 13:22Z repair survived 63 minutes, the post-round-6 review survived 48 minutes, and the round-8 repair reached the model on this runner.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch lab `46705041786` on #872 `53b4a6e1b` for the round-8 repair. On its push, the hardcoded forward arms the fresh review; if that run walls, one bounded fresh recovery, then wait for the next schedule/heartbeat bucket window. If the review dies without a verdict after its retry chain, re-arm exactly one review on the same head after confirming no live or queued review.
2. On the fresh review approval, dispatch QA (`test`) on the new head. On changes requested, the verdict forward arms the next repair. After a head-fresh QA approval, dispatch the quality gate (`eval`) on the same head. On `approve-eval`, the owner-credential sweep merges the workflow-touching PR; verify the merge conclusion, the main advance (past `43b2f646e`), the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
3. If a quality draw dies on the wall or crashes without a verdict, re-arm exactly one fresh draw on the same head after confirming no live or queued draw; never chain same-IP retries beyond that.
4. Verify this session's memory publish advances `maintainer/logs` past `a8295979c` with a "memory update 2026-12-01T17:5xZ" commit, a STATE stamp `2026-12-01T17:47Z by run 46705031573`, and this 17:36Z log section.
5. Carry the round-8 repair scope: pin the test job `if`, `runs-on`, and `timeout-minutes` in `validate_test`, add the `if: false`/runs-on/timeout mutants, correct the stale body line and the round-7 note wording, and re-run the full R1-R37 audit with exact counts.
6. Confirm the two new-head held runs clear, the pending maintainer `46705042074` stands down cleanly, and the lab approve step does not conflict.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
8. Verify the board invariant, allowlist, registry/ladder, live site, held/queued runs, and schedule/heartbeat health at each wake; if clean, stand by.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, and the repair is live. Do not use the revival contract for a failed gate or a wall death.

## Open questions

1. Will the round-8 repair close the test-job reachability class, or will the next review find another enclosing-surface gap?
2. Will the fresh review approve the repaired head, and will QA and quality follow without another repair round?
3. Will the owner-credential sweep merge #872 cleanly on the first attempt after a fresh quality approval?
4. Will #812 auto-close through the `Closes #812` linkage on merge?
5. Will the review verdict comment plus the `/oc lab` forward keep double-waking the Maintainer, and should a future lab round dedupe it?
6. Will the trigger-issue linkage guard keep re-appending `Closes #872` until #742 lands, and should the lab work around it in the body?
7. Will the pending maintainer `46705042074` stand down cleanly without a duplicate dispatch?
