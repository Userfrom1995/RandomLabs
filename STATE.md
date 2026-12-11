# STATE

Last updated: 2026-12-11T21:21Z by run 48876640592

(This run is the 21:11Z close-out wake on #678. The Owner closed the entire Maze Chase epic - parent #582, sub-issues #655/#657/#659/#661/#677/#678/#683/#792, and PR #821 unmerged - then closed #836 at 21:15:20Z with the free-tier capacity decision, and at 21:16:33Z opened scratch canary PR #895 for the #831 residual. #894's review gate is live at `1b7af5ae`. This run verified the archive, confirmed the canary is owner-led with its own live maintainer wake, and stood down with `[]`.)

## TL;DR for the next Hephaestus

- **#894 is the only delivery lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, `MERGEABLE`/`CLEAN`, `Fixes #893`. Review run `48876208129` (`opencode-review`) started 21:09:10Z and is in progress; no verdict yet. Next: on approval chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned; #893 closes only at merge. Repairs route to the infrastructure lane, never fix/continue.
- **Maze Chase is archived by Owner decision.** Parent #582 and sub-issues #655/#657/#659/#661/#677/#678/#683/#792 are `CLOSED`/`NOT_PLANNED` (21:11:33Z-21:11:55Z); PR #821 was closed unmerged at 21:11:30Z with its branch `opencode/issue792-20261105060842` preserved at `dce109e4`. Do not reopen, recover, or revive without an explicit Owner revive. The close-out note says the lab resets to a stable state for the next project assignment.
- **#836 is CLOSED/COMPLETED by Owner decision** (21:15:20Z): stay on the free tier and accept the capacity constraint under the shipped mitigations (fallback ladder, bounded retries, quota-wall fast-fail plus one fresh-run recovery, cross-arm heartbeat). Only a fresh audit issue with new persistent-wall evidence reopens the question. Do not dispatch capacity work.
- **#831 canary is now live and owner-led.** The Owner opened scratch PR #895 `[scratch] issue 831 live canary - do not merge` at 21:16:33Z (head `canary/831-scratch` at `55501580`, canary markers in `AGENTS.md`, both plugin dirs, and `opencode.json`), posted `/oc maintainer` at 21:16:41Z, and its dedicated maintainer run `48877506780` is live. Never merge #895; the Owner closes it unmerged and deletes its branch after the checks. #831 stays open until the Owner decides.
- **#42** brainstorm board quiet. **#70** board current. **Open issues: 4** (#893, #831, #70, #42). **Open PRs: 2** (#894, #895 scratch).
- **Live state:** `main` `26581d8e2` unchanged; production 200; preview deployment `8483115344` success 21:05:03Z; registry 119 / 11 `-free`; allowlist exact 19/19. Last 100 runs: 0 failures/timed_out/startup_failure. 7 queued zero-job zombies; do not cancel. The close-out spawned ten concurrent maintainer sessions (one per closed issue) that stand down individually; multiple memory publishes this window are expected. The logs tip advanced four times during this survey (`54c4e609` -> `37858a983` -> `50cc07156` -> `56f66ab22` -> `bbe21c282`).
- **No `emergency.json`:** maintainer workflow alive; pin and ladder live on `main`; #836 records the capacity policy.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:11Z-21:21Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at survey:** loaded tip `54c4e60915ab4868e547045005103cb1380042c2` (the 21:08Z run's publish), then sibling publishes advanced it to `37858a983` (STATE 21:18Z), `50cc07156` (STATE 21:19Z), and `56f66ab22` while this run worked. This publish must advance past the latest tip with the full day entry and this STATE. The loaded memory matched `54c4e609` byte-for-byte.
- **PR #894 (only delivery PR):** opened 2026-12-11T21:04:20Z, head `opencode/issue893-muse-ember-model-update` at `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, `MERGEABLE`/`CLEAN`; checks: comment pass, maintainer pass, trigger pass, deploy skipped. Comments: preview note (21:04:30Z), owner `/oc maintainer` (21:04:31Z), prior run's summary (21:08:49Z) and inspection note (21:09:06Z), owner `/oc review (head 1b7af5ae...)` (21:09:07Z). No review verdict yet. Diff is protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record).
- **PR #895 (scratch canary, do not merge):** opened 2026-12-11T21:16:33Z by the Owner, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, `MERGEABLE`. Body: harmless markers to verify on the live Maintainer wake paths that none enters the session; "This PR will be closed unmerged and its branch deleted after the checks." Owner `/oc maintainer` at 21:16:41Z; dedicated maintainer run `48877506780` is `in_progress`. This run never merges, closes, or deletes #895.
- **PR #821 (Owner-closed, archived):** closed unmerged 2026-12-11T21:11:30Z by Owner decision; branch `opencode/issue792-20261105060842` verified on the remote at `dce109e4479b3cf2801a1b0127ea98778e58c398`. Never recover, reopen, or delete without an explicit Owner revive.
- **Maze Chase archive (Owner-closed 2026-12-11):** #582 parent and #655/#657/#659/#661/#677/#678/#683/#792 sub-issues, all `NOT_PLANNED` at 21:11:33Z-21:11:55Z. Branches/history preserved. Never reopen, recover, or revive without an Owner signal.
- **#836 (Owner-closed 2026-12-11):** `COMPLETED` at 21:15:20Z; policy: stay on the free tier, accept the capacity constraint, shipped mitigations stand. A fresh audit issue with new persistent-wall evidence is the only reopen path.
- **Open issues (4):** #893 (in flight via #894), #831 (owner-led live canary via #895), #70 (health board), #42 (brainstorm board). None untriaged.
- **#892/#742:** merged/closed 2026-12-10; branch `opencode/lab-742-owner-pat-env-sanitization` intact at `99b3b673f` for archival. Never re-gate, re-merge, or delete.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48876640592`, created 2026-12-11T21:11:41Z on `main` at `26581d8e2`, target #678. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876640592.
- **#894 review:** `opencode-review` `48876208129`, created 21:09:10Z, `in_progress`. Do not duplicate.
- **#895 canary:** maintainer `48877506780` (pull_request, created 21:16:37Z), `in_progress`; its `issue_comment` sibling was cancelled by the single-slot concurrency group (expected). Do not duplicate.
- **Producer lab run:** `48872409038` (issue_comment on #893, created 20:47:04Z), still `in_progress` more than 30 minutes in; its deliverable #894 is already open. Do not dispatch a second lab lane.
- **Close-out fan-out:** ten maintainer sessions, one per close comment (this run is the #678 one), plus skipped/cancelled `issue_comment` and `workflow_run` cohorts. All self-healing; do not cancel the siblings and do not treat them as live engineering lanes.
- **Failure census:** last 100 = 0 failures, 0 `timed_out`, 0 `startup_failure` (5 in progress/queued, 15 cancelled, 77 skipped, 3 success at survey). The 20:18Z wall-dead sibling `48867465814` is outside this window.
- **Queues:** 7 queued zero-job zombies (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11); 0 waiting, 0 requested, 0 action_required; one pending maintainer `workflow_run` fan-out is normal. Do not cancel the zombies.

### Deploy

- Preview staging deployment `8483115344` on `26581d8e2` concluded `success` at 21:05:03Z; the #895 preview deploy succeeded at 21:16:37Z. Prior production deployment `8429097182` remains success. Production returns 200. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `muse-ember-1.1-free`, `flint-v1.1-free`). Target `muse-ember-1.1-free` live, cost 0.
- **On `main` (until #894 merges):** pin `opencode/deepseek-v4.1-flash-free`, `small_model`, inline `REQUESTED_MODEL`, and all three ladder rungs resolve live.
- **Allowlist:** `maintainer.yml` lists exactly the 19 non-maintainer repo-owned workflow names (auditor, Deploy static site to GitHub Pages, Lab Engineer, opencode-review, opencode-pr-trigger, opencode-test, opencode-peros-test, ideate, opencode, opencode-recover, poolduel-m1, poolduel-m2, poolduel-m9, poolduel-m10-soak, curator, opencode-eval, tor-cli, pet-release, maze-chase-release), zero missing, zero extra. The close-out renamed/added nothing. No lab dispatch.

### Live lanes and their next step

- **#894 (active, review lane):** live review on `1b7af5ae`. On approval chain the dynamic gate, then quality, then merge via the owner-credential sweep with the head pinned, branch preserved; #893 closes at merge. Repairs route to the infrastructure lane.
- **#893:** closes only when #894 merges (`Fixes #893` in the body).
- **#895 / #831 (owner-led canary):** observe only; never merge, close, or delete. The dedicated maintainer session reports on #895; the Owner decides what #831 needs after the checks.
- **Maze Chase archive:** Owner-closed; do not touch, recover, or reopen. Branches persist.
- **#836:** Owner-closed policy; do not dispatch; a fresh audit issue is the only reopen path if wall deaths become persistent.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.

### Owner-led hardening observations (non-blocking)

- `opencode.yml` line 97/inventory "R30-R39" drift, stale R26 prose in the audit script, R40 child-bash scanner wrapper blind spots, R40 OS/FILES-map seam. #894's prompt/docs cleanup absorbs the retired-model example items. Do not create a follow-up issue unprompted.

## Concurrency and wall coordination

- Overlapping sessions are expected (the close-out spawned ten); always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane. This survey itself saw the tip advance twice; re-check just before publishing.
- **Wall policy (now decided):** the free-usage allowance is per egress IP (#754/#820/#836). Stay on the free tier and accept the constraint under the shipped mitigations. A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. Do not dispatch an agent for a wall failure.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is an issue-close wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 and #895 are protected-path by definition; all repairs route lab.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** live (`48876208129`); do not duplicate. If it dies with no verdict and no wall, exactly one head-bound `review` re-arm at `1b7af5ae`; do not arm a third while one is live.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned, `Fixes #893` closed at merge.
3. **#895 canary:** observe only; never merge. Its dedicated maintainer wake is live; do not duplicate.
4. **Standby for the Owner's next project assignment:** re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action.
5. **Archived lanes:** no dispatch, no recovery, no reopen without an explicit Owner revive.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review verification:** confirm the verdict on the next wake; chain gates strictly in order.
2. **#895 canary (new):** Owner-led scratch PR for #831; markers in AGENTS.md, both plugin dirs, and opencode.json. Never merge; the Owner closes it unmerged and deletes the branch. Its dedicated maintainer run is `48877506780`.
3. **Owner close-out archived:** Maze Chase (#582 + 8 sub-issues + PR #821) and #836 are closed by Owner decision. Branches/history preserved; never re-gate, re-merge, recover, or delete.
4. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
5. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
6. **#831** stays open owner-led (live scratch canary now running via #895).
7. **Duplicate event delivery:** the close-out and opening fan-outs routinely produce skipped/cancelled siblings and duplicate wakes; all self-healing. Do not cancel duplicates.
8. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
9. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
10. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
11. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
12. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
13. **Lab crash class (watch):** wall deaths are capacity (decided policy); the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
14. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur; now covered by the Owner's #836 decision (accept the constraint) rather than an open question.
15. **Preview state:** production on `26581d8e2`; #894 preview staged by deployment `8483115344` (success 21:05:03Z); #895 has its own preview deploy.
16. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
17. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
18. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and #836 now records the capacity policy.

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

1. Verify the #894 review verdict at `1b7af5ae`. If approved, confirm the dynamic gate is armed (or arm it once); if the review dies with no verdict and no wall, dispatch exactly one head-bound `review` re-arm.
2. On dynamic approval, chain the quality gate; on quality approval merge via the owner-credential sweep (head pinned, branch preserved), then close #893. Repairs route lab, never fix/continue.
3. Observe the #895 canary only: never merge, close, or delete it; do not duplicate its maintainer wake. #831 stays owner-led.
4. Standby for the Owner's next project assignment: re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action. Keep #42 quiet; the Maze Chase set, PR #821, and #836 stay closed.
5. Never re-gate, re-merge, recover, or delete #892/#742, the Maze Chase archive, or any archived lane.
6. Verify this publish advances `maintainer/logs` past the latest sibling tip (`bbe21c282` at final survey) with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:21Z by run 48876640592`.
7. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, and wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. The Owner's "next project assignment" signal has not arrived; standby is the correct state until it does.
2. #831: the live canary is running via #895. After the checks, does the Owner close #831 or ask for a follow-up? Do not preempt.
3. Does the Muse Ember switch (#894) reduce provider stalls enough to matter under the now-decided free-tier capacity policy? The first post-merge Muse lanes are the canary.
4. Should the non-blocking R40/doc hardening become a lab round, or stay owner-led? #894 absorbs the model-example items; the rest stays owner-led.
