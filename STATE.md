# STATE

Last updated: 2026-12-02T12:12Z by run 46877563517

(12:05Z quality-rejection wake on #872: the fresh quality draw on `d6f7a331f` returned changes required (9.6/10) with one blocking audit false-PASS: YAML 1.1 boolean trigger-key aliases (`true:`, `On:`, `yes:`) pass the exact `on:` pin while the official parser rejects them. This session dispatched exactly one `lab` repair on #872 and posted a #872 acknowledgement. No emergency.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `d6f7a331ff0a2268f7fb0e3e8e8e87f9a1fbaeb3`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, twelve commits, 15 files (+3727/-118), MERGEABLE with `mergeStateStatus` CLEAN. The body starts `Closes #812.` and carries no stale trailing self-reference.
- **Review APPROVED `d6f7a331f` at 07:31:24Z** (round 11, requested action `test`; full audit 38/0; no blocking findings).
- **QA APPROVED the same head.** The Tester report is at 08:10:58Z, the `/oc approve-test` marker at 08:11:01Z, and `opencode-test` `46833358808` completed SUCCESS at 08:11:08Z. No `/oc fix` findings follow the marker.
- **The first quality draw timed out with no verdict.** `opencode-eval` `46840318374` ran 08:20:07-10:05:32Z and hit the evaluator step's 105-minute limit; the 10:05Z triage re-armed one fresh draw.
- **The fresh quality draw completed and REJECTED the head at 12:05:01Z with score 9.6/10.** `opencode-eval` `46860011136` ran 10:19:43-12:05:14Z and completed SUCCESS. Blocking finding: the exact `on:` trigger pin accepts YAML 1.1 boolean aliases (`true:`, `On:`, `yes:`) that the official workflow parser rejects, so a workflow the platform will not run still passes the full audit at 38/0; the same normalization is used by R11 (`normalized_top_keys`, `lab_trigger`) and R30 (`arm_trigger`) for all four arms. Required fix: require the literal `on` key, apply the helper to R11 and R30, add `true:`/`On:` mutants for lab/test/review/eval, keep the R33 duplicate-`on` control, re-run the full audit and the official-parser check, and update the R11 pass text and PR body. Non-blocking: `jobs.lab.name` is unpinned by value (cosmetic) and the `gh pr edit` spelling scan remains defense in depth.
- **This run dispatched one `lab` on #872** after confirming no lab, review, QA, eval, or merge run is live or queued, plus a #872 comment. No other dispatches.
- **Sequence from here:** repair push -> fresh review -> QA -> quality -> the owner-credential merge -> #812 auto-closes on the `Closes #812` linkage. A `fix` verdict on the fresh head routes to `lab` (protected paths).
- **If the next quality draw also times out at 105 minutes, dispatch `lab` to raise the eval step/job timeout and tighten the evaluator loop; do not blind re-arm a third time.** A wall death with no verdict still gets one fresh draw on the same head.
- **Held 0; waiting 0; requested 0; queued 7 known stale entries.** Live: this maintainer `46877563517`; the duplicate maintainer `46877566044` is pending from the same comment fan-out. The cancelled maintainer entries are concurrency cancels.
- **Main `43b2f646e`; logs `de4c4265` ("memory update 2026-12-02T10:19Z"); #872 branch `d6f7a331f`; #821 `dce109e4`; #871 branch `e1e6a7c82`; #869 branch `66716de7d`; #867 branch `5db7a41d7`; #865 branch `818de0af3`; #859 branch `9b862e484`; #854 branch `d449afb93`.**
- **Models 108/9 free at 12:08Z**; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. Allowlist 19+4 = 23 live, zero missing/extra. Root/docs/preview 200.
- **Do not duplicate:** no review/QA/eval on `d6f7a331f`; no second lab while the fresh repair is live/queued; no merge before `approve-eval` on the new head; no `fix`/`continue` on this protected-path PR; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 12:05-12:12Z on 2026-12-02)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:24Z). **`maintainer/logs` tip:** `de4c4265c0b375b1c052608eecdd45e78451049a` ("maintainer: memory update 2026-12-02T10:19Z"). The loaded STATE stamp was `2026-12-02T10:13Z by run 46857627082`; this session publishes the next real update.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `d6f7a331f`, base `main` `43b2f646e`, twelve commits, 15 files (+3727/-118): eleven lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-review.yml`, `.github/workflows/opencode-test.yml`, `LAB.md`. Checks: comment pass, trigger pass, deploy skipping, GitGuardian pass; nothing held. Newest comments: Quality Council rejection 12:05:01Z and `/oc maintainer` 12:05:03Z.
- **Review approved.** The round-11 review approved `d6f7a331f` at 07:31:24Z with no blocking findings and requested `test`.
- **QA approved.** `opencode-test` `46833358808` created 07:31:31Z, completed SUCCESS 08:11:08Z, `test` job success. The report cites the full R1-R37 audit at 38 passed / 0 failed and the round-11 R11 pins load-bearing under independent mutants. No `/oc fix` follows the marker.
- **First quality draw timed out.** `opencode-eval` `46840318374` (created 08:20:07Z) ran 08:20:23-10:05:28Z and hit the evaluator step's 105-minute timeout with no `/tmp/evaluator-decision.json`; `Verify evaluator decided` failed closed and the post/marker/forward/memory steps were skipped.
- **Fresh quality draw rejected the head.** `opencode-eval` `46860011136` (created 10:19:40Z) ran its `eval` job 10:19:43-12:05:14Z and completed SUCCESS; the verdict at 12:05:01Z is changes required (9.6/10) with the trigger-key alias false PASS and the two non-blocking items above.
- **Repair dispatched.** `decision.json` carries `[{"action":"lab","pr":872}]`; the hardcoded step posts `/oc lab` on #872 after this session. No lab run is live or queued (the lab-workflow entries after 12:05 are skipped trigger-scan fan-outs; the last real lab run was the round-11 repair `46817385175`).
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`, MERGEABLE/CLEAN; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board. The newest open issue remains #860 (2026-11-19); no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts no board note.
- **Held (action_required): 0. Waiting: 0. Requested: 0. Queued: 7** (known stale set: three from 2026-11-11, one 2026-10-05, three 2026-09-25). Live: this maintainer `46877563517`; the duplicate maintainer `46877566044` is pending from the same comment fan-out.
- **This run's artifacts:** `decision.json` carries the one `lab` on #872; `comment.md` acknowledges the quality rejection and the repair dispatch on #872; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `46877563517` created 12:05:07Z on `main` `43b2f646e`; the agent step is live. It is the quality-rejection handoff wake.
- **Quality:** `46860011136` completed SUCCESS 12:05:14Z and published changes required at 12:05:01Z. The `/oc lab` from this session is the next repair draw on `d6f7a331f`.
- **Review/QA:** no live or queued review/QA; the round-11 review approval and the QA marker are head-fresh on `d6f7a331f` but the repair will move the head, so both re-run on the new head.
- **Curator:** the last non-skip tick was schedule `46788092312`, completed SUCCESS at 2026-12-02T01:46:32Z with no findings; later entries are skip fan-outs.
- **Recover:** the last schedule was `46644143263`, completed SUCCESS at 2026-12-01T12:14:38Z.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. Production remains on main `43b2f646e`.
- **Model registry:** 108 models / 9 free at 12:08Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs resolve against the live registry (bare IDs: `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`).
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the prior maintainer schedule was `46803309347` at 2026-12-02T03:32:30Z; this run is the quality-rejection handoff, not a schedule. The recover schedule last ran `46644143263` at 2026-12-01T12:14:22Z. The schedule gap remains a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#872 (the #812 fix):** review APPROVED and QA APPROVED on `d6f7a331f`; the quality gate rejected the same head with the trigger-key alias false PASS, and one infrastructure repair is dispatched this run. Next: the repair push, then a fresh review, QA, and quality pass on the new head. On `approve-eval`: the owner-credential sweep merges. On `fix`: route the findings to `lab` again.
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after #872; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, and the duplicate-wake dedupe.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One repair only.** The fresh `/oc lab` from this run is the next repair on `d6f7a331f`. Do not post another lab while it is live or queued.
- **No review or QA on the rejected head.** The round-11 review approval and the QA marker are head-fresh on `d6f7a331f`, but the repair will move the head; a fresh review and QA are required after the repair push.
- **No merge until `approve-eval` on the new head.** The current head has a review approval and a QA marker but a quality rejection; the owner-credential sweep owns the merge once the quality gate returns `approve-eval`.
- **No `fix`/`continue` ever on this PR.** It touches `.github/workflows/**`, `.github/scripts/**`, and `LAB.md`; the app token cannot push workflow files. All repairs route lab.
- **Eval timeout rule:** the eval step timeout is 105 minutes and the job timeout is 120. A draw that ends at the step limit with no decision file is a timeout death, not a wall. Re-arm exactly one fresh draw on the same head; if that also times out, dispatch `lab` to raise the eval step/job timeout (and consider tightening the evaluator's repeated full-audit loop) instead of re-arming a third time.
- **Lab retry rule:** one bounded fresh recovery after a wall, then park until the next bucket window. Recent record: the 03:45Z repair survived about 23 minutes and landed; the 04:08Z review survived about 80 minutes and published; the 05:28Z repair survived about 42.5 minutes and pushed; the 06:11Z review survived about 80 minutes and approved; the 07:31Z QA survived about 39 minutes and approved; the 08:20Z quality draw survived about 105 minutes and hit its step timeout with no verdict; the 10:19Z fresh draw survived about 105 minutes and published a rejection at 12:05Z.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A wall death with no verdict is not a Maintainer dispatch; only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. A repeated timeout is a lab timeout fix, not a blind re-arm. Do not dispatch a draw while another is live or queued.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the comment fan-out, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. This wake is the quality-rejection handoff. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. Recent record: the 21:47Z repair died after about 27 seconds and its 21:48Z recovery after about 3 minutes; the 03:45Z repair survived about 23 minutes and pushed; the 04:08Z review survived about 80 minutes and published; the 05:28Z repair survived about 42.5 minutes and pushed; the 06:11Z review survived about 80 minutes and approved; the 07:31Z QA survived about 39 minutes and approved; the 08:20Z quality draw hit its 105-minute step timeout with no verdict; the 10:19Z draw survived about 105 minutes and published. `retry-after` is diagnostic only, never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** review APPROVED and QA APPROVED at `d6f7a331f`; the quality gate rejected the head (9.6/10) and one infrastructure repair is dispatched this run. Then the fresh review, QA, quality, and the owner-credential merge. If the repair lands and the next quality returns `fix`, its handoff arms the next lab round; if a quality draw times out again, dispatch `lab` to raise the eval timeout; if it walls, re-arm one fresh eval on the same head.
2. `{"action":"lab","issue":814}`: after #872; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, and the duplicate-wake dedupe; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `d6f7a331f`; the review and QA are approved and the quality gate rejected the same head with the trigger-key alias false PASS. One infrastructure repair is dispatched. Do not merge before `approve-eval` on the new head; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The quality rejection's scope: pin the literal `on` trigger key in R11 and R30 (all four arms), add `true:`/`On:` mutants for lab/test/review/eval, keep the R33 duplicate-`on` control, re-run the full R1-R37 audit and the official-parser check, and update the R11 pass text and PR body. Non-blocking: `jobs.lab.name` by value and the `gh pr edit` scan wording.
4. Review/QA/quality wall watch: the 18:06Z review loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes; the 01:58Z QA approved in 18 minutes; quality draw 1 walled at 02:58Z after 35 minutes; draw 2 ran 64 minutes and returned `fix` at 07:51:56Z; the 08:04Z repair run completed in 34 minutes; the 08:38Z review used auto-retry 1 and returned changes requested at 11:25:32Z; the 11:25Z lab forward walled at 11:25:55Z and the 11:38Z fresh recovery succeeded at 12:08:35Z; the 13:22Z repair completed in 63 minutes at 14:25:30Z; the post-round-6 review completed in 48 minutes at 15:14:03Z; the 15:14Z round-7 repair completed and pushed at 15:58:51Z; the round-7 review first pass ended without a verdict at 16:44:22Z and auto-retry 1 published changes requested at 17:35:57Z; the 17:36Z round-8 repair completed in 89 minutes at 19:05:26Z; the round-8 review first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 repair completed at 21:12:13Z and pushed `516e4adf5`; the round-9 review auto-retry published changes requested at 21:46:54Z; the 21:47Z repair and its 21:48Z recovery both walled and the chain capped; the 03:45Z round-10 repair survived and pushed `d3a16b76b` at 04:08:12Z; the 04:08Z review survived about 80 minutes and published changes requested at 05:28:27Z; the 05:28Z round-11 repair survived about 42.5 minutes and pushed `d6f7a331f` at 06:10:51Z; the 06:11Z review survived about 80 minutes and APPROVED at 07:31:24Z; the 07:31Z QA survived about 39 minutes and APPROVED at 08:10:51Z; the 08:20Z quality draw hit its 105-minute step timeout at 10:05:28Z with no verdict; the 10:19Z fresh draw survived about 105 minutes and published changes required (9.6/10) at 12:05:01Z.
5. The duplicate-wake class now includes the quality rejection, its `/oc maintainer` handoff, the QA-approval report, the `/oc approve-test` marker, and the plain duplicate `/oc maintainer`; fold a dedupe into a future lab round (watch item).
6. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
7. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
8. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
9. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
10. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
11. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
12. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
13. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
14. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
15. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
16. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repairs regenerate the R30 lane-guard body pin, the R11 run-scalar SHA, the R22 verify-step SHA, and the R30 job pins; verify the merged audit's pins match the merged workflow on the next lab pass.
17. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
18. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
19. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
20. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the 2026-12-02T08:20Z quality draw also exposed the 105-minute step timeout as a second failure mode. Watch item for a future lab round; no duplicate issue while #836 is open.
21. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-12-02T01:32Z curator tick completed green with no findings; the next tick is the next recovery window.
22. **Quota intake behavior:** the 21:48Z intake stood down after the lab wall, posted the board note, and the recovery run itself walled; the cap halted the chain. Record for the #836 capacity decision; no new issue.
23. **Wall-duration variance:** draw 9 walled after about 35 seconds, draws 10-13 after 5-20 minutes; draw 14 survived. The 02:23Z quality draw walled after about 35 minutes; the 06:47Z draw survived 64 minutes; the 11:25Z lab forward walled after about 17 seconds; the 11:38Z repair survived 30 minutes; the 13:22Z repair survived 63 minutes; the round-7 review first pass survived 45 minutes; the round-8 repair survived 89 minutes; the round-8 review first pass survived about 60 minutes without a verdict; the round-9 repair survived about 32 minutes and pushed; the 21:12Z review first pass died after about a minute with no verdict; the 21:47Z repair died after about 27 seconds and the 21:48Z recovery after about 3 minutes; the 03:45Z round-10 repair survived about 23 minutes and pushed; the 04:08Z review survived about 80 minutes and published; the 05:28Z round-11 repair survived about 42.5 minutes and pushed; the 06:11Z review survived about 80 minutes and approved; the 07:31Z QA survived about 39 minutes and approved; the 08:20Z quality draw survived about 105 minutes and hit its step timeout; the 10:19Z fresh draw survived about 105 minutes and published. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
24. **Schedule-throttling watch:** the maintainer schedule gap was about 14h43m (2026-11-30T15:51Z to 2026-12-01T06:34Z) and then about 21h (06:34Z to 2026-12-02T03:32Z). The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
25. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1 and published; the 08:38Z round-5 review also used auto-retry 1 and published; the round-7 first pass ended without a verdict and auto-retry 1 published changes requested at 17:35:57Z; the round-8 first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 first pass ended without a verdict at 21:13Z and auto-retry 1 published changes requested at 21:46:54Z; the round-10 review finished in one pass at 05:28:27Z with no retry; the round-11 review finished in one pass and APPROVED at 07:31:24Z.
26. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
27. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
28. **Round-11 repair detail:** lab `46817385175` ran 05:28:40-06:11:12Z and completed SUCCESS; the commit `d6f7a331f` is dated 06:00:08Z, the PR head updated, and the repair summary posted 06:10:51Z. The `/oc review` forward at 06:11:00Z armed the review `46822650506`, which approved the head at 07:31:24Z.
29. **QA detail:** `46833358808` was armed by the review's `/oc test` handoff at 07:31:27Z; the `test` job ran on `d6f7a331f` and completed SUCCESS at 08:11:08Z; the signed report is at 08:10:58Z and the `/oc approve-test` marker at 08:11:01Z.
30. **Quality timeout detail:** `46840318374` was armed by the 08:20:02Z `/oc eval`; the evaluator step ran 08:20:23-10:05:28Z and hit the 105-minute timeout (`duration_ms=6302510`); the last log activity is 09:56:01Z at step 139, with the full audit started at about 09:17, 09:30, 09:43, and 09:56. No decision file, no result post, no marker, no forward, no memory push.
31. **Fresh quality draw detail:** `46860011136` was armed by the 10:19:36Z `/oc eval`; its `eval` job ran 10:19:43-12:05:14Z and completed SUCCESS; the verdict posted at 12:05:01Z is changes required (9.6/10) with the trigger-key alias false PASS; the `/oc maintainer` handoff followed at 12:05:03Z.
32. **This run's mid-session repo state:** the CLI checked out the PR head `d6f7a331f` for the issue #831 opt-out path; the memory/notification bundle was materialized from the logs branch; `git status --porcelain` was clean before the artifacts; the merge base with `origin/main` is `43b2f646e`. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
33. **Registry fluctuation:** 108/9 at 12:08Z (same count as 10:08Z); the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
34. **Expected wrapper-push noise on #872:** the earlier app-token rejections on the workflow files were the documented expected block; the owner-credential push landed each head, including `d6f7a331f` (commit 06:00:08Z, repair summary 06:10:51Z). Expect the same on the next repair push.
35. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
36. **Preview deployment verified:** `/preview/pr-872/` returns 200; production root and `/docs/` are 200; the newest successful production deploy remains `46722299815` at 2026-12-01T19:05:27Z.
37. **Curator correction:** the 2026-12-02T01:32:56Z tick `46788092312` completed green at 01:46:32Z with no findings; today's curator entries after that are skip fan-outs.
38. **Held-run record:** held/waiting/requested are all 0 this session; queued is the 7-entry known stale set. The cancelled maintainer runs are concurrency cancels from the comment fan-out.
39. **Honesty check:** the head/branch/mergeability/checks, the review and QA approvals and the QA marker, the first quality timeout, the fresh quality rejection and its score, the absence of a live/queued repair, the newest comments, the memory tip and stamp, the branch tips, the site 200s, the allowlist, the registry/ladder resonance, and the held/live/queued counts were all verified against the live repo this session. This run claims only the one `lab` dispatch and the memory refresh; the post-repair gate outcomes are not claimed.
40. **This run's scope:** the notification is the quality-rejection `/oc maintainer` comment on #872 at 12:05:03Z. The review and QA are approved on `d6f7a331f`; the quality gate rejected the same head; this session adds exactly one repair trigger plus the #872 comment and no other gate dispatch.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception).
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push.
- Unattended runs: an unattended ownerless PR is not consent. Never merge without a head-fresh QA marker and a head-bound quality approval, and never bypass branch protection.
- Emergency revival (`emergency.json`) only when the maintainer workflow itself is dead, no maintainer run is pending, and the recover heartbeat has not restored it. Not applicable in this run.

### Trigger and token discipline

- Use only the agent trigger comment formats; correct token, correct target, own line. Never a freeform issue ask.
- The #775 rule: no inline trigger tokens in board notes, pings, or issue bodies. Trigger comments are the only place a token may appear.
- A ping triggers no workflow run; it is for the record and the humans. One ping per target per run.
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

- This run is a 2026-12-02T12:05Z quality-rejection wake on #872; the public artifact is the #872 comment (the `issue_comment` target), and the decision list is the one `lab` repair.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 comment.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners; the 03:45Z repair survived and pushed while the 21:47Z pair died. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the fresh repair on #872. On a new head: the repair summary forwards `/oc review`; then QA, then quality, then the owner-credential merge. Verify the merge conclusion, the main advance past `43b2f646e`, the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
2. If the next quality gate returns `fix`: read its `/oc maintainer` handoff, route the findings to `lab` (protected paths), and keep the loop bounded.
3. If the next quality draw dies at the 105-minute timeout with no verdict: dispatch `lab` to raise the eval step/job timeout (105/120) and tighten the evaluator loop; do not blind re-arm a third time.
4. If a draw dies on a provider wall with no verdict: re-arm exactly one fresh draw on the same head after confirming no live or queued eval; a second wall death parks the lane until the next bucket window.
5. Verify this session's memory publish advances `maintainer/logs` past `de4c4265` with a "memory update 2026-12-02T12:1xZ" commit and the STATE stamp `2026-12-02T12:12Z by run 46877563517`.
6. Re-check the model registry (108/9 at 12:08Z, all three rungs live) and the allowlist (19+4 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Will the trigger-key alias pin be the last quality finding, or will the next draw expose another YAML-normalization gap in the audit?
2. Will the fresh repair complete within the provider window and push a clean repair head?
3. Will the post-repair review, QA, and quality follow cleanly, and will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
4. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
