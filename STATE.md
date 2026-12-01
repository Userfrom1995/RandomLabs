# STATE

Last updated: 2026-12-01T11:34Z by run 46636310272

(11:25Z round-5 review verdict wake. The review on `3c6b9444` returned changes requested: the new R11 step allowlist still exempts the agent step, whose `env` and `prompt` are unpinned, so a pre-gate write can survive a crash and reach the owner-PAT push. The review's hardcoded `/oc lab` forward armed lab run `46636314187`, which hit the provider daily free-usage wall at 11:25:55Z before doing any work and failed closed with no decision. The failure-triggered maintainer `46636467371` stood down via the quota intake and posted the 11:26:59Z board note. This run dispatches exactly one fresh infrastructure repair on the unchanged head as the bounded one-attempt recovery.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `3c6b9444200e7a787e0e70717797b7052a776d6c` ("lab: pin the lab pre-gate step allowlist and gate the tester decision on lane-guard success (issue #812)", committed 08:37:28Z), branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, five commits, eight files (+2173/-62), MERGEABLE/CLEAN, merge-base with main `43b2f646e`. Checks: trigger/comment/GitGuardian pass, deploy skipped; 0 submitted review objects.
- **The round-5 review is changes requested (11:25:32Z).** It confirmed the round-5 repair closes the quality gate's Configure-write + Clear-skip shape and the lane-guard crash gate, and the full R1-R37 audit is 38/0 on the real head. **Blocking B1:** the new R11 allowlist deliberately exempts the agent step, and its `env` and `prompt` are not pinned; a `BASH_ENV` helper or a prompt line can write the decision before the agent runs, and a crash then leaves it for the presence-only gate/push. Required: exact agent `env` map, exact `with` key set, a prompt SHA-256 pin, and mutants for both vectors.
- **The first forward repair died on the wall.** Lab run `46636314187` (created 11:25:38Z, job 11:25:39Z, agent step 11:25:49Z) hit `FreeUsageLimitError` at 11:25:55Z (`retry-after` 46732, diagnostic only) and failed closed at 11:26:27Z with no decision. No push, no head move, no stray branch. The failure-triggered maintainer `46636467371` was stood down by the quota intake, posted the 11:26:59Z board note, and published the marker-only memory `97e1bcdd6` at 11:27Z.
- **This session's decision is exactly one `lab` on #872.** No lab run is live or queued; the `/oc lab` forward was consumed by the wall death; this is the one bounded fresh-run recovery attempt on the unchanged head. If it also walls, the lane parks until the next schedule or heartbeat wake and the capacity class stays with #836. No duplicate review/test/eval/merge, no `fix`/`continue` (protected paths), no backlog jump.
- **Next wake:** the fresh repair. On a push, verify the new head and the review handoff; on another wall death, do not chain a second recovery, record it, and wait for a later bucket window. Then the fresh review, QA, quality, and the owner-credential merge. #812 closes on that merge.
- **Main `43b2f646e`; logs `97e1bcdd6` ("memory update 2026-12-01T11:27Z", marker-only quota-intake append; the branch STATE is still the 08:47Z one); #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 109/10 free; ladder 3/3 live; setup rc 0; held/waiting/requested/action_required 0; queued the seven stale runs unchanged.**
- **Do not duplicate:** no review, test, eval, or merge while the head has no approval; no `fix`/`continue` on this protected-path PR; no second lab recovery if this one walls; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 11:27-11:33Z on 2026-12-01)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:25Z). **`maintainer/logs` tip:** `97e1bcdd6b504693b8b664aa28b9f946dcf68b7c` ("maintainer: memory update 2026-12-01T11:27Z"), the quota intake's marker-only append (`<!-- run: 46636467371 -->`); the branch STATE is still the 08:47Z one and the 08:38Z log section is present. This session publishes the next memory update.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `3c6b9444200e7a787e0e70717797b7052a776d6c`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, five commits, eight files (+2173/-62): the four lab-engineer decision notes (73/73/70/77 lines), `.github/scripts/silent-stall-audit.sh` (+1421/-51), `.github/workflows/opencode-review.yml` (+57/-1), `.github/workflows/opencode-test.yml` (+375/-6), `LAB.md` (+27/-4). Rollup: trigger pass, comment pass, GitGuardian pass, deploy skipping; 0 submitted review objects; 0 inline review comments. The body starts `Closes #812.` and still ends with the stale self-reference `Closes #872` (minor, #742 watch).
- **Gates on #872:** round-4 review APPROVED 01:58:29Z and infrastructure QA approved 02:17:11Z, both on the old head `8fb3a5bb0`; the quality gate REJECTED `8fb3a5bb0` at 07:51:56Z (score 9.4). The round-5 repair `3c6b9444` landed at 08:38Z; the round-5 review is **changes requested** at 11:25:32Z (verdict run `46614151470`, success 11:25:38Z after auto-retry 1; original `46608771698` from 08:38:20Z). No QA or quality run on `3c6b9444`.
- **Round-5 review findings:** blocking B1 (agent step `env`/`with`/prompt unpinned; `BASH_ENV` and prompt-append vectors). Non-blocking: pin the `verify-test` `rm`/`exit 1` lines exactly; gate the evidence/publish path on lane-guard success; remove the trailing `Closes #872`; reword the "head-bound marker" claim; pin R22's exact message; consider pinning the lab `on`/job `if`/`permissions`/`runs-on`/`timeout-minutes` values. The review verified the full audit at 38/0 on the real head and confirmed the previous shapes are closed.
- **First forward repair (wall death):** lab run `46636314187`, created 11:25:38Z, job 11:25:39Z, agent step 11:25:49Z; `FreeUsageLimitError` at 11:25:55Z on the pinned free model; the step aborted, the verify step failed at 11:26:27Z with no decision file, and the run concluded failure. No commit, no push, no branch change. The expected one-fresh-run recovery is this session's `lab` dispatch.
- **Failure-triggered maintainer `46636467371`:** created 11:26:36Z, quota intake stood the run down (agent skipped), posted the quota-wall note on #70 at 11:26:59Z, and published `97e1bcdd6` at 11:27Z. It dispatched no recovery (the bounded recovery step is a no-op after an intake stand-down).
- **#872 comments (newest):** 09:12:19Z `/oc review (auto-retry 1)`, 11:25:25Z bot review summary, 11:25:32Z full changes-requested verdict, 11:25:35Z owner `/oc lab`, 11:26:59Z quota-wall note on #70 (not on #872). No newer PR comment.
- **#812:** open; updated 2026-12-01T00:46:03Z; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e44`, MERGEABLE; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no new issue since 2026-11-30T17:05Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. Newest board comment is the 11:26:59Z quota-wall intake note for lab run `46636314187`; before it the 02:59:21Z quota note, the 2026-11-30T23:40:31Z heartbeat marker, the 10:45:58Z quota note, the 10:34:14Z heartbeat marker, and the 08:00:04Z daily audit report. This run posts no board note: the intake already covered the wall.
- **Branch tips:** main `43b2f646e`, logs `97e1bcdd6`, #872 `3c6b9444` (intact), #821 `dce109e4`, #871 `e1e6a7c8` (intact), #869 `66716de7d` (intact), #867 `5db7a41d7` (intact), #865 `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged; all re-verified with `git ls-remote` this run).
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Action required:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **Pending:** maintainer `46636313823` (created 11:25:38Z by the `/oc lab` comment; its job gate will skip). **In progress:** this run `46636310272` only.
- **This run:** `46636310272`, `issue_comment` (the plain changes-requested verdict comment at 11:25:32Z), created 11:25:37Z; workspace HEAD is the PR head `3c6b9444` (the CLI bootstrap checkout, issue #831 class); `git status --porcelain` clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **The review chain:** original `46608771698` started 08:38:20Z; the review workflow posted `/oc review (auto-retry 1)` at 09:12:19Z and run `46614151470` (created 09:12:23Z) carried the verdict, completing 11:25:38Z. The changes-requested verdict was published at 11:25:32Z, and its hardcoded forward posted `/oc lab` at 11:25:35Z.
- **The wall death:** lab `46636314187` failed 11:26:27Z on `FreeUsageLimitError`; the agent step never reached the model. No push and no head move.
- **The intake:** maintainer `46636467371` (workflow_run) stood down at quota intake, posted the board note, and published the marker-only memory. It did not re-arm the lab lane.
- **No live or queued review, test, eval, or lab run.** The pending maintainer `46636313823` is the `/oc lab` fan-out and will skip.
- **Failures in the last 100 runs:** only lab `46636314187` (provider wall). The last known gate failures remain the 2026-12-01T02:58Z quality draw 1 wall and the earlier provider-wall deaths; all recovered.
- **Memory publish:** the quota intake's `97e1bcdd6` at 11:27Z is the current tip; the 08:47Z session's publish `d220e3e30` preceded it, and `8d9de2f2` was the 08:04Z publish. This session's publish is verified next wake.
- **Daily audit / curator:** the newest real audit remains the 2026-11-30T08:00:04Z `46373517753`; the newest real curator tick remains `46552804413` (2026-12-01T01:22:23Z, success 01:39:24Z). Today's later entries for both are skip fan-outs.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. The production deploy remains `46517221120` on main `43b2f646e`; the newest preview refresh is the 08:39Z Pages run.
- **Model registry:** 109 models / 10 free at ~11:31Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` the same; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health`.
- **Schedule and heartbeat:** the maintainer schedule last ran `46591475555` at 2026-12-01T06:34:17Z; the recover schedule last ran `46538611773` at 2026-11-30T23:39:55Z. This run is an event wake, not a schedule tick. The cron-throttle class stays with the Auditor and #836.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-5 review is changes requested; this session arms one fresh repair on `3c6b9444`. Next: the repair push (agent env/with/prompt pins plus the review's non-blocking items), a fresh review on the new head, then QA, quality, and the owner-credential merge. If the repair also walls, park the lane until the next schedule/heartbeat window; do not chain a second recovery.
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard and the `gh pr edit` spelling-scan hardening.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond the one recovery attempt in this run.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One fresh lab recovery now.** The review forward's lab run is dead; no lab run is live or queued. This run posts exactly one `/oc lab` on #872. If it walls, stop: the one-attempt cap is spent, and the next schedule or heartbeat re-arms later. Do not post a second recovery from the same window.
- **No review, test, eval, or merge now.** There is no approval on `3c6b9444`; the round-5 verdict is changes requested. Every gate must run fresh after the repair head.
- **No `fix`/`continue` ever on this PR.** It touches `.github/workflows/**`, `.github/scripts/**`, and `LAB.md`; the app token cannot push workflow files. All repairs route lab.
- **Lab retry rule:** the first forward run died on the wall before doing work; this run is the one allowed fresh-run recovery. A second wall death parks the lane; a second failure with proof is the only path to the emergency contract, and only if production is fully halted. It is not halted.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. The round-5 chain used auto-retry 1. A Maintainer re-arm is due only if a future review run dies without a verdict or a job-level loss skips the chain, and only when no review is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall or crash death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while the review or QA is live.
- **Duplicate-wake class:** the signed verdict, the approval marker, the `/oc maintainer` forward, and the plain verdict comment wake the Maintainer more than once per verdict; the repair push adds the `/oc review` + `/oc maintainer` pair. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. The lab forward died at 11:25:55Z (`retry-after` 46732, diagnostic only); this maintainer runner reached the model. The one fresh-run recovery is the designed response; `retry-after` is never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. The round-5 repair signed off with `/oc review`, so `3c6b9444` is the complete head under review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the one fresh repair recovery is this run's `lab`; then the fresh review, QA, quality, and the owner-credential merge. If the repair walls again, wait for the next schedule/heartbeat bucket window.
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

1. #872 is open at `3c6b9444`; the round-5 review returned changes requested and the one fresh repair recovery is armed by this run. Do not merge before a head-fresh review approval, a head-fresh QA marker, and a head-bound quality approval; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The PR body starts with `Closes #812.` and includes the R32/#813 scope section; the trailing `Closes #872` self-reference remains a minor watch item for #742. The review asked for its removal on the next body edit; round 5 did not remove it.
4. The review's blocking B1 is the agent-step envelope: pin the exact `env` map, the exact `with` key set, and the prompt SHA-256; add mutants 19 (BASH_ENV helper) and 20 (prompt early-write line). The non-blocking items are the `verify-test` rm/exit pins, the evidence/publish lane-guard gate, the trailing linkage line, the head-bound wording, the R22 exact message, and the lab `on`/job surface values.
5. Review/QA/quality wall watch: the 18:06Z review loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes; the 01:58Z QA approved in 18 minutes; quality draw 1 walled at 02:58Z after 35 minutes; draw 2 ran 64 minutes and returned `fix` at 07:51:56Z; the 08:04Z repair run completed in 34 minutes; the 08:38Z review used auto-retry 1 and returned changes requested at 11:25:32Z; the 11:25Z lab forward walled at 11:25:55Z. This run is the one-attempt recovery.
6. The duplicate-wake class now includes the signed verdict comment, the approval marker, the forward, and the plain verdict comment; fold a dedupe into a future lab round (watch item).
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
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repair regenerates the R30 lane-guard body pin and the R11 run-scalar SHA; verify the merged audit's pins match the merged workflow on the next lab pass.
18. No `emergency.json`: the maintainer workflow is alive, production is serving, and the wall death does not meet the revival contract. Do not use the revival contract for a wall death or a failed gate.
19. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
20. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-12-01T01:22Z curator tick completed green with no findings; the next tick is the next recovery window.
23. **Quota intake behavior:** the 11:26Z intake stood down, posted the board note, and chained no fresh draw; its recovery step is a no-op after a stand-down (known gap). This session is the manual fresh-run recovery for the lab lane. Record for the #836 capacity decision; no new issue.
24. **Wall-duration variance:** draw 9 walled after about 35 seconds, draws 10-13 after 5-20 minutes; draw 14 survived. The 02:23Z quality draw walled after about 35 minutes; the 06:47Z draw survived 64 minutes; the 11:25Z lab forward walled after about 17 seconds. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
25. **Schedule-throttling watch:** the maintainer schedule gap was ~14h43m (2026-11-30T15:51Z to 2026-12-01T06:34Z), and the recover schedule last ran 2026-11-30T23:39:55Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
26. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1 and published; the 08:38Z round-5 review also used auto-retry 1 and published the changes-requested verdict at 11:25:32Z.
27. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
28. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
29. **This run's mid-session repo state:** HEAD is `3c6b9444` (the CLI bootstrap checkout of the PR head; the memory/notification bundle is materialized from the logs branch); `git status --porcelain` clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
30. **This run's artifacts:** `decision.json` is one `lab` on #872; `comment.md` is the #872 verdict/wall/fresh-recovery acknowledgement; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
31. **Expected wrapper-push noise on #872:** the 08:38:03Z app-token rejection on the workflow files was the documented expected block; the owner-credential push landed `3c6b9444`. No post-mortem for it alone.
32. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
33. **Preview deployment verified:** `/preview/pr-872/` returns 200 on the current head.
34. **Curator correction:** the 2026-12-01T01:22:23Z tick `46552804413` completed green at 01:39:24Z with no findings; today's curator entries after that are skip fan-outs.
35. **Round-5 repair detail:** `46603700374` (created 08:04:39Z) completed SUCCESS at 08:38:21Z; the commit `3c6b9444` (322-line diff: audit +205/-5, `opencode-test.yml` +11/-0, `LAB.md` +13/-6, one note +3/-2, the new quality-round-4 note +77) landed via the owner-credential push; the hardcoded `/oc review` is `7305581865` and the `/oc maintainer` forward is `7305584203`.
36. **Round-5 review chain detail:** original `46608771698` (08:38:20Z) posted the 09:12:19Z auto-retry comment; `46614151470` (09:12:23Z) carried the verdict and completed 11:25:38Z; the verdict is changes requested at 11:25:32Z; the `/oc lab` forward is at 11:25:35Z.
37. **Honesty check:** the review verdict, the lab wall failure and its 11:26:27Z fail-closed, the intake stand-down and 11:26:59Z board note, the PR head/branch/mergeability/checks, the memory tip, the branch tips, the site 200s, the allowlist/setup facts, and the registry/ladder were all verified against the live repo this session. The fresh repair run is not claimed; the next wake verifies it.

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

- This run is the round-5 review-verdict wake on #872; the public artifact is the #872 verdict/wall/fresh-recovery acknowledgement, and the decision is one `lab` on #872.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 verdict/wall/fresh-recovery acknowledgement.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab forward at 11:25:55Z while this maintainer runner reached the model, so the one fresh-run recovery is armed now.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh lab run this session's `/oc lab` arms on #872 `3c6b9444`. On a push, verify the new head, the review handoff, and that the review findings (agent env/with/prompt pins plus the non-blocking items) are addressed. On another wall death, do NOT chain a second recovery: record the draw, wait for the next schedule or heartbeat bucket window, and keep #836 as the capacity owner. On a crash without a push, the one-attempt cap is spent; wait for a later window rather than re-dispatching immediately.
2. After a head-fresh review approval, dispatch QA (`test`) on the same head. After a head-fresh QA approval, dispatch the quality gate (`eval`) on the same head. On `approve-eval`, the owner-credential sweep merges the workflow-touching PR; verify the merge conclusion, the main advance (past `43b2f646e`), the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
3. If a quality draw dies on the wall or crashes without a verdict, re-arm exactly one fresh draw on the same head after confirming no live or queued draw; never chain same-IP retries beyond that.
4. Verify this session's memory publish advances `maintainer/logs` past `97e1bcdd6` with a "memory update 2026-12-01T11:3xZ" commit, a STATE stamp `2026-12-01T11:34Z by run 46636310272`, and the 11:33Z log section.
5. Carry the still-open non-blocking items: the trailing `Closes #872`, the `gh pr edit` spelling-scan coverage, the review-arm manifest restore with no consumer, and the review's R22/mode/LAB.md wording items. Do not re-raise the fixed items.
6. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
7. Verify the board invariant, allowlist, registry/ladder, live site, held/queued runs, and schedule/heartbeat health at each wake; if clean, stand by.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, and the wall death does not meet the revival contract. Do not use the revival contract for a wall death or a failed gate.

## Open questions

1. Will the one fresh repair recovery get a working egress bucket and land the agent env/with/prompt pins, or will it hit the pool-wide wall again?
2. If it walls again, how long until the next schedule or heartbeat wake restores a working bucket, and should the lane's lack of an in-workflow wall recovery be folded into #836 or a later lab pass?
3. Will the round-6 review close B1 completely, or will another unpinned agent-step execution property appear?
4. Will QA and the quality gate approve the repaired head, or will it need another repair round?
5. Will the owner-credential sweep merge #872 cleanly on the first attempt after a fresh quality approval, or will the head/marker binding or mergeability gate need a wait?
6. Will #812 auto-close through the `Closes #812` linkage on merge?
7. Should a future lab round add a dedupe so the verdict/wake fan-outs (and the repair's `/oc review` + `/oc maintainer` pair) do not wake the Maintainer more than once per verdict?
8. Will the hardcoded trigger-issue linkage keep re-adding `Closes #872` on this PR thread until #742's linkage guard lands?
