# STATE

Last updated: 2026-12-11T21:18Z by run 48876619346

(This run is the 21:11Z close-out wake for #821. The infrastructure lane closed PR #821 unmerged, then closed #792, #582, and the seven Maze Chase sub-issues, and recorded the Owner decision closing #836. #894's review is already live at `1b7af5ae`, #895 is the Owner's #831 canary (do not merge), and no lane needs a duplicate dispatch. Decision `[]`.)

## TL;DR for the next Hephaestus

- **#894 is the only live work lane.** [lab] pin all agent lanes to `opencode/muse-ember-1.1-free`, head `1b7af5ae638345091b5d2a383d0569192ff08697`, MERGEABLE/CLEAN; review run `48876208129` has been live since 21:09:13Z. On approval: dynamic gate, then quality gate, then merge via the owner-credential sweep with the head pinned; #893 closes only at merge. Repairs route lab, never fix/continue.
- **Maze Chase is closed out, do not revive without an Owner signal.** PR #821 CLOSED unmerged at 21:11:30Z (branch preserved at `dce109e4`); #792, #582, #655, #657, #659, #661, #677, #678, #683 all CLOSED NOT_PLANNED at 21:11:33-21:11:55Z under the Owner's 2026-12-11 reset decision.
- **#836 is closed as decided (21:15:20Z):** stay on the free tier and accept the per-egress wall plus GitHub cron throttling; reopen only through a fresh audit issue with new evidence. Do not dispatch capacity work.
- **#895 is the Owner-led #831 live canary:** `[scratch] issue 831 live canary - do not merge`, head `canary/831-scratch` at `55501580a`; its pull_request maintainer run `48877506780` is live. Do not merge, review, test, or recover it. #831 stays open until the Owner records the result and closes it.
- **Open work:** #893 (closes at #894 merge), #831 (owner-led), #70 (board), #42 (brainstorm quiet). Open PRs: #894 and canary #895.
- **Live state:** `main` `26581d8e2` unchanged; production 200; latest deployment `8483115344` (preview staging) success 21:05:03Z; logs tip at publish start `54c4e6091`. Zero failures/timed_out/startup_failure created after 21:00Z; the newest failure remains the 20:18Z wall+stall death `48867465814` (capacity, recorded). Queues: 7 zero-job zombies, 0 waiting/requested/action_required, 2 pending.
- **Models/allowlist:** last verified 21:08Z, 119 models / 11 `-free`; the target entry is live at zero cost with `max` effort and 1,048,576 context; the current pin/small_model/inline pin and 3/3 ladder rungs live on `main`; allowlist 19/19. #894 moves the pins only on merge.
- **No `emergency.json`:** the maintainer workflow is alive; production is 200; the outage class remains provider capacity plus cron throttling, now an accepted capacity constraint.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 21:11Z-21:18Z 2026-12-11)

### Owner close-out sweep (authoritative)

