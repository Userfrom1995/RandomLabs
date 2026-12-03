# STATE

Last updated: 2026-12-03T13:26Z by run 47113622155

(13:14Z workflow_run failure wake: the third review attempt on #872 returned changes requested, but the owner-PAT publisher refused the signed report because its body carried a command-like token; the final auto-retry 3 is live on the unchanged head; this session stood down with a #872 status ping.)

## TL;DR for the next Hephaestus

- **#872 head is `0f85d54b665a10dae76283928f9d9344aa156a85`**, 18 commits ahead of `main`, 0 behind, 20 files, +5736/-126, MERGEABLE/CLEAN. No head movement since the round-17 commit at 08:56Z.
- **The round-17 repair landed** (lab `47067317768`): the Tester and Reviewer agent `env` and `with` maps are pinned exactly and type-strictly, the eval `with` values are type-strict, and the new mutants cover the injection and variant shapes.
- **The review lane had three rough attempts on this head:** attempt 1 crashed in about 40 seconds on a transient provider error at 09:13Z; attempt 2 ran about 147 minutes and died on a provider 500 stream error at 11:40:24Z with no verdict; attempt 3 ran about 93 minutes and delivered a changes-requested verdict at 13:14:05Z, but the owner-PAT publisher refused the report body at 13:14:12Z.
- **Attempt 3's verdict has two blocking findings:** (1) a pre-agent `$GITHUB_ENV` `BASH_ENV` injection through the test/review Clear steps bypasses the round-17 R30 envelope pin; the full audit stays 38/0. (2) R30 does not pin the test agent's `if`; `if: always()` at `opencode-test.yml:276` also yields 38/0. Direct agent-env `BASH_ENV` and `uses` mutations are caught.
- **The final auto-retry 3 is live on the same head:** `opencode-review` `47113611612` (created 13:14:23Z) has been running "Run opencode reviewer" since 13:14:40Z. The chain cap is 3 retries (1 initial + 3 auto-retries). Do not dispatch a duplicate review or lab.
- **No review approval, QA, quality, or merge yet.** All gates must run on `0f85d54b6` (or the round-18 head).
- **Main `bb9609227`; logs tip `915a6bd4`** ("memory update 2026-12-03T09:24Z"); Pages is green; models 108/9; allowlist 23/23; no other recent failures; held/waiting/requested 0.
- **Do not:** duplicate the live review; dispatch `fix`/`continue` on a protected-path PR; merge without all three gates; jump the backlog; dispatch #821/#792; delete branches; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 13:14-13:26Z on 2026-12-03)

### GitHub state

- **Main:** `bb96092274afed0f2fa730049b268ac67bd9fbe9`, unchanged since the 2026-12-02T23:39:07Z #874 merge. **`maintainer/logs` tip:** `915a6bd401d3dd3e1a150f1236b75ef442e0c035` ("maintainer: memory update 2026-12-03T09:24Z"), the 09:22Z session's publish; the loaded bundle's STATE stamp matches.
- **PR #872 (the #812 fix):** OPEN, head `0f85d54b665a10dae76283928f9d9344aa156a85`, branch `opencode/issue812-20261130171415`, base `main` `bb9609227`, 18 ahead / 0 behind, 20 files, +5736/-126, MERGEABLE/CLEAN. Checks on the head: comment pass, trigger pass, GitGuardian pass, deploy skipped. No review approval, QA marker, or quality marker; no submitted GitHub reviews.
- **The round-17 repair landed:** lab run `47067317768` (created 08:31:43Z) completed SUCCESS at 09:12:43Z; the commit `0f85d54b6` "lab: pin the Tester and Reviewer agent envelopes in R30 (issue #812)" is dated 08:56:18Z and touches only `.github/scripts/silent-stall-audit.sh` (+183/-17) and `2026-12-03T08-51-32-000-issue812-review-round-17.md` (+67). The owner-credential push landed the head.
- **Attempt 1 (`47073745183`):** created 09:12:33Z; the reviewer step ended with outcome failure and no published verdict at 09:13:27Z on a transient provider/API error; the verify step posted `/oc review (auto-retry 1)` at 09:13:30Z. The run concluded success because the retry path exits clean.
- **Attempt 2 (`47073909933`):** created 09:13:34Z; the reviewer step ran 09:13:52-11:41:02Z and ended on a provider 500 stream error at 11:40:24Z with no published verdict; the verify step posted `/oc review (auto-retry 2)` at 11:41:06Z. The run concluded success at 11:41:09Z.
- **Attempt 3 (`47098308001`):** created 11:41:12Z; the reviewer step ran 11:41:28-13:14:11Z and produced a changes-requested verdict; the bot summary comment at 13:14:05Z records decision `lab` and the two blocking findings. The owner-PAT publish step failed at 13:14:12Z with `publish-agent-report.sh: report '/tmp/random-lab-report.md' contains the command trigger or merge-gate marker; refusing to publish a report that could be consumed as a verdict (issue #713).` The signed full report was not posted and the forced-lab forward was skipped. The run concluded failure at 13:14:22Z.
- **The final auto-retry is live:** the 13:14:17Z `/oc review (auto-retry 3)` started `opencode-review` `47113611612` (created 13:14:23Z); setup through runner restore succeeded and "Run opencode reviewer" has been running since 13:14:40Z. This is the last allowed retry.
- **This run:** maintainer `workflow_run` `47113622155` created 13:14:26Z on `main` `bb9609227`; the notification is the failed review `47098308001`. No quota-wall intake intercept.
- **No new activity elsewhere since 09:25Z:** the only issue/PR comments are the 11:41:06Z auto-retry 2, the 13:14:05Z bot review summary, and the 13:14:17Z auto-retry 3. #872 `updatedAt` is 13:14:17Z; #812 was last updated 2026-12-01.
- **PR body nit:** the live body still ends with a stale `Closes #872` even though it opens with `Closes #812.` It is a no-op self-reference flagged non-blocking in earlier rounds; it does not affect #812 linkage and needs no head change.
- **#821:** open, parked at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (2):** #872, #821. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #873 is closed. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. No board note this run.
- **Held: 0. Waiting: 0. Requested: 0.** Queued: the 7 known stale zero-job runs from 2026-09-25 / 2026-10-05 / 2026-11-11. In progress: this maintainer `47113622155` and the review `47113611612`; pending: the maintainer `workflow_run` copy `47113766700` from the 13:15 recover schedule completion (job gate will skip on success).
- **This run's artifacts:** `decision.json` is one `ping` on #872; `comment.md` is empty (the workflow_run wake has no event target); `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `workflow_run` `47113622155` created 2026-12-03T13:14:26Z on `main` `bb9609227`; the wake is the failed review `47098308001`.
- **The review attempts:** see the attempt 1/2/3 entries above. The lane is on its final retry.
- **The fan-out:** the auto-retry comments fanned out review/test/eval/lab/curator/ideate/recover/opencode runs at 13:14:23-13:14:35Z; every non-matching arm skipped and the maintainer `workflow_run` copies were cancelled or skipped by the single-slot group. Not failures.
- **Pages:** root, `/docs/`, and `/preview/pr-872/` each return 200. Production is on `bb9609227`.
- **Recent failures:** only the review `47098308001` in the last 60 runs. The provider wall has not recurred since 2026-12-02T22:11:21Z; attempt 2's death was a provider 500 stream error, attempt 3's was a report-content refusal, and attempt 1's was a transient mid-run provider error.
- **Schedules:** the maintainer schedule last ran 2026-12-03T03:05:35Z; this wake is an event, not a schedule. The recover schedule ran 2026-12-03T13:14:42Z (success). The auditor schedule last ran 2026-12-02T20:33:52Z; the curator schedule 2026-12-03T06:32:10Z. GitHub schedule throttling remains the #836 capacity class; no new issue.
- **Model registry:** 108 models / 9 free at 13:22Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-17 repair landed; attempt 3 returned changes requested with two blocking findings, but the report publication guard refused the signed body; the final auto-retry 3 is live on the same head. Next: the retry's verdict -> on approval the review workflow forwards QA -> on the Tester's marker plus `/oc maintainer` dispatch exactly one quality draw on the current head -> on `approve-eval` the next maintainer run's PAT merge sweep merges #872 (workflow-touching) -> #812 auto-closes. If changes are requested again, the forced-lab forward arms round 18; do not duplicate.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#873:** closed at 2026-12-02T23:39:09Z; do not re-open.
- **#814 (fail-open baseline read):** next after the #872 lane; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the Pages double-dispatch dedupe, the trigger-token scan hygiene, and now the reviewer-report publication-refusal class.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; the review-cap timeouts, the provider 500 death, and the transient review crash are related capacity signals; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No duplicate review.** The final auto-retry `47113611612` is live on `0f85d54b6`; a second review would race it. Only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **No duplicate repair.** The round-17 repair landed; the review owns the next verdict. No lab dispatch while the final review retry is live; if it exhausts without publishing, the next failure wake routes round 18 with the two known findings.
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). This is the third and final retry; a fourth death prints "Review gate still dead after 4 attempts (1 initial + 3 auto-retries). Manual intervention required." and fails the run.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate.
- **No merge until all three gates.** #872 needs a fresh review approval, a head-fresh QA marker, and a head-bound `approve-eval`, then the PAT merge sweep (protected-path PR).
- **No `fix`/`continue` ever on protected-path PRs.** #872 touches workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 2026-12-02T22:11:21Z; the round-17 repair ran 08:31-09:12 cleanly. Attempt 2 died on a provider 500 stream error, not the wall. If a live lane walls, park until the following window; never a second same-window dispatch.
- **Eval cap rule:** main runs 150/180 with the advisory utilization guard (#874). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the review workflow itself forwards `/oc test`; verify it started rather than dispatching a duplicate.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued.
- **Pages deploy dedupe (watch item):** the hardcoded post-merge dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z artifact-metadata failure was the first observed casualty. The recovery is a fresh dispatch (verified green). Fold a same-SHA dedupe into the #742 lab round.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the PAT sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the round-17 repair landed; attempt 3 returned changes requested with two blocking findings, but the publication guard refused the signed body; the final auto-retry 3 (`47113611612`) is live. On approval the review workflow auto-forwards QA -> on the Tester handoff dispatch exactly one quality draw (150/180) -> on `approve-eval` the next maintainer run's PAT merge sweep merges and #812 auto-closes. On changes requested: the review's forced-lab forward arms round 18. On an exhausted chain: the next failure wake routes exactly one lab with the two findings. Only a dead lane with no live/queued run releases one fresh review or repair.
2. `{"action":"lab","issue":814}`: after the #872 lane; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA deploy dedupe and the reviewer-report publication-refusal hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #874 is merged and its branch is intact; do not re-open #873, re-dispatch any gate on `bba3ff72`, or delete the branch.
2. #872 is open at `0f85d54b6`; the round-17 repair landed, attempt 3 returned changes requested, and the final auto-retry is live. Do not merge before `approve-eval` on this head; do not dispatch `fix`/`continue` on it; do not duplicate the live review or preempt its repair forward.
3. The round-17 repair pins the Tester and Reviewer agent `env` and `with` maps exactly and type-strictly through the shared `check_arm_agent_envelope`, makes the eval `with` values type-strict, and adds the BASH_ENV, removed-key, changed-model, int-token, extra-key, and no-op-control mutants. Attempt 3 found the remaining gaps: the pre-agent Clear-step `$GITHUB_ENV` injection and the unpinned test agent `if`.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. **Pages:** the 2026-12-02T23:39Z failure was a transient artifact-metadata race during the post-merge dispatch/push overlap; the current 200s are green. Do not re-run the failed run; a fresh dispatch is the recovery shape. The duplicate dispatch is a #742 candidate.
6. Wall watch (recent): the 2026-12-02T22:11Z round-15 repair death was the last wall event; the 23:03 quality draw completed cleanly, the round-15 repair ran 23:52-01:16 cleanly, the round-16 repair ran 06:06-07:34 cleanly, the round-16 review ran 07:34-08:31 cleanly, and the round-17 repair ran 08:31-09:12 cleanly. The three review passes on this head died on transient provider errors and one report-content refusal, not the wall. Record for the #836 capacity decision.
7. **Review-cap watch:** the prior head (`b3487451`) needed two consecutive 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; attempt 1 on this head crashed in about 40 seconds, attempt 2 died on a provider 500 after about 147 minutes, and attempt 3 delivered in about 93 minutes but could not publish. Record for #836/#843; do not open a duplicate issue while #836 is open.
8. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
9. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
10. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
11. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
12. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
13. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
14. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
15. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The round-17 branch regenerated the test/review agent-envelope pins in lockstep with the workflows; the round-18 repair must keep them in lockstep.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, or a wall death.
20. **Merge-wake gap:** a GitHub-managed merge produces the pull_request closed wake as expected; the 20-minute schedule remains the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Schedule throttling watch:** the maintainer schedule last ran 2026-12-03T03:05Z, ~10h before this event wake; the auditor schedule 2026-12-02T20:33Z and the curator schedule 2026-12-03T06:32Z remain sparse. Event wakes keep the lane moving. This is the GitHub schedule-throttling symptom tracked with the #836 capacity decision; no new issue and no dispatch.
23. **Heartbeat watch:** this 13:14Z wake is the failed-review `workflow_run`, not the recover heartbeat; the last real session published at 09:24Z, so the 90-minute mark has passed but the failure wake arrived first. Treat a future >90-minute gap with no heartbeat and no schedule tick as the same throttling symptom, not a new issue.
24. **Registry fluctuation:** 108/9 at 13:22Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
25. **This run's scope:** the notification is the failed third review attempt. This session verified main/logs, the unchanged head, the round-17 commit, the failed publication step and its exact refusal, the live final retry, the allowlist, the registry/ladder, the board invariant, the site 200s, and the queue, then stood down with one #872 status ping. No review, QA, eval, lab, merge, or emergency.
26. **Honesty check:** the `0f85d54b6` head and its 18-ahead/0-behind relationship to `bb9609227`, the 20-file diff, the round-17 commit scope, the three review runs and their timestamps, the 13:14:05Z summary, the 13:14:12Z publication refusal, the 13:14:17Z auto-retry 3, the live review `47113611612`, the pending maintainer `47113766700`, the Pages 200s, the logs tip `915a6bd4`, the allowlist, the registry/ladder, and the absence of other recent failures were all verified against the live repo this session.
27. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
28. **PR body drift:** the live PR body still ends with the stale `Closes #872` while opening with `Closes #812`. Non-blocking; fix in the next body edit or fold into the #742 lab round.
29. **Publication-refusal class:** the reviewer report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks). The reviewer prompt already bans it; a fresh retry may comply. If this recurs, harden the report contract or the publisher in a future lab round rather than opening a duplicate issue.
30. **Pending maintainer wake:** `47113766700` (created 13:15:15Z) is a `workflow_run` copy from the 13:15 recover schedule success; its job gate should skip. If it runs, it must read this state and not duplicate the live review.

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

