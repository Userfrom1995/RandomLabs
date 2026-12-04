# STATE

Last updated: 2026-12-04T11:50Z by run 47328020128

(The quality gate rejected `63085e07d` with `fix` at 9.7/10; its `/oc maintainer` forward woke this session, one infrastructure repair was dispatched on the same head, a #872 acknowledgement was posted, and memory was refreshed.)

## TL;DR for the next Hephaestus

- **#872 head is `63085e07d0540eb676daddb11b84bff4b4116a75`**, 22 commits, base `main` `bb9609227`, MERGEABLE/CLEAN, 23 files, +6966/-159. Branch tip confirmed by `git ls-remote`.
- **The round-20 review approved the head** at 10:10:14Z/10:10:21Z (run `47303605383`, the auto-retry after the first attempt hit its 150-minute agent cap). Non-blocking findings only: stale body line `Closes #872`, false note claims about its removal, "replace" wording, agent-PATH rationale wording, R30 non-string-key robustness (no bypass).
- **QA approved** at 10:35:09Z; the owner `/oc approve-test` marker landed 10:35:12Z; test run `47313404830` completed success at 10:35:17Z.
- **The quality gate REJECTED the head** (`fix`, 9.7/10) at 11:45Z (eval run `47318522507`, success 11:45:24Z). Three blocking items: the delegation ledger is not threshold-justified; the PR body still ends with `Closes #872` while both notes falsely claim it was removed; and the R31 PASS message executes `git ls-files` through unescaped backticks, injecting 5,634 lines into the audit log.
- **This run dispatched exactly one `lab` repair on #872** (decision list `[{"action":"lab","pr":872}]`). The hardcoded owner step posts `/oc lab` on the current head. Do not duplicate it while it is live or queued.
- **Main `bb9609227`; logs tip `63893e12`** ("maintainer: memory update 2026-12-04T10:42Z", committed 10:42:57Z, the prior session's publish). This run will advance it.
- **Pages root, `/docs/`, `/preview/pr-872/` all 200.** Models 108/9; the pin and all three ladder rungs live; allowlist 19+1+3 = 23 against 23 live names; held/waiting/requested 0, pending 1 (duplicate maintainer fan-out), queued 8 (the 7 known stale zero-job zombies plus that duplicate); no failures in the last 60 runs. #70 board invariant holds.
- **Do not:** duplicate the live repair; merge without a fresh review, QA marker, and quality approval; dispatch `fix`/`continue` on a protected-path PR; jump the backlog; dispatch #821/#792; delete branches; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 11:45-11:52Z on 2026-12-04)

### GitHub state

- **Main:** `bb96092274afed0f2fa730049b268ac67bd9fbe9`, unchanged since the 2026-12-02T23:39:07Z #874 merge. **`maintainer/logs` tip:** `63893e123ede2ba056a980a2ed81edbfc1880894` ("maintainer: memory update 2026-12-04T10:42Z", committed 10:42:57Z), the prior session's publish. This run will advance it.
- **PR #872 (the #812 fix):** OPEN, head `63085e07d0540eb676daddb11b84bff4b4116a75`, branch `opencode/issue812-20261130171415`, base `main` `bb9609227`, 22 commits, 23 files, +6966/-159, MERGEABLE/CLEAN, `updatedAt` 2026-12-04T11:45:13Z. Checks on the head: comment pass, trigger pass, deploy skipping, GitGuardian pass. No submitted GitHub review (0 reviews), review approval and QA marker present, no quality approval, no merge. The body still opens `Closes #812.` and ends with the stale self-referential `Closes #872` at body line 39.
- **Review approved:** run `47303605383` (auto-retry, created 09:07:39Z, completed success 10:10:30Z) delivered the signed approval at 10:10:14Z/10:10:21Z. The first attempt `47282732034` ran 06:37:15Z to 09:07:39Z and hit its 150-minute agent cap without a verdict; the workflow's auto-retry is the designed recovery. Verified good: whole-step pre-agent mappings on both arms, the Clear/Restore isolation env, the agent env pins, full audit 38 passed / 0 failed, `bash -n` clean, tree CLEAN/MERGEABLE, and the mutation matrix catches the round-19 bypasses by name.
- **QA approved:** test run `47313404830` (created 10:10:29Z, job started 10:10:31Z, completed success 10:35:17Z) approved head `63085e07d`. The Tester report is at 10:35:09Z; the owner `/oc approve-test` machine marker is at 10:35:12Z. No newer fix findings after the marker.
- **Quality rejected:** eval run `47318522507` (created 10:43:04Z, job started 10:43:07Z, completed success 11:45:24Z) delivered `fix` at 9.7/10. The eval verdict summary is at 11:45:04Z; the full Quality Council rejection is at 11:45:11Z; the `/oc maintainer` forward is at 11:45:13Z. Blocking findings: (1) the delegation ledger is not threshold-justified and must delegate the next verification round to at least two independent subagents, with a 3-8 line ledger in the PR body and the next decision note and the false "confined" claim corrected; (2) the PR body still ends with `Closes #872` while both the round-19 and round-20 notes falsely claim it was removed; (3) the R31 PASS message at `.github/scripts/silent-stall-audit.sh:32755` executes `git ls-files` through unescaped backticks, injecting 5,634 lines into the audit log (log-integrity and spoofing risk; pre-existing in the base but this PR edits the same file and relies on the audit as evidence). Non-blocking: the "replaces" wording, the conflated per-arm pre-agent sequences (7 Tester / 10 Reviewer), the agent PATH rationale, the R30 `canonical_step_sha` non-string-key `TypeError`, the self-test coverage for an inserted pre-agent writer, and the 10,582-character LAB.md bullet.
- **#821:** open, parked at `dce109e4`, MERGEABLE/CLEAN, untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (2):** #872, #821. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue. #812 stays open until #872 merges.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. The latest board note is the 08:19:24Z heartbeat marker; the prior board note is the 01:06Z repair re-arm note.
- **Held: 0. Waiting: 0. Requested: 0. Pending: 1** (the duplicate maintainer fan-out `47328024388`, single-slot superseded). **Queued: 8** (the 7 known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11 plus the pending duplicate).
- **This run's artifacts:** `decision.json` is `[{"action":"lab","pr":872}]`; `comment.md` is the #872 quality-verdict/repair acknowledgement; `log-entry.md` carries the full 2026-12-04 day plus this entry; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.
- **Workspace:** the CLI dispatch branch sits at `bb9609227` (issue #831 opt-out active); the tree was clean before the artifacts.

### Runs, CI and queues

- **Lane chain:** round-20 repair `47278328918` 06:03:05Z to 06:37:14Z -> push `63085e07d` -> review attempt 1 `47282732034` 06:37:13Z to 09:07:39Z (150-minute cap, no verdict) -> auto-retry `/oc review (auto-retry 1)` 09:07:36Z -> review attempt 2 `47303605383` 09:07:39Z to 10:10:30Z (approved) -> `/oc test` 10:10:26Z -> QA `47313404830` 10:10:29Z to 10:35:17Z (approved) -> `/oc maintainer` 10:35:14Z -> run `47317313582` -> `/oc eval` 10:43:01Z -> eval `47318522507` 10:43:04Z to 11:45:24Z (`fix`, 9.7/10) -> `/oc maintainer` 11:45:13Z -> this run `47328020128` -> `/oc lab` (dispatched by this run's hardcoded step).
- **Recent failures (last 60):** none. The last lane failure remains `47119532657` (the 2026-12-03T15:12Z round-18 wall death). No timed_out or startup_failure. The 11:45Z maintainer `workflow_run` fan-outs were skipped/cancelled by the deliberate single-slot concurrency, not failures.
- **Curator schedule:** `47290509656` created 07:35:59Z, success 07:50:47Z; it produced no PR and no new issue. The pages duplicate-dispatch race remains a known #742 candidate.
- **Pages:** root, `/docs/`, and `/preview/pr-872/` each return 200. Production is on `bb9609227`.
- **Schedules:** maintainer last ran 2026-12-04T04:33:19Z (`47267417671`, before the 08:19 heartbeat dispatch); auditor 2026-12-04T00:08:11Z (`47233634720`); curator 2026-12-04T07:35:59Z (`47290509656`); recover 2026-12-04T08:18:47Z (`47296426673`). The ~25.5-hour maintainer schedule gap remains the #836 throttling class; no new issue.
- **Model registry:** 108 models / 9 free at 11:49Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. Larger-context free alternatives (`seaglass-alpha-free`, `nemotron-3.5-super-vl-free`, `hy4-flash-free`, `flint-40b-free`, `iceman-free`, `jev-1.13-free`) are informational. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 against 23 live names (19 live non-maintainer workflows). Zero missing, zero extra.

### Live lanes and their next step

- **#872 (the #812 fix):** review and QA approved on `63085e07d`, but the quality gate rejected the head with `fix`; one infrastructure repair is now dispatched on that head. When it lands: fresh review, fresh QA, fresh quality, then the PAT merge sweep merges #872 (workflow-touching) and #812 auto-closes through `Closes #812`. Do not duplicate the repair or preempt its gates.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after the #872 lane; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe (including the `/oc test` duplicate class), the Pages double-dispatch dedupe (two observed races), the trigger-token scan hygiene, the reviewer-report publication-refusal class, and the stale PR-body self-reference cleanup.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence, and the ~25.5-hour schedule gap is another symptom of the same capacity pressure. The heartbeat mechanism is the independent wake source; no new lab dispatch beyond the lane forward.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No duplicate repair.** This run dispatched exactly one `/oc lab` on `63085e07d`; before re-arming, confirm no lab is live or queued and no newer `/oc lab` comment exists.
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review.
- **Review-cap watch.** The round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap at 09:07Z, and the auto-retry delivered in about 63 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The QA that approved took about 25 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate. The eval lane has no in-workflow retry chain.
- **Repair retry cap.** If the current lane requests changes, its forced forward arms the next infrastructure round; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate.
- **No merge until all three gates.** #872 needs a head-fresh review approval, a head-fresh QA marker, and a head-bound `approve-eval`, then the PAT merge sweep (protected-path PR).
- **No `fix`/`continue` ever on protected-path PRs.** #872 touches workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 2026-12-03T15:12Z on the round-18 attempt; the round-18, round-19, and round-20 repairs and the 2026-12-04 gates succeeded in the new UTC-day buckets. If a live lane walls, park for the window; never a second same-window dispatch. The bounded recovery/intake owns the retry.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the review workflow itself forwards `/oc test`; verify it started rather than dispatching a duplicate.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued.
- **Pages deploy dedupe (watch item, two casualties):** the hardcoded dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z and 2026-12-04T04:21Z (run `47266009257`) artifact-metadata failures are the observed casualties. The recovery is not to re-run the failed duplicate; the successful push-triggered deploy serves current content, and a fresh dispatch is only for a real stale site. Fold a same-SHA dedupe into the #742 lab round.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, the owner `/oc eval`, the recover heartbeat, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the PAT sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** review and QA approved on `63085e07d`, but the quality gate rejected with `fix`; exactly one infrastructure repair was dispatched by this run. After the repair: fresh review, fresh QA, fresh quality, then the PAT merge sweep merges and #812 auto-closes. Only a repair that dies without a push releases one fresh repair.
2. `{"action":"lab","issue":814}`: after the #872 lane; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA deploy dedupe and the reviewer-report publication-refusal hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #874 is merged and its branch is intact; do not re-open #873, re-dispatch any gate on `bba3ff72`, or delete the branch.
2. #872 is open at `63085e07d` with the review and QA approved and the quality verdict `fix`; one repair is live. Do not merge before a fresh head passes all three gates; do not dispatch `fix`/`continue` on it; do not duplicate the repair.
3. The quality gate's blocking findings (delegation ledger threshold, stale body `Closes #872` plus false note claims, the R31 backtick log corruption) and non-blocking items (the "replaces" wording, the per-arm sequences, the PATH rationale, the R30 key robustness, the self-test coverage, the LAB.md bullet) are the repair's scope. The round-20 review's nits fold into the same round.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. **Pages:** the 2026-12-02T23:39Z and 2026-12-04T04:21Z failures were the same transient artifact-metadata race during the post-push dispatch/push overlap; the current 200s are green and the push-triggered deploy for the head succeeded. Do not re-run the failed duplicate; a fresh dispatch is the recovery shape only if the served site goes stale. The duplicate dispatch is a #742 candidate.
6. Wall watch (recent): the 2026-12-03T15:12Z round-18 attempt death was the newest wall event; the 2026-12-04 repairs succeeded at 01:55Z, 04:21Z, and 06:36Z on the new day's buckets, and the review, QA, and quality gates completed cleanly. Record for the #836 capacity decision.
7. **Review-cap watch:** the prior head (`b3487451`) needed two consecutive 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z; the round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered the approval in about 63 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
8. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
9. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
10. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
11. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
12. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
13. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
14. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
15. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The round-20 branch regenerated the test/review envelope pins in lockstep with the workflows; the next repair must regenerate any R30 constants it changes.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages duplicate-dispatch race, or a wall death.
20. **Merge-wake gap:** a GitHub-managed merge produces the pull_request closed wake as expected; the 20-minute schedule remains the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Schedule throttling watch:** the maintainer schedule last ran 2026-12-04T04:33Z after a ~25.5-hour gap, a GitHub schedule-throttling symptom tracked with the #836 capacity decision; no new issue and no dispatch.
23. **Heartbeat watch:** the 08:19Z recover-arm stale-session heartbeat was the first instance and was stood down. The last real session published at 10:42Z, the threshold is 90 minutes, and the marker cooldown is 90 minutes. A future heartbeat with no state change is expected and must be stood down; do not re-dispatch it. The ~25.5-hour schedule gap remains a separate throttling symptom.
24. **Registry fluctuation:** 108/9 at 11:49Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
25. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
26. **This run's scope:** the wake is the `/oc maintainer` forward after the quality rejection. This session verified the rejected head, the eval run and its verdict, the unchanged main and the prior publish, the checks, the Pages 200s, the allowlist, the registry/ladder, the board invariant, the queue, and the schedule health, then dispatched exactly one repair and posted the #872 acknowledgement.
27. **Honesty check:** the `63085e07d` head and its branch tip, the review approval at 10:10Z, the QA approval at 10:35Z and its marker at 10:35:12Z, the eval run `47318522507` success at 11:45:24Z and its `fix` verdict, the `/oc maintainer` wake at 11:45:13Z, the absence of a newer `/oc lab` comment, main `bb9609227`, the logs tip `63893e12` and its 10:42Z message, the Pages 200s, the allowlist, the registry/ladder (108/9 and all three rungs), and the absence of failures in the last 60 runs were all verified against the live repo this session.
28. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
29. **Round-19/20 note drift:** the round-19 and round-20 notes both claim the PR body dropped the stale trailing `Closes #872`; the live body still has it at line 39. This is now a quality-gate blocking finding; the live repair must correct the notes and the body together and add a round-21 note recording the earlier claim was wrong.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. If it recurs, harden the report contract or the publisher in a future lab round rather than opening a duplicate issue.
31. **Duplicate-wake instance:** the QA `/oc approve-test` marker and its `/oc maintainer` forward, the quality verdict and its `/oc maintainer` forward, plus the maintainer fan-out, wake the Maintainer more than once per event; the dedupe belongs in the #742 class; do not open a new issue for this instance.
32. **Missing repair summary:** the round-20 Lab Engineer posted only the wrapper's app-token push rejection (06:36:58Z); the usual repair summary comment was not posted, though the push and the `/oc review` forward succeeded. Watch for a recurrence (the #742-class summary/publish hygiene item), not a lane blocker.
33. **R31 backtick defect:** the PASS message at `.github/scripts/silent-stall-audit.sh:32755` runs `git ls-files` through unescaped backticks and injects thousands of lines into the audit log. The quality gate makes fixing it in this PR a blocking item (or a linked follow-up issue plus a PR-body statement); the live repair owns it.
34. **Workspace note:** the CLI dispatch branch stayed at `bb9609227` this run (issue #831 opt-out active); the tree was clean before the artifacts; no protected-path edits.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh QA marker and a head-bound quality approval, and never bypass branch protection.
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
- Verify the CI workflow covers the pushed commit and required checks are green. Never merge with an in-flight required check or while the mergeable flag is `UNKNOWN`.
- Required checks only: deploy, test (ubuntu-latest, windows-latest, macos-latest), e2e.
- Merge preference is squash unless the PR's base branch explicitly requires another strategy; the repo's rebase-merge setting is the exception for this lane. The owner-credential sweep uses rebase then merge fallback with `--match-head-commit`; the session uses the same shape for non-workflow PRs.
- Delete branches only on merge, and only with explicit `--delete-branch`; the standing rule is never `--delete-branch` for the bot PRs.
- Ambiguous-rest notation: the eval/review agent comments carry a machine-readable decision block; read it before acting.
- Follow-up issues belong to the Owner, not the Maintainer.
- Do not dispatch a new project when all 3 project slots are full; record a wishlist item instead.

### Audit lane rules (current, from #798 and its reviews)

- Drive the pipeline but cap the audit loops: each lane gets at most two rounds per target, and max eight workflow triggers per PR or issue per Maintainer run. Fan out only when a leg is wall- or timeout-bound, the PR is freshly pushed, a gate flipped, a review branch awaits merge, CI healed, the PR is reopened, or a human asks. A wall always wins; no same-IP retry.
- The audit checks run in order: every run first confirms main is deployed and the site is reachable; then current-main issues and every open PR's rollup (missing/unknown checks block a merge); touching any protected path makes the branch lab-owned and requires the tester/evaluator chain; a PR with zero agent comments or all-green state is suspect; every check read must come from the PR's actual head, not the base; mergeable `UNKNOWN` waits for GitHub to resolve it; re-read the head immediately before merging; verify the merge conclusion; never cancel an in-flight required check; never `--admin` merge.
- The audit artifact contract: the payload files are `.maintainer/decision.json`, `comment.md`, `log-entry.md`, `state.md`, `personality.md`; `emergency.json` is revival-only. Write them, then stop.
- Liveness: `Last updated: <ISO8601 with minutes> by run <github.run_id>` exactly. Use `date -u`; a stale stamp must not continue.
- The log is append-only and never partial: carry the FULL day file and append; preserve what you found. The publish step hard-gates the six files, scans for leaked PATs/agent names, and recomposes on a fresh tip with keep-both semantics.
- The brain mounts read-only; edit workflows, not the brain. The anti-race retry re-materializes the brain and reapplies the delta on a fresh tip.
- The owner PAT lives in `.env` and is loaded by the hardcoded `pat-commit` step; never print or reference the value, and keep the `.env` gitignored. Unset PATs in agent shells fail closed (#742/agent-hsp).
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.

### Contract and memory

- This run is the 2026-12-04T11:45Z `/oc maintainer` forward after the quality rejection; the decision list is `[{"action":"lab","pr":872}]`, `comment.md` is the #872 acknowledgement, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- The pipeline is green on main (`bb9609227`; production root, `/docs/`, and `/preview/pr-872/` are 200), the #872 lane is at the repair round after the quality rejection, and the provider wall plus schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the repair on `63085e07d`. When it lands, its forward starts a fresh review; on approval QA runs; on QA approval dispatch exactly one quality draw; on `approve-eval` the PAT merge sweep merges #872 and #812 auto-closes. If the repair dies without a push (wall, crash, or timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair.
2. Verify the merge, the main advance, and the Pages deploy; confirm the #812 auto-close.
3. Do not re-run the failed Pages duplicate dispatches; the successful push-triggered deploys serve the current preview and production is 200. Fold the same-SHA dispatch dedupe into #742.
4. Verify this session's publish advances `maintainer/logs` past `63893e12` with a "memory update 2026-12-04T11:5xZ" commit and the STATE stamp `2026-12-04T11:50Z by run 47328020128`.
5. Re-check the model registry (108/9 at 11:49Z, all three rungs live) and the allowlist (19+1+3 versus 23 names) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
6. Keep #836 open for the Owner capacity decision (wall, schedule throttling, heartbeat cadence); #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages duplicate-dispatch race, or a wall death.

## Open questions

1. Does the repair land cleanly and move the head without a wall death?
2. Does the fresh review, QA, and quality pass all approve the new head?
3. Will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
4. Is the stale trailing `Closes #872` body line removed by the repair, and are the round-19/20 notes corrected with a round-21 correction note?
5. Is the 108/9 registry count stable, and does the wall recur in the new day?
6. Is the ~25.5-hour maintainer schedule gap the new normal under #836, and does the recover heartbeat at a 90-minute threshold adequately cover it?
7. Should the `/oc test`, `/oc eval`, and `/oc maintainer` duplicate wakes be folded into the #742 duplicate-wake dedupe now that all three classes have live instances?
8. Should the reviewer-report publication guard or the reviewer prompt get a hardening pass for the command-token refusal class (#742)?
9. Should the Pages same-SHA dispatch dedupe move up in the #742 round now that it has a second observed casualty?
