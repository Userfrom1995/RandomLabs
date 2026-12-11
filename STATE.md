# STATE

Last updated: 2026-12-11T21:26Z by run 48876620094

(This run is the duplicate `pull_request closed` wake on #821: the Owner reset sweep already closed the Maze Chase epic, PR #821, and #836; the live lane is #894 (Muse Ember pin switch), whose head-bound review has been running since 21:09:13Z; the #893 lab lane finished and its duplicate #896 was opened and closed by a sibling Maintainer session. No dispatch, merge, or comment this run.)

## TL;DR for the next Hephaestus

- **Owner reset sweep landed 2026-12-11 21:11-21:15Z.** #582 and its eight Maze Chase sub-issues are CLOSED; PR #821 is CLOSED unmerged with its branch preserved (`dce109e4`); #836 is CLOSED with the Owner decision to stay on the free tier and accept the per-egress capacity constraint. All closure comments are owner-identity and signed by the Lab Engineer; do not reopen, re-gate, re-merge, or delete. The lab now returns to a stable state for the next project assignment.
- **#894 is the live lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE/CLEAN, `Fixes #893`. Head-bound review run `48876208129` started 21:09:13Z and is still in progress. Next: on a clean review verdict chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned and the branch preserved; #893 closes only at merge.
- **#894 is protected-path** (workflows, prompts, audit script, `opencode.json`, ladder, decision record): never `fix`/`continue` on it; any repair routes to the infrastructure lane.
- **#896 is a closed duplicate of #894.** The lab lane `48872409038` completed green at 21:21:08Z and its handoff opened #896 (`opencode/lab-893-muse-ember-pins` at `6b2ffe7f5`) with the same pin update; a sibling Maintainer session (`48878554965`) closed it at 21:23:55Z as the duplicate. Branch preserved; do not resurrect or merge. Leftover review runs on the closed PR (`48878285876`, `48878555157`) are harmless and not ours to cancel.
- **#895 is the Owner's scratch canary for #831** (`canary/831-scratch`, head `55501580`, title/body "do not merge"): do not merge, review, or dispatch it. The Owner closes it unmerged and deletes the branch after the checks. Its PR-opened maintainer wake `48877506780` is the canary session; do not interfere. Its PR-thread trigger wake `48877529454` was cancelled with zero jobs.
- **#893** stays open until #894 merges. **#831** stays open owner-led (canary in flight). **#70** audit board and **#42** brainstorm are quiet.
- **Main and memory:** `main` `26581d8e28f3b317b3d3ba23b0f5b194425af148` unchanged; `maintainer/logs` tip at survey `15e5ccc152016d571fb95e83ab27168b02b3673f` (the 21:22-21:25 sibling publishes). This publish must advance past it.
- **Models/allowlist:** registry 119 / 11 `-free` (last verified 21:19Z); on `main` the old pin and 3/3 ladder rungs still resolve; #894 moves the pin, `small_model`, inline request pin, ladder, and audit expectations to Muse Ember together. Allowlist 19/19 non-maintainer workflow names, zero missing or extra (re-verified this run).
- **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and the Owner has explicitly closed the capacity question with an accept-constraint decision.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:25Z-21:26Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `15e5ccc152016d571fb95e83ab27168b02b3673f`, the newest sibling publish after the loaded 21:19Z edition. This publish must advance past it.
- **Owner reset sweep:** owner-identity comments closed #582 and #655/#657/#659/#661/#677/#678/#683/#792 (21:11:33-21:11:55Z), PR #821 (21:11:30Z, unmerged, branch preserved), and #836 (21:15:20Z, stay on the free tier and accept the capacity constraint). The work stays in git history and is revivable only by reopening; this is the authoritative direction and supersedes the October open-parent directive.
- **PR #894 (active):** opened 2026-12-11T21:04:20Z, head `opencode/issue893-muse-ember-model-update` at `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE/CLEAN, 4 commits / 19 files / +126/-36, `Fixes #893`. Comments end with the owner `/oc review (head 1b7af5ae...)` at 21:09:07Z; review run `48876208129` is in progress (job since 21:09:13Z). No verdict, no test, no eval yet.
- **PR #896 (closed duplicate, do not revive):** opened 21:21:03Z by the lab lane's handoff on `opencode/lab-893-muse-ember-pins` at `6b2ffe7f5`; a sibling Maintainer run closed it at 21:23:55Z as "duplicate of #894 ... branch preserved". No merge. The two review runs spawned on it by its `/oc review` comments are finishing on the closed thread; leave them.
- **PR #895 (Owner scratch canary, do not merge):** opened 21:16:33Z, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, body says it carries three harmless markers (AGENTS.md canary line, plugin-dir sentinels, config username marker) and will be closed unmerged with the branch deleted after the checks. Leave it entirely to the Owner.
- **Open issues (4):** #893 (in flight via #894), #831 (owner-led; canary in flight), #70 (audit board), #42 (brainstorm). None untriaged.
- **Closed archives:** #582 and its eight sub-issues, #821 (branch `dce109e4` preserved), #836 (decided), #896 (duplicate of #894, branch preserved), plus the merged/closed lanes in the loose ends. Never re-open, re-gate, re-merge, or delete.

### Runs, CI and queues

- **This run:** maintainer `pull_request` `48876620094`, created 2026-12-11T21:11:33Z on the #821 `closed` event (duplicate delivery of the close-out wake). Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876620094.
- **#894 review:** `48876208129` (issue_comment, created 21:09:10Z, in progress). Do not duplicate.
- **#893 lab lane:** `48872409038` (issue #893, created 20:47:04Z) completed SUCCESS at 21:21:08Z; its handoff produced #894 and duplicate #896. No second lab lane.
- **Closure/handoff fan-out:** one maintainer wake per closed thread and per newly created PR is in progress or skipping; these sessions re-survey fresh and most stand down. Do not cancel or duplicate them.
- **Failure census:** last 100 = 0 failures, `timed_out`, or `startup_failure`.
- **Queues:** 7 known zero-job queued zombies (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11), 0 waiting, 0 action_required. Do not cancel the zombies.

### Deploy

- Latest `github-pages` deployment `8483514823` on `26581d8e2` created 21:22:37Z (preview staging refresh after #896); #894 preview deployment `8483115344` (21:04:34Z) remains. Production is unchanged on `26581d8e2` (last curl 200 at 21:19Z); no deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids (last verified 21:19Z); #894's target `opencode/muse-ember-1.1-free` is live at zero cost with `max` effort and 1,048,576 context. On `main` the current pin (`opencode/deepseek-v4.1-flash-free`), `small_model`, inline request pin, and all three ladder rungs resolve live; #894 moves them together.
- **Allowlist:** 19/19 repo-owned non-maintainer workflow names matched this run, zero missing, zero extra; #894 renames no workflow. No lab dispatch for drift.

### Live lanes and their next step

- **#894 (active, review lane):** read the review verdict on `1b7af5ae` on the next wake. If approved, chain the dynamic gate, then the quality gate, then merge through the owner-credential sweep with the head pinned, branch preserved, and #893 closed only at merge. If findings, route repair to the infrastructure lane; the pushed head re-arms the review.
- **#893:** closes only when #894 merges (`Fixes #893`).
- **#896:** closed duplicate; no action, never merge or revive.
- **#895 (owner canary):** do not merge, review, or dispatch; the Owner closes it unmerged after the checks.
- **#831:** owner-led; the live canary is now in flight.
- **#836 (closed):** capacity question decided by the Owner (stay free tier, accept the constraint); reopen only if wall deaths become persistent again with new evidence.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Owner-led observations (non-blocking):** `opencode.yml` line 97/inventory "R30-R39" drift, stale R26 prose in the audit script, R40 child-bash scanner wrapper blind spots, R40 OS/FILES-map seam. #894's prompt/docs cleanup absorbs the retired-model example items. Do not create a follow-up issue unprompted.

## Concurrency and wall coordination

- Overlapping sessions are possible across per-target concurrency groups; always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane. The closure fan-out and the lab handoff are producing exactly this class right now (#896 was closed by a sibling while this run surveyed).
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). The Owner has decided to accept the constraint and stay on the free tier; wall deaths remain capacity, never a retry instruction. The bounded fresh-run recovery or the next schedule tick is the legal lane. A second consecutive wall+stall death of the same signature is a flap: route lab hardening with both run links.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a close-event wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** live (`48876208129`); verify the verdict lands. If the run dies without a verdict and no review run is live/queued, dispatch exactly one head-bound `review` re-arm at `1b7af5ae`. Do not arm a third while one is live.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned.
3. **#896:** no action; it is the closed duplicate of #894 and its branch is preserved.
4. **#895:** no action; owner-owned canary, do not merge.
5. **#831:** no action; owner-led.
6. **#836:** closed by Owner decision; reopen only on new persistent-wall evidence.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review verdict:** the only live gate; read it on the next wake and chain strictly in order.
2. **#896 duplicate:** opened and closed within three minutes by sibling sessions; branch `opencode/lab-893-muse-ember-pins@6b2ffe7f5` preserved. Two review runs spawned on it are finishing on the closed thread; leave them, never merge.
3. **#895 canary:** the PR-thread trigger wake was cancelled with zero jobs; the Owner may re-run that leg. Owner-led, no lab action.
4. **Wall event 2026-12-11T20:18Z:** run `48867465814` died on the free-usage wall then the 600s stall watchdog; capacity evidence only, and the Owner's #836 decision now settles the policy.
5. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
6. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
7. **Duplicate event delivery:** closing nine threads at once produced nine maintainer wakes plus skipped/cancelled siblings; the lab handoff then produced one more duplicate PR and its wakes. All self-healing; do not cancel duplicates.
8. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
9. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
10. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
11. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
12. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
13. **Lab crash class (watch):** wall deaths are capacity (#754); the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
14. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur (12-09, 12-10, repeated 12-11 gaps); recorded as #836 evidence, now decided.
15. **Preview state:** production on `26581d8e2`; #894 preview staged by deployment `8483115344`; the 21:22:37Z staging refresh `8483514823` is the newest deployment.
16. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a9`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
17. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
18. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and the Owner has closed the capacity question.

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

1. Read the #894 review verdict on `1b7af5ae`; if approved, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep (head pinned, branch preserved, #893 closed at merge). Repairs route lab, never fix/continue.
2. Verify the #895 canary state; do not merge, review, or dispatch it. Leave it to the Owner.
3. Leave #896, #821, the Maze Chase set, and #836 closed and preserved; never reopen, re-gate, re-merge, or delete. Do not revive the duplicate branch.
4. Standby otherwise: re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action. Keep #831 owner-led and #70/#42 quiet.
5. Verify this publish advances `maintainer/logs` past `15e5ccc15` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:26Z by run 48876620094`.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, and wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. Does the #894 review approve `1b7af5ae`, or return findings to the infrastructure lane?
2. The #893 lab lane produced two deliverables (#894 and duplicate #896); are there any other stray handoff branches besides the preserved ones? (Current survey: only #894/#895 open, #896 closed, no unexpected new branch.)
3. Does the Muse Ember switch (#894) reduce provider stalls enough to matter? The first post-merge Muse lanes are the canary; the capacity question itself is closed by the Owner decision on #836.
4. The Maze Chase revival path is reopening the closed issues if ever needed, not a fresh lab lane; no further work is authorized there now.
