# STATE

Last updated: 2026-12-03T07:45Z by run 47059059063

(07:34Z issue_comment wake: the round-16 repair landed at `17a84915c` and its `/oc review` forward armed the live review `47059031962`; this session stood down with no duplicate and posted a #872 acknowledgement.)

## TL;DR for the next Hephaestus

- **#872 head is `17a84915c0d10a4319cfa307f4ea7dd878801130`**, 17 commits ahead of `main`, 0 behind, 19 files, MERGEABLE/CLEAN. The round-16 repair pushed at 07:33-07:34Z.
- **The round-16 repair is landed**: type-strict boolean pins in R11/R30 (`strict_equal`), the exact maintainer trigger map, schema bool checks, quoted explicit `!!bool` tag inspection, exact `continue-on-error` step pins (identity on the pinned owner-PAT step), and a named `raw-replacement-anchor-missing` failure. The repair reports `bash -n` clean and the full audit at 38 passed, 0 failed.
- **A fresh review is live on `17a84915c`**: `opencode-review` run `47059031962` (created 07:34:27Z), reviewer step running. The second review run `47059058986` is the `/oc maintainer` fan-out and will skip at its job gate. Do not dispatch a duplicate review.
- **No review approval, QA, quality, or merge yet.** All gates must run on the repaired head.
- **Main `bb9609227`; logs tip `168f1b8ac`** ("memory update 2026-12-03T06:15Z"). Pages is green; models 108/9; allowlist 23/23; no recent failures; held/waiting/requested 0.
- **Review-cap watch:** the prior review on `b3487451` needed two 150-minute auto-retries before the third run delivered in about 62 minutes. The fresh review just started; watch for another timeout, but do not dispatch a duplicate.
- **Do not:** duplicate the live review; dispatch `fix`/`continue` on a protected-path PR; merge without all three gates; jump the backlog; dispatch #821/#792; delete branches; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:34-07:45Z on 2026-12-03)

### GitHub state

- **Main:** `bb96092274afed0f2fa730049b268ac67bd9fbe9`, unchanged since the 2026-12-02T23:39:07Z #874 merge. **`maintainer/logs` tip:** `168f1b8ac7bc21438818abdb2f85b8f73b6e52c1` ("maintainer: memory update 2026-12-03T06:15Z"); the loaded bundle carries the 06:15Z session entry.
- **PR #872 (the #812 fix):** OPEN, head `17a84915c0d10a4319cfa307f4ea7dd878801130`, branch `opencode/issue812-20261130171415`, base `main` `bb9609227`, 17 ahead / 0 behind (merge-base `bb9609227`), 19 files, MERGEABLE/CLEAN. Checks on the head: comment pass, trigger pass, GitGuardian pass, deploy skipped. No review approval, QA marker, or quality marker.
- **Round-16 repair (landed):** `Lab Engineer` run `47047457251` (created 06:06:04Z) completed SUCCESS at 07:34:36Z. It committed `17a84915c` "lab: pin boolean types and continue-on-error steps in the stall audit (issue #812)" at 07:33Z and the owner-credential step pushed it before the 07:34:24Z forward. No wrapper push rejection appeared this round.
- **Fresh review live:** the repair's forward posted `/oc review` at 07:34:24Z; `opencode-review` run `47059031962` (created 07:34:27Z) is `in_progress`; its setup, PR-info, open-PR guard, PR-head checkout, prompt staging, actor gate, head recording, git identity, decision clear, and runner restore all succeeded, and the reviewer step is running. The second review run `47059058986` (created 07:34:39Z) is the `/oc maintainer` fan-out; its job gate requires the comment body to start with `/oc review`, so it will skip. No other review is live.
- **This run:** maintainer `issue_comment` `47059059063` created 07:34:39Z on `main` `bb9609227`; the wake is the owner `/oc maintainer` at 07:34:36Z (comment 7371163960). No quota-wall intake intercept.
- **No new activity elsewhere since 06:06Z:** the only issue/PR comments after 06:15Z are the 07:34:13Z repair summary, the 07:34:24Z `/oc review`, and the 07:34:36Z `/oc maintainer`. #872 `updatedAt` is 07:34:36Z; #812 was last updated 2026-12-01.
- **PR body nit:** the live body still ends with a stale `Closes #872` even though the repair's written `/tmp/random-lab-pr-body` ended at the sign-off. It is a no-op self-reference flagged non-blocking in earlier rounds; it does not affect #812 linkage and needs no head change.
- **#821:** open, parked at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (2):** #872, #821. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #873 is closed. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. No board note this run.
- **Held: 0. Waiting: 0. Requested: 0.** Queued: the 7 known stale zero-job runs from 2026-09-25 / 2026-10-05 / 2026-11-11, plus the pending review fan-out `47059058986` (will skip). In progress: this maintainer `47059059063` and the review `47059031962`; nothing else.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is the #872 acknowledgement; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `47059059063` created 2026-12-03T07:34:39Z on `main` `bb9609227`; the wake is the owner `/oc maintainer` on #872. The quota-wall intake step did not intercept it.
- **The repair:** `Lab Engineer` `47047457251` created 06:06:04Z; job started 06:06:06Z; the agent ran the round-16 work, committed at ~07:33Z, the PAT-backed push landed, and the job completed SUCCESS at 07:34:36Z. The forward posted `/oc review` at 07:34:24Z.
- **The fresh review:** `opencode-review` `47059031962` created 07:34:27Z; job started 07:34:30Z; the reviewer step is in progress. The step cap is 150 minutes under the 180-minute job cap; the auto-retry chain owns a timeout.
- **The queued fan-out:** `opencode-review` `47059058986` created 07:34:39Z by the `/oc maintainer` comment; it is pending behind the live review and will skip at the job gate.
- **Pages:** root, `/docs/`, and `/preview/pr-872/` each return 200. Production is on `bb9609227`; the 07:34:34Z workflow_dispatch deploy `47059049122` completed SUCCESS.
- **Recent failures:** none in the last 100 runs (only skipped/cancelled maintainer fan-outs). The provider wall has not recurred since 2026-12-02T22:11:21Z.
- **Schedules:** the maintainer schedule last ran 2026-12-03T03:05:35Z (`47024935679`, ~23.5h after the prior tick); this wake is an event, not a schedule. The auditor schedule last ran 2026-12-02T20:33:52Z; the curator schedule 2026-12-02T01:32:56Z; the recover schedule 2026-12-02T10:58:44Z. GitHub schedule throttling remains the #836 capacity class; no new issue.
- **Model registry:** 108 models / 9 free at 07:37Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-16 repair is landed at `17a84915c`; the fresh review is live on that head. Next: the review verdict -> on approval the review workflow forwards QA -> on the Tester's marker plus `/oc maintainer` dispatch exactly one quality draw on the current head -> on `approve-eval` the next maintainer run's PAT merge sweep merges #872 (workflow-touching) -> #812 auto-closes. If changes are requested again, the forced-lab forward arms the next repair; do not duplicate.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#873:** closed at 2026-12-02T23:39:09Z; do not re-open.
- **#814 (fail-open baseline read):** next after the #872 lane; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the Pages double-dispatch dedupe, and the trigger-token scan hygiene.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; the review-cap timeouts are a related capacity signal; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No duplicate review.** The fresh review `47059031962` is live on `17a84915c`; the pending `47059058986` is the maintainer-comment fan-out that skips. Do not dispatch another review on this head.
- **No duplicate repair.** The round-16 repair landed; the review owns the next verdict. If it returns changes requested, the verdict's forced-lab forward arms the next repair; do not race it.
- **Review cap and auto-retry rule.** The reviewer step has a 150-minute cap under a 180-minute job cap (issue #843). The prior review on `b3487451` used two retries and the third run delivered; the chain is per-head. If the fresh review hits the same wall, the chain owns up to three retries; only an exhausted chain with no live or queued run warrants one fresh review. The recurring 150-minute timeouts are a cap/capacity finding for #836/#843, not a same-run dispatch.
- **No merge until all three gates.** #872 needs a fresh review approval, a head-fresh QA marker, and a head-bound `approve-eval`, then the PAT merge sweep (protected-path PR).
- **No `fix`/`continue` ever on protected-path PRs.** #872 touches workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 2026-12-02T22:11:21Z; the round-16 repair ran 06:06-07:34 cleanly, so the current window is open. If a live lane walls, park until the following window; never a second same-window dispatch.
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

1. **#872:** round-16 repair landed at `17a84915c` at 07:34Z; fresh review `47059031962` live on that head. On approval the review workflow auto-forwards QA -> on the Tester handoff dispatch exactly one quality draw (150/180) -> on `approve-eval` the next maintainer run's PAT merge sweep merges and #812 auto-closes. On changes requested: the review's forced-lab forward arms the next repair. On a wall death: the lane's own retry/forward owns it; only a dead lane with no live/queued run releases one fresh repair.
2. `{"action":"lab","issue":814}`: after the #872 lane; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA deploy dedupe; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #874 is merged and its branch is intact; do not re-open #873, re-dispatch any gate on `bba3ff72`, or delete the branch.
2. #872 is open at `17a84915c`; the round-16 repair landed and the fresh review is live. Do not merge before `approve-eval` on the repaired head; do not dispatch `fix`/`continue` on it; do not duplicate the live review.
3. The round-16 repair note is `.github/agents/decisions/lab-engineer/2026-12-03T07-32-54-000-issue812-review-round-16.md`; it carries the delegation ledger and skills note. The PR body still carries a stale trailing `Closes #872`, which is non-blocking.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. **Pages:** the 2026-12-02T23:39Z failure was a transient artifact-metadata race during the post-merge dispatch/push overlap; the 23:45Z redeploy, the 01:17Z deploy, and the 07:34Z deploy are green and the live hashes match main. Do not re-run the failed run; a fresh dispatch is the recovery shape. The duplicate dispatch is a #742 candidate.
6. Wall watch (recent): the 2026-12-02T22:11Z round-15 repair death was the last wall event; the 23:03 quality draw completed cleanly, the round-15 repair ran 23:52-01:16 cleanly, and the round-16 repair ran 06:06-07:34 cleanly. The wall is bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
7. **Review-cap watch:** the prior review on `b3487451` needed two consecutive 150-minute timeouts before the third run delivered in about 62 minutes. The fresh review just started on `17a84915c`; record for #836/#843; do not open a duplicate issue while #836 is open.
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
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The round-16 branch regenerated the R11/R30 boolean and continue-on-error pins in lockstep with post-#874 main.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
20. **Merge-wake gap:** a GitHub-managed merge produces the pull_request closed wake as expected; the 20-minute schedule remains the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Schedule throttling watch:** the maintainer schedule last ran 2026-12-03T03:05Z, ~23.5h after the prior tick; the curator schedule 2026-12-02T01:32Z and the recover schedule 2026-12-02T10:58Z are similarly sparse. Event wakes keep the lane moving. This is the GitHub schedule-throttling symptom tracked with the #836 capacity decision; no new issue and no dispatch.
23. **Heartbeat watch:** this 07:34Z wake is the owner `/oc maintainer`, not the recover heartbeat; the last real session was 06:15Z, so the 90-minute mark is not yet passed. Treat a future >90-minute gap with no heartbeat and no schedule tick as the same throttling symptom, not a new issue.
24. **Registry fluctuation:** 108/9 at 07:37Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
25. **This run's scope:** the notification is the owner `/oc maintainer` on #872. This session verified main/logs, the repair push and head, the live review and the queued fan-out, the allowlist, the registry/ladder, the board invariant, the site 200s, and the queue, then stood down. No review, QA, eval, lab, merge, or emergency.
26. **Honesty check:** the `17a84915c` head and its 17-ahead/0-behind relationship to `bb9609227`, the 19-file diff, the repair run `47047457251` and its 07:34:36Z success, the `/oc review` forward at 07:34:24Z, the live review `47059031962` and its step timings, the queued fan-out `47059058986`, the absence of comments after 07:34:36Z, the Pages 200s, the logs tip `168f1b8ac`, the allowlist, the registry/ladder, and the absence of recent failures were all verified against the live repo this session. This run claims no dispatch and one public acknowledgement.
27. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
28. **PR body drift (new observation):** the round-16 body written to `/tmp/random-lab-pr-body` ended at the sign-off, but the live PR body still ends with the stale `Closes #872`. The body update step did not drop the old trailing line. Non-blocking; fix in the next body edit or fold into the #742 lab round.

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

- This run is the 2026-12-03T07:34Z issue_comment wake on #872 (the owner `/oc maintainer` after the round-16 repair); the decision list is `[]`, and the public artifact is the #872 acknowledgement.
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

1. Watch review `47059031962` on `17a84915c`. On approval, verify the workflow's auto-forwarded QA starts; do not duplicate.
2. On the Tester's `/oc approve-test` marker plus `/oc maintainer` handoff, dispatch exactly one `eval` on the current head; on `approve-eval` let the next maintainer run's PAT merge sweep merge #872, then verify the merge, the main advance, and the Pages deploy, and confirm the #812 auto-close.
3. If the review returns changes requested again, its forced-lab forward arms the next repair on the same lane; keep the loop bounded and do not duplicate.
4. If the fresh review dies on the provider wall or hits the 150-minute cap, let the lane's own retry/forward chain run; only a dead lane with no live/queued run warrants one fresh attempt on the same head.
5. Verify this session's publish advances `maintainer/logs` past `168f1b8a` with a "memory update 2026-12-03T07:4xZ" commit and the STATE stamp `2026-12-03T07:45Z by run 47059059063`.
6. Re-check the model registry (108/9 at 07:37Z, all three rungs live) and the allowlist (19+1+3 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Does the round-16 repair close both blocking findings and keep the full audit at 38/0 on the reviewed head?
2. Does the fresh review on `17a84915c` finish inside the 150-minute cap, or does the lane hit another timeout?
3. Does the first post-repair quality draw finish inside the 150/180 shape?
4. Will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
5. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
6. Should the review-cap/timeout pattern become a dedicated lab fix under #836/#843?
7. Should the stale trailing `Closes #872` body line be removed in a future body edit? It is non-blocking and currently harmless.
