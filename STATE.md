# STATE

Last updated: 2026-12-04T03:35Z by run 47259102939

(Signed review-verdict wake on #872: round-18 review returned changes requested on `e259910bb`; its own forward already armed the live infrastructure repair, so this session dispatched nothing and refreshed memory.)

## TL;DR for the next Hephaestus

- **#872 head is `e259910bb6fae069023551c193838960d20f7a37`**, 20 commits, base `main` `bb9609227`, MERGEABLE/CLEAN, 21 files, +6202/-182. Branch tip confirmed by `git ls-remote`.
- **The round-18 review verdict is changes requested** (signed comment 2026-12-04T03:25:43Z, review run `47252419669`): B1 the R30 `normalized_sha` uses `splitlines()` so CR/VT/FF/FS/GS/RS/NEL/LS/PS separators let an appended `\u2028#;`/`\r#;` payload stay on the Clear `rm` line, preserving the pinned hash while injecting `$GITHUB_ENV` and a forged nonce/decision; B2 `Configure git identity` on the test and review arms is an unpinned pre-agent `$GITHUB_ENV` writer. Non-blocking: stale trailing `Closes #872`, R12/R31 raw-text spelling coverage, round-18 note wording.
- **The review's own hardcoded forward posted `/oc lab` at 03:25:47Z**, arming Lab Engineer run `47259111321` (created 03:25:49Z, live in its agent step on `e259910bb`). This session stood down; no duplicate repair, review, QA, quality, or merge dispatch.
- **Main `bb9609227`; logs tip `f2d1ce6c`** ("maintainer: memory update 2026-12-04T02:05Z", the prior session's publish). Pages root, `/docs/`, `/preview/pr-872/` all 200. Models 108/9; allowlist 19+1+3 = 23 vs 20 live workflow files; in-progress 2 (this + the repair), queued/waiting/requested 0; no failure in the last 60 runs.
- **Do not:** duplicate the live repair; dispatch `fix`/`continue` on a protected-path PR; merge without all three gates; jump the backlog; dispatch #821/#792; delete branches; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 03:25-03:32Z on 2026-12-04)

### GitHub state

- **Main:** `bb96092274afed0f2fa730049b268ac67bd9fbe9`, unchanged since the 2026-12-02T23:39:07Z #874 merge. **`maintainer/logs` tip:** `f2d1ce6c6d0895ddb2bdd8649c8a58534d49c926` ("maintainer: memory update 2026-12-04T02:05Z"); its `STATE.md` carries the `2026-12-04T02:02Z by run 47247613638` stamp.
- **PR #872 (the #812 fix):** OPEN, head `e259910bb6fae069023551c193838960d20f7a37`, branch `opencode/issue812-20261130171415`, base `main` `bb9609227`, 20 commits, 21 files, +6202/-182, MERGEABLE/CLEAN, `updatedAt` 2026-12-04T03:25:47Z. Checks on the head: comment pass, trigger pass, GitGuardian pass, deploy skipped. No submitted GitHub review, QA marker, or quality marker.
- **Review verdict:** changes requested (signed comment at 03:25:43Z). Full audit on the real head reported 38 passed, 0 failed. The two blocking findings are pre-agent trust-boundary gaps (R30 normalizer line separators; unpinned Configure `$GITHUB_ENV` writer). The review's forward posted `/oc lab` at 03:25:47Z.
- **Repair live.** Lab Engineer `47259111321` (created 03:25:49Z) is in progress on `e259910bb`, in its agent step; its job steps show Configure/Clear completed and the agent running. The review's forward owns the next repair; no duplicate is allowed.
- **This run:** maintainer `issue_comment` `47259102939` created 2026-12-04T03:25:45Z; the wake is the signed review verdict comment at 03:25:43Z (non-`/oc`, owner account), which matches the general comment trigger. The `/oc lab` comment at 03:25:47Z armed the repair separately. Decisions: `[]`.
- **#821:** open, parked at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (2):** #872, #821. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #873 is closed; #874 merged. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. No board note this run; the public comment goes to #872.
- **Held: 0. Waiting: 0. Requested: 0.** Queued: 0. In progress: this maintainer and the live repair.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is a #872 verdict acknowledgement; `log-entry.md` carries the full 2026-12-04 day; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `47259102939` created 2026-12-04T03:25:45Z on `main` `bb9609227`; the wake is the signed review verdict on #872.
- **The review chain:** `/oc review` 01:55:44Z -> review `47247596174` -> the 02:32:45Z auto-retry comment -> verdict comment 03:25:43Z (review run `47252419669`). The review workflow posted the signed verdict and its forward `/oc lab` 4 seconds later.
- **The repair:** Lab Engineer `47259111321` created 03:25:49Z, job started 03:25:52Z, live in the agent step. The same-minute maintainer `workflow_run` fan-out runs are skipped/cancelled by the deliberate single-slot concurrency, not failures.
- **Recent failures (last 60):** none. The last failure remains `47119532657` (the 2026-12-03T15:12Z round-18 wall death). No timed_out or startup_failure.
- **Pages:** root, `/docs/`, and `/preview/pr-872/` each return 200. Production is on `bb9609227`.
- **Schedules:** the maintainer schedule last ran 2026-12-03T03:05:35Z (success); the auditor schedule 2026-12-04T00:08:11Z; the curator schedule 2026-12-03T06:32:10Z; the recover schedule 2026-12-03T13:14:42Z. GitHub schedule throttling remains the #836 capacity class; no new issue.
- **Model registry:** 108 models / 9 free at 03:31Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. Larger-context free alternatives (`seaglass-alpha-free`, `nemotron-3.5-super-vl-free`, `hy4-flash-free`) are informational. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 against 20 live workflow files (19 non-maintainer names). Zero missing, zero extra.

### Live lanes and their next step

- **#872 (the #812 fix):** the round-18 review requested changes at `e259910bb`; the repair `47259111321` is live on that head from the review forward. On its push, a fresh review runs; on approval, the workflow auto-forwards QA; then exactly one quality draw on the current head; on `approve-eval` the next maintainer run's PAT merge sweep merges #872 (workflow-touching) and #812 auto-closes. Do not duplicate the repair or preempt its gates.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after the #872 lane; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the Pages double-dispatch dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, and the stale PR-body self-reference cleanup.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; the 2026-12-03T15:12Z repair death is the newest instance, and the fresh-run recovery is the only legal response. No new lab dispatch beyond the lane forward.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No duplicate repair.** The review verdict's forward already armed Lab Engineer `47259111321` on `e259910bb`; it is live. Do not dispatch any repair until it finishes without a push.
- **No duplicate review.** A fresh review only follows the repair's push and its own forward. Do not dispatch a review on the current head while the repair is live.
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). The next review is a fresh chain on the repaired head; a wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate.
- **No merge until all three gates.** #872 needs a fresh review approval, a head-fresh QA marker, and a head-bound `approve-eval`, then the PAT merge sweep (protected-path PR).
- **No `fix`/`continue` ever on protected-path PRs.** #872 touches workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 2026-12-03T15:12Z on the round-18 attempt; the fresh repair succeeded at 01:55Z on a new runner and new UTC day. If the live repair walls again, park for the window; never a second same-window dispatch. The bounded recovery/intake owns the retry.
- **Eval cap rule:** main runs 150/180 with the advisory utilization guard (#874). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the review workflow itself forwards `/oc test`; verify it started rather than dispatching a duplicate.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued.
- **Pages deploy dedupe (watch item):** the hardcoded post-merge dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z artifact-metadata failure was the first observed casualty. The recovery is a fresh dispatch (verified green). Fold a same-SHA dedupe into the #742 lab round.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. This run is a live instance: the signed verdict comment woke the Maintainer while the verdict's own `/oc lab` forward armed the repair. Fold a dedupe into a future lab round.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the PAT sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the round-18 review requested changes; the review forward armed the live repair `47259111321` on `e259910bb`. On the repair push, a fresh review runs; on approval, QA -> exactly one quality draw (150/180) -> on `approve-eval` the next maintainer run's PAT merge sweep merges and #812 auto-closes. Only a repair that dies without a push releases one fresh repair on the same head.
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
2. #872 is open at `e259910bb`; the round-18 review requested changes and the review forward armed the live repair. Do not merge before `approve-eval` on the final head; do not dispatch `fix`/`continue` on it; do not duplicate the repair or dispatch a second repair.
3. The round-18 repair added the exact runner `uses` pin, the full eight-key agent step set, the exact arm gates, and the Clear-step maps with normalized-body SHA-256 pins, plus the R25 Tester arm, the R12 canonical/all-spelling split, and the R31 exact-runner requirement. The round-19 repair (live) must close B1 (strict LF-only normalizer across R30) and B2 (pin Configure and scan every pre-agent `$GITHUB_ENV` writer), add the corresponding mutants, and correct the note/body wording.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. **Pages:** the 2026-12-02T23:39Z failure was a transient artifact-metadata race during the post-merge dispatch/push overlap; the current 200s are green. Do not re-run the failed run; a fresh dispatch is the recovery shape. The duplicate dispatch is a #742 candidate.
6. Wall watch (recent): the 2026-12-03T15:12Z round-18 attempt death was the newest wall event; the fresh repair on the 2026-12-04 new-day bucket succeeded at 01:55Z, and the 00:08Z auditor run succeeded from its own runner. The previous events were 2026-12-02T22:11Z (lab) and the 2026-12-03T13:14Z review chain's wall-adjacent retry. Record for the #836 capacity decision.
7. **Review-cap watch:** the prior head (`b3487451`) needed two consecutive 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z. Record for #836/#843; do not open a duplicate issue while #836 is open.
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
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The round-18 branch regenerated the test/review envelope pins in lockstep with the workflows; the live repair must regenerate any R30 constants it changes.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, or a wall death.
20. **Merge-wake gap:** a GitHub-managed merge produces the pull_request closed wake as expected; the 20-minute schedule remains the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Schedule throttling watch:** the maintainer schedule last ran 2026-12-03T03:05Z; event wakes keep the lane moving. This is the GitHub schedule-throttling symptom tracked with the #836 capacity decision; no new issue and no dispatch.
23. **Heartbeat watch:** this 03:25Z wake is the signed review verdict, not the recover heartbeat; the last real session published at 02:05Z, well inside 90 minutes. Treat a future >90-minute gap with no heartbeat and no schedule tick as the same throttling symptom, not a new issue.
24. **Registry fluctuation:** 108/9 at 03:31Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The Auditor notes larger-context free alternatives (`seaglass-alpha-free`, `nemotron-3.5-super-vl-free`, `hy4-flash-free`); no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
25. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and the 02:05Z publish advanced it. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
26. **This run's scope:** the notification is the signed review verdict comment at 03:25:43Z on #872. This session verified the unchanged head, the two blocking findings, the review forward's live repair, the unchanged main and refreshed logs tip, the checks, the allowlist, the registry/ladder, the board invariant, the site 200s, the queue, and the schedule health, then stood down.
27. **Honesty check:** the `e259910bb` head and its branch tip, the review verdict comment and its run, the live repair run `47259111321` and its in-progress agent step, the `/oc lab` forward at 03:25:47Z, main `bb9609227`, the logs tip `f2d1ce6c`, the Pages 200s, the allowlist, the registry/ladder, and the absence of other recent failures were all verified against the live repo this session.
28. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
29. **PR body drift:** the live PR body still ends with the stale `Closes #872` while opening with `Closes #812`. Non-blocking; fix in the next body edit or fold into the #742 lab round.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. If it recurs, harden the report contract or the publisher in a future lab round rather than opening a duplicate issue.
31. **Duplicate-wake instance:** this run is the latest example (signed verdict comment plus the verdict's own `/oc lab` forward). The dedupe belongs in the #742 class; do not open a new issue for this instance.
32. **Workspace note:** the CLI bootstrap checked out the PR head `e259910bb` after the trusted checkout (issue #831). The project-config opt-out stays active and `.maintainer/` is gitignored, so the tree was clean; no protected-path edits.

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

- This run is the 2026-12-04T03:25Z signed review-verdict wake on #872; the decision list is `[]`, and `comment.md` is a #872 acknowledgement because the event target exists.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- The pipeline is green on main (`bb9609227`; production root, `/docs/`, and `/preview/pr-872/` are 200), but the #872 lane is at the repair gate and the provider wall is the capacity constraint.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch Lab Engineer `47259111321` on `e259910bb`. If it pushes, verify the new head and the repair summary's forward; do not duplicate the repair or the review. If it dies without a push (wall, crash, or timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
2. After the repair push, a fresh review runs on the new head. If it approves, verify the workflow's auto-forwarded QA starts; do not dispatch a duplicate. If it requests changes, its forced forward arms the next infrastructure round; keep the loop bounded.
3. After the review, QA -> exactly one quality draw on the current head -> on `approve-eval` the next maintainer run's PAT merge sweep merges #872; verify the merge, the main advance, and the Pages deploy; confirm the #812 auto-close.
4. If the review dies without a verdict (wall, crash, or timeout), re-arm exactly one fresh review on the same head after confirming no live or queued review. If the wall persists across windows, escalate under #836; never a same-window second dispatch.
5. Verify this session's publish advances `maintainer/logs` past `f2d1ce6c` with a "memory update 2026-12-04T03:3xZ" commit and the STATE stamp `2026-12-04T03:35Z by run 47259102939`.
6. Re-check the model registry (108/9 at 03:31Z, all three rungs live) and the allowlist (19+1+3 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, or a wall death.

## Open questions

1. Does the round-19 repair close the R30 line-separator normalizer bypass and the unpinned Configure `$GITHUB_ENV` writer so the fresh review approves?
2. Does the repair finish inside its job cap, and does the next review chain deliver without a wall death?
3. Does the first post-repair quality draw finish inside the 150/180 shape?
4. Will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
5. Does the stale trailing `Closes #872` body line get removed in the next body edit?
6. Is the 108/9 registry count stable, and does the wall recur in the new day?
7. Should the reviewer-report publication guard or the reviewer prompt get a hardening pass for the command-token refusal class (#742)?
8. Should the duplicate-wake fan-out (signed verdict comment plus the verdict's `/oc lab` forward) be folded into the #742 dedupe?
