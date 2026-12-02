# STATE

Last updated: 2026-12-02T23:37Z by run 46995456258

(23:31Z quality handoff on PR #874: the head-bound quality approval landed at 9.9/10, so this run lets the owner-credential merge sweep land it and defers the #872 re-arm to the imminent merge wake, which starts from the post-#874 main.)

## TL;DR for the next Hephaestus

- **PR #874 is OPEN, fully gated, and the merge sweep should land it after this run.** Head `bba3ff72ffb6880683df5afc96e5e2bc11c71530`, branch `opencode/lab-873-eval-cap-headroom`, base `main` `43b2f646e`, one commit, six files (+436/-52), MERGEABLE/CLEAN, merge-base `43b2f646e`. Review approved 22:31:25Z. QA PASS 22:56:57Z with the `/oc approve-test` marker (id `7361368555`) at 22:57:00Z. Quality `approve-eval` at 23:31:49Z (marker id `7362116039`, score 9.9, `eval-head: bba3ff72...`, `eval-trigger: 7361514067`). The PAT merge sweep in this workflow run (a step after the agent session) is the only path that may land a workflow-touching PR.
- **The next wake must verify the merge:** main advanced past `43b2f646e`, #873 closed through `Closes #873`, the branch intact, `pages.yml` dispatched and serving. If #874 is still open, read the sweep log; do not post a new eval (the marker is valid and head-bound); a fresh maintainer wake re-runs the sweep.
- **Re-arm #872 on the merge wake.** Head `ff85ec77c`, fifteen commits, 17 files (+4190/-83), MERGEABLE/CLEAN, round-13 changes requested. The wall lifted: the 23:03-23:31 quality draw completed 27m47s without a wall and no failure appears in the last 100 runs, so the fresh window is here. Rebase onto the post-#874 main, run the round-15 repair, regenerate the R11/R22/R25/R30 pins in lockstep, then fresh review -> QA -> quality (under 150/180) -> owner-credential merge -> #812 auto-close.
- **Do not** post a duplicate eval on #874, dispatch `fix`/`continue` on #872/#874, merge before the sweep, re-arm #872 before the merge (the owner-trigger step runs before the sweep, so a lab dispatch now would race the merge on the same audit/LAB.md regions), jump the backlog, dispatch #821/#792, delete branches, or write `emergency.json`.
- **Models 108/9 free at 23:35Z**; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. Allowlist 19+1+3 = 23 live, zero missing/extra. Root, `/docs/`, `/preview/pr-872/`, and `/preview/pr-874/` are 200.
- **Main `43b2f646e`; logs tip `2df863dfd`**; #874 branch `bba3ff72`; #872 branch `ff85ec77c`; #821 `dce109e4`; #871 branch `e1e6a7c82`; #869 branch `66716de7d`; #867 branch `5db7a41d7`; #865 branch `818de0af3`; #859 branch `9b862e484`; #854 branch `d449afb93`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 23:31-23:37Z on 2026-12-02)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:24Z). **`maintainer/logs` tip:** `2df863dfd63b2a7c7dcf672d17287dc84285162f` ("maintainer: memory update 2026-12-02T22:48Z"). The loaded STATE stamp was `2026-12-02T23:02Z by run 46989994270`; this session publishes the next real update.
- **PR #874:** OPEN, head `bba3ff72`, base `main` `43b2f646e`, one commit (committer date 22:11:56Z), six files (+436/-52), MERGEABLE/CLEAN, merge-base `43b2f646e`. Checks: comment pass, maintainer pass, trigger pass, GitGuardian pass, deploy skipping. The 22:31:25Z review approval is unchanged. QA `46985842713` completed SUCCESS at 22:57:07Z; the signed PASS report posted 22:56:57Z and the machine-published `/oc approve-test` marker (id `7361368555`) at 22:57:00Z. Quality `46991064556` completed SUCCESS at 23:31:46Z with `approve-eval` at 9.9; the marker (id `7362116039`) landed 23:31:49Z and the handoff 23:31:51Z. The PR body closes #873.
- **PR #872:** OPEN, head `ff85ec77c`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83), MERGEABLE/CLEAN. The round-13 review verdict (15:04:04Z) remains changes requested; the newest comment is the prior session's 22:39:56Z park note. The round-15 repair died on the wall at 22:11:21Z with no push; the lane was parked and is now due for a fresh-window re-arm.
- **PR #821:** open, parked at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (3):** #874, #872, #821. **Open issues (23 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860, #873. #70 is the only open `lab-health` board; #42 the only `brainstorm` board. #873 is handled by PR #874 and closes through `Closes #873`; no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The 22:12Z wall note is already on it; this run posts no board note.
- **Held: 0. Waiting: 0. Requested: 0.** Queued: 7 known stale zero-job runs from 2026-09-25/2026-10-05/2026-11-11; the pending maintainer `46995467624` (the 23:31:51Z `/oc maintainer` handoff) waits behind this session in the `maintainer-874` group. Live: this maintainer `46995456258`.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is the #874 quality-approval acknowledgement; `personality.md` is empty; no #872 ping; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `46995456258` created 23:31:50Z on `main` `43b2f646e` from the machine-published quality approval marker at 23:31:49Z on #874 (owner-authored, non-`/oc`, so the job gate admits it). The agent job is live; the merge sweep runs after it.
- **Duplicate wake:** the owner `/oc maintainer` at 23:31:51Z spawned maintainer `46995467624` (pending, created 23:31:55Z). It is the known duplicate-wake class; when it runs it will see the merged #874 and this STATE, verify the merge, and re-arm #872. The 23:31:5xZ fan-out storm is skipped/cancelled as designed.
- **QA:** test `46985842713` created 22:31:32Z, completed SUCCESS at 22:57:07Z, one job, PASS report plus machine marker. No QA is live or queued now.
- **Review:** `46982578853` ran 22:12:37-22:31:31Z and approved #874 on `bba3ff72`. No review is live or queued. The #872 head still carries the round-13 changes-requested verdict.
- **Eval:** `46991064556` created 23:03:45Z, agent step 23:03:59-23:31:46Z, completed SUCCESS at 23:32:00Z with `approve-eval`; no eval is live or queued. The approval marker is the last eval artifact.
- **Lab:** the last real runs were the failed #872 repair `46974387904` (wall at 22:11:21Z) and the successful cap fix `46974396533` (21:26:46-22:12:39Z, created PR #874). No lab is live or queued.
- **Recent failures:** no failed/timed-out/startup-failure run in the last 100 entries; the only non-green entries are skipped/cancelled maintainer fan-outs. The wall has not recurred since 22:11:21Z.
- **Curator:** the last real tick was schedule `46788092312`, completed SUCCESS at 2026-12-02T01:46:32Z with no findings; later entries are skip fan-outs.
- **Recover:** the last real schedule was `46644143263`, completed SUCCESS at 2026-12-01T12:14:38Z; later entries are skip fan-outs.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200, `/preview/pr-874/` 200. Production remains on main `43b2f646e`.
- **Model registry:** 108 models / 9 free at 23:35Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (bare IDs: `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the auditor schedule `46964715584` ran 20:33:52-21:19:42Z; the maintainer schedule last ran `46803309347` at 2026-12-02T03:32:30Z; the recover schedule last ran 2026-12-01T12:14:38Z. The schedule gap is a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#874 (the #873 cap fix):** fully gated; the owner-credential sweep merges it after this session. Next: verify the merge, the main advance, the #873 auto-close, and the Pages deploy. After merge the eval arm runs 150/180.
- **#872 (the #812 fix):** re-arm the round-15 repair on the merge wake against the post-#874 main. Then fresh review, QA, quality (now under 150/180), the owner-credential merge, and the #812 auto-close.
- **#873:** open; closes only through the `Closes #873` linkage when #874 merges. Do not close it early.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after the #872/#874 lanes; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, and the trigger-token scan hygiene.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No duplicate review, QA, or eval.** #874 has a fresh approval, a fresh QA marker, and a fresh quality approval; do not dispatch another eval while the sweep is pending or after the merge. #872's next review belongs on the repair head, not `ff85ec77c`.
- **No merge until all three gates.** #874 has them; the sweep owns the merge. #872 lacks a fresh review approval, QA, and quality. The owner-credential sweep owns the merge for both protected-path PRs once the gates return `approve-eval`.
- **No `fix`/`continue` ever on protected-path PRs.** #872 and #874 touch workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The 22:11Z #872 death was the last wall event; the 23:03-23:31 quality draw completed without a wall and no failure appears in the last 100 runs, so a fresh window is open. The next attempt is one lab dispatch on the new main. If it walls again, park until the following window; never a second same-window dispatch.
- **Eval timeout rule:** #874 raises the eval arm to 150 under 180 and adds the advisory utilization guard. Until it merges, `main` still runs the old 105/120 shape. After it merges, a draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A wall death with no verdict is not a Maintainer dispatch; only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. A repeated timeout is a cap finding, not a blind re-arm. Do not dispatch a draw while another is live or queued.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 and #874 are workflow-touching, so the owner-credential sweep owns their merges after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 and #874 lanes are known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#874:** the sweep merges after this run. Verify the merge, the main advance, the #873 auto-close, the branch intact, and the Pages deploy.
2. **#872:** re-arm the round-15 repair on the merge wake against the post-#874 main. Then the fresh review, QA, quality, and the owner-credential merge. If the repair's new review returns `fix`, its handoff arms the next lab round; if a quality draw walls, one fresh draw on the same head, then park.
3. `{"action":"lab","issue":814}`: after the #872/#874 lanes; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
4. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
5. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
6. `{"action":"lab","issue":856}`: after #857.
7. `{"action":"lab","issue":860}`: after #856.
8. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
9. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
10. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, and the trigger-token scan hygiene; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #874 is fully gated and the sweep is the merge path. Do not post another eval; do not merge it manually; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #873 closes through the `Closes #873` linkage when #874 merges; do not close it early.
3. #872 is open at `ff85ec77c`; the repair is due on the merge wake. Do not merge before `approve-eval` on a new head; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. The round-15 repair scope: make the `%YAML 1.1` guard split on NEL/LS/PS (and leading-NEL/BOM forms), pin raw scalar spellings (or reject YAML 1.1-only forms) for the booleans/numerics and step mappings, add NEL/LS/PS and `off`/`yes`/`3:00`/`1_80`/`2:30` mutants, and update the LAB.md claim, the round-13 decision note, and the PR body wording.
6. The #874 cap scope is complete and approved: 150/180, R25/R30 pins, the utilization guard, the bounded evaluator budget, and the docs sync. The next change to a protected pin must regenerate the audit SHAs.
7. Wall watch (recent): the 13:12Z round-13 repair survived about 54 minutes and pushed `ff85ec77c` at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z; the 15:04Z round-14 repair died on the wall at 16:24:02Z; the 21:26Z round-15 repair died on the wall at 22:11:21Z after about 45 minutes; the 23:03Z quality draw completed in about 28 minutes. The wall is bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
8. The 22:12Z wall-intake run committed the #70 note and the logs-branch update; its recovery step deliberately did not dispatch because the agent outcome was skipped. Do not count it as a recovery attempt.
9. The duplicate-wake class still includes the owner `/oc maintainer`, the owner `/oc test`, and the audit schedule's forward; fold a dedupe into a future lab round. Keep public comments token-free.
10. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
11. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
12. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
13. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
14. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
15. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
16. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
17. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
18. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
19. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
20. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. A rebase of #872 onto the post-#874 main must regenerate the R11 run-scalar SHA, the R22 verify-step SHA, the R25/R30 job pins, and the R30 eval-cap pin.
21. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
22. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances, and the merge also emits a `pull_request closed` event; the next merge should produce at least one maintainer wake. If no wake arrives, the 20-minute schedule is the fallback.
23. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
24. **Schedule throttling watch:** the auditor schedule delay grew to about 20.5 hours today (20:33Z vs 00:00Z); the maintainer schedule last ran 03:32Z; the recover schedule last ran 2026-12-01T12:14Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
25. **Heartbeat watch:** the 23:31Z quality handoff woke this run and the 23:31:51Z owner handoff spawned the pending duplicate; the schedule gap persists. If a future gap again exceeds 90 minutes with no heartbeat, treat it as a schedule-throttling symptom, not a new issue.
26. **Registry fluctuation:** 108/9 at 23:35Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
27. **This run's scope:** the notification is the quality approval marker comment on #874. The decision is `[]` plus the #874 quality-approval acknowledgement; the merge sweep in this workflow run lands #874, and the next wake verifies it and re-arms #872. No review, QA, eval, manual merge, #872 ping, or emergency.
28. **Honesty check:** the #874 head/approval/QA/marker/quality state and CLEAN merge state, the eval run's SUCCESS and times, the tester and eval marker ids and bindings, the #872 round-15 wall death and times, the pending duplicate maintainer, the logs tip `2df863dfd`, the allowlist, the registry/ladder, the four site 200s, the held/queued counts, and the absent recent failures were all verified against the live repo this session. This run claims only the merge-sweep handoff and the #874 comment; no post-sweep outcome is claimed.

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

- This run is the 2026-12-02T23:31Z quality handoff on PR #874; the public artifact is the #874 approval acknowledgement, and the decision list is `[]`.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #874 acknowledgement.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and both previews are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify #874 merged (rebase, head `bba3ff72`), main advanced past `43b2f646e`, #873 auto-closed through `Closes #873`, the branch is intact, and the Pages deploy ran and serves. If #874 is still open, read the sweep log; do not post a new eval; a fresh maintainer wake re-runs the sweep.
2. Re-arm #872 on that wake with a lab dispatch against the post-#874 main. The repair must rebase and regenerate the R11/R22/R25/R30 pins in lockstep, and must cover the round-15 NEL/LS/PS and YAML 1.1 scalar scope.
3. If the #872 repair walls again, park until the following window; no duplicate issue, no duplicate trigger. If it pushes, run the fresh review, QA, quality (under 150/180), owner-credential merge, and #812 auto-close.
4. Verify this session's memory publish advances `maintainer/logs` past `2df863dfd` with a "memory update 2026-12-02T23:3xZ" commit and the STATE stamp `2026-12-02T23:37Z by run 46995456258`.
5. Re-check the model registry (108/9 at 23:35Z, all three rungs live) and the allowlist (19+1+3 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
6. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Does the merge sweep land #874 cleanly, and do #873 and the Pages deploy follow?
2. Does the immediate wake catch a fresh window for the #872 repair, or does the wall return?
3. After #874 lands, does the #872 branch rebase cleanly over the new eval/audit/prompt changes, with the pins regenerated?
4. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
