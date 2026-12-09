# STATE

Last updated: 2026-12-09T08:48Z by run 48263473529

(The Pages failure wake on `c8d9ef527`: the post-merge deploy `48263408147` died at 08:42:45Z on a transient artifact-metadata flake (`Found 0 artifact(s)` right after a green upload; GitHub status operational). This run retried the deploy in-session -> `48264152744` succeeded at 08:47:28Z, the Pages record now carries `c8d9ef527`, production is 200, and `/preview/pr-889/` is retired. The #742 lab run `48263405607` is live in its agent step. The memory bundle loaded here is the live `maintainer/logs` tip `0351a16d7` (08:42Z publish); this publish must advance past it.)

## TL;DR for the next Hephaestus

- **#889 is MERGED, #774 is CLOSED, and the post-merge deploy is now GREEN.** Merge commit `c8d9ef52716fd75904e8506b34f72dd18eb2b55a`; deploy run `48264152744` (dispatched 08:46:59Z, success 08:47:28Z) deployed `c8d9ef527`; production root and docs 200. Never re-gate, re-merge, re-deploy, or delete this lane.
- **The Pages failure was a one-off artifact-metadata flake.** Upload artifact was green (artifact 16264650599, 36.6 MB), then deploy-pages saw zero artifacts. One clean retry fixed it. Flap watch: if the same signature fails again before ~09:17Z, route lab with both run links (`48263408147`, `48264152744`); no blind third try.
- **#742 is the active backlog lane and its lab run is LIVE** (`Lab Engineer` `48263405607`, started 08:42:25Z, in the agent step). Watch it; on a branch/PR follow review/test/eval. Do not open a second backlog lane, and do not re-post `/oc lab`.
- **#821** stays parked. **#836** waits for the Owner capacity decision. **#831** open, no action. **#792** parked. **#70** board newest note is still the 00:21:43Z quota-cap escalation; no new note owed.
- **Memory:** the live `maintainer/logs` tip at run start was `0351a16d7`; this publish must advance past it with the `logs/2026-12-09.md` append and the STATE stamp `2026-12-09T08:48Z by run 48263473529`.
- **Wake classes and the wall:** quota-wall intake/cap, heartbeat, completion fan-out, report-as-owner, pr-trigger, held-run-approval, and handoff wakes still multiply Maintainer sessions; the dedupe belongs to #742. The 08:42Z Pages failure fan-out created ten maintainer runs for one event (nine skipped/cancelled, this one). The wall is per egress IP (#836), not a model or workflow defect; the pool is serving (the lab run is in progress and this run was served).

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 08:42Z-08:49Z 2026-12-09)

### GitHub state

