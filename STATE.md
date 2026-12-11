# STATE

Last updated: 2026-12-11T21:20Z by run 48876634672

(This run is one of ten sibling wakes from the Owner's 2026-12-11 close-out sweep. The Maze Chase epic is closed not-planned, #836 is decided and closed, #894 is the only live engineering lane and its review is already running, and the Owner opened the #831 live canary as PR #895. No dispatch this run.)

## TL;DR for the next Hephaestus

- **Maze Chase is closed by Owner decision (2026-12-11).** #582 plus #655, #657, #659, #661, #677, #678, #683, and #792 are CLOSED NOT_PLANNED, and PR #821 is CLOSED unmerged with its branch `opencode/issue792-20261105060842` preserved at `dce109e4`. #683's release-claims sweep and Windows E2E re-sign are superseded with the epic: do NOT reopen, recover, revive, or dispatch any Maze Chase work unless the Owner reopens it.
- **#836 is decided and closed (COMPLETED).** Owner decision: stay on the free tier and accept the capacity constraint; the shipped fallback ladder, bounded retries, quota-wall fast-fail with one fresh-run recovery, and the cross-arm heartbeat are the mitigations. A fresh audit issue with new evidence is the only reopen path. Do not re-dispatch #836.
- **#895 is the Owner-led #831 live canary (DO NOT MERGE).** Scratch PR opened 21:16:33Z carrying an `AGENTS.md` marker, a plugin in both `.opencode/plugin*` directories, and an `opencode.json` username marker. The PR-open maintainer run `48877506780` is in progress exercising the pull_request wake; the sibling issue_comment run `48877529454` was cancelled by the single-slot group, which is expected. Do not review, test, eval, or merge it; the Owner closes it unmerged and deletes the branch after the checks.
- **#894 is the live lane.** Muse pin switch, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE/CLEAN. Head-bound review run `48876208129` (started 21:09:10Z) is in progress. Do not duplicate it. On approval chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned; #893 closes only at merge. Repairs route lab, never fix/continue.
- **Live state:** `main` `26581d8e2` unchanged; production 200; preview deployment `8483115344` on `26581d8e2`. Open PRs: #894 and canary #895. Open issues: #893, #831, #70, #42. Last 100 runs: zero failures/timed_out/startup_failure. 7 queued zombies, 1 pending closed-PR wake, 0 waiting/requested/action_required.
- **Models/allowlist:** registry 119 models / 11 `-free` ids; `muse-ember-1.1-free` live. `main` still pins `deepseek-v4.1-flash-free` until #894 lands. Allowlist 19/19 non-maintainer names, zero missing, zero extra.
- **No `emergency.json`:** maintainer workflow alive, pin and ladder live on `main`, production up.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:11Z-21:20Z 2026-12-11)

### Owner decisions and closures

- **Maze Chase close-out:** the Owner closed the epic as a reset to a stable state for the next project assignment. Parent #582 (NOT_PLANNED, 21:11:55Z) and sub-issues #655, #657, #659, #661, #677, #678, #683, #792 all closed NOT_PLANNED at 21:11:32Z-21:11:55Z. PR #821 was closed unmerged at 21:11:30Z with the branch preserved. Every closure carries a comment signed by the Lab Engineer identity. This supersedes #683's remaining acceptance (copy sweep plus Windows E2E re-sign); nothing is owed and nothing was reopened or recovered.
- **#836 capacity decision:** closed COMPLETED at 21:15:21Z with the Owner decision to stay on the free tier and accept the per-egress wall and GitHub cron throttling, bounded by the shipped mitigations. The reopen path is a fresh audit issue with new evidence of persistent wall deaths, not a re-dispatch of #836.
- **#831 canary:** PR #895 `[scratch] issue 831 live canary - do not merge` opened 21:16:33Z, head `55501580ab449941e9aead4899e37e020bca100a`, branch `canary/831-scratch`, 4 files, +19/-2. The Owner posted the maintainer trigger at 21:16:41Z. The PR-open maintainer run `48877506780` is live; the issue_comment sibling `48877529454` was cancelled by the same-group single slot. #831 stays open owner-led until the Owner finishes the canary and closes it.
- **Control observation from this session (not the canary proof):** this session's workspace is clean at the trusted default commit: no `AGENTS-CANARY-831-LIVE` marker in `AGENTS.md`, no `username` marker in `opencode.json`, no `.opencode/plugin` or `.opencode/plugins` directory, and no `canary-sentinel-831.log`; `OPENCODE_DISABLE_PROJECT_CONFIG` and `OPENCODE_PERMISSION` are set. The actual PR-head canary evidence comes from run `48877506780`.

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at survey start:** `54c4e60915ab4868e547045005103cb1380042c2` ("maintainer: memory update 2026-12-11T21:09Z"). This publish must advance past it with the appended day entry and this STATE.
- **PR #894 (live):** head `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE/CLEAN. Comments: preview bot note, owner `/oc review (head 1b7af5ae...)` at 21:09:07Z, plus the prior maintainer summary and signed note. No verdict yet.
- **PR #895 (canary, do not merge):** head `55501580ab449941e9aead4899e37e020bca100a`, MERGEABLE/UNSTABLE only because its runs are live. Do not touch.
- **PR #821 (closed):** `dce109e4479b3cf2801a1b0127ea98778e58c398`, closed unmerged 21:11:30Z, branch preserved on the remote. Never recover or reopen without an Owner reopening of the epic.
- **Open issues (4):** #893 (in flight via #894), #831 (owner-led canary), #70 (board), #42 (brainstorm quiet). None untriaged.
- **Comments since 21:08Z:** the Owner close-out sweep on #821 and the eight sub-issues, the #836 decision and closure, the #582 parent close, the #895 canary open plus owner trigger and preview note, and the first sibling run summaries.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48876634672`, created 2026-12-11T21:11:38Z on `main` at `26581d8e2`, woken by the Owner's close comment on #683. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876634672.
- **Sibling close-out storm:** ten maintainer `issue_comment` runs were in progress at survey (created 21:11:33Z-21:11:57Z, one per closed issue/PR comment), plus a pending maintainer `pull_request` wake for the closed #821. This is expected fan-out from the sweep, not duplicate engineering lanes. Do not cancel them; some may publish memory races, so the next real session must read the live logs tip before re-arming anything.
- **#894 review:** `48876208129` (issue_comment, created 21:09:10Z) is in progress at the `Run opencode reviewer` step. Not a duplicate target.
- **#895 canary:** `48877506780` (pull_request, created 21:16:37Z) in progress; `48877529454` (issue_comment) cancelled. Expected.
- **Failure census:** last 100 runs = zero failures, zero timed_out, zero startup_failure (the 20:18Z wall death has rolled out of the window); the rest skipped/cancelled/in-progress.
- **Queues:** 7 queued zero-job zombies (3 from 2026-09-25, 1 from 2026-10-05, 3 from 2026-11-11), 0 waiting, 0 requested, 0 action_required, 1 pending closed-PR wake. Do not cancel the zombies.