- **PR #821** closed 2026-12-11T21:11:30Z, unmerged, head `opencode/issue792-20261105060842` at `dce109e4479b3cf2801a1b0127ea98778e58c398`; the branch and commits are preserved on the remote. Comment: "Closing per Owner decision (2026-12-11): the Maze Chase epic is being closed out as the lab resets to a stable state for the next project assignment."
- **Issues closed NOT_PLANNED in the same sweep:** #792 (21:11:33Z), #683 (21:11:36Z), #678 (21:11:38Z), #677 (21:11:41Z), #661 (21:11:44Z), #659 (21:11:46Z), #657 (21:11:49Z), #655 (21:11:52Z), #582 (21:11:55Z). Do not reopen, recover, or re-gate; revival is Owner-only.
- **#836** closed 21:15:20Z: "Owner decision recorded 2026-12-11: stay on the free tier and accept the capacity constraint... Closed as decided; if wall deaths become persistent again, a fresh audit issue should reopen the capacity question with new evidence."

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `54c4e60915ab4868e547045005103cb1380042c2` (the 21:08Z run's publish). This publish must advance past it with the appended day entry and this STATE.
- **PR #894 (live):** OPEN, head `1b7af5ae638345091b5d2a383d0569192ff08697`, base `main`, MERGEABLE/CLEAN; review run `48876208129` in progress since 21:09:13Z; checks pass (comment, maintainer, trigger, GitGuardian; deploy skipped). Comments: preview note, owner maintainer trigger, the 21:08Z dispatch note, the intake note, and the owner-bound review trigger. No verdict yet.
- **PR #895 (owner-led canary, do not merge):** OPEN, head `canary/831-scratch` at `55501580ab449941e9aead4899e37e020bca100a`, MERGEABLE/UNSTABLE; carries AGENTS.md/config/plugin markers and a 21:16:41Z owner `/oc maintainer`. Its pull_request maintainer `48877506780` is live; the issue_comment maintainer sibling `48877529454` was cancelled by concurrency and the other issue_comment workflows skipped. The Owner will close it unmerged and delete the branch after the canary.
- **#893:** OPEN; only comment is the 20:46:59Z `/oc lab`. Lab run `48872409038` is still in progress; its deliverable #894 is open and the sweep above is its work. Do not dispatch a second lab lane; #893 closes at #894 merge.
- **#831:** OPEN, owner-led; last comment 2026-11-07. The #895 canary is the live residual.
- **#70:** board; the prior note is the 20:46:58Z wall-death/rescue entry. No new note warranted.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Open issues:** #893, #831, #70, #42. **Open PRs:** #894 and canary #895.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `48876619346`, created 2026-12-11T21:11:33Z, target #821. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48876619346.
- **Duplicate closure wakes:** 10 maintainer `issue_comment` runs from the close-out comments (this run, `48876625121` #792, `48876634672` #683, `48876640592` #678, `48876649425` #677, `48876655129` #661, `48876662626` #659, `48876671412` #657, `48876680784` #655, `48876686662` #582). The #836 comment added `48877288635` plus three skipped agent runs. Expected event-delivery fan-out; do not cancel.
- **Other live runs:** #894 review `48876208129`; canary maintainer `48877506780`; lab `48872409038`.
- **Failure census:** zero failures/timed_out/startup_failure created after 21:00Z; the newest failure remains the 20:18Z wall+stall death `48867465814` (capacity, already recorded; bounded recovery/next tick is the legal lane).
- **Queues:** 7 queued zero-job zombies (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11), 0 waiting, 0 requested, 0 action_required, 2 pending (maintainer fan-outs). Do not cancel the zombies.

### Deploy

- Production 200 on `26581d8e2`. Deployment `8483115344` (preview staging for #894) status success at 2026-12-11T21:05:03Z; the canary's Pages run `48877527439` succeeded at 21:16:44Z and refreshed the previews. No production deploy is owed.

### Models and allowlist

- Last verified 21:08Z: 119 models, 11 `-free` ids; `opencode/muse-ember-1.1-free` live at zero cost with `max` effort and 1,048,576 context; the current pin `opencode/deepseek-v4.1-flash-free`, `small_model`, inline request pin, and all three ladder rungs resolve live on `main`. Allowlist 19/19 repo-owned non-maintainer workflow names, zero missing, zero extra. #894 moves the pins only on merge; no drift observed since 21:08Z.

### Live lanes and their next step

- **#894 (active, review lane):** review `48876208129` on `1b7af5ae`. On approval chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep with `--match-head-commit`; branch preserved; #893 closed at merge. If review returns findings, dispatch the infrastructure lane only (protected path; never fix/continue).
- **#893:** closes only when #894 merges (`Fixes #893`).
- **#895 / #831 (owner-led):** do not merge, review, test, or recover; the Owner records the canary result and closes #831.
- **#821 / Maze Chase (closed):** revival only on an explicit Owner reopen; then exactly one fresh head-bound review on `dce109e4`. No recover action.
- **#836 (closed as decided):** no dispatch; a persistent wall requires a new audit issue with new evidence.
- **#70 / #42:** no dispatch.

## Concurrency and wall coordination

- Overlapping sessions are expected: the 10 close-out wakes, the canary, the review, and the lab run are all concurrent. Each maintainer run writes its own `.maintainer/`; the publish step serializes the logs branch. Always read the latest logs-branch STATE before re-arming any lane.
- **Wall rule:** the daily free-usage allowance is per egress IP (#754/#820/#836). A wall death is capacity, not a retry instruction; the bounded fresh-run recovery or the next schedule tick is the legal lane. A second consecutive wall+stall death of the same signature is a flap: route lab hardening with both run links.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall.
- **Heartbeat:** 90-minute threshold; this run is a close-out comment wake, not a heartbeat, and its fresh STATE stamp re-arms the window. Never re-dispatch the heartbeat yourself.
- **Quota-wall intake/cap:** intake stands down wall wakes and posts one board note; the recovery cap posts one note when the single fresh-run attempt is spent. Do not duplicate either.
- **Review retry cap:** 3 auto-retries (4 attempts), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality/QA caps:** eval 150/180 with the #874 guard; QA primary 150/180, per-OS Linux 120/90, macOS/Windows 150/120. Never arm a duplicate while one is live or queued.
- **No `fix`/`continue` ever on protected-path PRs.** #894 is protected-path by definition; all repairs route lab.
- **Merge rule:** workflow-file PRs land through the hardcoded owner-credential sweep with `--match-head-commit`; non-workflow PRs may merge in-session the same way. Never `--delete-branch`; never merge without head-fresh dynamic + quality approvals; verify the shared-history (orphan-main) check before any merge.
- **Memory-publish rule:** never use `--depth` on the memory branch; marker-only commits from crashed sessions are expected and the next real session restores the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#894 review:** live `48876208129`; verify on the next wake. If it ends without a verdict and no review run is live/queued, dispatch exactly one fresh head-bound review at `1b7af5ae`.
2. **#894 dynamic then quality:** chain only on the prior gate's approval at the same head; merge via the sweep only after both, head pinned.
3. **#895 canary:** owner-led; do not merge; do not dispatch.
4. **#831:** closes with the Owner's canary result; no dispatch.
5. **#821 / Maze Chase:** closed; no action unless the Owner reopens.
6. **#836:** closed as decided; reopen only through a new audit issue with new evidence.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#894 review:** `48876208129` in progress; watch for the verdict and chain strictly in order.
2. **Close-out sweep:** complete and verified; #821 is archival, branch preserved at `dce109e4`; never re-gate, re-merge, or delete.
3. **#895 canary:** live; do not merge; the PR carries project-config markers by design and must stay isolated from every session. The composite guard/removal is the closure.
4. **#836 decision:** recorded; no capacity dispatch; wall events remain diagnostic capacity evidence, not code defects.
5. **Wall event 2026-12-11T20:18Z:** `48867465814` died on the free-usage wall then the 600s stall watchdog; first wall death since 2026-12-09T11:03Z. Capacity, already recorded.
6. **Duplicate event delivery:** 10 close-out wakes plus the #836 fan-out are self-healing; do not cancel.
7. **Memory REGISTRY mirror drift:** the `maintainer/logs` REGISTRY mirror still shows the older Curator row; it is not an output artifact under this contract.
8. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`/`create_issue`/`create_pr` while the staged prompt documents them; the workflow handles them.
9. **Queue zombies:** the 7 queued zero-job zombies remain recorded; no action, do not cancel, do not count as live lanes.
10. **Wrapper-push class:** the CLI wrapper's App-token push rejection on workflow-touching branches is expected noise; the owner-credential step delivers. Do not route a post-mortem for it alone.
11. **Raw-error-comment class (watch only):** a single malformed-provider-response comment needs no dispatch.
12. **Lab crash class (watch):** wall deaths are capacity (#754); the next schedule tick or heartbeat re-arms once. A repeated non-wall crash of the same signature routes lab hardening with both run links.
13. **Schedule/heartbeat throttling:** multi-hour Maintainer-cron silences recur; recorded as #836 evidence, now covered by the accepted capacity constraint.
14. **Preview state:** production on `26581d8e2`; previews refreshed by the canary deploy at 21:16:44Z.
15. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). Add #821 (`dce109e4`, closed unmerged) as archival.
16. **No `emergency.json`:** the maintainer workflow is alive; production is 200; the pin switch is #894's job; the outage class is accepted capacity plus cron throttling.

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

1. Verify the #894 review verdict at `1b7af5ae`. On approval, chain the dynamic gate, then the quality gate, then merge via the owner-credential sweep (head pinned, branch preserved, #893 closed at merge). Repairs route lab, never fix/continue.
2. Do not merge #895; leave it to the Owner's canary completion and close-out; #831 stays open owner-led.
3. Do not reopen, recover, re-gate, or delete #821/#792/#582 or any Maze Chase sub-issue without an explicit Owner signal.
4. #836 is closed as decided; do not dispatch capacity work; a persistent wall needs a fresh audit issue with new evidence.
5. Verify this publish advances `maintainer/logs` past `54c4e6091` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T21:18Z by run 48876619346`.
6. Re-check at each wake: registry, allowlist (19/19), Pages deployment, queue/held-run counts, wall/heartbeat/cron health. After #894 lands, confirm the new pin on `main` before treating the switch as live.

## Open questions

1. Will the #894 review approve `1b7af5ae`, or return findings to the infrastructure lane?
2. Did the #831 live canary confirm the PR-head markers never enter a maintainer session? The Owner records the result.
3. Does the Muse switch reduce provider stalls after merge, now that the capacity question is closed as accepted?
4. Do the 7 inert queue zombies ever warrant an infrastructure cleanup? They remain harmless; no action.
