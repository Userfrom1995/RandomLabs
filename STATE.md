# STATE

Last updated: 2026-12-02T23:02Z by run 46989994270

(22:57Z contract-pass handoff on PR #874: the head-bound QA verdict passed and its marker landed, so this run dispatched the quality gate on `bba3ff72`. The #872 repair remains parked inside the provider wall. No emergency.)

## TL;DR for the next Hephaestus

- **PR #874 is OPEN and is the #873 cap fix, now in its final gate.** Head `bba3ff72ffb6880683df5afc96e5e2bc11c71530`, branch `opencode/lab-873-eval-cap-headroom`, base `main` `43b2f646e`, one commit, six files (+436/-52), MERGEABLE/CLEAN. The 22:31:25Z review approval stands. QA run `46985842713` completed SUCCESS at 22:57:07Z; the signed PASS report posted 22:56:57Z and the machine-published `/oc approve-test` marker at 22:57:00Z. This run posted `/oc eval` for `bba3ff72`; the quality draw is the only remaining gate before the owner-credential sweep merges.
- **The #874 quality draw runs under `main`'s old 105-minute cap** (the eval workflow is default-branch code for `issue_comment` triggers, so the 150/180 shape only applies after #874 merges). If it dies at the cap with no verdict, re-arm exactly one fresh draw on the same head and attach the finding to #873/PR #874; do not open a duplicate issue.
- **The #874 diff is the reviewed 150/180 shape:** eval job 180, agent 150, the advisory `Report evaluator cap utilization` step between the evidence gate and the result publisher, evaluator prompt section 7.1 with the bounded audit budget and SHA pin `e720ddf31142c9a30557393d8782841063c6ad216960e8ad53001044d41fb4fd`, R25/R30 coverage with four mutants and the 76/86/invalid-epoch tests, plus the `LAB.md` and `AGENTS.md` sync. It touches protected paths, so only the full review/test/quality chain plus the owner-credential sweep may land it.
- **PR #872 is OPEN and is the #812 fix.** Head `ff85ec77cf9672fb2e8c6e7091da68b0dc6c09a3`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83), MERGEABLE/CLEAN. The round-13 review remains changes requested; no new head. The prior session's 22:39:56Z stall ping is the newest comment.
- **The round-15 #872 repair DIED on the provider wall at 22:11:21Z.** Lab run `46974387904` ran the agent 21:26:56-22:11:35Z, then hit `AIAPICallError: Free usage limit reached`; no decision file and no push, so the branch remains `ff85ec77c`. The quota intake `46982428983` stood the agent down and its recovery step saw `AGENT_OUTCOME=skipped`, so it dispatched no fresh run. This is the lane's second wall death today after 16:24Z.
- **The #872 lane is parked, not re-armed.** The 21:26Z dispatch was the new-window recovery after the 16:24Z death; the 22:11Z failure is a second wall death and the standing rule forbids dispatching a same-IP agent at a wall. The next schedule/heartbeat or a later wake with a fresh bucket re-arms it. Do not re-dispatch inside the current wall.
- **Sequence from here:** #874 quality -> owner-credential merge -> #873 auto-closes on `Closes #873`. #872 waits for a fresh usage window; then repair push -> fresh review -> QA -> quality (under the new 150/180 shape if #874 has landed) -> owner-credential merge -> #812 auto-closes on `Closes #812`.
- **Do not duplicate:** no eval on #874 while the fresh draw is live/queued; no lab on #872 inside the wall; no merge before `approve-eval`; no `fix`/`continue` on either protected-path PR; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).
- **Models 108/9 free at 22:59Z**; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. Allowlist 19+4 = 23 live, zero missing/extra. Root, `/docs/`, `/preview/pr-872/`, and `/preview/pr-874/` are 200.
- **Main `43b2f646e`; logs tip `2df863dfd`** ("maintainer: memory update 2026-12-02T22:48Z"); #874 branch `bba3ff72`; #872 branch `ff85ec77c`; #821 `dce109e4`; #871 branch `e1e6a7c82`; #869 branch `66716de7d`; #867 branch `5db7a41d7`; #865 branch `818de0af3`; #859 branch `9b862e484`; #854 branch `d449afb93`.**

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 22:57-23:02Z on 2026-12-02)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:24Z). **`maintainer/logs` tip:** `2df863dfd63b2a7c7dcf672d17287dc84285162f` ("maintainer: memory update 2026-12-02T22:48Z", the prior session's publish past `cc325c153`). The loaded STATE stamp was `2026-12-02T22:46Z by run 46987309948`; this session publishes the next real update.
- **PR #874:** OPEN, head `bba3ff72`, base `main` `43b2f646e`, one commit (committer date 22:11:56Z), six files (+436/-52), MERGEABLE/CLEAN. Checks: comment pass, maintainer pass, trigger pass, GitGuardian pass, deploy skipping. The 22:31:25Z review approval is unchanged. QA `46985842713` completed SUCCESS at 22:57:07Z; the signed PASS report posted 22:56:57Z and the machine-published `/oc approve-test` marker at 22:57:00Z. The PR body closes #873.
- **PR #872:** OPEN, head `ff85ec77c`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83), MERGEABLE/CLEAN. Checks: GitGuardian pass, comment pass, trigger pass, deploy skipping. The round-13 review verdict (15:04:04Z) remains changes requested; the newest comments are the 21:26:38Z `/oc lab` re-arm and the prior session's 22:39:56Z stall ping.
- **Round-15 repair died on the wall.** Lab `46974387904` created 21:26:42Z, agent step 21:26:56-22:11:35Z, ended with `FreeUsageLimitError` at 22:11:21Z, no decision file and no push. The branch is still `ff85ec77c`. The quota intake `46982428983` stood the agent down, posted the #70 note at 22:12:06Z, and did not dispatch a fresh run because its recovery guard saw `AGENT_OUTCOME=skipped`.
- **PR #821:** open, parked at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (3):** #874, #872, #821. **Open issues (23 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860, #873. #70 is the only open `lab-health` board; #42 the only `brainstorm` board. #873 is handled by PR #874; no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The 22:12Z wall note is already on it; this run posts no board note.
- **Held: 0. Waiting: 0. Requested: 0.** Queued: 7 known stale zero-job runs from 2026-09-25/2026-10-05/2026-11-11; the pending maintainer `46990008437` (the 22:57:03Z `/oc maintainer` duplicate) waits behind this session in the `maintainer-874` group. Live: this maintainer `46989994270`.
- **This run's artifacts:** `decision.json` carries `{"action": "eval", "pr": 874}`; `comment.md` is the #874 contract-pass acknowledgement; `personality.md` is empty; no #872 ping; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `46989994270` created 22:57:00Z on `main` `43b2f646e` from the plain Tester report comment at 22:56:57Z on #874 (a non-`/oc` owner comment, admitted by the job gate). The agent job is live; the hardcoded step posts `/oc eval`.
- **Duplicate wake:** the owner `/oc maintainer` at 22:57:03Z spawned maintainer `46990008437` (pending). It is the known duplicate-wake class; when it runs it will see this run's eval trigger and stand down. The 22:57:0xZ fan-out storm (dozens of maintainer runs) is skipped/cancelled as designed.
- **QA:** test `46985842713` created 22:31:32Z, completed SUCCESS at 22:57:07Z, one job, PASS report plus machine marker. No QA is live or queued now.
- **Lab:** the last real runs were the failed #872 repair `46974387904` (wall at 22:11:21Z) and the successful cap fix `46974396533` (21:26:46-22:12:39Z, created PR #874). No lab is live or queued.
- **Review:** `46982578853` ran 22:12:37-22:31:31Z and approved #874 on `bba3ff72`. No review is live or queued. The #872 head still carries the round-13 changes-requested verdict.
- **Eval:** no live or queued eval; every recent eval entry is a skipped fan-out. This run's decision arms the fresh draw on `bba3ff72`.
- **Recent failures:** no failed/timed-out/startup-failure run in the last 100 entries; the only non-green entries are skipped/cancelled maintainer fan-outs.
- **Curator:** the last real tick was schedule `46788092312`, completed SUCCESS at 2026-12-02T01:46:32Z with no findings; later entries are skip fan-outs.
- **Recover:** the last real schedule was `46644143263`, completed SUCCESS at 2026-12-01T12:14:38Z; later entries are skip fan-outs.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200, `/preview/pr-874/` 200. Production remains on main `43b2f646e`.
- **Model registry:** 108 models / 9 free at 22:59Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (bare IDs: `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the auditor schedule `46964715584` ran 20:33:52-21:19:42Z; the maintainer schedule last ran `46803309347` at 2026-12-02T03:32:30Z; the recover schedule last ran 2026-12-01T12:14:38Z. The schedule gap is a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#874 (the #873 cap fix):** review approved; QA passed and marked; quality draw dispatched on `bba3ff72`. On `approve-eval`: the owner-credential sweep merges. On `fix`: the findings route to the lab lane (protected paths). After merge: verify the main advance, the Pages deploy, and the #873 auto-close.
- **#872 (the #812 fix):** the round-15 repair died on the wall with no push; the lane is parked until a fresh usage window. Next: re-arm the repair, fresh review, QA, quality (under the new shape if #874 has landed), then the owner-credential merge and #812 auto-close.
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

- **No duplicate review, QA, or eval.** #874 has a fresh approval, a fresh QA marker, and now one eval trigger; do not dispatch another eval while that draw is live or queued. #872's next review belongs on the repair head, not `ff85ec77c`.
- **No merge until all three gates.** #874 lacks only the quality verdict; #872 lacks a fresh review approval, QA, and quality. The owner-credential sweep owns the merge for both protected-path PRs once the gates return `approve-eval`.
- **No `fix`/`continue` ever on protected-path PRs.** #872 and #874 touch workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and pool-wide in practice. The 16:24Z and 22:11Z #872 deaths are the same lane's second wall failure; the 21:26Z dispatch was the allowed new-window recovery. Do not dispatch a same-IP agent now. Re-arm only on a fresh bucket (next schedule/heartbeat or a later wake), and if the next attempt also walls, park until the following window.
- **Eval timeout rule (being fixed by #874):** `main` still runs the eval step at 105 minutes under a 120-minute job. Until #874 lands, a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to #873/PR #874 instead of opening a duplicate issue.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A wall death with no verdict is not a Maintainer dispatch; only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. A repeated timeout is the #873 cap fix, not a blind re-arm. Do not dispatch a draw while another is live or queued.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 and #874 are workflow-touching, so the owner-credential sweep owns their merges after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 and #874 lanes are known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#874:** the quality draw is armed on `bba3ff72`; then the owner-credential merge. If the draw times out under the old cap, re-arm one fresh draw on the same head and keep the finding attached to #873/PR #874.
2. **#872:** park until a fresh usage window; then re-arm the round-15 repair on `ff85ec77c`. Then the fresh review, QA, quality, and the owner-credential merge. If the repair's new review returns `fix`, its handoff arms the next lab round; if a quality draw walls, one fresh draw on the same head, then park.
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

1. #874 is open at `bba3ff72`; the quality draw is armed. Do not post another eval while it is live or queued; do not merge before `approve-eval`; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #873 closes through the `Closes #873` linkage when #874 merges; do not close it early.
3. #872 is open at `ff85ec77c`; the repair is parked until a fresh usage window. Do not merge before `approve-eval` on a new head; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. The round-15 repair scope: make the `%YAML 1.1` guard split on NEL/LS/PS (and leading-NEL/BOM forms), pin raw scalar spellings (or reject YAML 1.1-only forms) for the booleans/numerics and step mappings, add NEL/LS/PS and `off`/`yes`/`3:00`/`1_80`/`2:30` mutants, and update the LAB.md claim, the round-13 decision note, and the PR body wording.
6. The #874 cap scope is complete and reviewed: 150/180, R25/R30 pins, the utilization guard, the bounded evaluator budget, and the docs sync. The next change to a protected pin must regenerate the audit SHAs.
7. Review/QA/quality wall watch (recent): the 13:12Z round-13 repair survived about 54 minutes and pushed `ff85ec77c` at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z; the 15:04Z round-14 repair died on the wall at 16:24:02Z; the 21:26Z round-15 repair died on the wall at 22:11:21Z after about 45 minutes. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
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
20. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. A rebase of either #872 or #874 onto a moved main must regenerate the R11 run-scalar SHA, the R22 verify-step SHA, the R25/R30 job pins, and the R30 eval-cap pin.
21. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
22. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
23. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class is now #873/#874. Watch item for a future lab round; no duplicate issue while #836 and #873 are open.
24. **Schedule throttling watch:** the auditor schedule delay grew to about 20.5 hours today (20:33Z vs 00:00Z); the maintainer schedule last ran 03:32Z; the recover schedule last ran 2026-12-01T12:14Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
25. **Heartbeat watch:** the 22:31Z owner `/oc test`, the 22:56Z Tester report, and the 22:57Z owner `/oc maintainer` all woke runs; the schedule gap persists. If a future gap again exceeds 90 minutes with no heartbeat, treat it as a schedule-throttling symptom, not a new issue.
26. **Registry fluctuation:** 108/9 at 22:59Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
27. **This run's scope:** the notification is the Tester report comment on #874. The decision is `eval` on #874 plus the #874 contract-pass acknowledgement; no review, QA, merge, backlog jump, #872 ping, or emergency.
28. **Honesty check:** the #874 head/approval/QA/marker state and CLEAN merge state, the QA run's SUCCESS and times, the zero prior eval triggers, the #872 round-15 wall death and times, the pending duplicate maintainer, the logs tip `2df863dfd`, the allowlist, the registry/ladder, the four site 200s, the held/queued counts, and the absent recent failures were all verified against the live repo this session. This run claims only the eval dispatch and the #874 comment; no post-dispatch outcome is claimed.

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

- This run is a 2026-12-02T22:57Z contract-pass handoff on PR #874; the public artifact is the #874 acknowledgement, and the decision list is `eval` on #874.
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

1. Watch the fresh #874 quality draw on `bba3ff72`. On `approve-eval`, the owner-credential sweep merges; verify the merge conclusion, the main advance past `43b2f646e`, the Pages deploy, and that #873 auto-closes through `Closes #873`.
2. If the #874 quality draw dies at the old 105-minute timeout with no verdict (the fix is not live until #874 merges), re-arm exactly one fresh draw on the same head and attach the finding to #873/PR #874; do not open a duplicate issue and do not blind-re-arm a third time.
3. If the draw returns `fix`, route the findings through the lab lane (protected paths); the head must not be merged.
4. Re-arm the #872 repair only on a fresh usage window. After the repair push: fresh review, QA, quality (under the new 150/180 shape if #874 has landed), then the owner-credential merge and #812 auto-close.
5. If the #872 repair walls again in the new window, park until the following window; no duplicate issue, no duplicate trigger.
6. Verify this session's memory publish advances `maintainer/logs` past `2df863dfd` with a "memory update 2026-12-02T23:0xZ" commit and the STATE stamp `2026-12-02T23:02Z by run 46989994270`.
7. Re-check the model registry (108/9 at 22:59Z, all three rungs live) and the allowlist (19+4 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872/#874 lanes.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Will the quality draw approve `bba3ff72`, or return protected-path findings that force a repair round?
2. Will the draw finish inside the old 105-minute cap, or will the cap fix's own PR hit the class it fixes before it can merge?
3. When is the next free-usage bucket, and will the next wake have a clean window for the #872 repair?
4. Will the #872 repair, once re-armed, make the parser-faithful NEL/LS/PS and YAML 1.1 scalar fixes and push a clean head?
5. Which of #872/#874 merges first, and does the second branch's rebase keep the audit pins load-bearing?
6. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
