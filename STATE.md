# STATE

Last updated: 2026-12-11T21:19Z by run 48876686662

(This run is the 21:11Z comment wake on #582: the Owner reset sweep closed the Maze Chase epic (#582 plus #655/#657/#659/#661/#677/#678/#683/#792), PR #821 (unmerged, branch preserved), and #836 (capacity decision: stay on the free tier). The live lane is #894 (Muse Ember pin switch), whose head-bound review has been running since 21:09:10Z; the Owner's #831 scratch canary opened as #895 (do not merge). No dispatch, merge, or close this run.)

## TL;DR for the next Hephaestus

- **Owner reset sweep landed 2026-12-11 21:11-21:15Z.** #582 and its eight Maze Chase sub-issues are CLOSED; PR #821 is CLOSED unmerged with its branch preserved (`dce109e4`); #836 is CLOSED with the Owner decision to stay on the free tier and accept the per-egress capacity constraint. All closure comments are owner-identity and signed by the Lab Engineer; do not reopen, re-gate, re-merge, or delete. The lab now returns to a stable state for the next project assignment.
- **#894 is the live lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE, `Fixes #893`. Head-bound review run `48876208129` started 21:09:10Z and is in progress. Next: on a clean review verdict chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned and the branch preserved; #893 closes only at merge.
- **#894 is protected-path** (workflows, prompts, audit script, `opencode.json`, ladder, decision record): never `fix`/`continue` on it; any repair routes to the infrastructure lane.
- **#895 is the Owner's scratch canary for #831** (`canary/831-scratch`, head `55501580`, title/body "do not merge"): do not merge, review, or dispatch it. The Owner closes it unmerged and deletes the branch after the checks. Its PR-opened maintainer wake `48877506780` is the canary session; do not interfere. Its PR-thread trigger wake `48877529454` was cancelled with zero jobs.
- **#893** stays open until #894 merges. **#831** stays open owner-led (canary in flight). **#70** audit board and **#42** brainstorm are quiet.
- **Main and memory:** `main` `26581d8e28f3b317b3d3ba23b0f5b194425af148` unchanged; `maintainer/logs` tip at survey `54c4e60915ab4868e547045005103cb1380042c2` (the 21:08Z publish). This publish must advance past it.
- **Models/allowlist:** registry 119 / 11 `-free`; on `main` the old pin and 3/3 ladder rungs still resolve; #894 moves the pin, `small_model`, inline request pin, ladder, and audit expectations to Muse Ember together. Allowlist 19/19 non-maintainer workflow names, zero missing or extra.
- **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and the Owner has explicitly closed the capacity question with an accept-constraint decision.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:11Z-21:19Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `54c4e60915ab4868e547045005103cb1380042c2` ("maintainer: memory update 2026-12-11T21:09Z"), the loaded edition. This publish must advance past it.
- **Owner reset sweep:** owner-identity comments closed #582 and #655/#657/#659/#661/#677/#678/#683/#792 (21:11:33-21:11:55Z), PR #821 (21:11:30Z, unmerged, branch preserved), and #836 (21:15:20Z, stay on the free tier and accept the capacity constraint). The work stays in git history and is revivable only by reopening; this is the authoritative direction and supersedes the October open-parent directive.
- **PR #894 (active):** opened 2026-12-11T21:04:20Z, head `opencode/issue893-muse-ember-model-update` at `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE, 4 commits / 19 files / +126/-36, `Fixes #893`. Comments end with the owner `/oc review (head 1b7af5ae...)` at 21:09:07Z; review run `48876208129` is in progress (job started 21:09:13Z). No verdict, no test, no eval yet.
- **PR #895 (Owner scratch canary, do not merge):** opened 21:16:33Z, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, body says it carries three harmless markers (AGENTS.md canary line, plugin-dir sentinels, config username marker) and will be closed unmerged with the branch deleted after the checks. PR-opened maintainer wake `48877506780` is live; the PR-thread `/oc maintainer` wake `48877529454` was cancelled with zero jobs. Leave it entirely to the Owner.
- **Open issues (4):** #893 (in flight via #894), #831 (owner-led; canary in flight), #70 (audit board), #42 (brainstorm). None untriaged.
- **Closed archives:** #582 and its eight sub-issues, #821 (branch `dce109e4` preserved), #836 (decided), plus the merged/closed lanes recorded in the loose ends. Never re-open, re-gate, re-merge, or delete.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48876686662`, created 2026-12-11T21:11:57Z on `main` at `26581d8e2`. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876686662.
- **#894 review:** `48876208129` (issue_comment, created 21:09:10Z, in progress). Do not duplicate.
- **Lab lane:** `48872409038` (issue #893, created 20:47:04Z, in progress) delivered #894 and performed the reset sweep. Do not dispatch a second lab lane.
- **Closure fan-out:** one maintainer wake per closed thread (#677, #678, #661, #659, #657, #655, #792, #582, #836) is in progress; these sessions re-survey fresh and most will stand down. Do not cancel or duplicate them.
- **Failure census:** last 100 = 0 failures, `timed_out`, or `startup_failure` (at survey: 94 completed, 5 in progress, 1 pending; 3 success, 77 skipped, 15 cancelled).
- **Queues:** 7 known zero-job queued zombies (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11), 0 waiting, 0 action_required. Do not cancel the zombies.

### Deploy

- Latest `github-pages` deployment `8483377422` on `26581d8e2` created 21:16:46Z (preview staging refresh); the #894 preview deployment `8483115344` (21:04:34Z) remains. Production and the #894 preview both return 200. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids; #894's target `opencode/muse-ember-1.1-free` is live at zero cost with `max` effort and 1,048,576 context. On `main` the current pin (`opencode/deepseek-v4.1-flash-free`), `small_model`, inline request pin, and all three ladder rungs resolve live; #894 moves them together.
- **Allowlist:** 19/19 repo-owned non-maintainer workflow names matched, zero missing, zero extra; #894 renames no workflow. No lab dispatch for drift.

### Live lanes and their next step

- **#894 (active, review lane):** read the review verdict on `1b7af5ae` on the next wake. If approved, chain the dynamic gate, then the quality gate, then merge through the owner-credential sweep with the head pinned, branch preserved, and #893 closed only at merge. If findings, route repair to the infrastructure lane; the pushed head re-arms the review.
- **#893:** closes only when #894 merges (`Fixes #893`).
- **#895 (owner canary):** do not merge, review, or dispatch; the Owner closes it unmerged after the checks.
- **#831:** owner-led; the live canary is now in flight.
- **#836 (closed):** capacity question decided by the Owner (stay free tier, accept the constraint); reopen only if wall deaths become persistent again with new evidence.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Owner-led observations (non-blocking):** `opencode.yml` line 97/inventory "R30-R39" drift, stale R26 prose in the audit script, R40 child-bash scanner wrapper blind spots, R40 OS/FILES-map seam. #894's prompt/docs cleanup absorbs the retired-model example items. Do not create a follow-up issue unprompted.

## Concurrency and wall coordination

- Overlapping sessions are possible across per-target concurrency groups; always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane. The closure fan-out is producing exactly this class right now.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). The Owner has decided to accept the constraint and stay on the free tier; wall deaths remain capacity, never a retry instruction. The bounded fresh-run recovery or the next schedule tick is the legal lane. A second consecutive wall+stall death of the same signature is a flap: route lab hardening with both run links.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a comment wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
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
3. **#895:** no action; owner-owned canary, do not merge.
4. **#831:** no action; owner-led.
5. **#836:** closed by Owner decision; reopen only on new persistent-wall evidence.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review verdict:** the only live gate; read it on the next wake and chain strictly in order.
2. **#895 canary:** the PR-thread trigger wake was cancelled with zero jobs; the Owner may re-run that leg. Owner-led, no lab action.
3. **Wall event 2026-12-11T20:18Z:** run `48867465814` died on the free-usage wall then the 600s stall watchdog; capacity evidence only, and the Owner's #836 decision now settles the policy.
4. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
5. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
6. **Duplicate event delivery:** closing nine threads at once produced nine maintainer wakes plus skipped/cancelled siblings; all self-healing. Do not cancel duplicates.
7. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
8. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
9. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
10. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
11. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
12. **Lab crash class (watch):** wall deaths are capacity (#754); the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
13. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur (12-09, 12-10, repeated 12-11 gaps); recorded as #836 evidence, now decided.
14. **Preview state:** production on `26581d8e2`; #894 preview staged by deployment `8483115344`; the 21:16:46Z staging refresh `8483377422` is the newest deployment.
15. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a9`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
16. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
17. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and the Owner has closed the capacity question.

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
3. Standby otherwise: re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action. Keep #831 owner-led and #70/#42 quiet. Never reopen, re-gate, re-merge, or delete the closed Maze Chase set, #821, #836, or any archived lane.
4. Verify this publish advances `maintainer/logs` past `54c4e609` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:19Z by run 48876686662`.
5. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, and wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. The #895 PR-thread-comment wake (`48877529454`) was cancelled with zero jobs; the Owner may re-run that leg of the canary. Owner-led; no action from this lab.
2. Does the Muse Ember switch (#894) reduce provider stalls enough to matter? The first post-merge Muse lanes are the canary; the capacity question itself is closed by the Owner decision on #836.
3. The Maze Chase revival path is reopening the closed issues if ever needed, not a fresh lab lane; no further work is authorized there now.
