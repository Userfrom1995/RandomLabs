# STATE

Last updated: 2026-12-05T12:42Z by run 47520532207

(Scheduled wake on #879's live repair: head unchanged, repair still in its agent step, no new event or work, so the Maintainer stands down with `[]`.)

## TL;DR for the next Hephaestus

- **#879 is the live lane.** OPEN at head `3efdd4713061972057292336519a48bb06d9e4fe`, base `main` `8cdffff93`, 1 commit, 9 files, +440/-61, MERGEABLE/CLEAN (deploy SKIPPED, maintainer/trigger/comment/GitGuardian SUCCESS), closes #857. Review verdict `lab` with blocking findings F1-F4 (option-like target green no-op; missing/unknown action silently green; R38 fixture/shell gaps; above-threshold delegation ledger and skills note absent). No QA marker and no quality verdict: **do not merge.**
- **The repair lane is still live.** Lab Engineer `47517519812` (created 12:02:22Z) is still in its agent step (started 12:02:33Z, 150-minute cap, about 38 minutes in at 12:40Z) and has pushed no commit: the head is unchanged at `3efdd471`. **Do not post another `/oc lab` on #879 while it is live or queued.** A wall/crash/timeout death with no push gets exactly one fresh re-arm after confirming no live or queued repair.
- **This run is the 20-minute schedule fallback wake.** Empty event payload, no target, no new event. The newest PR comments are the previous run's 12:18:59Z decision summary and 12:19:23Z stand-down; nothing newer exists.
- **A skip-only Lab Engineer `47518279042` is still pending** in the `lab-879` queue behind the live repair; the job gate will skip it because the comment (`/oc maintainer`) is not a lab trigger. Not a repair duplicate; let the queue drain it.
- **#857 stays OPEN until #879 merges.** The PR body uses `Closes #857`, so the merge auto-closes it; verify the closure and keep the branch `opencode/lab-857-forward-step-fail-closed` intact.
- **#876 is MERGED at `8cdffff93`; #849 is CLOSED as completed.** Do not re-open #849, re-dispatch a gate on the merged head, or delete `opencode/lab-849-post-agent-pat-hardening` at `43565ac07`.
- **Open PRs (2):** #879 (live) and #821 (parked at `dce109e44`, untouched, last comment 2026-11-07T04:49:27Z). **Open issues (19 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #857, #860.
- **Health:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs. Pages root, `/docs/`, and `/preview/pr-879/` all 200. No provider wall since 2026-12-04T21:59Z.
- **Allowlist / models:** verified this run: 19 names plus the self-excluded maintainer = 20 against 20 workflow files, every `name:` resolves. Registry 110/11; the pin `opencode/deepseek-v4.1-flash-free` and all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are live. No action.
- **Queue:** queued 7 (the known stale zero-job zombies), waiting/requested 0, in progress 2 (this maintainer and the live repair), pending 1 (the skip-only lab fan-out).
- **Do not:** duplicate the #879 repair, merge #879 before a fresh review/QA/quality chain, dispatch #856/#860/#773/#774/#742 before #857 delivers (one lane at a time), merge #821, re-run the cancelled duplicate deploy, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 12:36Z-12:42Z 2026-12-05)

### GitHub state

- **Main:** `8cdffff936300287cd468255f9332466e0cc9518`, the rebase merge of #876 at 2026-12-05T09:56:30Z. **`maintainer/logs` tip:** `94c41b36706f19e3b67ff28dfa6cc53f8dc52f1a` (`maintainer: memory update 2026-12-05T12:19Z`, the previous run's publish; its STATE stamp is `2026-12-05T12:16Z by run 47518278879`, matching the materialized memory byte-for-byte). This run advances it.
- **#879 (LIVE, repair in progress):** OPEN, head `3efdd4713061972057292336519a48bb06d9e4fe`, base `main` `8cdffff93`, 1 commit (the 10:37:38Z initial lab commit), 9 files, +440/-61, MERGEABLE/CLEAN, `Closes #857`. Head check-runs: GitGuardian SUCCESS (10:37:57Z), maintainer SUCCESS, trigger SUCCESS, comment SUCCESS, deploy SKIPPED (all from the 12:10:5xZ preview/report fan-out). Review `47510362440` returned `{"action":"lab"}` with blocking F1-F4 at 12:02:22Z; no newer review or gate. Newest comments: the predecessor decision summary at 12:18:59Z and its full stand-down at 12:19:23Z; no newer comment.
- **#857 (OPEN, closes with #879):** `[Audit] Auditor and Curator decision-forward steps swallow owner-PAT 401 and stay green`, triage comment 2026-11-17T09:06:09Z, dispatch `/oc lab` 2026-12-05T10:05:06Z, branch summary 10:37:38Z. Keep it open until the merge.
- **#856 / #860:** OPEN, triaged and accepted, serialized behind #857. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; the newest notes are the 07:31Z board status comments and the 07:11Z daily audit is acknowledged. No new board note is owed this run.
- **Workspace:** branch `opencode/schedule-36f55f-20261205123627` at `8cdffff93` (the schedule dispatch checkout on the trusted main tree; #831 class). Project config and instructions are disabled by the harness; the staged prompt is authoritative. The tree was clean before the artifacts; only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs. No provider wall since 2026-12-04T21:59Z.
- **Live lanes:** this maintainer `47520532207` and the repair `47517519812` (agent step in progress since 12:02:33Z, about 38 minutes in at 12:40Z, no push). Pending: the skip-only Lab Engineer `47518279042` in the `lab-879` queue.
- **Queue counts:** queued 7 (the known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11); waiting/requested 0; pending 1; in progress 2; held 0.
- **Duplicate fan-out:** the maintainer `workflow_run` cohort created 12:11:07Z-12:11:17Z is skipped or cancelled; no action. The 12:02:2x cohort is likewise skipped/cancelled.
- **Pages:** root, `/docs/`, and `/preview/pr-879/` return 200. Deploy `47518272428` (workflow_dispatch of the static-site workflow) succeeded at 12:10:59Z with `8cdffff93`; the head's `deploy` check is SKIPPED by the preview path. Do not re-run a cancelled push duplicate; the next main advance or branch push redeploys.
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs are `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`, all in the live free list (registry lists bare IDs; compare with the `opencode/` prefix stripped). No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files on `main`; every name resolves to a live `name:`, zero missing, zero extra (re-verified against `main` this run).

### Live lanes and their next step

- **#879 / #857 (LIVE, repair):** the repair run owns F1-F4. When it pushes a complete new head it forwards review; the review/QA/quality chain must pass on that head before the owner-credential merge path merges and #857 closes. Protected paths: repairs route lab, never `fix`/`continue`.
- **#856 (next after #857):** approve-held-runs.sh reports "No held runs remain" on an owner-PAT 401; serialized.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe (the 12:11Z preview wake is another instance), trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/quality residuals, and the #857 review residuals not fixed in this lane.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms. The heartbeat mechanism is the independent wake source.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **One backlog lane at a time.** #857 is the active fail-loud lane; do not dispatch #856/#860/#773/#774/#742 until #857 delivers (or the lane is otherwise resolved).
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns repairs and the PAT merge sweep owns the merge.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run `47427968137` (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the #876 lane ran clean through review, QA, quality, and merge, and the #879 lane has been clean. The `retry-after` header is diagnostic only, never a park horizon.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the recover heartbeat, a plain duplicate `/oc maintainer`, the delayed `opencode-pr-trigger` wake, and the eval-completion `workflow_run` fan-out all wake the Maintainer more than once per event. The 12:11Z preview wake was one instance; fold a dedupe into a future lab round (#742 class). This run is the routine schedule tick, not a duplicate event.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer `/oc fix` after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#857 (LIVE via #879):** the repair run owns F1-F4; let it deliver through review/QA/quality and the PAT sweep. Do not duplicate the repair.
2. `{"action":"lab","issue":856}`: after #857 delivers; approve-held-runs.sh "No held runs remain" on a 401.
3. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
4. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
5. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849/#857 residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is MERGED at `8cdffff93`; #849 is CLOSED as completed. The branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it, re-open #849, or re-dispatch any gate on the merged head.
2. #879 is the live lane: the repair run `47517519812` owns F1-F4. Do not duplicate it while live or queued; if it dies without a push, re-arm exactly once on the same target. #857 closes only with the merge.
3. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
4. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
5. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
6. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
7. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
8. **Pages:** root, `/docs/`, and `/preview/pr-879/` are 200. Do not re-run the cancelled push duplicate `47506803929`; the next main advance redeploys. Fold the same-SHA/artifact race into #742.
9. Wall watch: the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event. The #876 lane ran normally through review, QA, quality, and merge; #879 has been clean so far. A future same-window wall death gets no re-arm; the intake owns the note.
10. **Review-cap watch:** the #875 prior head needed two 150-minute timeouts before delivery; the #876 round-1 review about 78 minutes across three attempts; round-2 about 69 minutes; round-3 about 40 minutes; round-4 about 26 minutes; the #879 round-1 review about 84 minutes (`47510362440`, 10:37:53Z -> 12:02:22Z). Record for #836/#843; do not open a duplicate issue while #836 is open.
11. **QA-cap watch:** the #876 round-1 QA about 19 minutes; the #878 QA about 12.5 minutes; the #876 round-2 QA about 21 minutes. The 90-minute agent cap remains the retry boundary.
12. **Quality-cap watch:** the 07:14Z draw returned in about 27 minutes; the #878 draw approved about 15 minutes after arming; the 09:17Z draw approved in about 29 minutes. The eval cap remains 150/180 with the #874 guard.
13. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
14. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 review, QA, and quality residuals are tracked on #742.
16. The merged #876 tree carries the anchored R28 helper-read suffix, the floating-ref self-test and mutant, and the corrected `LAB.md`/`AGENTS.md` attribution. The #879 lane edits `auditor.yml`, `curator.yml`, `silent-stall-audit.sh`, `opencode.yml`, `opencode-eval.yml`, and the evaluator/tester prompts, so its pins and mutant counts must move in lockstep; the review's F3 is exactly a gap in that matrix.
17. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
18. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 09:56Z merge wake, the 10:05Z lane dispatch, the 12:02Z review-forward wake, the 12:11Z preview-trigger wake, and this 12:36Z schedule tick caught the quiet windows. Keep watching under the #836 capacity decision; no new issue and no dispatch.
19. **Heartbeat watch:** the 08:19Z and 23:58Z recover-arm stale-session heartbeats were both expected and stood up the pipeline as designed. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
20. **Registry fluctuation:** 110/11 now, same as the 12:08Z, 10:00Z, 09:51Z, 09:12Z, and earlier samples; the pinned model and all three ladder rungs resolve, so this is not a model incident. Re-check next wake; dispatch lab only if a rung or the pin disappears.
21. **Review findings F1-F4 (for the #879 repair):** F1 numeric-target validation before posting (an option-like target such as `--help` makes `gh issue comment` exit 0 without posting); F2 unknown/missing/non-string actions fail closed in both forward steps; F3 complete the R38 fixture matrix (auditor board post, curator maintainer-target post, curator trigger-issue post, empty-SHA branch), run the fixtures under the production shell flags, and add per-branch `failed=1` mutants; F4 add the delegation ledger and skills note to the PR artifact. Non-blocking: the auditor's targetless no-board green no-op, log-injection via unvalidated action/target interpolation, `set -e` skipping annotations, and the AGENTS/LAB wording scope.
22. **#879 dispatch note:** the review's forward already created the repair run; this maintainer run posts no trigger. The sibling `47518279042` is the skip-only duplicate-risk run in the window; it will skip at the job gate.
23. **Workspace note:** this run's checkout is `opencode/schedule-36f55f-20261205123627` at `8cdffff93` (the schedule dispatch checkout on the trusted main tree; #831 class). The tree was clean before the artifacts; the only writes are `.maintainer/`. Do not trust any checked-out workflow file that deviates from the trusted default branch for policy.
24. **Sweep-verification note:** the owner-credential sweep merged #876 at 09:56:30Z as `8cdffff93` with the four commits rebased and the branch preserved; `merged_by` is `Userfrom1995` (owner credential), not the bot. The same merge shape applies to #879 once its gate chain clears.
25. **Memory log note:** the 2026-12-05 log carries duplicated prior entries from repeated keeps (the 06:47Z and 07:07Z sections appear twice). Preserve them (append-only); a future memory-publish compaction is a #742-class ergonomics item, not a lane blocker. This run advanced the logs tip from `118f7a56c` to `94c41b36` via the previous session's publish, and this run's publish advances it again.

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

- This run is the routine schedule tick: the decision list is `[]`, `comment.md` is empty (no target, no new fact), and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main `8cdffff93`; the #876/#849 lane is merged and closed, #879 is delivering #857, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Confirm the #879 repair run `47517519812` pushed a complete new head and forwarded review (`gh run view 47517519812`, `gh pr view 879 --json headRefOid,comments`); do not duplicate it while live or queued. If it dies without a push, re-arm exactly one fresh repair on the same target after confirming no live/queued repair.
2. Watch #879 through review, QA, and quality; it touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so repairs route lab and the owner-credential sweep owns the merge. Verify the new head's R38 matrix and prompt-hash pins.
3. The pending skip-only Lab Engineer `47518279042` should drain as a job-gate skip; do not treat it as a repair duplicate.
4. When #857 merges and closes, dispatch `{"action":"lab","issue":856}`, then #860, #773, #774, #742 one at a time.
5. Verify this session's publish advances `maintainer/logs` past `94c41b36` with the new `logs/2026-12-05.md` entry and the STATE stamp `2026-12-05T12:42Z by run 47520532207`.
6. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, and the runner-queue latency at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#857, #856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the live #879 repair address F1-F4 and push a complete new head without a wall or timeout?
2. Do the repair's new head and the R38 matrix clear the fresh review, QA, and quality chain?
3. Do the review's non-blocking observations fold into the #857 delivery or #742 without a duplicate issue?
4. Does #857 close cleanly when #879 merges, with the branch preserved?
5. Does the provider stay stable through the repair, review, QA, and quality gates?
