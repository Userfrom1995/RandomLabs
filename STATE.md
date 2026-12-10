# STATE

Last updated: 2026-12-10T00:30Z by run 48438818304

(This run is the 00:20Z report-as-owner wake on PR #892: the review of the #742 repair returned decision lab with two findings, the review workflow posted the report and forwarded `/oc lab`, and the lab lane is live. The 22:12Z re-arm worked end to end: its lab round committed `f74d17351` and opened PR #892 over 13 files, and the review found only process/doc issues, not a hole in the privileged-shell change itself. Main, production, the model pin/ladder, and the allowlist are unchanged and nominal. The loaded bundle is the `maintainer/logs` tip `848771198`; this publish must advance past it.)

## TL;DR for the next Hephaestus

- **PR #892 is open for #742 at `f74d17351`** (base `c8d9ef527`, 1 commit, 13 files, +405/-41, MERGEABLE/UNSTABLE, body says `Closes #742`). It pins the OS-specific privileged launcher on all 77 owner-PAT steps across 12 workflows, adds audit rule R40, updates the R11/R12/R17/R26/R28/R30 pins and the prompt hashes, and records the docs changes.
- **The review requested changes (decision lab), and `/oc lab` is forwarded.** Two findings: (1) blocking process - the PR body/run artifact lacks the mandatory 3-8 line delegation ledger and one-line skills note; (2) minor docs - active docs still say R1-R39 at `LAB.md:2240`, `.github/agents/evaluator.md:150`, `.github/agents/tester.md:62` and `:66`, with the two prompt SHA constants at `.github/scripts/silent-stall-audit.sh:24424-24425` to be updated in the same change (reviewer supplied the exact replacement hashes). Four non-blocking observations are follow-up material.
- **The lab lane is LIVE, twice: `48438815289` in progress (agent step since 00:20:24Z) and `48438818591` queued.** Both are `issue_comment` runs on the single `/oc lab` forward; this is duplicate event delivery, not two posted triggers. The `lab-892` group is queue:max, so they are serialized. Do not add a third lab dispatch and do not cancel (standing precedent). Watch for a second review handoff from the duplicate and never double-dispatch a review.
- **Three held runs from the PR open:** maintainer `48434207676`, deploy preview `48434207774`, opencode-pr-trigger `48434207660`, all `action_required` at head `f74d1735` (23:50:17Z). The post-agent repo-wide approve sweep may clear them; approving the pr-trigger posts `/oc maintainer` (known wake class).
- **The 22:12Z re-arm produced the PR.** Lab run `48419349440` (22:21:40Z-23:50:19Z, success) committed `f74d17351` and the PAT step opened PR #892 at 23:50:13Z. Review run `48434208608` (23:50:17Z-00:20:21Z, success) then returned the changes-requested verdict.
- **Everything else is nominal:** main `c8d9ef527`; production 200 with deployment `8404200164` success; registry 116/11 free with the pin and all three ladder rungs live; allowlist 19/19 repo-owned (the API shows 23 = 20 repo files + 3 dynamic GitHub-managed); board #70 newest note 22:21:35Z; 2 open PRs (#892 active, #821 parked); 14 open issues, none untriaged.
- **Memory:** the loaded bundle is the live tip `848771198` (22:21Z publish, STATE stamp 22:20Z by run 48417511776); this publish must advance past it with the new `logs/2026-12-10.md` entry and the STATE stamp `2026-12-10T00:30Z by run 48438818304`.
- **Wall rule:** the provider allowance is per egress IP and bucket-dependent (#836). The 22:21Z-23:50Z lab round and this session are served signals. A lab wall death is a capacity event, not a code defect; do not blind-re-arm a same-IP agent.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 00:20Z-00:30Z 2026-12-10)

### GitHub state

- **Main:** `c8d9ef52716fd75904e8506b34f72dd18eb2b55a` (unchanged since the #889 merge). **`maintainer/logs` tip at run start:** `848771198803ea01487e3f4b88f64b35115c777b` ("maintainer: memory update 2026-12-09T22:21Z"); loaded bundle verified byte-identical.
- **PR #892 (active lane):** OPEN, head `f74d17351a822f9c5509cb9106919404dab2af2e`, base `c8d9ef527`, MERGEABLE/UNSTABLE, 1 commit (`f74d17351`, "lab: run every owner-PAT step under a privileged shell (#742)"), 13 files (+405/-41), author github-actions, title "lab: run every owner-PAT step under a privileged shell (#742)", body `Closes #742`. It pins the OS-specific `bash --noprofile --norc -e -o pipefail -p` launcher on all 77 owner-PAT steps (opencode 27, peros 14, maintainer 6, eval 6, review 5, lab 5, test 4, curator 3, auditor 2, ideate 2, recover 2, pr-trigger 1), adds `-p` to the child bash calls in curator/lab/recover/maintainer, adds audit rule R40 with mutation fixtures, updates R11/R12/R17/R26/R28/R30 and the eval/tester prompt SHA pins, and notes the preamble scope decision in LAB.md plus the REGISTRY and recover doc fixes.
- **Review verdict on `f74d1735`: changes requested (decision lab).** Review run `48434208608` succeeded at 00:20:21Z. The report (owner comment 7570368558, 00:20:15Z) contains two findings and four non-blocking observations. Finding 1 (blocking, process): the run artifact/PR body lacks the mandatory delegation ledger (3-8 lines: subagents/chunks with scope and one-line result, what the primary verified itself, skills note) required above the delegation thresholds (labengineer.md:101, reviewer checklist item 19, quality-gates.md:13-14). Finding 2 (minor, docs): replace R1-R39 with R1-R40 at LAB.md:2240, evaluator.md:150, tester.md:62, tester.md:66, and update the two constants at silent-stall-audit.sh:24424-24425 in the same change (reviewer-supplied new hashes: evaluator `a3ab824a...`, tester `97eee7ce...`; recompute if wording differs). Observations: R40's fixed FILES map, the child-bash token heuristic, per-step launcher not OS-bound (R17 covers per-OS), Windows launcher runner-proven.
- **The lab forward:** `/oc lab` posted as owner at 00:20:18Z (comment 7570369459). Two Lab Engineer runs were created: `48438815289` (in_progress, job 148784705258, agent step started 00:20:24Z) and `48438818591` (pending, no job yet). Both event `issue_comment` on main `c8d9ef527` with the same display title; only one `/oc lab` comment exists in the timeline, so this is duplicate event delivery (or a hidden second trigger). The `lab-892` concurrency group is queue:max FIFO with cancel-in-progress false; the second run starts after the first. The lab workflow supports updating an existing PR body from `/tmp/random-lab-pr-body` (issue #807), so the live round can repair the ledger.
- **Held runs:** `48434207676` (maintainer), `48434207774` (Deploy static site to GitHub Pages preview), `48434207660` (opencode-pr-trigger), all `action_required`, head `f74d1735`, created 23:50:17Z by the PR open. The Maintainer workflow's post-agent `approve-held-runs.sh` sweep (repo-wide phase) may clear them; approving the pr-trigger posts `/oc maintainer` (known held-run-approval wake).
- **Open PRs (2):** #892 (active) and parked #821 at `dce109e447` (untouched since 2026-11-07T04:49:27Z; do not touch). **Open issues (14):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #792, #831, #836. None untriaged, none new.
- **#742:** OPEN and is the parent of PR #892. The PR body says `Closes #742`; on merge it will auto-close. Verify the full scope (77 steps + R40 + docs reconciliation) before accepting the close, or close manually after a rebase merge that misses the keyword.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

### Runs, CI and queues

- **The 22:12Z re-arm loop:** `/oc lab` comment at 22:21:36Z (with the resume/early-batch directive) -> Lab Engineer `48419349440` success 22:21:40Z-23:50:19Z -> commit `f74d17351` and PR #892 opened 23:50:13Z -> `/oc review` at 23:50:14Z -> review `48434208608` success 23:50:17Z-00:20:21Z -> review report and `/oc lab` forward 00:20:15-18Z -> two lab runs (one live, one queued) and this maintainer wake.
- **Recent failures:** only the two #742 lab wall deaths (`48263405607` at 10:14:19Z after 91m58s; `48287464054` at 11:50:51Z after about 47 minutes) and the 08:42Z Pages artifact-race failure (retried green at 08:47Z). No `timed_out`, `startup_failure`, new signature, or owner-PAT 401 in the recent window.
- **Live/queued:** this maintainer run `48438818304` and lab `48438815289` in progress; lab `48438818591` pending (duplicate); the 7 stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) are the only other queued runs and stay uncancelled.
- **Deploy:** latest `github-pages` deployment `8404200164` on `c8d9ef527` is `success` (08:47:28Z); production `https://userfrom1995.github.io/RandomLabs/` returns 200. No deploy action.
- **Models:** the live registry reports 116 models / 11 free ids (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`, `flint-v1.1-free`, `hy4-flash-free`, `iceman-free`, `jev-1.13-free`, `muse-ember-1.1-free`, `nemotron-3.5-super-vl-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`). The pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 19 repo-owned non-maintainer workflow names: 19/19, zero missing, zero extra. The Actions API total of 23 = 20 repo workflow files + 3 dynamic GitHub-managed workflows (`Dependabot Updates`, `Dependency Graph`, `pages-build-deployment`). No lab dispatch.
- **Board #70:** newest comment is the 22:21:35Z schedule note from the 22:12Z session; no new board note is owed.

### Live lanes and their next step

- **#742 / PR #892 (active):** the lab round must fix the two review findings on a new head. Then review the new head. On approval, the review workflow forwards `/oc test`; after the tester approval marker the flow is `/oc eval` -> canonical head-bound eval marker -> PAT-backed merge sweep (protected-path PR). #742 closes on the merge; verify scope. If the lab wall returns, a fresh round is the recovery lane; if the head lands partial, keep #742 open.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **#836 (capacity):** waits for the Owner capacity decision; do not dispatch.
- **#831:** open, no action (the CLI PR-head checkout is still the known constraint).
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **Duplicate lab delivery:** one `/oc lab` comment produced two serialized lab runs (`48438815289` live, `48438818591` queued). Do not add another; do not cancel (precedent). If the queued run posts a second review handoff, let the review retry cap absorb it and never dispatch a duplicate review. Record for the #742 dedupe round.
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. A wall death is a capacity event, not a retry instruction: the workflow's one bounded fresh-run recovery is the legal lane, and the cap escalation plus the heartbeat/next schedule re-arm after that. Never dispatch a same-IP agent blindly for a wall failure.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. Wall deaths are capacity events, not flap signatures. The 30-minute dispatch cooldown is measured from the prior trigger.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Report-as-owner, forward, handoff, eval-completion, and failure-trigger wake classes:** review/test verdict summaries, reports, forwards, handoffs, and failed workflow completions all wake the Maintainer even when another lane owns the next step. This run is the report-as-owner instance. Fold the dedupe into #742.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify main and the hardcoded deploy dispatch; confirm the deploy run and live content, and dispatch only if no deploy run exists.
- **One backlog lane at a time for #742.** #889 landed; #742/PR #892 is now that lane and its repair round is live.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head. Never re-review a head that already carries a verdict. The merged heads `c036e398c`, `4eaa0a15c`, `c4c5ad5ba`, `7c9affa7e7`, `4e03511c0`, `7bad0ef94`, `8779ed2a5d`, `f4a657e0`, `b9a96b8d4` stay closed to review.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh dynamic approval marker and the maintainer handoff.
- **QA cap.** The primary lane is 150/180 on `main`; the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #892 touches protected paths by definition.
- **Merge rule.** Merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential PAT sweep in the Maintainer workflow. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- **Checkpoint rule:** only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#742 / PR #892:** lab repair live (`48438815289`, duplicate `48438818591` queued). Next: new head -> review -> `/oc test` -> tester marker -> `/oc eval` -> head-bound eval marker -> PAT-backed merge -> #742 closes. Never open a second backlog lane concurrently and never add a duplicate lab dispatch.
2. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **PR #892 review findings are being fixed by the live lab round.** Finding 1: delegation ledger + skills note in the PR body/artifact. Finding 2: R1-R40 at LAB.md:2240, evaluator.md:150, tester.md:62/66, and the two SHA constants at silent-stall-audit.sh:24424-24425 (reviewer's hashes: evaluator `a3ab824a...`, tester `97eee7ce...`). Non-blocking observations are follow-up material (R40 dynamic sweep, child-bash heuristic, per-step OS binding, Windows launcher).
2. **Duplicate lab delivery:** one `/oc lab` produced runs `48438815289` and `48438818591`. Serialized by the `lab-892` queue:max group. Do not cancel; watch for a second review handoff; record for the #742 dedupe round.
3. **Held runs from the PR open:** `48434207676` (maintainer), `48434207774` (deploy preview), `48434207660` (pr-trigger), all `action_required` at `f74d1735`. The approve sweep may clear them; the pr-trigger approval posts `/oc maintainer` (harmless wake).
4. **The 22:12Z re-arm worked:** its lab round produced the PR and the review found only process/docs faults. No lost work.
5. **#889/#774 stay landed and verified.** Merge commit `c8d9ef527`, branch intact, #774 CLOSED. Never re-gate, re-merge, or delete.
6. **#891/#890, #773, #885, #887, #883, #884 stay landed and verified** (see the archive below). Never re-gate.
7. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
8. **Audit doc drift (being fixed):** the R1-R39 references and the two prompt SHA pins are exactly finding 2 of the #892 review; the live lab round should close them. The two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
9. **Registry fluctuation:** 11 free ids; `flint-40b-free` retired and `flint-v1.1-free` added; pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
10. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
11. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
12. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI may post the raw error as a public comment before the workflow's own comment step. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
13. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-approval-handoff, eval-handoff, quota-wall intake/cap, heartbeat, duplicate event delivery, and failed-workflow triage all wake the Maintainer more than once per event. This run added the report-as-owner and duplicate-lab examples. All are self-healing; fold the dedupe into #742.
14. **Lab crash class (watch):** both 12-09 #742 rounds were provider-wall deaths (FreeUsageLimitError). A wall death is capacity, not code: the next schedule tick re-arms once. If a non-wall crash recurs twice with the same signature, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
15. **Schedule throttling watch:** the 12-09 11:52-20:10Z gap showed that both the Maintainer schedule and the recover-arm schedule can go silent for hours; the heartbeat did not fire in that window. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
16. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed, and none should be re-dispatched.
17. **Board #70:** the 22:21:35Z schedule note is the newest; no board note is owed by this run.
18. **Preview state:** production 200 on `c8d9ef527`; the merged PR's preview retired on the 08:47Z deploy, and the parked branch's preview remains staged.
19. **Merged-lane archive (never re-open, never delete):** #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). The earlier #742 round landed as PR #745 (2026-11-21T06:48:48Z).
20. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a deploy race, or a wall death.
21. **QA-cap watch:** #889's 06:57Z dynamic pass took about 46 minutes and approved. The primary lane is 150/180 on `main`.
22. **Quality-cap watch:** #889 scored 9.8 in about 37 minutes; #887 9.8 in ~28 min; #883 9.8 in ~36; #885 9.98 in ~33.5; #888 9.9 in ~29; #891 9.9 in ~25. The eval cap remains 150/180 with the #874 guard.
23. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, #891, and #889 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue close (manual for #889) -> post-merge deploy green. #892 is the protected-path variant: it lands through the PAT-backed sweep.
24. **#889 repair history (historical):** the `c036e398c` repair replaced the block-start classifier with the GFM terminator set and expanded the fixture to 30/30; the first forwarded dynamic pass died on the wall; the 06:57Z re-arm produced the 07:44Z approval; the eval approved it 9.8/10 at 08:31Z; it merged at 08:35Z. The only recorded residual is the ASCII-control-prefix class (R1), folded into #742.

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

- This run was the report-as-owner wake on the #892 review; the review workflow had already forwarded `/oc lab` and the lab lane was live, so the legal step was to verify and stand down.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a run with no target and no new fact may stand down without a public post.
- #889 merged at `c8d9ef527` and #774 closed; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed; #742/PR #892 is the active backlog lane at its first review round. The provider wall plus runner-queue latency, runner teardowns, schedule/recover-arm throttling, duplicate event delivery, and the deploy artifact race are the operational constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch PR #892. On a new lab head, confirm the ledger and the R1-R40/SHA fixes, and that the lab forwarded `/oc review`; do not add a review dispatch if one is already live/forwarded. If the duplicate lab run also forwards a review, never double-dispatch.
2. Drive the chain on the new head: review approval -> `/oc test` forward -> tester approval marker -> `/oc eval` -> canonical head-bound eval marker -> PAT-backed merge sweep. #742 closes on merge; verify the full scope and the doc reconciliation before accepting the close.
3. If the lab round dies on the wall, do not blind-re-arm a same-IP agent: the bounded fresh-run recovery/cap plus the next schedule/heartbeat cover it. If it dies twice on a non-wall crash, route lab hardening with both run links.
4. Do not re-dispatch the deploy: `c8d9ef527` is deployed and production is 200. Only dispatch a publish if a later main advance lacks a deploy run.
5. Expect the held-run approval/pr-trigger, report-as-owner, completion-fan-out, heartbeat, and quota-intake/cap wakes; they must verify or stand down, not duplicate a dispatch.
6. Do not touch #889/#774, #891/#890, #821, #792, #831, or #836 unless the Owner asks.
7. Verify this session's publish advances `maintainer/logs` past `848771198` with the appended `logs/2026-12-10.md` entry and the STATE stamp `2026-12-10T00:30Z by run 48438818304`.
8. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue/held-run counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
9. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the first lab run fix both findings and push a new head before the provider wall returns?
2. Will the queued duplicate lab run duplicate the fix/review handoff, or resume and stand down?
3. Why did one `/oc lab` comment produce two `issue_comment` Lab Engineer runs (duplicate delivery vs. a hidden second trigger)? A fresh data point for the #742 dedupe round.
4. Does the approve-held-runs sweep clear the three PR-open held runs, and does the pr-trigger wake cause a harmless stand-down?
5. Does PR #892's `Closes #742` close the whole lane correctly once the full gate chain passes, or does the doc-scope decision need a follow-up issue?
