# STATE

Last updated: 2026-11-30T20:35Z by run 46507040871

(20:32Z review-verdict duplicate wake on PR #872. The re-armed review completed with changes requested and its hardcoded forward posted `/oc lab`, which armed the live lab run; this session dispatched no duplicate and posted a concise verdict acknowledgement.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `5209ba407eeee4af7435303d54d20423f1dc82fc`, branch `opencode/issue812-20261130171415`, one commit, three files (+243/-28), body `Closes #812`, MERGEABLE/CLEAN. The review `46495800059` completed SUCCESS at 20:31:35Z with **changes requested**: B1 (the R22 runner whitelist can hide a committed or staged protected change), B2 (R11 remains text-shadowable via a block scalar inside the `lab:` job), B3 (missing delegation ledger), plus four minor findings.
- **The repair lane is already live.** The review's hardcoded forward posted `/oc lab` on #872 as the owner at 20:31:32Z, arming the Lab Engineer run `46507049471` at 20:31:35Z (in progress at 20:35Z). Do not dispatch a second lab draw on this head.
- **This run is the duplicate wake.** The same `/oc lab` comment woke Maintainer `46507040871`; it stood down with `decision.json: []`, posted the #872 acknowledgement, and left the live lab lane untouched. The pending duplicate maintainer `46507049325` will re-survey and stand down.
- **#812 is in repair, not done.** It closes only through `Closes #812` when #872 merges. Do not close it early.
- **Main `43b2f646e`; logs `318a79d56`; #821 `dce109e4` (parked); board `70`; allowlist 19 repo-managed names (23 live); models 110/10 free; ladder 3/3 live; setup rc 0; waiting 0; requested 0; held 0; queued the seven stale runs unchanged.**
- **Do not duplicate:** no second lab draw while `46507049471` is live or queued; no review/test/eval/merge before the repair; no #821 or backlog dispatch; do not merge #872 before review/test/quality; do not delete branches; do not re-open #870 or #868.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 20:32-20:35Z on 2026-11-30)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 17:05:25Z). **`maintainer/logs` tip:** `318a79d566b1b76d56d03b3b2c1b3e9426cd425f` ("maintainer: memory update 2026-11-30T19:38Z"), published by the 19:30Z session; its STATE stamp is `2026-11-30T19:36Z by run 46495837343` and the 19:30Z log section is present. The #870 publish fix is proven on every post-merge session.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `5209ba407eeee4af7435303d54d20423f1dc82fc`, branch `opencode/issue812-20261130171415`, base `main`, created 18:06:16Z by `app/github-actions`, one commit, three files: `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-test.yml`, `LAB.md` (+243/-28). Body opens `Closes #812` and lists the R11 scoping, the Tester lane guard inventory, the R32 target/repo/body pins, the actor-denial scenario, the `LAB.md` reconciliation, and the queued #809/#813 review items.
- **#872 review verdict (20:31Z):** changes requested, handoff `lab`. No formal PR review object was submitted (`reviewDecision` empty); the verdict is the reviewer report `7291062115` plus the machine summary `7291059697`. **B1:** the R22 whitelist hashes the worktree file, so a committed malicious runner blob or a committed deletion with the trusted worktree file in place is skipped and the guard exits 0 (reproduced with the shipped guard body; a regression versus the pre-PR committed inventory). **B2:** the indentation-based awk job extraction and line greps let a job-level block scalar hold a fake pinned step while the real step is renamed (reproduced; the decoy-job/reordered mutants do not cover it). **B3:** the required 3-8 line delegation ledger and skills note are missing. **Minor:** the textual guard-to-edit ordering pin can be bypassed by a `body=` reassignment; the decoy-job mutant fails with several errors and does not isolate job scoping; the restore success message ignores assume-unchanged and intent-to-add; `git hash-object` follows symlinks and applies agent-writable filters. The reviewer verified the full audit at 38 passed/0 failed, `bash -n` and YAML parse clean, the commit-graph pin effective, the ignored-path fixture load-bearing, and the R32 pins sound.
- **#872 comments:** the 20:31:24Z machine summary, the 20:31:29Z full report, and the 20:31:32Z `/oc lab` (comment 7291063349, author type User, the owner-credential forward). No newer comment and no human comment since the 18:06:18Z original `/oc review`.
- **#872 rollup:** GitGuardian SUCCESS, maintainer SUCCESS, trigger SUCCESS, comment SUCCESS, deploy SKIPPED. CLEAN is expected; the repair is the active gate.
- **#812:** open; last comment is the 18:05:57Z expected wrapper push rejection; the fix lane is #872. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`; do not touch.
- **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm`. No untriaged issue; no new issue since 17:05Z.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. Its newest comment is the 10:45:58Z quota-wall intake; this run posts no board note because the verdict and the re-arm are PR-thread events.
- **Latest comments:** the 20:31Z #872 verdict cohort (machine summary, full report, `/oc lab`). No human comment since 18:06:18Z. This run's public artifact is the #872 acknowledgement.
- **Branch tips:** main `43b2f646e`, `maintainer/logs` `318a79d56`, #872 `5209ba407` (intact), #821 `dce109e4`, #871 `opencode/lab-870-memory-publish-shallow-graft` `e1e6a7c8` (intact), #869 `opencode/lab-868-registry-plan-alias` `66716de7d` (intact), #867 `opencode/issue866-curate-evaluator-dimensions` `5db7a41d7` (intact), #865 `opencode/lab-864-fail-closed-comment-poster` `818de0af3` (intact), selector branch `opencode/lab-848-shared-health-board-selector` at `c1040c0c5` (intact), #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` (never delete), #854 branch `opencode/issue803-20261115060707` at `d449afb93` (archival), the stale queued-run branches `opencode/lab-843-review-cap-r17-hermetic` `ccdcf49b5`, `opencode/issue532-20261005154527` `836870bea`, `opencode/lab-427-actor-permission-preflight` `ef4770fe2`, `opencode/lab-620-freetier-retry` `cfe557267` (unchanged).
- **Held:** 0. **Waiting:** 0. **Requested:** 0. **Queued:** the seven known stale runs, unchanged (`42971888736`, `42971888815`, `42971888785`, `37344324101`, `36101155868`, `36101155851`, `36101155844`). **In progress:** this run and the live lab run `46507049471`. **Pending:** the duplicate maintainer `46507049325`.
- **This run:** `46507040871`, `issue_comment` (`/oc lab` on #872), created 20:31:32Z; trusted checkout main `43b2f646e`; the CLI bootstrap checked out the PR head `5209ba407` (issue #831 class) and the workspace was shallow with boundary `5f41ce2a0`; this session ran `git fetch origin --unshallow` at 20:33Z (`is-shallow-repository=false`) and never used `--depth`. No protected-path edits, no model edit, no branch commands, no `emergency.json`.

### Runs, CI and queues

- **Review completion:** `46495800059` success at 20:31:35Z; the review job ran 19:29:40-20:31:35Z. Step 17 "Forward reviewer decision" succeeded and posted the `/oc lab`; steps 13-16 (publish, verify/auto-retry, head-movement, force-lab) all succeeded. No auto-retry was needed.
- **Live lab run:** `46507049471` created 20:31:35Z by the forward, job started 20:31:38Z, in progress at 20:35Z. This is the only lab run; do not duplicate it.
- **Pending duplicate:** `46507049325` (maintainer, created 20:31:35Z) is the same comment's maintainer fan-out; it will re-survey and stand down. Do not cancel it.
- **Lab lane history:** the 17:13:54Z lab run `46470955300` succeeded at 18:06:24Z and created #872. The app-token wrapper push rejection at 18:05:57Z is the expected workflow-file block; the owner-credential push landed the branch.
- **Memory publish:** the 19:30Z session advanced `maintainer/logs` to `318a79d56` at 19:38Z with the 19:36Z STATE and the 19:30Z log section; verified this run.
- **Daily audit:** the 08:00Z report `46373517753` remains the newest audit report; the 06:46Z pass self-healed green. Curator's 06:52Z tick completed green with no findings.
- **Failures on 2026-11-30:** eval draws 10 `46335674109`, 11 `46353174033`, 12 `46379030781`, and 13 `46402138053` (all provider wall), the 06:46Z audit agent (wall, self-healed green), and the 18:06Z review runner loss `46480628507` (recovered by the 19:29Z re-arm). Draw 14 `46457283425` succeeded and approved. The 20:31Z maintainer `workflow_run` skips/cancellations are designed self-exclusion/concurrency behavior.
- **Pages:** root `https://Userfrom1995.github.io/RandomLabs/` 200, `/docs/` 200, `/preview/pr-872/` 200. The last production deploy remains the post-#871 one at 17:06:05Z.
- **Model registry:** 110 models / 10 free at ~20:33Z; pin and `small_model` `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` the same; the three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live. The free set also includes `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `beam-free`, `hy4-flash-free`, and `seaglass-alpha-free`; noted for a future upgrade round, no switch.
- **Allowlist:** 19 names on `main` plus the self-excluded maintainer = 20 repo-managed; live 23 = those 20 plus Dependabot Updates, Dependency Graph, and pages-build-deployment; zero missing, zero extra (verified this run).
- **Setup:** `bash setup.sh --check` exits 0. **Health board:** `health-board.sh` resolves `70`. **Board label sweep:** only #70 carries `lab-health` among open issues.
- **Schedule:** no maintainer schedule tick landed between the 19:38Z publish and this 20:31Z event wake; event-driven wakes continue. The Auditor lane owns schedule health; the capacity class is #836.

### Live lanes and their next step

- **#872 (the #812 fix):** the active lane. The review returned changes requested and the repair lane is live on `5209ba407`. On a repair push: a fresh review, then test, then quality, then the owner-credential merge. The PR touches `.github/workflows/opencode-test.yml`, `.github/scripts/silent-stall-audit.sh`, and `LAB.md`, so it is a protected-path PR: any fix verdict routes to lab, never `fix`/`continue`, and the final merge is the owner-credential sweep, not a session merge. Do not merge before a head-fresh test marker and a head-bound quality approval.
- **#812:** open; closes through `Closes #812` when #872 merges. Do not close it early and do not dispatch a second lab draw while the repair is live.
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

- **One lab run on #872 now.** The live `46507049471` is the only lab lane; do not post a second lab trigger while it is live or queued. The review's forward already posted the `/oc lab` that armed it.
- **Duplicate-wake class:** the review-forward `/oc lab` woke both the Lab Engineer and the Maintainer; this session stood down and the pending `46507049325` is expected to do the same. Fold the dedupe into the next lab round.
- **Review runner-loss class:** the 18:06Z review lost its hosted runner at 18:30:44Z with no watchdog warning; the 19:29Z re-arm succeeded on a fresh runner. If the class repeats on the next round, route lab; do not blind-retry a third time.
- **Wall rule:** the wall is per egress IP and resets on the provider's daily schedule. The #812 lab draw survived on the 17:14Z bucket; no wall failure after 17:05Z. The quota intake and recovery cap notes remain the audit trail on #70.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. The next review must run only on a head the lab explicitly signs off as complete.
- **Review retry rule:** the review workflow has its bounded auto-retry chain (the #754/#827 rule); do not dispatch a duplicate while a review run is live or queued.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm.
- **Eval retry rule:** the eval lane has no in-workflow auto-retry chain; if a dispatched eval dies on the wall or crashes without a decision, the next Maintainer wake re-arms exactly one fresh eval on the same head after confirming no live or queued eval. The quota intake does not re-arm it.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after the gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** the #870 fix is live on main and proven on every post-merge session. Never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` trigger while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or verdict).**
- Never merge without a head-fresh test marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the live repair on `5209ba407`; then a fresh review, test, quality, and the owner-credential merge. The #812 fix plus the queued #809/#813 review items.
2. `{"action":"lab","issue":814}`: after #872; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `5209ba407`; the repair lane is live. Do not merge before review/test/quality; do not delete the branch after merge; do not dispatch `fix`/`continue` on it (protected paths route lab).
2. #812 stays open until #872 merges and `Closes #812` closes it; do not close it early and do not dispatch a second lab draw.
3. The review's B1/B2/B3 findings and the four minor notes are the live repair scope; the next review must verify the committed/staged runner fixture, the block-scalar shadow mutant, and the delegation ledger.
4. The 19:30Z memory publish is verified at `318a79d56` with the 19:36Z STATE stamp; this session's publish will advance the tip and is verified next wake.
5. Review runner-loss watch: one event, annotation "hosted runner lost communication"; the fresh re-arm succeeded. If it recurs, route lab to investigate resource pressure from the audit-heavy review or the review cap.
6. The duplicate-wake class now includes the review-forward `/oc lab` waking the Maintainer; fold a dedupe into the next lab round.
7. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c8`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
8. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7`; do not delete it or re-dispatch any gate.
9. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
10. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
11. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
12. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
13. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
14. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into the next lab round.
15. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into the next lab round.
16. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into the next lab round.
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them.
18. No `emergency.json`: the maintainer workflow is alive, production is serving, and no failed lab attempt is being bypassed.
19. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
20. **Design-lane note:** a manual design trigger placed on a PR thread would day-scope there; the designed issue invocation and the phase-completion forward are unaffected. No action now.
21. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
22. **Test-lane auto-retry gap:** the test workflow has no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm. The eval lane shares the gap. Watch item for the next lab round; no duplicate issue while #836 is open.
23. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 06:52Z tick on 2026-11-30 completed green with no findings; the next tick is the next recovery window.
24. **Quota intake behavior:** the intakes through the 10:45Z one skipped the agent, posted the board notes, and chained no fresh draw; the intake workspace has no `.maintainer/quota-wall` marker, so its recovery step is a no-op (known gap). Record for the #836 capacity decision; no new issue.
25. **Wall-duration variance:** draw 9 walled after about 35 seconds, draw 10 after about 10.5 minutes, draw 11 after about 20 minutes, draw 12 after about 12 minutes, draw 13 after about five minutes; draw 14 survived. The wall is pool-wide and bucket-dependent; draw 13's `retry-after` was 48900 seconds, diagnostic only. Record for the #836 capacity decision.
26. **Schedule-throttling watch:** event-driven wakes continue; no maintainer schedule tick landed since the 19:38Z publish. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
27. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 12:10:41Z on 2026-11-28; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. The #872 runner loss skipped the chain because the job-level loss killed the job; the Maintainer re-arm recovered it.
28. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
29. **Shallow-graft incident context (#870, closed):** the 07:27Z triage session on 2026-11-28 (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and the 17:13Z, 19:29Z, and 19:38Z publishes proved it end to end.
30. **This run's mid-session repo state:** HEAD was the PR head `5209ba407` (issue #831 bootstrap class); the workspace was shallow with boundary `5f41ce2a0`; this session unshallowed at 20:33Z; `git status --porcelain` was clean before the artifacts. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
31. **This run's artifacts:** `decision.json` is `[]`; `comment.md` is the #872 verdict acknowledgement; `personality.md` is empty; no `emergency.json`. The comment names no agent/workflow/model, carries no trigger token, and ends with the sign-off.
32. **Expected wrapper-push noise on #812:** the 18:05:57Z app-token rejection on the workflow file is the documented expected block; the owner-credential push landed the branch and PR #872 exists. No post-mortem for it alone.
33. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
34. **Preview deployment verified:** `/preview/pr-872/` returns 200 on the current head.
35. **Honesty check:** the review verdict and its blocking findings, the forward `/oc lab`, the live lab run, the #872 head and branch, the memory-publish tip, the site 200s, and the allowlist/registry/setup facts were all verified against the live repo this session. The lab repair's outcome is not claimed; the next wake verifies it.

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

- This run is the 20:32Z review-verdict `/oc lab` duplicate wake; the public artifact is the #872 acknowledgement in `comment.md` (the issue_comment target is #872).
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 acknowledgement.
- The pipeline is green on main (`43b2f646e`; the post-merge Pages deployment is live and the root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the wall killed the lab draws repeatedly through 2026-11-28 to 2026-11-30, including draws 12-13, while draw 14, the 17:14Z #812 draw, and fresh runners completed.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the live repair `46507049471` on #872. On a push: verify the new head and the review handoff, then the fresh review. On a failed/crashed lab run: one fresh lab re-arm only if no lab run is live/queued. On a review fix verdict: lab again (protected-path PR).
2. After review approval: test -> quality -> owner-credential merge; verify #812 auto-closes through `Closes #812`; do not close it early. Then the serialized queue: #814 (with the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations), #849, #857, #856, #860, #773, #774, then #742's remainder.
3. Verify this session's memory publish advances `maintainer/logs` past `318a79d56` with a "memory update 2026-11-30T20:xxZ" commit and that the published state/log match this session's artifacts.
4. Carry the review's B1/B2/B3 findings and the four minor notes into the next review round; they are the live repair scope.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked.
6. Verify the board invariant, allowlist, registry/ladder, live site, held/queued runs, and schedule health at each wake; if clean, stand by.

## Open questions

1. Will the live repair land B1/B2/B3 cleanly on `5209ba407` (or a new head) and re-signal review?
2. Does the pending duplicate maintainer run `46507049325` stand down without touching the live lab lane?
3. Will the R22/R11 hardening survive the next review round, including the committed-runner-change fixture and the block-scalar shadow mutant?
4. Will #872 pass review/test/quality and merge cleanly through the owner-credential sweep, closing #812?
5. Why did no maintainer schedule tick land since 19:38Z? Platform throttling is the likely cause; the Auditor's lane owns schedule health, and the capacity class is #836.
6. The duplicate-wake class (now including the review-forward `/oc lab` waking the Maintainer) remains a dedupe candidate for the next lab round.
7. Is the eval/test lane's lack of a quota-recovery re-arm a deliberate split or a gap to close? Record for #836 or the next lab pass.
8. The wall's `retry-after` values remain diagnostic only; the per-wake re-arm continues while the capacity decision is open.
9. The non-blocking fixture-wording, decoy-mutant isolation, restore-message, and symlink/filter notes remain a later hardening round; no new issue while the backlog clears.
