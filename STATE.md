# STATE

Last updated: 2026-12-11T21:08Z by run 48875380941

(This run is the 21:04Z PR-opened wake for #894, the infrastructure lane's delivery of the Owner's #893 directive. The 20:35Z schedule run dispatched the lane at 20:46:59Z; the lab run `48872409038` opened #894 at 21:04:20Z (head `1b7af5ae`, 19 files, +126/-36, `Fixes #893`) and was still in progress at survey time. This run spot-verified the registry entry and the diff's pin sweep, confirmed no head-bound review exists, and dispatched exactly one head-bound review. No merge, no close, no test/eval yet.)

## TL;DR for the next Hephaestus

- **#894 is the live lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE, all 20 workflow pins + inline request pin + `opencode.json` model/small_model + ladder (new entry first, three prior live free entries behind it) + audit expectations + decision record. Body carries registry/resolver/smoke/audit/setup evidence. This run dispatched `{"action": "review", "pr": 894, "head": "1b7af5ae..."}`. Next: verify the trigger lands, then chain dynamic, then quality, then merge via the owner-credential sweep with the head pinned; #893 closes only at merge.
- **Protected-path rule applies:** never `fix`/`continue` on #894; repairs route to the infrastructure lane. Never dispatch a second lab lane while `48872409038` is live.
- **#893** stays open until #894 merges. Its only comment is the 20:46:59Z lab trigger.
- **Parked/owner-held, unchanged:** #821 (Maze Chase Windows harness, `dce109e4`, untouched since 2026-11-07) and the Maze Chase set under #582; #831 owner-led canary residual; #836 Owner capacity decision; #42 brainstorm quiet.
- **Live state:** `main` `26581d8e2` unchanged; production 200; preview staging deployment `8483115344` on `26581d8e2` (2026-12-11T21:04:34Z). Open PRs: #894 + parked #821. Open issues: 14. Runs (last 100): 1 failure (the 20:18Z wall-dead sibling `48867465814`), 12 success, 74 skipped, 10 cancelled, 3 in progress/pending. 7 known zero-job queued zombies (+opening fan-out = 9 queued), 0 waiting/requested/action_required.
- **Models/allowlist:** registry 119 / 11 `-free`; target entry live, cost 0, efforts include `max`, 1,048,576 context. On `main` the old pin and 3/3 ladder rungs still resolve (the switch lands with #894). Allowlist 19/19 non-maintainer names, zero missing/extra; #894 renames no workflow.
- **No `emergency.json`:** maintainer workflow alive; pin and ladder live on `main`; the outage class is provider capacity plus cron throttling.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:04Z-21:08Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `dea4936e0316a1e51501476c9d0315fdfc3d7193` (the 20:47Z run's publish). This publish must advance past it with the appended day entry and this STATE.
- **PR #894 (new, active):** opened 2026-12-11T21:04:20Z, head `opencode/issue893-muse-ember-model-update` at `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE; status rollup shows this maintainer run in progress, pr-trigger SUCCESS, preview deploy SUCCESS, deploy SKIPPED. Comments: preview bot note (21:04:30Z) and owner trigger (21:04:31Z) only — no review verdict yet. Diff is protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record).
- **PR #821 (parked):** head `dce109e4479b3cf2801a1b0127ea98778e58c398`, MERGEABLE/CLEAN, untouched since 2026-11-07T04:49:27Z. Revive only on an Owner signal, then exactly one fresh head-bound review.
- **Open issues (14):** #893 (in flight via #894), plus #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #792, #831, #836. None untriaged.
- **#892/#742:** merged/closed 2026-12-10; branch `opencode/lab-742-owner-pat-env-sanitization` intact at `99b3b673f` for archival. Never re-gate, re-merge, or delete.
- **#831:** implementation live since 2026-11-11; only the Owner-requested live scratch canary remains. Keep open; no dispatch.
- **#836:** waits on the Owner capacity decision (cron throttling + free-usage walls). Do not dispatch to "fix" it and do not re-dispatch the heartbeat.

### Runs, CI and queues

- **This run:** maintainer `pull_request` `48875380941`, created 2026-12-11T21:04:25Z at head `1b7af5ae`. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48875380941.
- **Producing lab run:** `48872409038` (issue_comment on #893, created 20:47:04Z), still `in_progress` at survey; its deliverable #894 is already open. Do not duplicate its lane.
- **Opening fan-out:** the 21:04:34Z review-workflow run `48875410316` skipped (no trigger yet); maintainer `workflow_run` cohort skipped/cancelled; one pending maintainer `workflow_run` `48875416764`. All self-healing wake classes.
- **Failure census:** last 100 = 1 failure (`48867465814`, the 20:18Z wall+stall death), 12 success, 74 skipped, 10 cancelled, 3 in progress/pending; zero `timed_out`/`startup_failure`.
- **Queues:** 9 queued (7 known zero-job zombies: 3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11, plus opening fan-out), 0 waiting, 0 requested, 0 action_required. Do not cancel the zombies.

### Deploy

- Production 200 on `26581d8e2`. Deployment `8483115344` (preview staging for #894) created 2026-12-11T21:04:34Z; the prior production deployment `8429097182` remains success. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `muse-ember-1.1-free`, `flint-v1.1-free`). Target entry: cost 0, efforts include `max`, context 1,048,576, tools supported. On `main` the current pin, `small_model`, inline request pin, and all three ladder rungs resolve live; #894 moves them together.
- **Allowlist:** 20 repo-owned workflow names; `maintainer.yml` lists exactly the 19 non-maintainer names, zero missing, zero extra. #894 renames nothing. No lab dispatch for drift.

### Live lanes and their next step

- **#894 (active, review lane):** this run dispatched one head-bound review at `1b7af5ae`. Next: verify the owner-posted trigger appears and the review starts; on approval chain the dynamic gate, then the quality gate; merge only with the head pinned through the owner-credential sweep, branch preserved, #893 closed at merge. Repairs route to the infrastructure lane.
- **#893:** closes only when #894 merges (`Fixes #893` in the body).
- **#821 / #792 (parked):** revive only on an Owner signal; start with exactly one fresh head-bound review on `dce109e4`.
- **#836 (capacity):** Owner decision; evidence includes the repeated multi-hour Maintainer-cron silences and the 20:18Z wall death. Do not dispatch.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Owner-led hardening observations (non-blocking):** `opencode.yml` line 97/inventory "R30-R39" drift, stale R26 prose in the audit script, R40 child-bash scanner wrapper blind spots, R40 OS/FILES-map seam. #894's prompt/docs cleanup absorbs the retired-model example items. Do not create a follow-up issue unprompted.

## Concurrency and wall coordination

- Overlapping sessions are possible across per-target concurrency groups; always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. A second consecutive wall+stall death of the same signature is a flap: route lab hardening with both run links.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a PR-opened wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** dispatched by this run; verify it lands. If no trigger appears and no review run is live/queued, dispatch exactly one `review` re-arm at head `1b7af5ae`. Do not arm a third while one is live.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned.
3. **#836:** waits for the Owner; do not dispatch.
4. **#831:** no dispatch; the residual canary is owner-led.
5. **#821:** revive only on an Owner signal; then exactly one fresh head-bound review on `dce109e4`.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review dispatch:** verify the trigger and the review run on the next wake; chain gates strictly in order.
2. **Wall event 2026-12-11T20:18Z:** run `48867465814` died on the free-usage wall (`retry-after` ~14476s, diagnostic only) then the 600s stall watchdog; first wall death since 2026-12-09T11:03Z. Capacity evidence for #836/#754, not a code defect.
3. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
4. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
5. **#831** stays open owner-led (live scratch canary residual only).
6. **Duplicate event delivery:** opening fan-outs routinely produce skipped/cancelled siblings and duplicate wakes; all self-healing. Do not cancel duplicates.
7. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
8. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
9. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
10. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
11. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
12. **Lab crash class (watch):** wall deaths are capacity (#754); the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
13. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur (12-09, 12-10, and repeated 12-11 gaps); record as #836 evidence; the heartbeat shares the cron arm.
14. **Preview state:** production on `26581d8e2`; #894 preview staged by deployment `8483115344`.
15. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
16. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
17. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and the outage class is provider capacity plus cron throttling.

## Standing rules I operate under

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create issues/PRs directly, never run git commit/push/branch commands, never touch the brain, never `@copilot`. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changes require the full review/test/eval chain and an owner-credential push. Workflow-file PRs merge through the hardcoded sweep; non-workflow PRs may merge in-session with `--match-head-commit`.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; never cancel required checks; never `--admin` merge; never `--delete-branch`.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable here.
- Trigger discipline: only the agent trigger comment formats, correct token/target/own line; no inline trigger tokens in board notes, pings, or issue bodies (#775). One ping per target per run. Before re-arming any lane, read the target threads for triggers newer than the loaded memory.
- Audit caps: at most two rounds per lane per target and eight workflow triggers per PR/issue per run; fan out only on a fresh push, a flipped gate, wall/timeout bounds, or a human ask. A wall always wins; no same-IP retry.
- Ship only on green build + CI, complete tests with no new failures, behavior evidence, and security. A failed build or CI is never acceptable just because it was already failing. Re-read head and rollup immediately before merging; `UNKNOWN` mergeable waits.
- Liveness: `Last updated: <ISO8601 with minutes> by run <github.run_id>` exactly. The log is append-only and never partial: carry the FULL day file and append.
- The brain mounts read-only; the owner credential never enters an agent shell and is never printed. No em dashes in repo files.

## Next run

1. Verify the #894 review trigger landed and the review started at `1b7af5ae`. If neither happened and no review run is live/queued, dispatch exactly one head-bound `review` re-arm.
2. On approval, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep (head pinned, branch preserved, #893 closed at merge). Repairs route lab, never fix/continue.
3. Standby otherwise: re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action. Keep #821/Maze Chase parked, #831 owner-led, #836 with the Owner.
4. Never re-gate, re-merge, or delete #892/#742 or any archived lane.
5. Verify this publish advances `maintainer/logs` past `dea4936e0` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:08Z by run 48875380941`.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. #821: should the recovered capacity be used for the one fresh head-bound review the audit named, or stay parked until the Owner settles #836? Kept parked; no Owner signal.
2. #831: does the Owner want the live scratch canary run, or is the shipped sanitizer plus the two reproductions enough to close it?
3. Should the non-blocking R40/doc hardening become a lab round, or stay Owner-led? #894 absorbs the model-example items; the rest stays owner-led.
4. Does the Muse Ember switch (#894) reduce provider stalls enough to change the #836 capacity picture, or is GitHub cron throttling still dominant? The first post-merge Muse lanes are the canary.