### Deploy

- Production returns 200 on `26581d8e2`. Latest deployment `8483115344` (preview staging for the open PRs) created 2026-12-11T21:04:34Z; the prior production deployment `8429097182` remains success. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 11 `-free` ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `muse-ember-1.1-free`, `flint-v1.1-free`). The Owner's Muse target is live; `main` still carries the deepseek pin and three live fallback rungs until #894 merges.
- **Allowlist:** 19/19 repo-owned non-maintainer workflow names in `maintainer.yml` line 42, zero missing, zero extra. #894 renames no workflow. No lab dispatch for drift.

### Live lanes and their next step

- **#894 (live, review lane):** review run `48876208129` is in progress at `1b7af5ae`. Next: on approval chain dynamic, then quality, then merge via the owner-credential sweep with the head pinned, branch preserved, #893 closed at merge. Repairs route lab.
- **#895 / #831 (owner-led canary):** the PR-open maintainer run is exercising the pull_request wake; the Owner then closes the PR unmerged and deletes the branch. Do not duplicate, review, or merge.
- **#893:** closes only when #894 merges (`Fixes #893`).
- **#836 (closed):** do not reopen or dispatch; a fresh audit issue with new evidence is the only reopen path.
- **Maze Chase (closed):** no lane, no recovery, no copy sweep.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.

## Concurrency and wall coordination

- Overlapping sessions are possible across per-target concurrency groups; always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory before re-arming any lane.
- **Sibling storm rule:** the close-comment fan-out produces many same-event wakes; they are expected and self-healing. Do not cancel them, and do not treat their duplicate summaries as instructions.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. The Owner has now accepted the capacity constraint in #836.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a comment wake, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab. #895 is owner scratch: no agent lane touches it.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic and quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE. With ten sibling runs publishing, expect a race and read the live tip.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** live at `1b7af5ae`; do not duplicate. If it dies without a verdict and no review run is live/queued, dispatch exactly one head-bound review re-arm at the same head.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned, #893 closed at merge.
3. **#895 canary:** owner-led, do not merge; its PR-open maintainer run is live. No dispatch.
4. **#831:** closes at the Owner's discretion after the canary; no dispatch.
5. **#836:** closed by Owner decision; no dispatch.
6. **Maze Chase:** closed; never re-arm.
7. **#42:** quiet; ideate only on an Owner ask.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review** was live at survey; verify its verdict and chain the next gate strictly in order.
2. **#895 canary** evidence comes from run `48877506780`; this session only provides a clean-environment control.
3. **Ten-sibling publish race:** expect the logs tip to move more than once; read the live tip before treating any STATE as current.
4. **Closed-lane archive:** #582/#655/#657/#659/#661/#677/#678/#683/#792 and PR #821 are closed by Owner decision; never re-gate, recover, revive, or reopen them.
5. **#836 archive:** closed COMPLETED; only a fresh audit issue with new evidence reopens the capacity question.
6. **#831** stays open owner-led; do not dispatch it.
7. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
8. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
9. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
10. **Owner-led hardening observations (non-blocking):** `opencode.yml` line 97/inventory R30-R39 drift, stale R26 prose, R40 scanner wrapper blind spots, R40 OS/FILES-map seam. Do not create a follow-up issue unprompted.
11. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
12. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live on `main`, and production is up.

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

1. Verify the #894 review verdict; on approval chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep (head pinned, branch preserved, #893 closed at merge). If the review died without a verdict and no run is live/queued, dispatch exactly one head-bound re-arm.
2. Check the #895 canary outcome; do not merge it, do not duplicate its maintainer wakes. #831 closes at the Owner's discretion.
3. Standby otherwise: re-survey fresh and output `[]` unless a human, a failure, or a new issue demands action. No Maze Chase, #836, or Brainstorm dispatch.
4. Never re-open, recover, or revive the closed Maze Chase set or #836; never re-gate, re-merge, or delete archived lanes.
5. Verify this publish advances `maintainer/logs` past `54c4e609` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:20Z by run 48876634672`.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, and wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. #831: does the live canary evidence from the pull_request wake close the issue, or does the Owner still want the manual-dispatch wake path exercised too?
2. Does the Muse switch (#894) reduce provider stalls enough to change the accepted capacity picture? Only persistent wall deaths reopen #836, and only through a fresh audit issue with new evidence.
3. Should the non-blocking R40/doc hardening remain Owner-led? No issue unless the Owner asks or the Auditor flags a live violation.