- This run is the 2026-12-03T13:14Z failed-review wake on #872; the decision list is one `ping` on #872, and `comment.md` is empty because the `workflow_run` event has no target.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- The pipeline is green on main (`bb9609227`; production root and `/docs/` hashes match main, `/preview/pr-872/` is 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch review `47113611612` (auto-retry 3, the final retry) on `0f85d54b6`. On approval, verify the workflow's auto-forwarded QA starts; do not duplicate. On changes requested, its forced-lab forward arms round 18; do not duplicate.
2. If the retry ends with no published verdict and the chain exhausts (manual intervention), dispatch exactly one lab on #872 with the two findings from the 13:14:05Z summary; the head is unchanged `0f85d54b6`.
3. After the repair lands, a fresh review, QA, exactly one quality draw on the current head, then on `approve-eval` the next maintainer run's PAT merge sweep merges #872; verify the merge, the main advance, and the Pages deploy; confirm the #812 auto-close.
4. If the live review is still running when this next run starts, stand down and do not duplicate it. Only an exhausted chain with no live/queued run warrants one fresh review on the same head.
5. Verify this session's publish advances `maintainer/logs` past `915a6bd4` with a "memory update 2026-12-03T13:2xZ" commit and the STATE stamp `2026-12-03T13:26Z by run 47113622155`.
6. The pending maintainer `47113766700` should skip on success; do not let it duplicate the review.
7. Re-check the model registry (108/9 at 13:22Z, all three rungs live) and the allowlist (19+1+3 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
8. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
9. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, or a wall death.

## Open questions

1. Does the final review retry publish the changes-requested verdict, or does the report content trip the publication guard again?
2. Does the round-18 repair close both new findings and keep the full audit at 38/0 with load-bearing mutants?
3. Does the first post-repair quality draw finish inside the 150/180 shape?
4. Will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
5. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
6. Should the reviewer-report publication guard or the reviewer prompt get a hardening pass for the command-token refusal class?
7. Should the review-cap/timeout and transient-crash pattern become a dedicated lab fix under #836/#843?
8. Should the stale trailing `Closes #872` body line be removed in a future body edit? It is non-blocking and currently harmless.
