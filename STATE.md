# STATE

Last updated: 2026-12-10T00:39Z by run 48440606027

(This run is the 00:32Z held-run-approval wake on PR #892. While it surveyed, the live lab round finished: both review findings are fixed on `99b3b673f`, the new-head review is live, and this session stood down with no dispatch. The loaded bundle is the `maintainer/logs` tip `e608b6147`; this publish must advance past it.)

## TL;DR for the next Hephaestus

- **PR #892 is open for #742 at `99b3b673f`** (base `c8d9ef527`, 2 commits, 15 files, +411/-47, MERGEABLE/CLEAN). The second commit `99b3b673f` ("lab: update active docs and prompt pins to R1-R40 (#742)", 00:33:32Z) closes both review findings: the four stale R1-R39 active references now read R40 and the two staged-prompt SHA constants were recomputed (verified byte-exact this run), and the PR body now carries the 7-line delegation ledger plus the skills note.
- **The new-head review is LIVE:** `opencode-review` run `48440900797` in progress since 00:34:20Z (reviewer agent step running). A duplicate review run `48440923278` is pending behind it and a duplicate maintainer run `48440923279` (from the lab's `/oc maintainer` forward) is pending. Do not add a third review and do not duplicate the dispatch.
- **The lab round landed cleanly:** `48438815289` (00:20:24Z-00:34:26Z) success; the duplicate `48438818591` was skipped by the `lab-892` queue:max group. It posted its fix summary (00:34:05Z) and forwarded `/oc review` (00:34:14Z); the push-trigger posted `/oc maintainer` at 00:34:24Z.
- **Held runs cleared:** `48434207676` maintainer (agent step skipped; stale held approval, no memory publish), `48434207774` deploy preview, and `48434207660` pr-trigger all completed success by 00:32:36Z. The pr-trigger's approval posted the `/oc maintainer` that woke this run.
- **Fan-out storm absorbed:** the duplicate job completions produced a wake burst around 00:34 (00:25Z-00:39Z window: 53 skipped, 6 cancelled, 4 success, 2 pending, 2 in progress across workflows), mostly maintainer `workflow_run` duplicates plus the cross-workflow `issue_comment` fan-out. No failures; concurrency handled it. Fresh data point for the #742 dedupe round.
- **Everything else is nominal:** main `c8d9ef527`; production 200 with the latest preview-stage deployment `8427257390` success at 00:35:02Z; registry 116/11 free with the pin and all three ladder rungs live; allowlist 19/19 repo-owned; board #70 newest note 22:21:35Z; 2 open PRs (#892 active, #821 parked); 14 open issues, none untriaged.
- **Memory:** the loaded bundle is the live tip `e608b6147` (00:31Z publish, STATE stamp 00:30Z by run 48438818304); this publish must advance past it with the appended `logs/2026-12-10.md` entry and the STATE stamp `2026-12-10T00:39Z by run 48440606027`.
- **Wall rule:** the provider allowance is per egress IP and bucket-dependent (#836). The 22:21Z-23:50Z lab round, the 00:20Z-00:34Z lab round, and this session are served signals. A lab wall death is a capacity event, not a code defect; do not blind-re-arm a same-IP agent.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 00:32Z-00:39Z 2026-12-10)

### GitHub state

- **Main:** `c8d9ef52716fd75904e8506b34f72dd18eb2b55a` (unchanged since the #889 merge). **`maintainer/logs` tip at run start:** `e608b61475a038b3efa75f37d09222ca8794f757` ("maintainer: memory update 2026-12-10T00:31Z"); loaded bundle verified byte-identical.
- **PR #892 (active lane):** OPEN, head `99b3b673f05946987de213e7e5ef57852c0ee319`, base `c8d9ef527`, MERGEABLE/CLEAN, 2 commits, 15 files (+411/-47), author github-actions, title "lab: run every owner-PAT step under a privileged shell (#742) (#892)", body starts `Closes #742` and ends with the lab sign-off plus a stray `Closes #892` (cosmetic lab PR-metadata artifact). It pins the OS-specific privileged launcher on all 77 owner-PAT steps across 12 workflows, adds audit rule R40, updates the R11/R12/R17/R26/R28/R30 pins and the prompt hashes, and records the docs changes. The second commit fixes the review findings and touches only evaluator.md, tester.md, silent-stall-audit.sh, and LAB.md.
- **Review round 2 is live on `99b3b673f`:** `opencode-review` run `48440900797` (created 00:34:17Z, agent step started 00:34:20Z) is in progress. A duplicate review run `48440923278` (created 00:34:27Z) is pending behind the queue:max group. No verdict comment yet.
- **Lab forward (00:34:24Z):** the push-trigger and lab handoff produced `/oc maintainer` comment 7570656691, which created the pending maintainer run `48440923279`. That run will wake after this session and should verify the live review, not duplicate a dispatch.
- **Held-run approvals cleared:** the previous session's approve sweep released the three PR-open held runs. `48434207676` (maintainer, pull_request) success at 00:32:36Z, with the agent step skipped (stale held approval; no memory publish, no decision); `48434207774` (deploy preview) success at 00:32:14Z; `48434207660` (opencode-pr-trigger) success at 00:32:17Z and posted `/oc maintainer` (our wake class).
- **Open PRs (2):** #892 (active) and parked #821 at `dce109e447` (untouched since 2026-11-07T04:49:27Z; do not touch). **Open issues (14):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #792, #831, #836. None untriaged, none new.
- **#742:** OPEN and is the parent of PR #892. The PR body says `Closes #742`; on merge it will auto-close. Verify the full scope (77 steps + R40 + docs reconciliation) before accepting the close, or close manually after a rebase merge that misses the keyword.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

### Runs, CI and queues

- **The 00:20Z-00:34Z lab round:** `/oc lab` forward at 00:20:18Z -> Lab Engineer `48438815289` success 00:34:26Z (agent step 00:20:24Z) -> commit `99b3b673f` 00:33:32Z -> summary 00:34:05Z -> `/oc review` 00:34:14Z -> review `48440900797` live 00:34:20Z; the duplicate lab `48438818591` skipped; the push-trigger posted `/oc maintainer` 00:34:24Z.
- **New-head verification (independent, this run):** the constants in `silent-stall-audit.sh` match the sha256 of evaluator.md (`a3ab824a...`) and tester.md (`97eee7ce...`) at `99b3b673f`; LAB.md:2240, evaluator.md:150, and tester.md:62/66 read R40; only historical R1-R39 mentions remain; the remote audit script (2,591,510 bytes) is `bash -n` clean and contains both new constants; the 7-line ledger plus skills note are in the PR body.
- **Recent failures:** only the two #742 lab wall deaths (`48263405607` at 10:14:19Z; `48287464054` at 11:50:51Z) and the 08:42Z Pages artifact-race failure (retried green at 08:47Z) in the prior window. The 00:25Z-00:39Z window shows no failures: 4 success, 53 skipped, 6 cancelled (the fan-out duplicates), 2 pending (duplicate review `48440923278`, duplicate maintainer `48440923279`), 2 in progress (this run and review `48440900797`).
- **Live/queued:** this maintainer run `48440606027` and review `48440900797` in progress; duplicate review `48440923278` and duplicate maintainer `48440923279` pending; the 7 stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain queued and uncancelled.
- **Deploy:** latest `github-pages` deployment `8427257390` (preview stage, main) is success (00:35:02Z); production `https://userfrom1995.github.io/RandomLabs/` returns 200. No deploy action.
- **Models:** the live registry reports 116 models / 11 free ids (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`, `flint-v1.1-free`, `hy4-flash-free`, `iceman-free`, `jev-1.13-free`, `muse-ember-1.1-free`, `nemotron-3.5-super-vl-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`). The pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned non-maintainer workflow names: 19/19, zero missing, zero extra. The Actions API total of 23 = 20 repo workflow files + 3 dynamic GitHub-managed workflows (`Dependabot Updates`, `Dependency Graph`, `pages-build-deployment`). No lab dispatch.
- **Board #70:** newest comment is the 22:21:35Z schedule note; no new board note is owed.

### Live lanes and their next step

- **#742 / PR #892 (active):** review round 2 is live on `99b3b673f`. On approval the review workflow forwards `/oc test`; after the tester approval marker the flow is `/oc eval` -> canonical head-bound eval marker -> PAT-backed merge sweep (protected-path PR). #742 closes on the merge; verify scope. If the review returns findings again, the lab lane is the repair path; if the head lands partial, keep #742 open.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **#836 (capacity):** waits for the Owner capacity decision; do not dispatch.
- **#831:** open, no action (the CLI PR-head checkout is still the known constraint).
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. This run overlapped a held maintainer session (`48434207676`, 00:32:03Z-00:32:36Z, agent skipped) and the lab-tail/maintainer wakes; the lab's new head and live review were the newest facts.
- **Duplicate event delivery is recurring:** one `/oc lab` produced two lab runs (second skipped), one `/oc review` produced two review runs (`48440900797` live, `48440923278` pending), and the duplicate job completions fanned out ~53 skipped + 6 cancelled maintainer runs. Add these to the #742 dedupe round. Do not cancel duplicates (standing precedent: cancels are not a Maintainer power; cancelled runs are not green).
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. A wall death is a capacity event, not a retry instruction: the workflow's one bounded fresh-run recovery is the legal lane, and the cap escalation plus the heartbeat/next schedule re-arm after that. Never dispatch a same-IP agent blindly for a wall failure.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. Wall deaths are capacity events, not flap signatures. The 30-minute dispatch cooldown is measured from the prior trigger.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742. This run is the held-run-approval instance and the new push instance.
- **Report-as-owner, forward, handoff, eval-completion, and failure-trigger wake classes:** review/test verdict summaries, reports, forwards, handoffs, and failed workflow completions all wake the Maintainer even when another lane owns the next step. Fold the dedupe into #742.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify main and the hardcoded deploy dispatch; confirm the deploy run and live content, and dispatch only if no deploy run exists.
- **One backlog lane at a time for #742.** #889 landed; #742/PR #892 is now that lane and review round 2 is live.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head. Never re-review a head that already carries a verdict. The merged heads `c036e398c`, `4eaa0a15c`, `c4c5ad5ba`, `7c9affa7e7`, `4e03511c0`, `7bad0ef94`, `8779ed2a5d`, `f4a657e0`, `b9a96b8d4` stay closed to review. The new head `99b3b673f` is the current review target.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh dynamic approval marker and the maintainer handoff.
- **QA cap.** The primary lane is 150/180 on `main`; the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #892 touches protected paths by definition.
- **Merge rule.** Merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential PAT sweep in the Maintainer workflow. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- **Checkpoint rule:** only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#742 / PR #892:** review round 2 live (`48440900797`) on `99b3b673f`; duplicate review `48440923278` pending behind it; duplicate maintainer `48440923279` pending. Next: review verdict -> `/oc test` -> tester marker -> `/oc eval` -> head-bound eval marker -> PAT-backed merge -> #742 closes. Never add a third review or a second lab dispatch.
2. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **PR #892 review round 2 is live on `99b3b673f`.** Both round-1 findings are verified fixed: the prompt SHA hashes match, R40 is in the active docs, and the ledger plus skills note are in the body. Wait for the verdict; do not duplicate.
2. **Duplicate review delivery:** `48440923278` is pending behind the live `48440900797` from the single `/oc review` at 00:34:14Z. Do not cancel; if it runs after the verdict, let the review retry/dedupe absorb it and never dispatch another review. Record for the #742 dedupe round.
3. **Pending duplicate maintainer:** `48440923279` (from the 00:34:24Z `/oc maintainer`) will wake after this session; it should verify the live review and stand down.
4. **Held runs cleared:** all three PR-open held runs completed success (maintainer with the agent skipped, deploy preview, pr-trigger). No further approval action.
5. **Fan-out storm:** ~53 skipped + 6 cancelled maintainer-keyed runs plus a cross-workflow fan-out around 00:34; no failures. A fresh dedupe data point, not a defect.
6. **PR body/title quirk:** the lab's metadata update appended " (#892)" to the title and a trailing `Closes #892` to the body. Cosmetic; confirm no gate treats it as a second issue close.
7. **#889/#774 stay landed and verified.** Merge commit `c8d9ef527`, branch intact, #774 CLOSED. Never re-gate, re-merge, or delete.
8. **#891/#890, #773, #885, #887, #883, #884 stay landed and verified** (see the archive below). Never re-gate.
9. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
10. **Audit doc drift is fixed on the PR head:** the R1-R39 references and the two prompt SHA pins were finding 2 of the #892 review and now read R40 with recomputed constants on `99b3b673f` (verified). The two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
11. **Registry fluctuation:** 11 free ids; `flint-40b-free` retired and `flint-v1.1-free` added; pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
12. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
13. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
14. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI may post the raw error as a public comment before the workflow's own comment step. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
15. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-approval-handoff, eval-handoff, quota-wall intake/cap, heartbeat, duplicate event delivery, and failed-workflow triage all wake the Maintainer more than once per event. This run added the held-run-approval, push-trigger, duplicate-review, and fan-out-storm examples. All are self-healing; fold the dedupe into #742.
16. **Lab crash class (watch):** both 12-09 #742 rounds were provider-wall deaths (FreeUsageLimitError). A wall death is capacity, not code: the next schedule tick re-arms once. If a non-wall crash recurs twice with the same signature, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
17. **Schedule throttling watch:** the 12-09 11:52-20:10Z gap showed that both the Maintainer schedule and the recover-arm schedule can go silent for hours; the heartbeat did not fire in that window. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
18. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed, and none should be re-dispatched.
19. **Board #70:** the 22:21:35Z schedule note is the newest; no board note is owed by this run.
20. **Preview state:** production 200 on `c8d9ef527`; the latest preview-stage deployment `8427257390` succeeded at 00:35:02Z; the parked branch's preview remains staged.
21. **Merged-lane archive (never re-open, never delete):** #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). The earlier #742 round landed as PR #745 (2026-11-21T06:48:48Z).
22. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a deploy race, or a wall death.
23. **QA-cap watch:** #889's 06:57Z dynamic pass took about 46 minutes and approved. The primary lane is 150/180 on `main`.
24. **Quality-cap watch:** #889 scored 9.8 in about 37 minutes; #887 9.8 in ~28 min; #883 9.8 in ~36; #885 9.98 in ~33.5; #888 9.9 in ~29; #891 9.9 in ~25. The eval cap remains 150/180 with the #874 guard.
25. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, #891, and #889 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue close (manual for #889) -> post-merge deploy green. #892 is the protected-path variant: it lands through the PAT-backed sweep.
26. **#889 repair history (historical):** the `c036e398c` repair replaced the block-start classifier with the GFM terminator set and expanded the fixture to 30/30; the first forwarded dynamic pass died on the wall; the 06:57Z re-arm produced the 07:44Z approval; the eval approved it 9.8/10 at 08:31Z; it merged at 08:35Z. The only recorded residual is the ASCII-control-prefix class (R1), folded into #742.
27. **#892 repair history (current):** round 1 `f74d17351` added the 77-step launcher + R40 + pin updates and was reviewed at 00:20Z (changes requested: ledger + stale R1-R39). Round 2 `99b3b673f` fixed both findings at 00:33:32Z and is under review. The reviewer's four non-blocking observations (R40 fixed FILES map, child-bash token heuristic, per-step OS binding, Windows launcher provenance) are follow-up material.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR directly, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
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

- This run was the held-run-approval wake on #892; the lab round had already fixed both review findings and forwarded the new-head review, so the legal step was to verify and stand down.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a run with no target and no new fact may stand down without a public post.
- #889 merged at `c8d9ef527` and #774 closed; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed; #742/PR #892 is the active backlog lane at review round 2 on `99b3b673f`. The provider wall plus runner-queue latency, runner teardowns, schedule/recover-arm throttling, duplicate event delivery, and the deploy artifact race are the operational constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch PR #892's review round 2 on `99b3b673f` (`48440900797` live). On approval, the review workflow forwards `/oc test`; do not add a review dispatch and do not add a third review while `48440923278` is queued.
2. Drive the chain on the new head: review approval -> `/oc test` forward -> tester approval marker -> `/oc eval` -> canonical head-bound eval marker -> PAT-backed merge sweep. #742 closes on merge; verify the full scope and the doc reconciliation before accepting the close.
3. If the review returns findings, route the lab lane (protected paths) with the exact file:line findings; do not use `fix`/`continue`.
4. If a gate dies on the wall, do not blind-re-arm a same-IP agent: the bounded fresh-run recovery/cap plus the next schedule/heartbeat cover it. If it dies twice on a non-wall crash, route lab hardening with both run links.
5. Do not re-dispatch the deploy: main `c8d9ef527` is deployed and production is 200. Only dispatch a publish if a later main advance lacks a deploy run.
6. Expect the duplicate-review, duplicate-maintainer, report-as-owner, completion-fan-out, heartbeat, and quota-intake/cap wakes; they must verify or stand down, not duplicate a dispatch.
7. Do not touch #889/#774, #891/#890, #821, #792, #831, or #836 unless the Owner asks.
8. Verify this session's publish advances `maintainer/logs` past `e608b6147` with the appended `logs/2026-12-10.md` entry and the STATE stamp `2026-12-10T00:39Z by run 48440606027`.
9. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue/held-run counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
10. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Will the new-head review approve `99b3b673f`, and does the queued duplicate review `48440923278` duplicate the verdict or stand down?
2. Does the reviewed ledger plus skills note satisfy the delegation gate end to end, or will the reviewer ask for a different ledger shape?
3. Why did one `/oc review` comment produce two review runs (`48440900797` + `48440923278`) and one `/oc lab` produce two lab runs? A fresh duplicate-delivery data point for the #742 dedupe round.
4. Does the lab's PR-metadata quirk (` (#892)` title suffix and trailing `Closes #892`) matter to any gate, or is it purely cosmetic?
5. Does PR #892's `Closes #742` close the whole lane correctly once the full gate chain passes, or does the doc-scope decision need a follow-up issue?
