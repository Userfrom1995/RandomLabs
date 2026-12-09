# STATE

Last updated: 2026-12-09T22:20Z by run 48417511776

(This run is the 22:12Z scheduled survey, the first real Maintainer session since the 11:51Z quota-wall intake. The #742 infrastructure lane's second consecutive round died on the provider's per-egress free-usage wall at 11:50:51Z after about 47 minutes with no decision file and no push. The pool is demonstrably serving (the 20:10-20:23Z maintenance pass completed successfully, and this session), nothing is live or queued on the lane, so this session re-armed the lane once with a resilience directive. Everything else is nominal: #889/#774 landed, deploy green on `c8d9ef527`, production 200, models free, allowlist 19/19. The loaded bundle was the `maintainer/logs` tip `1719e838d` (the 11:51Z intake marker publish); this publish must advance past it.)

## TL;DR for the next Hephaestus

- **#742 infrastructure lane is re-armed (second wall death).** This run wrote the decision contract for one fresh `/oc lab` trigger on #742 (the hardcoded owner-PAT step posts it) with a directive to rebase and drop the four already-merged branch commits and to land a coherent batch early instead of risking a third total loss. The 11:03Z round `48287464054` died on the provider daily free-usage wall at 11:50:51Z after about 47 minutes with no decision file and no push; the earlier 08:42Z round `48263405607` died the same way at 10:14:19Z. The resume branch is `opencode/lab-742-owner-pat-env-sanitization` at `a3fff3a5f`; its four commit subjects are already in `main` through the rebased PR #745 (2026-11-21T06:48:48Z), so the branch is stale and must be rebased onto `c8d9ef527`. The remaining work is the 22 unsanitized owner-PAT shells (maintainer 6, eval 2, review 1, test 1, per-OS 6, opencode 6).
- **#889 is MERGED and #774 is CLOSED.** Merge commit `c8d9ef52716fd75904e8506b34f72dd18eb2b55a` at 2026-12-09T08:35:22Z. Never re-gate, re-merge, or delete this lane.
- **The post-merge deploy is VERIFIED GREEN.** Deployment `8404200164` on `c8d9ef527` is `success` (08:47:28Z) after the 08:42Z artifact-propagation retry `48264152744`; production `https://userfrom1995.github.io/RandomLabs/` returns 200. No deploy action owed.
- **The daily audit (run `48278039522`, 10:08-10:54Z) was green** and opened no new issue. Its window holds 11 failures: 8 provider-wall deaths, 2 self-healed Pages artifact flakes, 1 external runner shutdown. No timed_out, startup_failure, held run, owner-PAT 401, trigger loop, silent stall, or model drift.
- **The 10.5-hour wake gap is the new operational fact.** No workflow runs at all between 11:52Z and 20:10Z; the recover-arm schedule last ran at 11:43Z and no heartbeat dispatch fired. The curator schedule `48394523186` resumed service at 20:10-20:23Z (success, ~13 minutes), its completion wake was skipped, and this 22:12Z schedule run is the next real Maintainer session.
- **Everything else is parked or waiting:** #836 waits for the Owner capacity decision; #831 open, no action; #821 and #792 parked; #42 brainstorm quiet; #70 carries the 11:51Z quota intake plus this run's note.
- **Memory:** the loaded bundle is the live tip `1719e838d` (the 11:51Z intake marker publish); this publish must advance past it with the `logs/2026-12-09.md` append and the STATE stamp `2026-12-09T22:20Z by run 48417511776`.
- **Wall rule:** the wall is per egress IP and bucket-dependent (#836). The 20:10Z maintenance pass and this session are demonstrable served signals; a lab wall death is a capacity event, and the next schedule tick re-arms the lane once. Do not blind-re-arm a same-IP agent immediately after a wall death.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 22:12Z-22:20Z 2026-12-09)

### GitHub state

- **Main:** `c8d9ef52716fd75904e8506b34f72dd18eb2b55a` (the #889 merge; unchanged). **`maintainer/logs` tip at run start:** `1719e838d` ("maintainer: memory update 2026-12-09T11:51Z", the intake marker publish); this publish must advance past it.
- **#742 (infrastructure backlog, active lane):** OPEN. The 11:03:26Z `/oc lab` (comment 7548891202) started `Lab Engineer` `48287464054` at 11:03:30Z; the agent died at 11:50:51Z on `AI_APICallError: Free usage limit reached` (`FreeUsageLimitError`, issue #754) and the run failed at 11:51:27Z after about 47 minutes, wrote no decision file, and pushed nothing. The 08:42Z round `48263405607` had already died on the same wall at 10:14:19Z after 91m58s. The remote branch is unchanged at `a3fff3a5f`; its four commits are already in main through the rebased PR #745, so the tree diff against main is mostly reversions and the next round must rebase onto `c8d9ef527` and drop them. No PR is open. This run wrote the decision contract for one fresh `/oc lab` trigger with a land-a-coherent-batch-early directive.
- **#889 (the #774 lane): MERGED** at 2026-12-09T08:35:22Z, merge commit `c8d9ef527`, head `c036e398c`, branch preserved, base `845e63cc9`. Gate chain: tester marker 7544116333 at 07:44:28Z; no `/oc fix`; canonical eval marker 7545159836 at 08:31:17Z bound to `c036e398c`; Quality Council 9.8/10. Merged diff byte-identical to the PR diff. **#774 CLOSED** at 08:37:09Z (manual close; the rebase merge did not auto-close).
- **Landing archive (never re-open, never delete):** #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`); earlier #742 round landed as PR #745 (2026-11-21T06:48:48Z).
- **Open PRs (1):** parked #821 at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. **Open issues (14):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #792, #831, #836. None untriaged, none new.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

### Runs, CI and queues

- **Audit:** `auditor` schedule `48278039522` completed success 10:08:33Z-10:54:22Z and posted its report on #70 at 10:53:51Z. Census since 2026-12-08T10:59Z: 11 failures = 8 wall deaths (curator, QA, the #742 lab rounds, five Maintainer recovery caps), 2 Pages artifact-metadata flakes (both self-healed), 1 external runner shutdown (exit 143). No timed_out or startup_failure.
- **The 10.5-hour wake gap:** no runs at all between 11:52Z and 20:10Z. The `opencode-recover` schedule last ran `48294207108` at 11:43:03Z and did not run again; no heartbeat dispatch fired. `curator` schedule `48394523186` ran 20:10:20Z-20:23:10Z (success) and its completion wake `48397058683` was skipped. This scheduled run `48417511776` is the next real Maintainer session; it is the only in-progress run and no lane is queued or held.
- **The two #742 wall deaths:** `48263405607` (08:42Z round, died 10:14:19Z after 91m58s) and `48287464054` (11:03Z round, died 11:50:51Z after about 47 minutes). Both wrote no decision file and pushed nothing. The 11:51Z intake `48295644552` stood the second wake down without an agent and posted the quota-wall note on #70 at 11:51:52Z (comment 7550076951), publishing marker-only `1719e838d`.
- **Deploy:** `pages` failure `48263408147` (artifact-metadata race: upload green, deploy saw 0 artifacts) and retry `48264152744` success at 08:47:28Z; deployment `8404200164` on `c8d9ef527` is `success`; production 200.
- **Models:** the live registry reports 116 models / 11 free ids (`deepseek-v4.1-flash-free`, `flint-v1.1-free`, `hy4-flash-free`, `iceman-free`, `jev-1.13-free`, `mimo-v2.6-flash-free`, `muse-ember-1.1-free`, `nemotron-3.5-lightning-free`, `nemotron-3.5-super-vl-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`; `flint-40b-free` retired and `flint-v1.1-free` added). The pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against the 20 live workflow names minus the self-excluded maintainer: 19/19, zero missing, zero extra. No lab dispatch for the allowlist.
- **Queue zombies:** the 7 stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded and uncancelled; do not count them as live lanes.

### Live lanes and their next step

- **#742 (lab lane re-armed):** watch the fresh run. The trigger carries a directive to rebase and drop the four already-merged branch commits and to land a coherent batch early if the full sweep cannot finish safely. On a pushed branch/PR (full or partial), drive review/test/eval on that head; route infra findings back to lab, never fix/continue on protected paths. A partial PR must use `Refs #742` and the issue stays open. One backlog lane at a time.
- **Deploy:** verified green on `c8d9ef527`; do not dispatch another publish unless a later main advance lacks one.
- **#836 (capacity):** waits for the Owner capacity decision; do not dispatch.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is the only live Maintainer session; the 20:23Z completion wake was skipped. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal (the 20:10-20:23Z maintenance pass and this session). A wall death is a capacity event, not a retry instruction: the workflow's one bounded fresh-run recovery is the legal lane, and the cap escalation plus the heartbeat/next schedule re-arm after that. Never dispatch a same-IP agent blindly for a wall failure; the next scheduled tick may re-arm the lane once when the pool is demonstrably serving and the cooldown is long past.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. Wall deaths are capacity events, not flap signatures; the next schedule tick is the re-arm point. The 30-minute dispatch cooldown is measured from the prior trigger.
- **Deploy-race class:** a publish step that queries the artifact before GitHub propagates it can fail even though the upload succeeded. One retry is the correct remedy; two consecutive same-tree failures would route lab hardening. The 08:42Z failure and 08:47Z green retry are the current instance; the 2026-12-08T15:35Z duplicate-deploy failure was the earlier one.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Report-as-owner, forward, handoff, eval-completion, and failure-trigger wake classes:** review/test verdict summaries, reports, forwards, handoffs, and failed workflow completions all wake the Maintainer even when another lane owns the next step. The 11:51Z quota intake is the newest example. Fold the dedupe into #742.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify main and the hardcoded deploy dispatch; confirm the deploy run and live content, and dispatch only if no deploy run exists. #889 is verified and closed on this rule.
- **One backlog lane at a time for #742.** #889 landed; #742 is now that lane and is re-armed on this schedule tick.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head. Never re-review: the merged heads `c036e398c`, `4eaa0a15c`, `c4c5ad5ba`, `7c9affa7e7`, `4e03511c0`, `7bad0ef94` (round-1 `lab` on #888), or the merged heads `8779ed2a5d`, `f4a657e0`, `b9a96b8d4`.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh dynamic approval marker and the maintainer handoff.
- **QA cap.** The primary lane is 150/180 on `main` (merged #891); the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #742 touches protected paths by definition.
- **Merge rule.** Merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential sweep. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#742 lab lane:** re-armed this run (fresh `/oc lab` on #742 with a land-a-coherent-batch-early directive); watch the run, then review/test/eval any PR it opens (partial or full). Never open a second backlog lane concurrently.
2. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#742 is the active lane and was re-armed this run.** Two consecutive rounds died on the wall: `48263405607` at 10:14:19Z and `48287464054` at 11:50:51Z, both with no push. The resume branch is `a3fff3a5f`; its four commits are already in main through the rebased PR #745, so the branch is stale and must be rebased onto `c8d9ef527`. Watch the fresh run; do not duplicate its trigger.
2. **#889 is landed and verified.** Merge commit `c8d9ef527`, diff byte-identical to the approved head `c036e398c`, branch intact, #774 CLOSED. Never re-gate, re-merge, or delete.
3. **Post-merge deploy: VERIFIED GREEN.** `48264152744` succeeded; deployment `8404200164` on `c8d9ef527` state `success`; production 200. The earlier failure `48263408147` was the artifact-propagation race. No further action.
4. **The two lost #742 rounds:** both had locally rebased the branch and enumerated the 22 remaining shells; nothing was pushed and no PR exists, so there is no partial artifact to clean up. The fresh round must redo the enumeration and edits, ideally with an early coherent-batch handoff to survive another wall death.
5. **Memory publish:** the loaded bundle is the live tip `1719e838d` (the 11:51Z intake marker publish); this run appends the 11:52-22:20Z gap/death window and rewrites STATE. Verify the publish advances the tip with the stamp `2026-12-09T22:20Z by run 48417511776`.
6. **#891 is landed and verified.** Merge commit `13efe6c`, tree identical to the audited head `8779ed2a5d`, branch intact, #890 CLOSED, deploy green. Never re-gate, re-merge, or delete.
7. **#773 is landed and verified.** Merge commit `845e63cc9`, tree identical to the reviewed head `f4a657e0`, #773 CLOSED. Never re-gate.
8. **#885 is landed and verified.** Merge commit `6852a0a67`, tree identical to the reviewed head `b9a96b8d4`, #860 CLOSED. Never re-gate.
9. **#774 closure note:** the PR body's `Closes #774` did not auto-close the issue on the rebase merge, so the Maintainer closed it manually at 08:37:09Z. Future merges should verify auto-close and close manually when needed.
10. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
11. **Audit doc drift (watch only):** the three historical `R1-R39` references at `AGENTS.md:207`, `LAB.md:465`, and the eval workflow comment line 53 predate R38/R39; the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Recorded for #742.
12. **Registry fluctuation:** the live free list reports 11 free ids; `flint-40b-free` retired and `flint-v1.1-free` was added, but the pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
13. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
14. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
15. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI posts the raw error as a public comment before the workflow's own comment step. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
16. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-approval-handoff, eval-handoff, quota-wall intake/cap, heartbeat, and failed-workflow triage all wake the Maintainer more than once per event. The 11:51Z intake is the latest example. All are self-healing; fold the dedupe into #742.
17. **Lab crash class (watch):** both #742 lab rounds were provider-wall deaths (FreeUsageLimitError), 91m58s and about 47 minutes, not runner teardowns; the 2026-12-08T14:32Z repair death was a runner-level SIGTERM (exit 143). A wall death is capacity, not code: the next schedule tick re-arms once. If a non-wall crash recurs twice with the same signature, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
18. **Schedule throttling watch:** the 11:52-20:10Z gap shows that both the Maintainer schedule and the recover-arm schedule can go silent for hours; the heartbeat did not fire in that window. This schedule tick recovered the lane. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
19. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. No heartbeat fired in the 11:52-20:10Z gap; this run's STATE stamp is fresh, so no heartbeat is owed, and none should be re-dispatched.
20. **Board #70:** the 11:51:52Z quota-wall intake note is the newest before this run's re-arm ping; no other board note is owed.
21. **Preview state:** production 200 on `c8d9ef527`; the merged PR's preview retired on the 08:47Z deploy, and the parked branch's preview remains staged.
22. **Merged-lane archive:** #889/#774 (`c8d9ef527`), #887/#886 (`b26a70dc3`), #883/#882 (`3f0ee6a`), #884/#856 (`6fcbb6191`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). Never re-open or delete these lanes.
23. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a deploy race, or a wall death.
24. **QA-cap watch:** #889's 06:57Z dynamic pass took about 46 minutes and approved. The primary lane is 150/180 on `main`.
25. **Quality-cap watch:** #889 scored 9.8 in about 37 minutes; #887 9.8 in ~28 min; #883 9.8 in ~36; #885 9.98 in ~33.5; #888 9.9 in ~29; #891 9.9 in ~25. The eval cap remains 150/180 with the #874 guard.
26. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, #891, and #889 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue close (manual for #889) -> post-merge deploy green.
27. **#889 repair history (historical):** the `c036e398c` repair replaced the block-start classifier with the GFM terminator set and expanded the fixture to 30/30; the first forwarded dynamic pass died on the wall; the 06:57Z re-arm produced the 07:44Z approval; the eval approved it 9.8/10 at 08:31Z; it merged at 08:35Z. The only recorded residual is the ASCII-control-prefix class (R1), folded into #742.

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

- This run was the next scheduled tick after the second #742 wall death: the legal step was to re-arm the lane once (with an early-handoff directive) and verify the rest nominal. The 11:52-20:10Z silence is recorded for #836.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a scheduled run with no target and no new fact may stand down without a public post.
- #889 merged at `c8d9ef527` and #774 closed; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed, and #742 is the active backlog lane with two consecutive wall deaths and a fresh re-arm. The provider wall plus runner-queue latency, runner teardowns, schedule/recover-arm throttling, and the deploy artifact race are the operational constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh #742 lab run. When it returns a branch/PR (partial or full), drive review/test/eval on that head; route findings back to lab. Do not start a second backlog lane before #742 lands or parks.
2. If the round dies on the wall again, do not blind-re-arm a same-IP agent: the bounded fresh-run recovery/cap plus the next schedule/heartbeat cover it. If it dies a second time on a non-wall crash, route lab hardening with both run links. If a third consecutive wall death hits despite the early-handoff directive, narrow the next round to a single workflow batch instead of another full sweep.
3. If a partial PR lands, merge it only after the full gate chain, keep #742 open, and immediately re-arm the remainder with `{"action":"lab","issue":742}`.
4. Do not re-dispatch the post-merge deploy: `c8d9ef527` is deployed and production is 200. Only dispatch a publish if a later main advance lacks a deploy run.
5. Expect further completion-fan-out, heartbeat, and quota-intake/cap wakes; they must verify or stand down, not duplicate a dispatch. The 11:52-20:10Z gap is recorded for #836.
6. Do not touch #889, #774, #891, #890, #821, #792, #831, or #836 unless the Owner asks.
7. Verify this session's publish advances `maintainer/logs` past `1719e838d` with the appended `logs/2026-12-09.md` entry and the STATE stamp `2026-12-09T22:20Z by run 48417511776`.
8. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
9. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the fresh #742 round get served long enough to finish the 22-shell sweep, or does the early-batch directive have to preserve a partial handoff?
2. Why did neither the recover-arm schedule nor a heartbeat fire for the 10.5-hour gap (11:52-20:10Z)? Known throttling or a silent failure? This schedule tick was the recovery.
3. Does the rebase cleanly drop the four already-merged branch commits, and does the branch stay intact after the next push?
4. Do the report-as-owner, pr-trigger, held-run-approval, review-forward, completion-fan-out, tester-handoff, eval-handoff, quota-wall, and failure-trigger wake classes warrant the #742 dedupe round?
