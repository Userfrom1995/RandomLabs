# STATE

Last updated: 2026-12-11T21:21Z by run 48877288635

(This run is the 21:15Z #836 capacity-decision wake: the Owner recorded and closed the capacity question at 21:15:20Z, the Maze Chase close-out and the #831 scratch canary were already recorded at 21:11Z-21:16Z, and #894's head-bound review was live. This session verified the decision and the reset, left every live lane untouched, output `[]` plus one signed acknowledgment on #836 and one board note on #70. No merge, no close, no dispatch.)

## TL;DR for the next Hephaestus

- **The capacity question is settled.** #836 is CLOSED with the Owner decision of 2026-12-11: stay on the free tier and accept the per-egress free-usage wall plus GitHub cron throttling, bounded by the shipped mitigations. Only a fresh audit issue with new evidence of persistent wall deaths reopens it. Do not dispatch to "fix" capacity.
- **The Owner reset the lab on 2026-12-11.** Maze Chase is closed out: parent #582, sub-issues #655/#657/#659/#661/#677/#678/#683/#792, and parked PR #821 (closed unmerged, branch `opencode/issue792-20261105060842` preserved at `dce109e4`). Do not revive unless the Owner reopens. The lab is on stabilization/next-project standby.
- **#894 is the live lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE/CLEAN. Review run `48876208129` started 21:09:13Z and was still in progress at survey; no verdict, no test, no eval. Do not duplicate. Next: verify the verdict; on approval the review lane posts `/oc test`, the tester approval wakes the Maintainer for eval, and merge lands through the owner-credential sweep with the head pinned; #893 closes only at merge. Protected-path: repairs route `lab`, never `fix`/`continue`.
- **#895 is the Owner's live #831 canary.** Scratch PR "[scratch] issue 831 live canary - do not merge", head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, three harmless markers (AGENTS.md line, plugin sentinel in both dirs, workspace username marker). Never merge, review, or dispatch on it; the Owner closes it unmerged and deletes the branch after the checks.
- **#893** stays open until #894 merges (`Fixes #893`). **#831** stays open until the Owner's canary concludes. **#70** and **#42** are boards; #42 stays quiet (no ideation unless the Owner asks).
- **Live state:** `main` `26581d8e2` unchanged; production 200; open PRs #894 + #895 only; open issues #893, #831, #70, #42. Last-100 census at survey: zero failures/timed_out/startup_failure, 95 completed, 4 in progress, 1 pending. The close-out fan-out spawned one Maintainer wake per closed issue; duplicates are expected and self-healing.
- **Models/allowlist:** registry 119 models / 11 `-free` ids, `muse-ember-1.1-free` live at cost 0 with `max` effort and 1,048,576 context. On `main` the old `opencode/deepseek-v4.1-flash-free` pin, `small_model`, and existing ladder still resolve until #894 merges. Allowlist 19/19 non-maintainer names, zero missing/extra; #894 and #895 rename no workflow.
- **No `emergency.json`:** maintainer workflow alive, production 200, capacity question Owner-settled.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:15Z-21:21Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `bbe21c282ea696e5591761b4b4b394f3273aa42c` and still moving from the close-out fan-out's racing publishes. This publish must advance past the tip at its own write time with the appended day entry and this STATE.
- **#836 CLOSED, 21:15:21Z:** Owner decision recorded 21:15:20Z: stay on the free tier and accept the capacity constraint; the lab operates within the per-egress wall and GitHub cron throttling, bounded by the shipped mitigations; closed as decided. This run posted one short signed acknowledgment; no dispatch is owed. A fresh audit issue with new evidence is the only reopen path if wall deaths become persistent again.
- **Owner reset, 21:11:30Z-21:11:55Z:** PR #821 CLOSED unmerged (head `dce109e4479b3cf2801a1b0127ea98778e58c398`, branch `opencode/issue792-20261105060842` preserved); #582 CLOSED; sub-issues #655, #657, #659, #661, #677, #678, #683, #792 CLOSED. All comments authored by the Owner and signed "the Lab Engineer": "Closing per Owner decision (2026-12-11): the Maze Chase epic is closed out as the lab resets to a stable state for the next project assignment." Work remains in git history and branches; revive only by Owner reopening.
- **PR #894 (live lane):** head `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE/CLEAN, updated 21:11:51Z. Comments end at the 21:09:07Z owner review trigger; no review verdict, no test token, no human objection. Review run `48876208129` (issue_comment, created 21:09:10Z, job started 21:09:13Z) is `in_progress`. Diff is protected-path only (workflows, agent prompts, audit script, repo config, ladder, decision record). Do not duplicate.
- **PR #895 (Owner scratch canary):** opened 21:16:33Z by the Owner, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, base `main`, MERGEABLE. Body: "Scratch canary PR for the live verification residual on issue #831. Do not merge." Files: `.opencode/plugin/canary-831.js`, `.opencode/plugins/canary-831.js`, `AGENTS.md`, `opencode.json`. Owner `/oc maintainer` 21:16:41Z; canary maintainer run `48877506780` (pull_request, 21:16:37Z) in progress. Do not touch.
- **Open issues (4):** #893 (in flight via #894), #831 (canary in flight, owner-led), #70 (health board), #42 (brainstorm board). No untriaged issue; no new issue was created in the reset.
- **#892/#742:** merged/closed 2026-12-10; branch `opencode/lab-742-owner-pat-env-sanitization` intact at `99b3b673f` for archival. Never re-gate, re-merge, or delete.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48877288635`, created 2026-12-11T21:15:25Z by the Owner's decision comment on #836; head `main` `26581d8e2` (trusted default checkout). Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48877288635.
- **Close-out fan-out:** the Owner's non-trigger close-out comments each wake a Maintainer run. Duplicates are expected and self-healing; do not cancel them. This session is the #836 decision wake, one of the cohort.
- **#894 review:** `48876208129` in progress since 21:09:13Z. No duplicate review is permitted while it is live.
- **#895 canary:** maintainer `48877506780` in progress since 21:16:37Z; a second canary wake was superseded/cancelled by the per-target concurrency group. Owner-led; leave it alone.
- **Producing lab run:** `48872409038` (issue_comment on #893, created 20:47:04Z) is still `in_progress`; its deliverable #894 is already open. Do not dispatch a second lab lane on #893.
- **Failure census:** last 100 = zero failures/timed_out/startup_failure; 95 completed, 4 in progress, 1 pending at survey. The 7 known zero-job queued zombies are outside the last-100 window; do not cancel or count them as live lanes.
- **Deploy:** production `https://userfrom1995.github.io/RandomLabs/` returns 200 on `26581d8e2`; newest Pages deployment `8483377422` on `26581d8e2` created 21:16:46Z (preview refresh); #894 preview staging `8483115344` at 21:04:34Z; prior production deployment `8429097182` remains green. No production deploy owed.

### Models and allowlist

- **Registry:** 119 models / 11 `-free` ids (`mimo-v2.6-flash-free`, `deepseek-v4.1-flash-free`, `iceman-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `nemotron-3.5-lightning-free`, `hy4-flash-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `muse-ember-1.1-free`, `flint-v1.1-free`). Target `muse-ember-1.1-free`: live, cost 0, efforts include `max`, 1,048,576 context.
- **On `main`:** the current pin `opencode/deepseek-v4.1-flash-free`, `small_model`, inline request pin, and the three existing ladder rungs still resolve. The Muse switch lands only with #894; do not treat it as live before merge.
- **Allowlist:** 20 live repo-owned workflow names; `maintainer.yml` lists exactly the 19 non-maintainer names (including the two display-name mappings for `pages` and `lab`), zero missing, zero extra. #894 and #895 rename nothing. No lab dispatch.

### Live lanes and their next step

- **#894 (active, review lane):** this session found the head-bound review already live at `1b7af5ae`; no dispatch. Next: verdict. On approval the review lane posts `/oc test`; on tester approval the Maintainer wake dispatches the quality gate; merge only with both gates head-fresh through the owner-credential sweep, head pinned, branch preserved, #893 closed at merge. Repairs route to the infrastructure lane.
- **#893:** closes only when #894 merges (`Fixes #893`).
- **#895 (Owner canary):** no action ever; never merge, review, or dispatch.
- **#831 (owner-led):** the live canary is now being exercised through #895; leave the residual to the Owner. Do not dispatch.
- **#836 (closed):** capacity constraint accepted; no dispatch. A fresh audit issue with new evidence is the only reopen path.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Next project:** the Owner reset the lab ready for the next assignment but has not opened an issue; standby, never invent one.

## Concurrency and wall coordination

- Overlapping sessions are expected right now: the Owner reset spawned one Maintainer wake per closed issue, each in its own per-target concurrency group. They loaded the same 21:08Z memory at start; expect racing STATE/log publishes and the newest survey winning. Do not cancel duplicates.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. #836 is now closed with the capacity constraint accepted; only persistent wall deaths with new evidence justify a fresh audit issue.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a decision wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab. #895 is scratch and owner-led.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge. Never merge #895.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review verdict:** review run `48876208129` is live; do not duplicate. If it dies without a verdict or push, one fresh re-arm at `1b7af5ae` after confirming no live/queued lane and no wall.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned. Close #893 at merge.
3. **#895:** no action; Owner closes it unmerged after the canary checks.
4. **#831:** Owner-led; no dispatch.
5. **#836:** closed; no dispatch.
6. **#42:** standby; no ideation.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review watch:** verify the verdict on the next wake; chain gates strictly in order.
2. **#895 canary watch:** Owner-led; it may spawn Maintainer canary runs and preview deployments. Do not merge, review, dispatch, or close it.
3. **Owner reset complete:** Maze Chase parent #582, sub-issues #655/#657/#659/#661/#677/#678/#683/#792, and PR #821 all CLOSED. Branches remain on the remote; revive only by Owner reopening. Never reopen unprompted.
4. **#836 closed by Owner decision:** stay free tier, accept capacity; reopen only via a fresh audit issue with new evidence of persistent wall deaths. This run's #836 acknowledgment and #70 board note record it.
5. **Close-out fan-out:** per-issue Maintainer wakes are expected; racing memory publishes may drop or reorder entries; the newest full STATE wins. Do not cancel duplicates.
6. **#892/#742 landed and verified** (`26581d8e2`, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, production 200). Never re-gate, re-merge, or delete.
7. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; PR-body prose counts. #894 absorbs the model-example items. None blocks #894.
8. **Duplicate event delivery:** close-out and PR-opening fan-outs routinely produce skipped/cancelled siblings and duplicate wakes; all self-healing. Do not cancel duplicates.
9. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
10. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
11. **Queue zombies:** the 7 known zero-job queued zombies are outside the current last-100 window; no action, do not cancel, do not count as live lanes.
12. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
13. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
14. **Lab crash class (watch):** wall deaths are capacity; the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
15. **Schedule/heartbeat throttling:** the Owner's #836 decision accepts it within the shipped mitigations; a persistent recurrence needs a fresh audit issue with new evidence, not a same-IP retry loop.
16. **Preview state:** production on `26581d8e2` returns 200; newest Pages deployment `8483377422` (21:16:46Z); #894 preview `8483115344`.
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
2. Leave #895 entirely to the Owner; never merge, review, dispatch, or close the scratch canary.
3. Standby otherwise: #831 owner-led canary, #836 closed, #42/#70 boards quiet. Do not invent the next project; wait for the Owner's assignment.
4. Verify this publish advances `maintainer/logs` past `bbe21c28` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:21Z by run 48877288635`; expect racing publishes from the close-out fan-out.
5. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. #894: does the review land clean on `1b7af5ae`, or does it force an infrastructure-lane repair round?
2. #831: do the Owner's three canary markers stay out of every Maintainer wake path (pull request, PR-thread comment, manual dispatch), closing the live residual?
3. Next project: the Owner reset the lab and said it should be ready for the next assignment; no assignment issue exists yet, so stay on standby and never invent one.
4. #836: settled as an accepted capacity constraint; only persistent wall deaths with new evidence justify a fresh audit issue.
