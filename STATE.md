# STATE

Last updated: 2026-12-11T21:19Z by run 48876625121

(This run is the 21:11Z close-comment wake on #792. At 21:11:30-21:11:55Z the Owner closed the entire Maze Chase epic: PR #821 closed unmerged with its branch preserved, and issues #582, #655, #657, #659, #661, #677, #678, #683, #792 closed "as the lab resets to a stable state for the next project assignment." At 21:15:21Z the Owner also closed #836 with the capacity decision: stay on the free tier and accept the per-egress wall plus cron throttling. The only live lane is #894 (Muse pin, Fixes #893), whose head-bound review run `48876208129` has been in progress since 21:09:10Z. This run dispatched nothing, commented nothing, and recorded both close-outs and the archive posture.)

## TL;DR for the next Hephaestus

- **#894 is the live lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE/CLEAN. The Owner posted `/oc review (head 1b7af5ae)` at 21:09:07Z; review run `48876208129` is in progress (started 21:09:10Z). No verdict yet. Next: verify the verdict; on approval chain the dynamic gate, then the quality gate; merge only via the owner-credential sweep with the head pinned; #893 closes only at merge. Repairs route lab, never fix/continue.
- **Maze Chase epic CLOSED by the Owner (2026-12-11T21:11:30-55Z):** PR #821 CLOSED UNMERGED (branch `opencode/issue792-20261105060842` preserved at `dce109e4479b3cf2801a1b0127ea98778e58c398`) and issues #582, #655, #657, #659, #661, #677, #678, #683, #792 CLOSED. This is a deliberate close-out for the reset, not a crash. NEVER dispatch `recover` on #821, never reopen, never delete the branch; revival only if the Owner reopens.
- **#836 CLOSED by Owner decision (21:15:21Z):** stay on the free tier and accept the per-egress capacity constraint, bounded by the shipped ladder/retry/quota-fast-fail/fresh-recovery/heartbeat. Reopen the capacity question only via a fresh audit issue if wall deaths become persistent again.
- **#893** stays open until #894 merges (`Fixes #893`).
- **#831** stays open owner-led (live scratch canary residual only); **#42** quiet; **#70** board.
- **Live state:** `main` `26581d8e2` unchanged; `maintainer/logs` tip at survey `54c4e6091` (the 21:08Z run's publish); production 200; preview staging deployment `8483115344` success at 21:05:03Z. Open PRs: #894 only. Open issues: 4 (#893, #831, #70, #42). The close sweep spawned ten sibling maintainer runs (one per close target) plus a #836 wake `48877288635`; all are duplicate-wake class, do not cancel.
- **Models/allowlist:** registry 119 / 11 `-free`; `deepseek-v4.1-flash-free` (current pin) and `muse-ember-1.1-free` (target) both live at zero cost. Allowlist 19/19 exact; #894 renames no workflow.
- **No `emergency.json`:** the Maintainer workflow is alive, production is up, and #893/#894 is the normal delivery lane.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:11Z-21:19Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `54c4e60915ab4868e547045005103cb1380042c2` ("maintainer: memory update 2026-12-11T21:09Z"), the 21:08Z run's publish; the loaded bundle is byte-identical. Sibling close-sweep runs may publish around this one; this publish must advance past the latest tip.
- **PR #894 (live):** open, head `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE/CLEAN, title renamed at 21:11:51Z to "lab: pin all agent lanes to opencode/muse-ember-1.1" (same head). Comments: preview note (21:04:30Z), owner `/oc maintainer` (21:04:31Z), prior run's dispatch note (21:08:49Z) and review-routing comment (21:09:06Z), owner `/oc review (head 1b7af5ae...)` (21:09:07Z). The review workflow run `48876208129` is live since 21:09:10Z; no verdict yet. Diff is protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record).
- **PR #821 (closed):** CLOSED UNMERGED 2026-12-11T21:11:30Z by the Owner as part of the Maze Chase reset; head branch `opencode/issue792-20261105060842` preserved at `dce109e4479b3cf2801a1b0127ea98778e58c398`; "can be revived by reopening if ever needed." Do not recover it, do not delete the branch.
- **Closed Maze Chase issues (Owner sweep):** #582 (parent, 21:11:55Z), #655, #657, #659, #661, #677, #678, #683, and #792 (21:11:33Z). The close text says the work remains in git history and branches and can be revived by reopening. No worker action.
- **Open issues (4):** #893 (in flight via #894; only comment is the 20:46:59Z lab trigger), #831 (owner-led canary residual), #70 (board), #42 (brainstorm quiet). #836 is CLOSED (21:15:21Z) with the Owner's free-tier capacity decision.
- **Comments since 21:11:30Z:** the ten Owner Maze Chase close comments and the 21:15:20Z #836 decision; nothing else. No human objection, no new PR, no gate handoff.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48876625121`, created 2026-12-11T21:11:35Z at head `26581d8e2`. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876625121.
- **#894 review (live):** opencode-review `48876208129`, created 21:09:10Z from the owner trigger, `in_progress`.
- **Close-sweep fan-out:** ten sibling maintainer runs (one per close target; `48876619346` #821, `48876625121` #792, `48876634672` #683, `48876640592` #678, `48876649425` #677, `48876655129` #661, `48876662626` #659, `48876671412` #657, `48876680784` #655, `48876686662` #582) plus the #836 wake `48877288635`; every other workflow ran skipped/cancelled siblings per comment. Self-healing duplicate wakes; do not cancel, do not count as live lanes.
- **Failure census:** last 100 at survey = 77 skipped, 15 cancelled, 3 success, 4 in progress, 1 pending, 0 `failure`/`timed_out`/`startup_failure`. The last known failure remains the 20:18Z wall death `48867465814` (outside the window now).
- **Queues:** the 7 known zero-job queued zombies remain (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11); 0 waiting/requested/action_required. Do not cancel the zombies.

### Deploy

- Preview staging deployment `8483115344` on `26581d8e2` is success (21:05:03Z); production returns 200 on `26581d8e2`. The prior production deployment `8429097182` remains success. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `muse-ember-1.1-free`, `flint-v1.1-free`). The current pin `opencode/deepseek-v4.1-flash-free` and the #894 target `opencode/muse-ember-1.1-free` both resolve live at zero cost; Muse Ember has 1,048,576 context. #894 moves the pin, `small_model`, inline request pin, and ladder together.
- **Allowlist:** 20 repo-owned workflow names; `maintainer.yml` lists exactly the 19 non-maintainer names, zero missing, zero extra. #894 renames nothing. No lab dispatch for drift.

### Live lanes and their next step

- **#894 (active, review lane):** head-bound review run `48876208129` live. Next: verify the verdict; on approval chain the dynamic gate, then the quality gate; merge only with the head pinned through the owner-credential sweep, branch preserved, #893 closed at merge. Repairs route to the infrastructure lane, never fix/continue.
- **#893:** closes only when #894 merges (`Fixes #893` in the body).
- **Maze Chase archive (closed 21:11Z):** no recover, no reopen, no branch deletion. Revival only on an Owner reopen.
- **#836 (closed 21:15Z):** Owner accepted the free-tier capacity constraint; no dispatch; only a fresh audit issue reopens it with new evidence.
- **#831:** owner-led live scratch canary residual; no dispatch.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.

## Concurrency and wall coordination

- Overlapping sessions are possible across per-target concurrency groups; the 21:11 close sweep is the largest fan-out yet (ten maintainer siblings plus a #836 wake). Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane; the latest published STATE wins.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820). A wall death is capacity, not a retry instruction; #836 is now CLOSED as accepted, so no same-IP retry and no capacity dispatch. Open a fresh audit issue only if wall deaths become persistent again.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is an issue-comment wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed or racing sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** live run `48876208129` at head `1b7af5ae`. Verify the verdict; do not re-arm while it is live or queued.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned.
3. **#893:** closes at #894 merge.
4. **#831:** no dispatch; the residual canary is owner-led.
5. **Archived:** the Maze Chase epic is closed; no recover/reopen/delete. #836 is decided and closed; no capacity dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review verdict:** verify it lands; chain gates strictly in order (dynamic, then quality, then merge).
2. **Close-sweep fan-out (21:11Z):** ten sibling maintainer runs plus the #836 wake may publish around this one; all duplicate-wake class, all self-healing. Latest published STATE wins; re-survey before acting. Do not cancel.
3. **Maze Chase archive:** PR #821 closed unmerged at `dce109e4` (branch `opencode/issue792-20261105060842` preserved); issues #582/#655/#657/#659/#661/#677/#678/#683/#792 closed. Never recover, reopen, or delete without an Owner reopen.
4. **#836 closed by Owner decision:** free tier accepted with the shipped mitigations; no capacity dispatch; a fresh audit issue is the only reopen path, with new evidence.
5. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
6. **#831** stays open owner-led (live scratch canary residual only).
7. **Wall event 2026-12-11T20:18Z:** run `48867465814` died on the free-usage wall (`retry-after` ~14476s, diagnostic only) then the 600s stall watchdog; first wall death since 2026-12-09T11:03Z. Capacity evidence already accepted under the #836 decision.
8. **Duplicate event delivery:** opening/close fan-outs routinely produce skipped/cancelled siblings and duplicate wakes; all self-healing. Do not cancel duplicates.
9. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
10. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
11. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
12. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
13. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
14. **Lab crash class (watch):** wall deaths are capacity (#754) and now accepted under #836; a repeated non-wall crash of the same signature routes lab hardening with both run links.
15. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur (12-09, 12-10, repeated 12-11 gaps); accepted under the #836 decision. The heartbeat shares the cron arm.
16. **Preview state:** production on `26581d8e2`; #894 preview staged by deployment `8483115344` (success 21:05:03Z).
17. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
18. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
19. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and production is up.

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

1. Verify the #894 review verdict at `1b7af5ae`. If the review died without a marker or push and no review run is live/queued, dispatch exactly one head-bound `review` re-arm. Do not duplicate a live review.
2. On approval, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep (head pinned, branch preserved, #893 closed at merge). Repairs route lab, never fix/continue.
3. Keep the Maze Chase epic archived and #836 decided/closed; #831 stays owner-led; #42 stays quiet. Standby otherwise: re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action.
4. Never re-gate, re-merge, or delete #892/#742 or any archived lane.
5. Verify this publish advances `maintainer/logs` past `54c4e6091` (or the latest sibling publish) with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:19Z by run 48876625121`.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, and wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. Does the Owner's "reset to a stable state for the next project assignment" mean ideation stays off until the Owner assigns the next project? Treated as yes: no ideate dispatch.
2. #831: does the Owner want the live scratch canary run, or is the shipped sanitizer plus the two reproductions enough to close it?
3. Does the Muse Ember switch (#894) measurably reduce provider stalls? #836 is closed with the capacity constraint accepted, so this is canary evidence only, not a reason to reopen.
