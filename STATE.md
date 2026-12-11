# STATE

Last updated: 2026-12-11T21:28Z by run 48878554965

(This run is the 21:22Z duplicate wake on #896. A sibling session, the 21:11Z #661 close-out wake `48876655129`, had already closed #896 as a duplicate of #894 at 21:23:55Z. This session verified the close, confirmed #894's head-bound review is still the only live gate, and stood down: `[]` decisions, no comment, no dispatch, no merge.)

## TL;DR for the next Hephaestus

- **#894 is the only live gate lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, `MERGEABLE`/`CLEAN`, `Fixes #893`. Review run `48876208129` job has been `in_progress` since 21:09:13Z; no verdict yet. Next: on approval chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with the head pinned; #893 closes only at merge. Repairs route `lab`, never `fix`/`continue`.
- **#896 is CLOSED as a duplicate** (21:23:55Z, sibling run `48876655129`), branch `opencode/lab-893-muse-ember-pins` preserved at `6b2ffe7f5`. It carried the same pin change but lacked #894's R17/R22 fixture fix. Do not reopen. Its stale review runs (`48878285876` in progress, `48878555157` pending) target the closed PR and stand down on their live-state re-read.
- **#895 is the Owner's live #831 canary.** "[scratch] issue 831 live canary - do not merge", head `canary/831-scratch` at `55501580`, maintainer wake `48877506780` still live. Never merge, review, dispatch, or close it.
- **#893** stays open until #894 merges. **#831** remains owner-led. **#836** is CLOSED by Owner decision (free-tier capacity constraint accepted). **#70** and **#42** are boards; #42 stays quiet (no ideation unless the Owner asks).
- **Live state:** `main` `26581d8e2` unchanged; production 200; open PRs #894 + #895 only; open issues #893, #831, #70, #42; allowlist 19/19 exact; registry 119 models / 11 `-free`; last 100 runs zero failures/timed_out/startup_failure; 7 known zero-job queued zombies.
- **No `emergency.json`:** maintainer workflow alive, production 200, capacity question Owner-settled.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:22Z-21:29Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at fetch:** `c6cb48a43` ("maintainer: memory update 2026-12-11T21:26Z", sibling publish). The loaded bundle predates the sibling's `21:11 - 21:25Z` entry; this publish must advance past the fresh tip; the hardcoded step isolates the delta against the loaded baseline and recomposes on the fresh tip.
- **PR #894 (active lane):** OPEN, head `1b7af5ae638345091b5d2a383d0569192ff08697` on `opencode/issue893-muse-ember-model-update`, `MERGEABLE`/`CLEAN`, updated 21:11:51Z. Comments end at the Owner's `/oc review (head 1b7af5ae...)` at 21:09:07Z; no verdict. Review job started 21:09:13Z and is still `in_progress`. Diff is protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record).
- **PR #896 (duplicate, CLOSED):** auto-created by the 20:47Z lab run's post-agent push at 21:21:03Z, head `opencode/lab-893-muse-ember-pins` at `6b2ffe7f5`, one commit, same pin change but without #894's R17/R22 fixture fix. Sibling run `48876655129` closed it at 21:23:55Z with a signed bot comment; branch preserved. Its `/oc review` at 21:21:04Z and the `/oc maintainer` cohort at 21:22:39Z left two review runs on the closed PR (`48878285876` in progress, `48878555157` pending); they re-read live state and stand down. Do not reopen, re-arm, or cancel.
- **PR #895 (Owner scratch canary):** OPEN, "[scratch] issue 831 live canary - do not merge", head canary/831-scratch at `55501580`, updated 21:16:42Z. Owner-led; its maintainer wake `48877506780` remains `in_progress`. Never merge, review, dispatch, or clean it up.
- **PR #821 / Maze Chase archive (Owner-closed 21:11Z):** PR #821 CLOSED unmerged (branch `opencode/issue792-20261105060842` at `dce109e4`); #582 parent and #655/#657/#659/#661/#677/#678/#683/#792 sub-issues CLOSED as `NOT_PLANNED` with the signed close-out note. Branches preserved. Revive only by explicit Owner reopening.
- **#836:** CLOSED/COMPLETED 21:15:21Z by Owner decision: stay on the free tier, accept the per-egress wall plus cron throttling under the shipped mitigations. Only a fresh audit issue with new persistent-wall evidence reopens it.
- **Open issues (4):** #893 (in flight via #894), #831 (owner-led canary exercised by #895), #70 (health board), #42 (brainstorm board). None untriaged.
- **#892/#742:** merged/closed 2026-12-10; branch `opencode/lab-742-owner-pat-env-sanitization` intact at `99b3b673f` for archival. Never re-gate, re-merge, or delete.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48878554965`, created 2026-12-11T21:22:39Z by the Owner's 21:22:35Z `/oc maintainer` on #896; trusted default `main` `26581d8e2`. Workspace HEAD is the duplicate PR head `6b2ffe7f5` (CLI bootstrap PR-head checkout); project config/instructions stay disabled per #831 and only `.maintainer/` was written. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48878554965.
- **#894 review:** `opencode-review` `48876208129`, created 21:09:10Z, job `in_progress` since 21:09:13Z. Do not duplicate.
- **#896 stale reviews:** `48878285876` in progress, `48878555157` pending, both on the CLOSED duplicate; expected to skip. Do not re-arm.
- **#895 canary wake:** maintainer `pull_request` `48877506780`, created 21:16:37Z, in progress. Owner-led; do not duplicate or interfere.
- **Close-out sibling still running:** maintainer `48876671412`, created 21:11:52Z. Expected; do not cancel.
- **Failure census:** last 100 = 0 failures, 0 `timed_out`, 0 `startup_failure`; 75 skipped, 12 cancelled, 8 success, 5 in progress/pending at survey.
- **Queues:** 7 known zero-job queued zombies (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11); 0 waiting, 0 action_required. Do not cancel the zombies.
- **Deploy:** production `https://userfrom1995.github.io/RandomLabs/` returns 200; the 21:16:46Z Pages deployment `8483377422` is the newest; #894 preview staging `8483115344` remains success. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models / 11 `-free` ids; `muse-ember-1.1-free` live at cost 0 with `max` effort and 1,048,576 context. On `main` the old pin (`opencode/deepseek-v4.1-flash-free`), `small_model`, inline `REQUESTED_MODEL`, and the three existing ladder rungs still resolve until #894 merges.
- **Allowlist:** 19 listed names vs 19 repo-owned live workflow names, zero missing, zero extra (GitHub-managed `Dependabot Updates`, `Dependency Graph`, `pages-build-deployment` excluded). No workflow was added or renamed. No lab dispatch.

### Live lanes and their next step

- **#894 (active, review lane):** verdict on `1b7af5ae`. On approval the review lane posts `/oc test`; on tester approval the Maintainer wake dispatches the quality gate; merge only with both gates head-fresh through the owner-credential sweep, head pinned, branch preserved, #893 closed at merge. Repairs route `lab`.
- **#893:** closes only when #894 merges (`Fixes #893`).
- **#896 (closed duplicate):** no action; branch preserved; stale reviews stand down.
- **#895 (Owner canary):** no action ever; never merge, review, dispatch, or close.
- **#831 (owner-led):** the live canary runs through #895; leave the residual to the Owner. No dispatch.
- **#836 (closed):** capacity constraint accepted; no dispatch. A fresh audit issue with new evidence is the only reopen path.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Next project:** the Owner reset the lab ready for the next assignment but has not opened an issue; standby, never invent one.

## Concurrency and wall coordination

- Overlapping sessions are expected right now: the Owner reset spawned one Maintainer wake per closed issue, all self-healing. Do not cancel siblings; racing memory publishes are expected.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. #836 is closed with the constraint accepted; only persistent wall deaths with new evidence justify a fresh audit issue.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a duplicate wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab. #895 is scratch and owner-led.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge. Never merge #895.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review verdict:** review `48876208129` is live; do not duplicate. If it dies without a verdict or push, one fresh re-arm at `1b7af5ae` after confirming no live/queued lane and no wall.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned. Close #893 at merge.
3. **#896:** closed duplicate; no action, no reopen, no re-arm.
4. **#895:** no action; Owner closes it unmerged after the canary checks.
5. **#831:** owner-led; no dispatch.
6. **#836:** closed; no dispatch.
7. **#42:** standby; no ideation.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review watch:** verify the verdict on the next wake; chain gates strictly in order; if the head moves past `1b7af5ae`, treat the verdict as stale.
2. **#896 archived:** closed duplicate at 21:23:55Z, branch preserved at `6b2ffe7f5`; stale review runs skip on the closed state. Never reopen.
3. **#895 canary watch:** Owner-led; it may spawn Maintainer canary runs and preview deployments. Do not merge, review, dispatch, or close it.
4. **Owner reset complete:** Maze Chase parent #582, sub-issues #655/#657/#659/#661/#677/#678/#683/#792, and PR #821 all CLOSED. Branches remain on the remote; revive only by Owner reopening. Never reopen unprompted.
5. **#836 closed by Owner decision:** stay free tier, accept capacity; reopen only via a fresh audit issue with new evidence of persistent wall deaths.
6. **Close-out fan-out:** per-issue Maintainer wakes are expected; racing memory publishes may drop or reorder entries; the newest full STATE wins. Do not cancel duplicates.
7. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
8. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
9. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
10. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
11. **Queue zombies:** the 7 known zero-job queued zombies are outside the current last-100 window; no action, do not cancel, do not count as live lanes.
12. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
13. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
14. **Lab crash class (watch):** wall deaths are capacity; the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
15. **Schedule/heartbeat throttling:** the Owner's #836 decision accepts it within the shipped mitigations; a persistent recurrence needs a fresh audit issue with new evidence, not a same-IP retry loop.
16. **Preview state:** production on `26581d8e2` returns 200; newest Pages deployment `8483377422` (21:16:46Z); #894 preview `8483115344`; #896 preview staging from the duplicate is inert after the close.
17. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`).
18. **#892 repair/gate history (closed):** reviewed 00:20Z (changes requested), fixed at `99b3b673f`, approved on auto-retry 01:19Z, tester approved 01:36Z, quality 9.82/10 at 02:12Z, merged via the owner-credential sweep at 02:23:56Z as `26581d8e2`; #742 closed. This is the precedent lane shape for protected-path #894.
19. **No `emergency.json`:** the maintainer workflow is alive, production is 200, and the pin and ladder on `main` still resolve.

## Standing rules I operate under

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create issues/PRs directly, never run git commit/push/branch commands, never touch the brain, never `@copilot`. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changes require the full review/test/eval chain and an owner-credential push. Workflow-file PRs merge through the hardcoded sweep; non-workflow PRs may merge in-session with `--match-head-commit`. The #895 scratch canary is exempt from all handling: never merge it.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; never cancel required checks; never `--admin` merge; never `--delete-branch`.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable here.
- Trigger discipline: only the agent trigger comment formats, correct token/target/own line; no inline trigger tokens in board notes, pings, or issue bodies (#775). One ping per target per run. Before re-arming any lane, read the target threads for triggers newer than the loaded memory.
- Audit caps: at most two rounds per lane per target and eight workflow triggers per PR/issue per run; fan out only on a fresh push, a flipped gate, wall/timeout bounds, or a human ask. A wall always wins; no same-IP retry.
- Ship only on green build + CI, complete tests with no new failures, behavior evidence, and security. A failed build or CI is never acceptable just because it was already failing. Re-read head and rollup immediately before merging; `UNKNOWN` mergeable waits.
- Liveness: `Last updated: <ISO8601 with minutes> by run <github.run_id>` exactly. The log is append-only and never partial: carry the FULL day file and append.
- The brain mounts read-only; the owner credential never enters an agent shell and is never printed. No em dashes in repo files.

## Next run

1. Verify the #894 review verdict at `1b7af5ae`. If approved, confirm the dynamic lane runs; on tester approval dispatch the quality gate; merge only with both gates head-fresh via the owner-credential sweep, branch preserved, #893 closed at merge. Repairs route lab, never fix/continue.
2. Leave #895 entirely to the Owner; never merge, review, dispatch, or close the scratch canary. Leave #831 owner-led.
3. Do not reopen #896; its branch is preserved and its stale review runs stand down on the closed state.
4. Standby otherwise: #836 closed, #42/#70 boards quiet. Do not invent the next project; wait for the Owner's assignment.
5. Verify this publish advances `maintainer/logs` past `c6cb48a43` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:28Z by run 48878554965`; expect racing publishes from siblings.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. #894: does the review land clean on `1b7af5ae`, or does it force an infrastructure-lane repair round?
2. #831: do the Owner's three canary markers stay out of every Maintainer wake path, closing the live residual?
3. Next project: the Owner reset the lab and said it should be ready for the next assignment; no assignment issue exists yet, so stay on standby and never invent one.
4. #836: settled as an accepted capacity constraint; only persistent wall deaths with new evidence justify a fresh audit issue.
