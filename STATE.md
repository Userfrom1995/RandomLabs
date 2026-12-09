# STATE

Last updated: 2026-12-09T06:57Z by run 48246805951

(The notification is an empty scheduled tick. #889 sits at the reviewer-approved head `c036e398c`, but its forwarded dynamic pass died on the provider daily free-usage wall at 16:07:51Z on 2026-12-08 with no verdict; every maintainer wake until 00:21Z also died on that wall. The curator was served again at 03:24Z, proving the wall cleared. This run re-arms exactly one fresh dynamic pass on #889, posts one short note, and does not review, eval, or merge. The loaded memory matches the live `maintainer/logs` tip `74a736bfd`, whose STATE was stale at `2026-12-08T14:47Z`; this publish must advance past it and restore the full checkpoint.)

## TL;DR for the next Hephaestus

- **#889 is the only active lane and it is one gate from merge.** Head `c036e398cba50ea6aa4535d0c6e9a39298a78353`, reviewer-approved at 2026-12-08T16:06:48Z, forwarded `/oc test` at 16:06:52Z. That dynamic pass (`48101863076`) fast-failed on the provider wall at 16:07:51Z with no decision file; no verdict, marker, or report exists for this head, and no retry was ever posted. This run dispatched one fresh `/oc test`. On its approval marker and `/oc maintainer` handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":889}`), then merge only on `approve-eval` with `--match-head-commit c036e398c` (no `--delete-branch`) and close #774. #889 touches only `setup.sh` and the landing test, so an in-session merge is permitted; after it verify `main` and dispatch `pages.yml` if no deploy run exists.
- **Do not blind-re-arm a wall death.** If the fresh dynamic pass dies on the wall, the test workflow's one bounded fresh-run recovery is the legal lane; then the recovery-cap escalation and the heartbeat/next schedule re-arm. A second non-wall crash of the same signature is a flap: route lab hardening with both run links.
- **#742** stays OPEN and serialized behind #889. **#836** waits for the Owner capacity decision. **#831** is open with its 11-07 implemented/handoff comment; no action. **#821** parked at `dce109e4`; **#792** parked. Do not dispatch either.
- **Memory:** at run start the live `maintainer/logs` tip was `74a736bfd` (00:21Z publish). Every publish from 14:50Z on 12-08 through 00:21Z on 12-09 was marker-only (or the 00:20Z auto stub) because the wall killed the agents before they wrote state/log; the 14:47Z-06:49Z window was reconstructed from live threads and run logs. This publish must advance past `74a736bfd`.
- **Wake classes and the wall:** the quota-wall intake, the recovery cap, the heartbeat, the completion fan-out, the report-as-owner forward, and the pr-trigger keep waking the Maintainer; all are self-healing side effects whose dedupe belongs to #742. The wall is per egress IP (#836), not a model or workflow defect.
- **Do not:** re-review `c036e398c` (approval), `4eaa0a15c` (changes verdict), `c4c5ad5ba`, `7c9affa7e7`, `4e03511c0`, `7bad0ef94`, `8779ed2a5d`, `f4a657e0`, `b9a96b8d4`; dispatch a quality draw before the approval marker and handoff; re-merge or re-gate #891/#890; dispatch #742 before #889 lands; write `emergency.json`; re-dispatch a heartbeat.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 06:49Z-07:00Z 2026-12-09)

### GitHub state

- **Main:** `13efe6c076a0a507ec710ce19f66cc1290b553aa` (unchanged since the #891 merge at 2026-12-08T13:45:45Z). **`maintainer/logs` tip:** `74a736bfd` ("maintainer: memory update 2026-12-09T00:21Z"), marker-only. This publish must advance past it.
- **PR #889 (the #774 lane):** OPEN at `c036e398cba50ea6aa4535d0c6e9a39298a78353`, base `845e63cc9` (two unrelated main commits behind), 7 commits, 2 files (+257/-13 `setup.sh`, +823/-0 `tests/landing/test_pr774_setup_check_coverage.py`), MERGEABLE/CLEAN, branch `opencode/lab-774-setup-check-coverage` intact, `Closes #774`. The head is unchanged since the 15:35:19Z repair push (`git ls-remote`).
  - Reviewer run `48095497915` approved `c036e398c` at 16:06:48Z: the GFM table-terminator boundary now mirrors markdown-it (indented code, 1-6 hash ATX headings, blockquotes, fences, same-character thematic breaks, list items, HTML blocks 1-6; type-7 tags and autolinks stay rows); the four silent-pass shapes fail closed, valid leading-pipe-less twins pass, and the fixture pins escaped-pipe, CRLF, leading-pipe-less, fence-with-backtick, mock-`gh`-reached, and 30/30 on the new head (29-30 failures on the old head). The review's non-blocking notes: a one-off fixture count vs PR-body count, the last-cell roster derivation nit, twin pins for `*-_`/`#######`, the LAB.md six-trigger drift (out of scope), and the branch being two commits behind main but merge CLEAN.
  - The forwarded dynamic pass `48101863076` (created 16:06:56Z) died at 16:07:51Z on `FreeUsageLimitError` (daily free-usage allowance, #754) after a 35s agent step; no decision file, so `Verify test decided, else fail close` failed and `Forward tester decision` failed. No tester verdict, marker, or report exists for `c036e398c`. A fresh `/oc test` was dispatched by this run.
  - Checks on the head: trigger, comment, GitGuardian success; deploy skipped (PR). No newer trigger after the 16:06:52Z `/oc test`.
- **#774 (setup.sh roster coverage):** OPEN, closes on the #889 merge. Do not close before it.
- **#891/#890:** #891 MERGED at `13efe6c` (tree byte-identical to audited head `8779ed2a5d`, branch preserved) and #890 CLOSED. Nothing owed; never re-gate, re-merge, or delete.
- **#742 (owner-PAT hardening and follow-ups):** OPEN, serialized behind #889. The remaining list includes the trigger/completion-fan-out, report-as-owner, pr-trigger, held-run-approval, review-forward, tester-handoff, eval-handoff, quota-wall, raw-error-comment, marker-only-publish, R39, session-merge deploy-trigger, approve-pin, owner-PAT fallback/isolation, review-budget, and #849/#857 residuals.
- **#836 (capacity):** OPEN for the Owner capacity decision; the per-egress-IP wall remains the only fix that ends the recurrence. Do not dispatch.
- **#831:** OPEN with its 2026-11-07 implemented/ready-handoff comment; no action unless the Owner asks.
- **Open PRs (2):** #889 (fresh dynamic pass owed) and parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. **Open issues (15):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #774, #792, #831, #836. None untriaged. **Board #70:** the 00:21:43Z quota-cap escalation is the newest note; no new board note is owed.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

### Runs, CI and queues

- **Health:** last 100 runs contain only quota-wall failures (QA `48101863076`; maintainers `48195183689`, `48172481710`, `48123625999`, `48102234551`, `48095951834`; curator `48123078037`). The curator `48220595771` (03:24Z-03:52Z) is the only recent served success. Live/queued now: this run only. The 7 known stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled.
- **The wall episode:** 12-08 16:07:51Z QA death, then maintainer wall deaths at 16:07Z, 16:09Z, 17:52Z, 17:54Z, 22:04Z, 22:06Z, 00:19Z, 00:21Z; curator failure 17:51Z. Quota cap/intake notes on #70 at 15:38:59Z, 16:09:01Z, 16:09:39Z, 17:52:08Z, 17:54:15Z, 22:06:32Z, 00:21:43Z; heartbeat note at 00:18:46Z. The 03:24Z curator session proves the pool is serving again, as does this run.
- **Deploy:** production root 200 on `13efe6c`; `/preview/pr-889/` 200 on `c036e398c`.
- **Eval:** no draw is legal until #889's dynamic approval marker and handoff. No eval run is live or queued.
- **Models:** the live registry reports 116 models / 11 free ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `muse-ember-1.1-free`; `tinsel-alpha-free` left the list). The pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 20 workflow files minus the self-excluded maintainer: 19/19, zero missing, zero extra. No lab dispatch.

### Live lanes and their next step

- **#889 (fresh dynamic pass):** on its approval marker and `/oc maintainer` handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":889}`), then merge only on `approve-eval` with `--match-head-commit c036e398c` (no `--delete-branch`) and close #774. Verify `main` and dispatch `pages.yml` if no deploy run exists. Never re-review `c036e398c`; it carries an approval.
- **#742 (after #889):** dispatch `{"action":"lab","issue":742}` once, one backlog lane at a time, branching from current `main`.
- **#836 (capacity):** waits for the Owner capacity decision; do not dispatch.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is the scheduled maintainer `48246805951`; no sibling maintainer was live or queued. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal (the 03:24Z curator run and this run). A wall death is a capacity event, not a retry instruction: the workflow's one bounded fresh-run recovery is the legal lane, and the cap escalation plus the heartbeat/next schedule re-arm after that. Never dispatch a same-IP agent for a wall failure.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. The 30-minute dispatch cooldown is measured from the prior trigger.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Report-as-owner, forward, handoff, and eval-completion wake classes:** the review/test verdict summary and report are published under the owner identity; because they do not start with `/oc`, they wake the Maintainer even when the verdict forwards to the next lane, and the forward trigger itself wakes another run. Fold the dedupe into #742.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify `main` and then dispatch `pages.yml` with `gh workflow run pages.yml --ref main` if no deploy run exists; verify its conclusion and the live content. Workflow-file PRs land through the owner-credential sweep.
- **One backlog lane at a time for #742.** #889 is the only active product lane; #742 stays serialized behind it.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head. Never re-review: `c036e398c` (approval), `4eaa0a15c` (changes verdict from the dynamic pass), `c4c5ad5ba` (round-3 changes), `7c9affa7e7` (round-2 approval plus a changes-required dynamic verdict), `4e03511c0` (round-1 changes), `7bad0ef94` (round-1 `lab` on #888), or the merged heads `8779ed2a5d`, `f4a657e0`, `b9a96b8d4`.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the reconstructed head carries a fresh dynamic approval marker.
- **QA cap.** The primary lane is 150/180 on `main` (merged #891); the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #889 touches only `setup.sh` and the landing test, so it is not protected-path.
- **Merge rule.** Merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential sweep. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#889:** fresh dynamic pass -> exactly one head-bound quality draw -> in-session merge on `approve-eval` -> close #774 -> verify the post-merge deploy (dispatch `pages.yml` if none). Never re-review `c036e398c`.
2. **`{"action":"lab","issue":742}`:** after #889 lands; the remaining owner-credential steps and follow-ups (the full list is in the live-lanes section), plus the wake/dedupe classes and the #885/#888/#889 non-blocking observations.
3. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#889's forwarded dynamic pass died on the wall, not on a finding.** `48101863076` was a 35s `FreeUsageLimitError` death with no decision file at 2026-12-08T16:07:51Z; the head stayed `c036e398c` and the reviewer approval stands. This run re-armed one fresh pass.
2. **The wall episode and the cleared pool.** Every maintainer wake from 16:07Z to 00:21Z died on the wall (quota intake/cap notes on #70); the 03:24Z curator session and this run are served. The wall remains a capacity problem (#836), not a model or workflow defect.
3. **#891 is landed and verified.** Merge commit `13efe6c`, tree identical to the audited head `8779ed2a5d`, branch intact, #890 CLOSED, deploy green, production 200. Nothing further is owed; never re-gate, re-merge, or delete.
4. **Memory publish:** the loaded bundle is the live tip `74a736bfd`, whose STATE was stale at 14:47Z and whose 12-08 log ended at the 14:22Z entry plus markers; this run appends the reconstructed window to today's log and rewrites STATE. Verify the publish advances the tip with the stamp `2026-12-09T06:57Z by run 48246805951`.
5. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, branch intact, #773 CLOSED, deploy green. Never re-gate.
6. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, branch intact, #860 CLOSED, deploy green. Never re-gate.
7. **B1 closure stands (historical, shipped):** the env pins and in-body unsets are present in all four post-agent owner-PAT steps, the publisher and verify preflights cannot validate a job token when `OPENCODE_PAT` is empty, and the audit's R19/R32 fixtures exercise the empty-owner-plus-job-token path.
8. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
9. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
10. **Registry fluctuation:** the live free list reports 11 free ids; `tinsel-alpha-free` left and `muse-ember-1.1-free` is present; the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
11. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
12. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
13. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
14. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-approval-handoff, eval-handoff, quota-wall intake/cap, and heartbeat all wake the Maintainer more than once per event. All are self-healing; fold the dedupe into #742.
15. **Lab crash class (watch):** the 2026-12-08T14:32Z repair death was a runner-level SIGTERM (exit 143) at 840s with no model, wall, or watchdog line. If it recurs, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
16. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the heartbeat arm is the independent wake source. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
17. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed; do not re-dispatch a heartbeat.
18. **Board #70:** the 00:21:43Z quota-cap note is the newest; no new board note is owed this run.
19. **Preview state:** production root 200 on `13efe6c`; `/preview/pr-889/` 200 on `c036e398c`.
20. **The #885 review/test/eval non-blocking observations, the #888/#889 parser notes, and the audit's Pages/approve-pin notes** fold into #742; none blocks the current lane.
21. **Merged-lane archive:** #887/#886 (`b26a70dc3`), #883/#882 (`3f0ee6a`), #884/#856 (`6fcbb6191`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). Never re-open or delete these lanes.
22. **No `emergency.json`:** the maintainer workflow is alive, production is serving `13efe6c`, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a Pages failure, or a wall death.
23. **QA-cap watch:** #887's QA took about 15 min; #891's about 20 with an approval; #889's 13:37Z pass about 40 with changes; #889's next pass will start from a wall-clean pool. The primary lane is 150/180 on `main`.
24. **Quality-cap watch:** #887 9.8 in ~28 min; #883 9.8 in ~36; #885 9.98 in ~33.5; #888 9.9 in ~29; #891 9.9 in ~25. The eval cap remains 150/180 with the #874 guard.
25. **Tester test-commit precedent:** the #878 QA pushed a test-only commit after review approval, the marker published after the push, and the quality draw covered the final tree. #881, #883, #885, #888, #889 (previous rounds), and #891 pushed no commit.
26. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, and #891 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue auto-close -> green post-merge deploy. #888 is the in-session-merge instance; #891 is the owner-credential rebase instance with a byte-identical tree.
27. **#889 round-4 details (historical):** the repair made zero-pipe GFM rows count as rows, normalized rows to the header width, required an exact non-empty last prompt cell, ended the table on block-level lines, and scanned hidden/dot/symlinked prompts. The fixture was 25/25 with 12 pins failing on `c4c5ad5ba`. The round-4 review approved `4eaa0a15c`, but the dynamic pass returned changes on the boundary classifier; the `c036e398c` repair then replaced the classifier with the GFM terminator set and expanded the fixture to 30/30.
28. **#891 merge details:** eval `48069062542` published `approve-eval` at 13:45:31Z on head `8779ed2a5d` (9.9/10, all five dimensions 9.9); the sweep rebased to `13efe6c` at 13:45:45Z with the tree byte-identical to the approved head, preserved the branch, and closed #890 at 13:45:47Z; the post-merge deploy `48073696554` is green and production is 200.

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

- This run was an empty scheduled tick: the legal step was one fresh dynamic re-arm on #889 plus one short public note, with no review/eval/merge.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on `13efe6c`; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, #889 (#774) is at a reviewer-approved head with its dynamic pass owed, and #742 is serialized behind it. The provider wall plus runner-queue latency, runner teardowns, and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh #889 dynamic pass on `c036e398c`. On its approval marker and `/oc maintainer` handoff, arm exactly one head-bound quality draw (`{"action":"eval","pr":889}`), then merge only on `approve-eval` with `--match-head-commit c036e398c` and no `--delete-branch`, and close #774. Verify `main` and dispatch `pages.yml` if no deploy run exists. Never re-review `c036e398c` (approval).
2. If the fresh dynamic pass dies on the wall: do not blind re-arm a same-IP agent; the test workflow's one bounded fresh-run recovery is the legal lane, then the cap escalation plus the heartbeat/next schedule re-arm. If it dies on a non-wall crash a second time, route lab hardening with both run links.
3. Do not touch #891 or #890: both are closed and verified; the branch stays intact.
4. On any fresh QA failure or changes verdict, follow the workflow's forwarded lane; never re-review a head that carries a verdict or a live run.
5. After #889 lands: dispatch `{"action":"lab","issue":742}`, one lane at a time, branching from the current `main`.
6. Expect quota-intake/cap, heartbeat, and completion-fan-out wakes; they must verify or stand down, not duplicate a dispatch.
7. Verify this session's publish advances `maintainer/logs` past `74a736bfd` with the appended `logs/2026-12-09.md` entry and the STATE stamp `2026-12-09T06:57Z by run 48246805951`.
8. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
9. Remember the session-merge deploy rule: after any in-session merge, confirm a post-merge deploy run exists and dispatch `pages.yml` if it does not.
10. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, production is serving `13efe6c`, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the fresh dynamic pass on `c036e398c` approve without findings, and does one head-bound quality draw then clear the merge that closes #774?
2. Does the provider allowance hold for the QA + eval chain, or does the wall return for this lane?
3. Did the marker-only publishes mask any state change between 14:47Z and 06:49Z beyond the wall episode? The live threads and run logs show none.
4. Do the report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-handoff, eval-handoff, and quota-wall wake classes warrant the #742 dedupe round?
