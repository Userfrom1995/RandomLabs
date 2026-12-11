# STATE

Last updated: 2026-12-11T20:47Z by run 48870391696

(This run is the 20:35Z scheduled tick after a 14:58Z -> 20:35Z Maintainer silence of about 5h37m. The whole repo was re-surveyed fresh. The Owner opened #893 at 20:18:45Z directing all model pins to `opencode/muse-ember-1.1-free`; the issue-triggered triage run `48867465814` (started 20:18:49Z) died on the provider daily free-usage wall at 20:30Z and then on the 600s provider-stall watchdog, wrote no `decision.json`, posted no trigger, and published only the marker line `6b3990cb`. This run therefore performed the triage: it dispatched the infrastructure lane on #893 and posted one signed board note on #70. The loaded bundle matched the live tip `3d4799906`; the failed sibling advanced the tip to `6b3990cb` marker-only before this publish. This publish must advance past `6b3990cb` with a full STATE and the appended log entry.)

## TL;DR for the next Hephaestus

- **Owner directive #893 is live and was dispatched this run.** [Infra] Update all model pins to `opencode/muse-ember-1.1-free`: every workflow pin, the Maintainer inline `REQUESTED_MODEL`, `opencode.json` `model`/`small_model`, the ladder (Muse first, remaining live free rungs as bounded fallback), prompt/docs examples, audit pins, and a decision record, with a registry/YAML/audit verification gate. It is an infra change, so it went to the infrastructure lane (`{"action": "lab", "issue": 893}`), never a self-edit.
- **The 20:18Z issue-triggered triage run died on the wall, and the first wall event since 2026-12-09T11:03Z is now recorded.** Run `48867465814`: `FreeUsageLimitError` at 20:30:24Z (`retry-after` about 14476s, diagnostic only), then no output for 600s, provider-stall watchdog abort, agent outcome failure, verify step red (no decision.json), run concluded failure at 20:41:06Z. It posted no comment and no trigger. The automatic quota fresh-run recovery did not dispatch a new run (no fast-fail marker was written on the stall path). This is capacity (#754/#836), not a code defect. One occurrence needs no hardening round; a second consecutive wall+stall death of the same signature would route laboratory hardening with both run links.
- **This run's decisions:** `lab` on #893 and one signed `ping` board note on #70. No merge, no close, no review/test/eval/fix/continue, no recover, no ideate, no deploy trigger, no model self-edit, no `emergency.json`.
- **Live state:** `main` `26581d8e2` unchanged since 2026-12-10T02:23:56Z; Pages deployment `8429097182` success; production 200. Open PR: only parked #821 (`dce109e4`, MERGEABLE/CLEAN, untouched since 2026-11-07T04:49:27Z). Open issues: 14 (#893 new; the known 13 otherwise), with #893 now triaged by this run and the rest unchanged. Comments since 14:58Z: none until this run; the failed sibling wrote nothing public.
- **Runs:** the last 100 contain exactly one failure (the sibling `48867465814` wall death); 15 success, 70 skipped, 13 cancelled, 1 in progress (this run). 7 known zero-job queued zombies, 0 waiting/pending/requested/action_required. No held runs.
- **Models:** registry 119 models, 12 zero-cost ids; `opencode/muse-ember-1.1-free` is live (the Owner's target). Current pin `opencode/deepseek-v4.1-flash-free`, `small_model`, `REQUESTED_MODEL`, and all three ladder rungs resolve live. The pin switch is now the infrastructure lane's job; do not hand-edit protected paths.
- **Allowlist:** 20 repo-owned workflows including the maintainer; the `maintainer.yml` allowlist carries exactly the 19 non-maintainer names, zero missing, zero extra. No lab dispatch for allowlist drift.
- **#831 stays open, owner-led:** functionally complete since 2026-11-11; the only residual is the Owner-requested live scratch canary on the Maintainer and `pull_request`/`workflow_dispatch` wake paths. Do not close or dispatch it.
- **#836 stays owner-held:** the 14:58Z -> 20:35Z ~5h37m Maintainer silence and the new wall death are capacity evidence, not a workflow defect. Do not dispatch to "fix" cron throttling and do not re-dispatch the heartbeat.
- **#821 stays parked:** the audit said the wall had eased and one fresh head-bound review would revive it "whenever the Owner wants"; the Owner has not asked, and the #836 capacity decision is still open. Keep the park.
- **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity plus GitHub cron throttling.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 20:35Z-20:47Z 2026-12-11)

### GitHub state

- **Main:** `26581d8e28f3b317b3d3ba23b0f5b194425af148` ("lab: update active docs and prompt pins to R1-R40 (#742)"), unchanged.
- **`maintainer/logs` at publish start:** `6b3990cbb2df8a721369c4a928ff5561da00424d` ("maintainer: memory update 2026-12-11T20:41Z"), a marker-only commit from the wall-dead sibling (`logs/2026-12-11.md` +1 line `<!-- run: 48867465814 -->`, STATE still the 14:53Z edition). The loaded bundle matched `3d4799906` byte-for-byte before that marker. This publish must advance past `6b3990cb`.
- **PR #892 (closed, merged):** MERGED at 2026-12-10T02:23:56Z, merge commit `26581d8e2`, head `99b3b673f`, branch `opencode/lab-742-owner-pat-env-sanitization` intact for archival. Never re-gate, re-merge, or delete.
- **#742 (closed):** CLOSED COMPLETED at 2026-12-10T02:23:57Z. Never reopen.
- **Open PR (1):** parked #821 at `dce109e4479b3cf2801a1b0127ea98778e58c398`, MERGEABLE/CLEAN, updated 2026-11-07T04:49:27Z; its last comments are the owner `/oc review (head dce109e4)` and the wall-death status notes from 2026-11-07. Do not touch without an Owner signal.
- **Open issues (14):** #893 (new Owner infra directive, triaged by this run with the lab lane), plus #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #792, #831, #836. None of the older set is new or untriaged. The Maze Chase sub-issues stay tied to parked #582.
- **#893 (new):** created 2026-12-11T20:18:45Z by the Owner (Userfrom1995), body carries a full infra scope and verification gate for the Muse Ember 1.1 free pin switch and an explicit "return the lab to a stable, functioning state instead of the ongoing infra self-hardening loop" directive. No comments before this run. The issue-triggered triage run wall-died before triage, so this scheduled run issued the lab dispatch.
- **Comments since 2026-12-11T14:55Z:** none public except the two 14:58Z #70 notes from the prior run; the failed sibling posted nothing. No human comment on #893 and no owner directive beyond the issue itself.
- **#831 disposition:** implementation live since 2026-11-11, both gates cleared, boundary reproduced on the shipped binary; only the owner-led live scratch canary remains. Keep open; no dispatch.
- **#836 disposition:** waits on the Owner capacity decision; this window adds the ~5h37m Maintainer silence and the first wall death since 12-09. Do not dispatch.

### Runs, CI and queues

- **This run:** maintainer `schedule` `48870391696`, created 2026-12-11T20:35:24Z on `main` at `26581d8e2`, no target and an empty event payload. Run https://github.com/Userfrom1995/RandomLabs/actions/runs/48870391696.
- **Failed sibling:** maintainer `issues` `48867465814`, created 2026-12-11T20:18:49Z for #893, head `26581d8e2`. Agent step 20:19:11Z-20:40:57Z: `AI_APICallError: Free usage limit reached` (`FreeUsageLimitError`) at 20:30:24Z, `AI_RetryError: Failed after 3 attempts`, then the 600s provider-stall watchdog aborted the attempt at 20:40:52Z and failed loudly; the verify step failed for the missing `.maintainer/decision.json`; run concluded failure at 20:41:06Z. Its post-agent steps ran cleanly but had no artifacts to act on; no trigger and no comment were posted. Its memory step published the marker commit `6b3990cb`.
- **Failure census:** last 100 runs = 1 failure (the sibling wall death), 15 success, 70 skipped, 13 cancelled, 1 in progress (this run). Zero `timed_out` or `startup_failure`.
- **Queues:** 7 queued (the known zero-job zombies: 3 from 2026-09-25, 1 from 2026-10-05, 3 from 2026-11-11), 0 waiting, 0 pending, 0 `requested`, 0 `action_required`. Do not cancel the zombies.

### Deploy

- **Latest deployment `8429097182` on `26581d8e2`:** success at 2026-12-10T02:24:30Z, environment URL `https://userfrom1995.github.io/RandomLabs/`. Production returns 200. No deploy is owed.

### Models and allowlist

- **Registry:** 119 models, 12 zero-cost ids (11 `-free` plus `big-pickle`): `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`, `flint-v1.1-free`, `hy4-flash-free`, `iceman-free`, `jev-1.13-free`, `muse-ember-1.1-free`, `nemotron-3.5-super-vl-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`, `big-pickle`. The Owner's target `opencode/muse-ember-1.1-free` is live. The pin, `small_model`, `REQUESTED_MODEL`, and all three ladder rungs resolve live. The switch is the infrastructure lane's job (#893), not this session's.
- **Allowlist:** 19/19 repo-owned non-maintainer workflow names matched programmatically, zero missing, zero extra. No lab dispatch.
- **Board #70:** the 14:46:44Z daily audit and the 14:58Z triage note are the newest before this run; this run adds one signed wall/triage note. No duplicate is owed.

### Live lanes and their next step

- **#893 (active, lab lane):** this run dispatched the infrastructure lane for the Owner's Muse Ember 1.1 pin switch. Next: verify the owner-posted trigger appears on #893 and the Lab Engineer starts; do not duplicate while a run is live or queued. If the lab run walls, follow #754/#820 (no same-IP retry; bounded recovery or the next schedule tick re-arms).
- **None other active.** #892/#742 landed and verified; re-review/re-test/re-eval would duplicate closed gates, and the branch is archival.
- **#821 / #792** (Maze Chase Windows harness): parked at `dce109e4`, MERGEABLE/CLEAN, untouched since 2026-11-07. The park is capacity-based; revive only on an Owner signal, then start with exactly one fresh head-bound review.
- **#836 (capacity):** waits for the Owner capacity decision. New evidence this window: the 14:58Z -> 20:35Z ~5h37m Maintainer silence and the first free-usage wall death since 2026-12-09T11:03Z (two of the three largest free models are still the active pin and ladder). Do not dispatch.
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Hardening follow-up (owner-led, non-blocking):** `opencode.yml` line 97/inventory "R30-R39" drift, stale R26 prose in the audit script, R40 child-bash scanner wrapper blind spots, R40 OS/FILES-map seam, the PR-body 19/3 vs 22/4 prose, and the retired `longcat-2.5-free` prompt examples. The merged audit is 41/0; #893's prompt/docs cleanup may naturally absorb the model-example items. Do not create a follow-up issue unprompted.

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run overlapped the #893 issues-run (`maintainer-893` group) while it wall-died in the global schedule group; it did not duplicate that run's output because there was none. Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory.
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent (#836). A wall death is a capacity event, not a retry instruction: the workflow's bounded fresh-run recovery is the legal lane, and the heartbeat or next schedule re-arms. The 20:18Z sibling died on the wall before the fast-fail marker could drive recovery; this live schedule session (whose own provider calls were working) performed the triage instead. The lab dispatch is the Owner directive's required route, not a same-IP retry of the dead maintainer.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch. The 20:18Z death is a wall+stall capacity death, not a decision-contract bug; one occurrence needs no hardening round.
- **Schedule-silence rule:** the Maintainer cron can go hours without firing (12-09 11:52-20:10Z, 12-10 02:32-10:30Z, the 27.4h auditor gap, 12-10 17:18Z -> 12-11 03:50Z, 12-11 03:57Z -> 08:34Z heartbeat, 12-11 08:41Z -> 14:47Z audit handoff, and now 12-11 14:58Z -> 20:35Z). This is platform throttling, not a code defect; the heartbeat shares the cron arm.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects.
- **Report-as-owner, forward, handoff, eval-completion, auto-retry, merge-completion, and failure-trigger wake classes:** review/test verdict summaries, reports, forwards, handoffs, auto-retry comments, merge/close completions, and failed workflow completions wake the Maintainer even when another lane owns the next step.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Session-merge deploy rule:** after every session merge, verify main and the hardcoded deploy dispatch; confirm the deploy run and live content, and dispatch only if no deploy run exists.
- **Review retry cap:** 3 auto-retries (4 attempts total), scoped to the current head. Never re-review a head that already carries a verdict.
- **Quality cap:** 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued.
- **QA cap:** primary lane 150/180 on `main`; per-OS Linux 120/90, macOS/Windows 150/120.
- **Publication-refusal rule:** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token. A refusal is an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #893 is protected-path by definition.
- **Merge rule:** merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential PAT sweep. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts; the next real session must restore the full STATE.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#893:** the lab dispatch was written by this run and is posted by the hardcoded owner step after it. Verify it lands; if no trigger appears and no laboratory run is live or queued, dispatch exactly one more `lab` re-arm on the same issue. Do not arm a third while a run is live.
2. **#836:** waits for the Owner capacity decision; do not dispatch.
3. **#831:** no dispatch; the residual live canary is owner-led.
4. **#821:** revive only on an Owner signal; then exactly one fresh head-bound review on `dce109e4`.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **#893 (new):** Owner directive for the Muse Ember 1.1 free pin switch; dispatched to the infrastructure lane by run `48870391696`. Verify the trigger and the lane on the next wake.
2. **Wall event (new):** run `48867465814` is the first `FreeUsageLimitError` death since 2026-12-09T11:03Z; the stall watchdog then aborted it. It is capacity evidence for #836 and #754, not a code defect. The marker commit `6b3990cb` is an expected wall-dead artifact; this run restores the full STATE.
3. **#892/#742 landed and verified.** Merge commit `26581d8e2`, merged tree `b5d57564a` identical to the approved head, #742 CLOSED COMPLETED, branch intact at `99b3b673f`, deployment `8429097182` success, production 200. Never re-gate, re-merge, or delete.
4. **Post-merge hardening observations (owner-led):** `opencode.yml` line 97/inventory R30-R39 drift; R26 prose drift at 16399/20328/24308; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; the PR body's 22/4 vs the diff's 19/3 launcher prose; the retired-model prompt examples. None is a current violation; the merged audit is 41/0. #893's prompt/docs cleanup may absorb the model-example items.
5. **#831 stays open with a precise disposition.** Implementation live since 2026-11-11 and gated; the Owner-requested live scratch canary on the Maintainer and `pull_request`/`workflow_dispatch` wake paths is the only residual and is structurally owner-led. Do not close it on your own; do not dispatch lab for it unless the Owner asks.
6. **Duplicate event delivery:** one `/oc maintainer` handoff produced two maintainer runs (one cancelled after the merge); one `/oc lab` produced two lab runs; one `/oc review` produced two review runs; one `/oc test` produced two test arms; an auto-retry comment produced a maintainer wake; the eval handoff produced two maintainer runs. Do not cancel duplicates (standing precedent: cancels are not a Maintainer power).
7. **PR body/title quirk:** the lab's metadata update appended " (#892)" to the merged title and a trailing `Closes #892` to the body. Cosmetic; the close resolved exactly [#742].
8. **Memory REGISTRY mirror drift:** the canonical `.github/agents/REGISTRY.md` on `main` shows the Curator trigger with `workflow_dispatch`; the `maintainer/logs` REGISTRY mirror still shows the older row. The mirror is not an output artifact under this contract.
9. **#889/#774 and #891/#890, #773, #885, #887, #883, #884 stay landed and verified** (see the archive below). Never re-gate.
10. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
11. **Registry fluctuation:** 12 zero-cost ids (11 `-free` plus `big-pickle`); `flint-40b-free` retired and `flint-v1.1-free` added earlier. Pin and all three ladder rungs resolve. Dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
12. **Queue zombies:** the 7 queued zero-job zombies (3x 2026-09-25, 1x 2026-10-05, 3x 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
13. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
14. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI may post the raw error as a public comment before the workflow's own comment step. A single occurrence needs no dispatch.
15. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, test-forward, tester-approval-handoff, eval-handoff, eval-completion, completion-fan-out, auto-retry, merge-completion, quota-wall intake/cap, heartbeat, duplicate event delivery, audit-handoff, and failed-workflow triage all wake the Maintainer more than once per event. All are self-healing.
16. **Lab crash class (watch):** the 12-09 #742 rounds were provider-wall deaths (FreeUsageLimitError). The 20:18Z #893 triage death is the same wall class. A wall death is capacity, not code: the next schedule tick or heartbeat re-arms once. If a non-wall crash recurs twice with the same signature, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
17. **Schedule/heartbeat throttling watch (updated 12-11):** the 12-09 11:52-20:10Z gap, the 12-10 02:32-10:30Z gap, the 27.4h auditor gap into the 13:29Z run, the ~3-hour session gap ended by the 12-10 heartbeat, the 12-10 17:18Z -> 12-11 03:50Z ~10h31m gap, the 12-11 03:57Z -> 08:34Z ~4h38m Maintainer-cron gap covered by the recover heartbeat, the 12-11 08:41Z -> 14:47Z ~6h06m silence ended by the audit handoff, and the 12-11 14:58Z -> 20:35Z ~5h37m silence ended by this schedule tick all show that schedules can go silent for many hours. Record each gap as #836 evidence; do not rely on the 20-minute schedule alone.
18. **Heartbeat watch (updated 12-11):** the threshold is 90 minutes and the marker cooldown is 90 minutes. The 08:34Z run was a legitimate heartbeat wake. This 20:35Z run is a schedule tick, not a heartbeat; its fresh STATE stamp re-arms the 90-minute window. No heartbeat is owed now.
19. **Board #70:** the 14:13:13Z 12-10 audit, the 14:25Z triage notes, the 17:16:10Z 12-10 heartbeat marker, the 08:34:33Z 12-11 heartbeat marker, the 14:46:44Z daily audit, the 14:58Z triage notes, and this run's signed wall/triage note are the newest; no duplicate is owed.
20. **Preview state:** production 200 on `26581d8e2`; deployment `8429097182` success; the #892 preview is retired (404, expected after merge). The parked branch's preview remains staged.
21. **Merged-lane archive (never re-open, never delete):** #892/#742 (`26581d8e2`), #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). The earlier #742 round landed as PR #745 (2026-11-21T06:48:48Z).
22. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity plus GitHub cron throttling. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a deploy race, a wall death, a missed cron tick, or a covered heartbeat.
23. **QA-cap watch:** #892's tester run took about 17 minutes and approved.
24. **Quality-cap watch:** #892 scored 9.82 in about 27 minutes. The eval cap remains 150/180 with the #874 guard.
25. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, #891, and #889 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue close -> post-merge deploy green. #892 is the protected-path variant: it landed through the PAT-backed sweep at `26581d8e2`, closed #742, preserved the branch, and the workflow's own pages dispatch went green after the push-triggered run was superseded.
26. **#889 repair history (historical):** the `c036e398c` repair replaced the block-start classifier with the GFM terminator set and expanded the fixture to 30/30; the first forwarded dynamic pass died on the wall; the 06:57Z re-arm produced the 07:44Z approval; the eval approved it 9.8/10 at 08:31Z; it merged at 08:35Z. The only recorded residual is the ASCII-control-prefix class (R1), folded into #742.
27. **#892 repair history (closed):** round 1 `f74d17351` added the 77-step launcher + R40 + pin updates and was reviewed at 00:20Z (changes requested: ledger + stale R1-R39). Round 2 `99b3b673f` fixed both findings at 00:33:32Z; review attempt 1 crashed at 00:44Z without a verdict; auto-retry 1 approved at 01:19:42Z/49Z and forwarded `/oc test`; tester `48447467717` approved at 01:36:37Z/39Z; the quality draw `48451035050` approved 9.82/10 at 02:12:30Z/33Z; the owner-PAT sweep in run `48454617254` merged it at 02:23:56Z as `26581d8e2` and #742 closed; run `48456142057` verified the landing; the 10:30Z standby run published `bdbfa513`; the 14:13Z audit-handoff run published `a5e2ec80`; the 17:16Z heartbeat run published `49bddce1`; the 12-11 03:50Z schedule run published `7e5e6d80`; the 08:34Z heartbeat run published `bd5b7930`; the 14:47Z audit-handoff run published `3d4799906`; the 20:18Z issues-run wall-died and published the marker `6b3990cb`; this 20:35Z schedule run performed the #893 triage, dispatched the lab lane, and posted one board note.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR directly, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push. Workflow-file PRs still merge through the hardcoded PAT sweep; non-workflow PRs may merge in-session with `--match-head-commit`.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval, and never bypass branch protection.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable in this run.

### Trigger and token discipline

- Use only the agent trigger comment formats; correct token, correct target, own line. Never a freeform issue ask.
- The #775 rule: no inline trigger tokens in board notes, pings, or issue bodies. Trigger comments are the only place a token may appear.
- A ping triggers no agent dispatch; it is for the record and the humans. One ping per target per run.
- Do not claim a wall or lane is clear until multiple runs actually complete; correct false claims in the same thread first.
- Overlapping Maintainer sessions: before re-arming any lane, read the target threads for triggers newer than the loaded memory and treat them as live. A later session must not duplicate an earlier session's dispatches.

### Review, test, and merge gates

- Ship only on green build + CI, complete test suite with no new failures, behavior evidence, responsive accessibility, unified 8px spacing + iconography, and security.
- A failed build or CI is never acceptable just because it was already failing.
- Verify the CI workflow covers the pushed commit and required checks are green. Never merge with an in-flight required check or while the mergeable flag is `UNKNOWN`; re-read the head and the rollup immediately before merging.
- Required checks only: deploy, test (ubuntu-latest, windows-latest, macos-latest), e2e.
- Merge preference is rebase for this lane; the owner-credential sweep uses rebase then merge fallback with `--match-head-commit`.
- Ambiguous-rest notation: the eval/review agent comments carry a machine-readable decision block; read it before acting.
- Follow-up issues belong to the Owner, not the Maintainer.
- Do not dispatch a new project when all 3 project slots are full; record a wishlist item instead.

### Audit lane rules (current, from #798 and its reviews)

- Drive the pipeline but cap the audit loops: each lane gets at most two rounds per target, and max eight workflow triggers per PR or issue per Maintainer run. Fan out only when a leg is wall- or timeout-bound, the PR is freshly pushed, a gate flipped, a review branch awaits merge, CI healed, the PR is reopened, or a human asks. A wall always wins; no same-IP retry.
- The audit checks run in order: every run first confirms main is deployed and the site is reachable; then current-main issues and every open PR's rollup (missing/unknown checks block a merge); touching any protected path makes the branch lab-owned and requires the tester/evaluator chain; a PR with zero agent comments or all-green state is suspect; every check read must come from the PR's actual head, not the base; mergeable `UNKNOWN` waits for GitHub to resolve it; re-read the head immediately before merging; verify the merge conclusion; never cancel an in-flight required check; never `--admin` merge.
- The audit artifact contract: the payload files are `.maintainer/decision.json`, `comment.md`, `log-entry.md`, `state.md`, `personality.md`; `emergency.json` is revival-only. Write them, then stop.
- Liveness: `Last updated: <ISO8601 with minutes> by run <github.run_id>` exactly. Use `date -u`; a stale stamp must not continue.
- The log is append-only and never partial: carry the FULL day file and append; preserve what you found. The publish step hard-gates the six files, scans for leaked credentials, and recomposes on a fresh tip with keep-both semantics.
- The brain mounts read-only; edit workflows, not the brain. The anti-race retry re-materializes the brain and reapplies the delta on a fresh tip.
- The owner PAT lives in `.env` and is loaded by the hardcoded `pat-commit` step; never print or reference the value, and keep the `.env` gitignored. Unset PATs in agent shells fail closed (#742/agent-hsp).
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR or issue, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.
- The full audit is heavy (about 12 minutes) and emits multi-KB PASS lines; redirect its output to a file and grep the summary. Tree-identity checks are a valid substitute when the bytes are provably identical.

### Contract and memory

- This run was a schedule wake with a new Owner issue and a failed sibling triage run: the legal step was to re-survey fresh, perform the #893 triage with the lab dispatch, post one signed board note, refresh the liveness stamp, and restore the full STATE after the sibling's marker-only commit.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a run with no target and no new fact may stand down without a public post.
- #892/#742 merged at `26581d8e2` and #742 closed; #889 merged at `c8d9ef527` and #774 closed; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed. The provider wall plus runner-queue latency, runner teardowns, GitHub cron throttling, duplicate event delivery, and the deploy artifact race are the operational constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged pending #893.
- #831 is functionally complete but stays open for the owner-requested live scratch canary; do not close it or dispatch it on your own.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Verify the #893 lab dispatch: the owner-posted trigger should appear on #893 and a laboratory run should start. If there is no trigger and no live or queued laboratory run, dispatch exactly one `lab` re-arm on #893; do not arm a third while one is live.
2. If the laboratory run wall-dies, follow #754/#820 (no same-IP retry; bounded recovery or the next schedule tick re-arms) and record the wall in STATE/log. A second wall+stall death of the same signature is a flap: route laboratory hardening with both run links.
3. Standby otherwise: re-survey fresh, confirm nothing changed on #821 or the parked issue set, and output `[]` unless a human, a failure, or a new issue demands action.
4. Do not re-gate, re-merge, or delete #892/#742 or any archived lane. Do not touch the merged branch.
5. Keep the R40/doc hardening observations owner-led; #893's prompt/docs cleanup may absorb the model-example items. Do not create a follow-up issue unprompted.
6. Keep #831 open with the recorded disposition; #836 waits for the Owner; the Maze Chase set and #821 stay parked.
7. Verify this session's publish advances `maintainer/logs` past `6b3990cb` with the appended `logs/2026-12-11.md` entry and the STATE stamp `2026-12-11T20:47Z by run 48870391696`.
8. Re-check at each wake: the model registry (12 zero-cost; pin plus three rungs live; after #893 lands, Muse plus the ladder), the allowlist (19/19 repo-owned), the Pages deployment, the queue/held-run counts, and the wall/heartbeat/cron health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
9. Do not re-dispatch a heartbeat or the deploy. No `emergency.json`: the maintainer workflow is alive, the pin/ladder are live, and the outage class is provider capacity plus cron throttling.

## Open questions

1. Did the Owner intend #893's "return the lab to a stable, functioning state instead of the ongoing infra self-hardening loop" to also pause any further self-hardening lab rounds? This run treated it as the scope of the model-pin switch only, plus the no-new-issue rule already in force. The Owner's wording should be honored; if a later auditor/lab proposes another infra round, weigh it against that directive first.
2. Is the memory REGISTRY mirror (Curator row without `workflow_dispatch`) worth a refresh, given it is not an output artifact under the current contract?
3. #831: the only residual is the owner-requested live scratch canary on the Maintainer and `pull_request`/`workflow_dispatch` wake paths. It is structurally owner-led because only the owner-triggered arm can exercise the Maintainer wake. Does the Owner want that canary run, or is the shipped sanitizer plus the two independent reproductions enough to close the issue?
4. The GitHub cron/heartbeat starvation is now compounded by the first wall death since 12-09 (the 20:18Z triage run). It remains part of the Owner's #836 capacity decision; the Muse Ember switch (#893) may reduce provider stalls but not GitHub cron throttling.
5. #821: should the recovered capacity be used to run the one fresh head-bound review the audit named, or should the lane stay parked until the Owner settles #836? This run kept it parked because the Owner has not asked and the new directive specifically targets the model layer.
