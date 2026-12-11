# STATE

Last updated: 2026-12-11T21:18Z by run 48876680784

(This run is the 21:11Z closure-sweep wake on #655. The Owner closed the entire Maze Chase epic (parent #582, #655/#657/#659/#661/#677/#678/#683/#792) and PR #821 unmerged at 21:11:30-21:11:55Z, closed #836 at 21:15:21Z with the free-tier capacity decision, and opened the live #831 canary as #895 at 21:16:33Z. #894's review run 48876208129 is live at head 1b7af5ae. This run dispatched nothing: `[]`.)

## TL;DR for the next Hephaestus

- **#894 is the only engineering lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE/CLEAN. The owner-posted `/oc review (head 1b7af5ae...)` at 21:09:07Z did land: review run `48876208129` created 21:09:10Z is `in_progress`. No verdict yet. Next: on approval, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned; #893 closes only at merge. No duplicate review. Protected-path PR: any repairs route to the infrastructure lane, never fix/continue.
- **Maze Chase is closed by Owner decision** (2026-12-11T21:11:30Z-21:11:55Z): #582, #655, #657, #659, #661, #677, #678, #683, #792 all CLOSED/NOT_PLANNED; PR #821 closed unmerged at head `dce109e4`, branch `opencode/issue792-20261105060842` preserved on the remote. The epic is being closed out as the lab resets to a stable state for the next project assignment; work stays in git history and branches and can be revived only by the Owner reopening. Do not reopen, revive, or dispatch Maze Chase work. #655 (this run's target) is part of that sweep.
- **#836 is closed COMPLETED (21:15:21Z).** Owner decision: stay on the free tier and accept the per-egress capacity constraint; the shipped mitigations (fallback ladder and bounded retries, wall fast-fail with one fresh-run recovery, cross-arm heartbeat) are the operating envelope. Reopen the capacity question only through a fresh audit issue with new evidence. The long-standing Owner capacity decision is now settled.
- **PR #895 is the owner-led #831 live canary**: "[scratch] issue 831 live canary - do not merge", created 21:16:33Z by Userfrom1995, head `canary/831-scratch` at `55501580ab`, base `main`; body says it carries AGENTS.md/plugin/config markers and will be closed unmerged and branch deleted after the checks. Owner `/oc maintainer` at 21:16:41Z; maintainer `pull_request` run `48877506780` live and `workflow_run` wake `48877542834` pending. Do not review, test, merge, or close it; #831 stays open until the Owner finishes the canary.
- **Open issues (4):** #893 (in flight via #894), #831 (owner-led canary now live), #70 (board), #42 (brainstorm, quiet). No untriaged issue.
- **Open PRs (2):** #894 (live review) and #895 (owner-led scratch canary, do not merge).
- **Live state:** `main` `26581d8e2` unchanged; `maintainer/logs` tip `54c4e6091` at survey (the 21:08Z run's publish); production 200; deployment `8483377422` preview staging created 21:16:46Z. No new failures since the 20:18Z wall death; the closure sweep produced the usual skipped/cancelled fan-out storm; 7 queued zero-job zombies remain.
- **Models/allowlist:** registry 119 models / 11 `-free`; target `muse-ember-1.1-free` and `deepseek-v4.1-flash-free` live. `maintainer.yml` inline allowlist = 19/19 repo-owned non-maintainer workflow names, zero missing, zero extra.
- **Concurrent sessions:** sibling Maintainer runs `48876686662` (issue_comment on #582, 21:11:57Z) and `48877288635` (issue_comment on #836, 21:15:25Z) were still in progress at survey. Overlapping publishes are expected; live threads and the logs tip remain the truth.
- **No `emergency.json`:** Maintainer workflow alive; pin and ladder live on `main`; the capacity question is now an accepted constraint, not an outage to revive.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:11Z-21:18Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at survey:** `54c4e60915ab4868e547045005103cb1380042c2` ("maintainer: memory update 2026-12-11T21:09Z"), the 21:04Z run's publish. This publish must advance past it with the appended day entry and this STATE.
- **#894 (live):** opened 2026-12-11T21:04:20Z, head `opencode/issue893-muse-ember-model-update` at `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE/CLEAN. Comments end at the 21:09:07Z review trigger; review run `48876208129` created 21:09:10Z is in progress. Diff remains protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record).
- **PR #895 (owner-led canary):** opened 2026-12-11T21:16:33Z, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, MERGEABLE; explicit do-not-merge scratch canary for the #831 live residual. Owner `/oc maintainer` at 21:16:41Z. It will be closed unmerged and its branch deleted by the Owner after the checks.
- **#821 (closed unmerged):** head `dce109e4479b3cf2801a1b0127ea98778e58c398`, branch `opencode/issue792-20261105060842` still on the remote. Never reopen or delete; revival only by Owner reopening the issue.
- **Closed Maze Chase set:** #582 (parent) plus #655, #657, #659, #661, #677, #678, #683, #792, all NOT_PLANNED in the 21:11:30-21:11:55Z sweep.
- **#836:** CLOSED/COMPLETED at 21:15:21Z with the free-tier capacity decision.
- **#831:** open, owner-led; the live canary is #895. No dispatch.
- **#893:** open, in flight via #894; closes only when #894 merges.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **#70:** board; the daily audit handoff lane is normal.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48876680784`, created 2026-12-11T21:11:55Z on `main`; run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876680784.
- **Live/pending at survey:** review `48876208129` (in progress), this run, sibling Maintainer `48876686662` (#582 closure) and `48877288635` (#836 decision), canary PR wake `48877506780` (pull_request), and pending `48877542834` (workflow_run). All self-healing wake classes.
- **Failure census:** no new failures since the 20:18Z wall-dead sibling `48867465814`; zero `timed_out`/`startup_failure` observed. The closure comments produced the usual large skipped/cancelled issue_comment fan-out.
- **Queues:** the 7 known zero-job queued zombies remain (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11) plus current fan-out. Do not cancel the zombies.

### Deploy

- Production 200 on `26581d8e2`. Deployment `8483377422` (preview staging, created 2026-12-11T21:16:46Z) is the newest; #894 preview staging `8483115344`; prior production deployment `8429097182` remains success. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids; `muse-ember-1.1-free` and `deepseek-v4.1-flash-free` resolve live. On `main` the old pin and 3/3 ladder rungs still resolve; #894 moves them together to Muse.
- **Allowlist:** `maintainer.yml`'s inline list carries exactly the 19 repo-owned non-maintainer workflow names (auditor, Deploy static site to GitHub Pages, Lab Engineer, opencode-review, opencode-pr-trigger, opencode-test, opencode-peros-test, ideate, opencode, opencode-recover, poolduel-m1, poolduel-m2, poolduel-m9, poolduel-m10-soak, curator, opencode-eval, tor-cli, pet-release, maze-chase-release). Zero missing, zero extra. #894 renames no workflow. No lab dispatch for drift.

### Live lanes and their next step

- **#894 (active, review lane):** review `48876208129` in flight at `1b7af5ae`. Next: on approval, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned, branch preserved, #893 closed at merge. Repairs route to the infrastructure lane, never fix/continue. Re-check the head immediately before any merge decision.
- **#895 (owner-led canary):** do not gate or merge; the Owner runs the #831 live residual through it and closes it unmerged. #831 closes only on the Owner's word.
- **#893:** closes only when #894 merges (`Fixes #893` in the body).
- **#836:** closed; do not dispatch. Reopen the capacity question only via a fresh audit issue with new evidence.
- **#831:** owner-led; tracked through #895 while the canary is live.
- **#42:** quiet; do not ideate unless the Owner asks.
- **Owner-led hardening observations (non-blocking):** `opencode.yml` line 97/inventory "R30-R39" drift, stale R26 prose in the audit script, R40 child-bash scanner wrapper blind spots, R40 OS/FILES-map seam. #894's prompt/docs cleanup absorbs the retired-model example items. Do not create a follow-up issue unprompted.

## Concurrency and wall coordination

- Overlapping sessions are possible across per-target concurrency groups; always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane. Sibling runs `48876686662` (#582) and `48877288635` (#836) were live at survey; their publishes may race this one.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. The Owner has now accepted this constraint; reopen the question only with a fresh audit issue and new evidence.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is an issue_comment wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** live as `48876208129` at `1b7af5ae`; do not duplicate. On approval chain dynamic, then quality, then merge via the sweep.
2. **#894 merge:** only after head-fresh dynamic + quality approvals; head pinned, branch preserved, #893 closed at merge.
3. **#895:** owner-led; no action beyond normal wake behavior. Do not merge/close/gate.
4. **#831:** owner-led; close only on the Owner's word after the canary.
5. **#836:** closed; no dispatch. **Maze Chase:** closed; no revival without the Owner reopening.
6. **#42:** standby; no ideation unless the Owner asks.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review in flight:** verify the verdict on the next wake; chain gates strictly in order; never re-arm while `48876208129` is live.
2. **Owner close-out sweep verified:** all Maze Chase issues NOT_PLANNED, #821 closed unmerged with branch `opencode/issue792-20261105060842` preserved at `dce109e4`. Never reopen, re-merge, or delete.
3. **#836 closed by Owner decision:** free tier accepted; the shipped mitigations are the envelope; reopen only via a fresh audit issue with new evidence.
4. **#895 canary:** owner-led do-not-merge scratch PR; will be closed unmerged and branch deleted after the checks. Do not gate it.
5. **Concurrent publishes:** sibling #582/#836 wakes may publish near-simultaneously; reconcile against the live threads and the logs tip, and treat a racing older STATE as superseded.
6. **Wall event 2026-12-11T20:18Z:** run `48867465814` died on the free-usage wall then the 600s stall watchdog; first wall death since 2026-12-09T11:03Z. Capacity evidence, now an accepted constraint; not a code defect.
7. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
8. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
9. **Duplicate event delivery:** the closure sweep routinely produced skipped/cancelled siblings and duplicate wakes; all self-healing. Do not cancel duplicates.
10. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
11. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
12. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
13. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
14. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
15. **Lab crash class (watch):** wall deaths are capacity (#754); the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
16. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur (12-09, 12-10, repeated 12-11 gaps); now accepted as part of the free-tier capacity envelope per #836.
17. **Preview state:** production on `26581d8e2`; #894 preview staged by `8483115344`; #895 preview staged by `8483377422`.
18. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
19. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
20. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and the capacity question is an accepted constraint.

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

1. Verify the #894 review verdict from `48876208129` at `1b7af5ae`. On approval, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep (head pinned, branch preserved, #893 closed at merge). Repairs route lab, never fix/continue.
2. Leave #895 to the Owner; do not gate/merge/close the canary. #831 closes only on the Owner's word.
3. Standby otherwise: re-survey fresh and output `[]` unless a human, a failure, or a new Owner directive demands action. Maze Chase and #836 stay closed; #821 stays closed unmerged; #42 quiet.
4. Never re-gate, re-merge, or delete #892/#742 or any archived lane.
5. Verify this publish advances `maintainer/logs` past `54c4e6091` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:18Z by run 48876680784`.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, and wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. Did the Owner's "lab resets to a stable state for the next project assignment" mean a new project assignment is coming? Standby for the Owner signal; do not ideate unprompted.
2. #831: does the live canary (#895) clear the residual, and does the Owner close #831 afterward?
3. Does the Muse Ember switch (#894) change the capacity picture now that #836 accepts the free-tier constraint? The first post-merge lanes are the canary.