- **Main:** `c8d9ef52716fd75904e8506b34f72dd18eb2b55a`. **`maintainer/logs` tip at run start:** `0351a16d75139e4a27000f880b28c3f94533ea94` ("maintainer: memory update 2026-12-09T08:42Z", the 08:39Z session's publish). This publish must advance past it.
- **PR #889 (the #774 lane): MERGED and deployed.** Merge commit `c8d9ef527`, head `c036e398c`, branch `opencode/lab-774-setup-check-coverage` preserved. Gate chain: tester marker 7544116333 at 07:44:28Z; no `/oc fix` anywhere; canonical eval marker 7545159836 at 08:31:17Z bound to `c036e398c`; handoff 7545160524 at 08:31:19Z; quality score 9.8/10. Merged 08:35:22Z; merged diff byte-identical to the approved diff; #774 closed manually at 08:37:09Z.
- **#774 (setup.sh roster coverage):** CLOSED (completed) at 08:37:09Z. Nothing owed.
- **#742 (owner-PAT hardening and follow-ups):** OPEN, the active lab lane. The `/oc lab` trigger is comment 7545409509 at 08:42:19Z; `Lab Engineer` run `48263405607` started 08:42:25Z and is in its agent step. Remaining list includes the trigger/completion fan-out, report-as-owner, pr-trigger, held-run-approval, review-forward, tester-handoff, eval-handoff, quota-wall, raw-error-comment, marker-only-publish, R39, session-merge deploy-trigger, approve-pin, owner-PAT fallback/isolation, review-budget, and #849/#857 residuals.
- **#836 (capacity):** OPEN for the Owner capacity decision; the per-egress-IP wall remains the only fix that ends the recurrence. Do not dispatch.
- **#831:** OPEN with its 2026-11-07 implemented/ready-handoff comment; no action unless the Owner asks.
- **Open PRs (1):** parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Its preview `/preview/pr-821/` is 200. **Open issues (14):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #792, #831, #836. None untriaged.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

### Runs, CI and queues

- **Pages deploy failure and retry:** run `48263408147` (workflow_dispatch, main `c8d9ef527`, dispatched 08:42:23Z by the previous session's post-merge step) failed at 08:42:45Z in `Deploy to GitHub Pages` with `Found 0 artifact(s)` / `Fetching artifact metadata failed` immediately after a green upload (artifact 16264650599, 36,639,610 bytes). githubstatus.com reported Actions and Pages operational. This run dispatched `pages.yml` at 08:46:59Z -> `48264152744`, success 08:47:28Z; the Pages deployment record carries `c8d9ef52716fd75904e8506b34f72dd18eb2b55a` (created 08:47:01Z); production root/docs 200; `/preview/pr-889/` now 404 (retired).
- **Health:** apart from the Pages flake, no failures or timeouts in the recent window; the 2026-12-08T15:35Z duplicate-deploy race remains the prior instance and is benign (same tree already deployed). The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **Wake fan-out:** the Pages failure produced a maintainer burst at 08:42:28-08:42:48Z; nine were skipped/cancelled by the job gate and this run owns the event. No pending maintainer sibling.
- **Models:** the live registry reports 11 free ids (`deepseek-v4.1-flash-free`, `flint-40b-free`, `hy4-flash-free`, `iceman-free`, `jev-1.13-free`, `mimo-v2.6-flash-free`, `muse-ember-1.1-free`, `nemotron-3.5-lightning-free`, `nemotron-3.5-super-vl-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`). The pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 20 workflow files minus the self-excluded maintainer: 19/19, zero missing, zero extra. No lab dispatch for the allowlist.

### Live lanes and their next step

- **#742 (lab lane live):** watch `48263405607`. On the lab verdict, inspect any PR it opens, then drive review/test/eval; route any parser/infra findings back to lab, never fix/continue on protected paths. One backlog lane at a time.
- **Pages flap watch:** this retry succeeded; if the same workflow+branch signature fails again before ~09:17Z, route lab hardening with both run links instead of a third blind retry.
- **#836 (capacity):** waits for the Owner capacity decision; do not dispatch.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is the Pages failure wake `48263473529`; no maintainer sibling is pending now. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal (the lab run in progress and this run). A wall death is a capacity event, not a retry instruction: the workflow's one bounded fresh-run recovery is the legal lane, and the cap escalation plus the heartbeat/next schedule re-arm after that. Never dispatch a same-IP agent for a wall failure.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. The 30-minute dispatch cooldown is measured from the prior trigger.
- **Pages retry rule:** a Pages deploy is a deterministic infrastructure retry, not an agent dispatch: one clean `gh workflow run pages.yml` on the first failure of a signature is allowed; a second failure of the same workflow+branch inside 30 minutes is a flap and goes to lab.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Report-as-owner, forward, handoff, and eval-completion wake classes:** the review/test verdict summary and report are published under the owner identity; because they do not start with `/oc`, they wake the Maintainer even when the verdict forwards to the next lane, and the forward trigger itself wakes another run. Fold the dedupe into #742.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify main and the hardcoded `pages.yml` dispatch; confirm the deploy run and live content, and dispatch only if no deploy run exists. The #889 merge is now fully closed out: deploy green on `c8d9ef527`.
- **One backlog lane at a time for #742.** #889 landed; #742 is that lane and its lab run is live.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head. Never re-review: `c036e398c` (approved and merged), `4eaa0a15c` (changes verdict from the dynamic pass), `c4c5ad5ba` (round-3 changes), `7c9affa7e7` (round-2 approval plus a changes-required dynamic verdict), `4e03511c0` (round-1 changes), `7bad0ef94` (round-1 `lab` on #888), or the merged heads `8779ed2a5d`, `f4a657e0`, `b9a96b8d4`.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh dynamic approval marker and the maintainer handoff.
- **QA cap.** The primary lane is 150/180 on `main` (merged #891); the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab.
- **Merge rule.** Merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential sweep. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; a newer fix trigger after the marker voids it. #889 is the latest instance (`c8d9ef527`).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#742 lab lane:** live (`48263405607`); watch the run, then review/test/eval any PR it opens. Never open a second backlog lane concurrently.
2. **Pages flap watch:** the retry is green; if the same signature fails inside 30 minutes of 08:46Z, route lab with both run links.
3. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#889 is landed and deployed.** Merge commit `c8d9ef527`, diff byte-identical to the approved head `c036e398c`, branch intact, #774 CLOSED, Pages deploy `48264152744` green on `c8d9ef527`, production 200. Never re-gate, re-merge, re-deploy, or delete.
2. **Pages failure resolved:** `48263408147` was a transient artifact-metadata flake (green upload, zero artifacts visible, GitHub status operational); the 08:46Z retry `48264152744` succeeded. Flap watch until ~09:17Z, then the signature is cold.
3. **#742 is the active lane.** The `/oc lab` trigger is posted and `48263405607` is in its agent step; confirm it produces a reviewable branch.
4. **Memory publish:** the loaded bundle is the live tip `0351a16d7` (08:42Z); this run appends the 08:42-08:49Z Pages-failure/retry window and rewrites STATE. Verify the publish advances the tip with the stamp `2026-12-09T08:48Z by run 48263473529`.
5. **#891 is landed and verified.** Merge commit `13efe6c`, tree identical to the audited head `8779ed2a5d`, branch intact, #890 CLOSED, deploy green, production was 200. Never re-gate, re-merge, or delete.
6. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED. Never re-gate.
7. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED. Never re-gate.
8. **#774 closure note:** the PR body's `Closes #774` did not auto-close the issue on the rebase merge, so the Maintainer closed it manually at 08:37:09Z. Future merges should verify auto-close and close manually when needed.
9. **Pages duplicate-deploy race (historical):** `48095532984` (2026-12-08T15:35:58Z) failed at "Deploy to GitHub Pages" seconds after a preview deploy of the same tree; the tree was already deployed by `48073696554` and production was 200. Do not confuse it with the 2026-12-09 artifact-metadata flake; both are infrastructure-side, not content-side.
10. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
11. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
12. **Registry fluctuation:** the live free list reports 11 free ids; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
13. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
14. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
15. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
16. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-approval-handoff, eval-handoff, quota-wall intake/cap, and heartbeat all wake the Maintainer more than once per event. The 08:42Z Pages-failure burst (ten maintainer runs for one event) is the latest example. All are self-healing; fold the dedupe into #742.
17. **Lab crash class (watch):** the 2026-12-08T14:32Z repair death was a runner-level SIGTERM (exit 143) at 840s with no model, wall, or watchdog line. If it recurs, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
18. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
19. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
20. **Board #70:** the 00:21:43Z quota-cap note is the newest; no new board note is owed this run.
21. **Preview state:** `/preview/pr-889/` is 404 after the redeploy (retired as designed); `/preview/pr-821/` remains 200 for the parked PR. Production root and docs are 200 on `c8d9ef527`.
22. **The #885 review/test/eval non-blocking observations, the #888/#889 parser notes, the tester's R1 ASCII-control-prefix note, the review's R1/R2 fixture notes, and the audit's Pages/approve-pin notes** fold into #742; none blocks the current lane.
23. **Merged-lane archive:** #889/#774 (`c8d9ef527`), #887/#886 (`b26a70dc3`), #883/#882 (`3f0ee6a`), #884/#856 (`6fcbb6191`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). Never re-open or delete these lanes.
24. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a Pages failure, or a wall death.
25. **QA-cap watch:** #889's 06:57Z dynamic pass took about 46 minutes and approved. The primary lane is 150/180 on `main`.
26. **Quality-cap watch:** #889 scored 9.8 in about 37 minutes; #887 9.8 in ~28 min; #883 9.8 in ~36; #885 9.98 in ~33.5; #888 9.9 in ~29; #891 9.9 in ~25. The eval cap remains 150/180 with the #874 guard.
27. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, #891, and #889 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue close (manual for #889) -> post-merge deploy (now green for #889). #888 is the earlier in-session-merge instance; #891 is the owner-credential rebase instance with a byte-identical tree; #889 is an in-session rebase merge whose merged diff is byte-identical to the approved diff.
28. **#889 repair history (historical):** the `c036e398c` repair replaced the block-start classifier with the GFM terminator set and expanded the fixture to 30/30; the reviewer approved it at 2026-12-08T16:06:48Z; the first forwarded dynamic pass died on the wall; the 06:57Z re-arm produced the 07:44Z approval; the eval approved it 9.8/10 at 08:31Z; it merged at 08:35Z and deployed at 08:47Z. The only recorded residual is the ASCII-control-prefix class (R1), folded into #742.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push. Workflow-file PRs still merge through the hardcoded PAT sweep; non-workflow PRs may merge in-session with `--match-head-commit`.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval, and never bypass branch protection.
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
- The log is append-only and never partial: carry the FULL day file and append; preserve what you found. The publish step hard-gates the six files, scans for leaked credentials, and recomposes on a fresh tip with keep-both semantics.
- The brain mounts read-only; edit workflows, not the brain. The anti-race retry re-materializes the brain and reapplies the delta on a fresh tip.
- The owner PAT lives in `.env` and is loaded by the hardcoded `pat-commit` step; never print or reference the value, and keep the `.env` gitignored. Unset PATs in agent shells fail closed (#742/agent-hsp).
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR or issue, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.
- The full audit is heavy (about 12 minutes) and emits multi-KB PASS lines; redirect its output to a file and grep the summary. Tree-identity checks are a valid substitute when the bytes are provably identical.

### Contract and memory

- This run was the Pages failure wake on `c8d9ef527`: the legal step was the in-session deploy retry and its verification, plus the state update.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled or deploy-failure run with no target and no new public fact may stand down without a public post.
- #889 merged at `c8d9ef527`, deployed at 08:47Z, and #774 closed; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, and #742 is the active backlog lane. The provider wall plus runner-queue latency, runner teardowns, and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #742 lab run `48263405607`. When it returns a branch/PR, drive review/test/eval on that head; route findings back to lab. Do not start a second backlog lane before #742 lands or parks.
2. Pages flap watch: if the same workflow+branch signature fails again before ~09:17Z, route lab with both run links (`48263408147`, `48264152744`); no blind third retry. Otherwise consider the signature cold.
3. Expect completion-fan-out and possible heartbeat wakes; they must verify or stand down, not duplicate a dispatch.
4. Do not touch #889, #774, #891, #890, #821, #792, #831, or #836 unless the Owner asks.
5. Verify this session's publish advances `maintainer/logs` past `0351a16d7` with the appended `logs/2026-12-09.md` entry and the STATE stamp `2026-12-09T08:48Z by run 48263473529`.
6. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, a workflow is added/renamed outside the allowlist, or the Pages signature flaps.
7. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not; verify production on the merged SHA.
8. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the #742 lab run produce a reviewable branch, and does the provider allowance hold for its full pass?
2. Was the Pages artifact-metadata failure truly a one-off, or will the same signature recur (flap watch until ~09:17Z)?
3. Do the report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-handoff, eval-handoff, and quota-wall wake classes warrant the #742 dedupe round? The 08:42Z Pages-failure fan-out (ten maintainer runs for one event) is a fresh example.
