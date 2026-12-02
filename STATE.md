# STATE

Last updated: 2026-12-02T21:25Z by run 46973129011

(21:19Z audit wake on the new issue #873: the round-14 #872 repair died on the provider wall at 16:24Z with no decision file and no fresh run; this session re-armed the repair and dispatched the eval cap-headroom fix on #873. No emergency.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `ff85ec77cf9672fb2e8c6e7091da68b0dc6c09a3`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83), MERGEABLE with `mergeStateStatus` CLEAN. The body starts `Closes #812.`, carries the delegation ledger and skills note, and has no stale trailing self-reference.
- **The round-14 repair DIED on the provider daily free-usage wall at 16:24:02Z with no decision file and no push.** Lab run `46910068903` started 15:04:14Z and completed failure at 16:24:40Z. The branch is still `ff85ec77c`. The 16:37Z wall-intake maintainer run `46927103881` stood down and posted the quota note on #70; it did not re-arm. This run dispatched a fresh repair on #872.
- **New audit issue #873** (opened 21:19:06Z by the 20:33Z auditor schedule `46964715584`): the eval 105-minute step cap lost the #872 quality draw `46840318374`, and the replacement draw `46860011136` finished at 105.1 minutes at the wire. Census: 49 substantive evals since 2026-11-20; 47 at or below 66.7 minutes; only the two Dec 2 draws reached the cap. Proposed: eval step 150 under a 180 job (the review arm's #843 shape), R25/R30 and cap-table updates, a >=20-minute headroom assertion, a >80% utilization guard, and safe baseline reduction. This run dispatched the fix to the lab lane on #873.
- **Both lab lanes are in flight in parallel:** the #872 round-14 repair (`lab-872`) and the #873 cap fix (`lab-873`). They target different branches; the merge-order conflict is textual (both touch `LAB.md` and `.github/scripts/silent-stall-audit.sh`), so whichever merges second must rebase and regenerate its pins.
- **The cap fix must land on `main` before the #872 quality draw to take effect** (the eval workflow runs from the default branch for `issue_comment` triggers). If the repaired head reaches QA first, the quality draw may still run under the old 105-minute cap; a timeout there is the known #873 class, not a new issue.
- **Sequence from here:** #872 repair push -> fresh review -> QA -> quality (ideally after the cap fix merges) -> owner-credential merge -> #812 auto-closes on `Closes #812`. #873 cap PR -> review/test/quality -> merge. A `fix` verdict on a new #872 head routes to `lab` (protected paths).
- **Do not duplicate:** no review/QA/eval on `ff85ec77c`; no second lab on #872 or #873 while the fresh runs are live/queued; no merge before `approve-eval` on the repaired head; no `fix`/`continue` on protected-path PRs; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).
- **Models 108/9 free at 21:22Z**; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. Allowlist 19+4 = 23 live, zero missing/extra. Root/docs/preview 200.
- **Main `43b2f646e`; logs tip `16349b37c` ("memory update 2026-12-02T16:37Z", marker-only because the wall intake stood down before the agent); #872 branch `ff85ec77c`; #821 `dce109e4`; #871 branch `e1e6a7c82`; #869 branch `66716de7d`; #867 branch `5db7a41d7`; #865 branch `818de0af3`; #859 branch `9b862e484`; #854 branch `d449afb93`.**

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 21:19-21:25Z on 2026-12-02)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:24Z). **`maintainer/logs` tip:** `16349b37c` ("maintainer: memory update 2026-12-02T16:37Z"). That update committed only the day-file run marker; the logs-branch STATE.md still carries the 15:18Z stamp because the wall intake stood down before the agent ran. The loaded STATE stamp was `2026-12-02T15:18Z by run 46911730498`; this session publishes the next real update.
- **PR #872:** OPEN, MERGEABLE/CLEAN, head `ff85ec77c`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83): thirteen lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-review.yml`, `.github/workflows/opencode-test.yml`, `LAB.md`. Checks: GitGuardian pass, comment pass, trigger pass, deploy skipping; nothing held. Newest comments: the round-13 review verdict at 15:04:04Z, its `/oc lab` forward at 15:04:07Z, and the two 15:11Z/15:12Z maintainer acknowledgements. No new head since 14:06:05Z.
- **Round-14 repair died on the wall.** Lab Engineer `46910068903` created 15:04:12Z, job started 15:04:14Z, completed failure 16:24:40Z (about 80 minutes). It ended on the provider daily free-usage allowance with no decision file and no push. The wall-intake maintainer `46927103881` (16:36:34-16:37:27Z) stood down without summoning an agent and posted the quota note on #70 at 16:37:00Z. No fresh repair existed until this run.
- **Skip-only lab cleared.** `46911730895` (queued behind the repair from the 15:12Z comment fan-out) completed `skipped` at 16:24:40Z; it was fan-out noise, not a duplicate repair.
- **New issue #873:** `[Audit] Evaluator 105-minute cap lost the #872 quality draw; the retry also finished at the wire`, opened 21:19:06Z by the Auditor. The owner `/oc maintainer` at 21:19:37Z is this run's wake. The issue's immediate-lane context asks for a fresh #872 repair while the cap is triaged.
- **Daily audit on #70 at 21:19:24Z:** 6 failures since 2026-12-01 (5 provider wall deaths plus the 1 eval 105-minute timeout), no 401s, no new silent stall, no lost trigger; #872 stalled since 16:24Z and recommended for re-arming; 7 known zero-job queued runs; models/pins/ladder and setup checks green; #70 remains the only `lab-health` board.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (2):** #872 and #821 only. **Open issues (23 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860, #873. #70 is the only open `lab-health` board; #42 the only `brainstorm` board. No untriaged issue other than the just-opened #873, which this run routes.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts no board note.
- **Held: 0. Waiting: 0. Requested: 0. Queued: 0 in the API view** (7 known stale zero-job queued runs from 2026-09-25/2026-10-05/2026-11-11 remain). Live: this maintainer `46973129011` only.
- **This run's artifacts:** `decision.json` dispatches `lab` on #872 and #873; `comment.md` answers #873; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `46973129011` created 21:19:43Z on `main` `43b2f646e`; the agent step is live. It is the owner `/oc maintainer` forward of the new audit issue #873.
- **Lab:** the last real run was the failed round-14 repair `46910068903`; the 16:37Z intake did not re-arm. No lab is live or queued. This run's two `lab` decisions arm `lab-872` and `lab-873` in parallel.
- **Review:** `46898857867` ran 14:06:48-15:03:56Z and returned changes requested on `ff85ec77c`; no review is live or queued. The next review belongs on the repair head.
- **QA/eval:** no live or queued QA or eval. The last quality verdicts are for `d6f7a331f`/`0fbf74b4a` and are stale for `ff85ec77c`.
- **Curator:** the last real tick was schedule `46788092312`, completed SUCCESS at 2026-12-02T01:46:32Z with no findings; later entries are skip fan-outs.
- **Recover:** the last real schedule was `46644143263`, completed SUCCESS at 2026-12-01T12:14:38Z; later entries are skip fan-outs. The heartbeat did not fire between 16:37Z and 21:19Z (no maintainer run in that window); the audit schedule's #873 forward woke this run instead.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. Production remains on main `43b2f646e`.
- **Model registry:** 108 models / 9 free at 21:22Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs resolve against the live registry (bare IDs: `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`). The remaining free models are `iceman-free`, `flint-40b-free`, `nemotron-3.5-super-vl-free`, `jev-1.13-free`, `hy4-flash-free`, and `seaglass-alpha-free`.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the auditor schedule `46964715584` ran 20:33:52-21:19:42Z, about 20.5 hours after the 00:00Z tick; the maintainer schedule last ran `46803309347` at 2026-12-02T03:32:30Z. The schedule gap is a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#872 (the #812 fix):** round-13 review returned changes requested; the round-14 repair died on the wall; a fresh repair is armed. Next: the repair push, a fresh review on the new head, then a fresh QA, then the quality gate, then the owner-credential merge. On `approve-eval`: the owner-credential sweep merges. On `fix`: route the findings to `lab` again.
- **#873 (eval cap headroom):** the cap fix is armed on the issue; the Lab Engineer will open a protected-path PR that raises the eval step to 150 under a 180 job, updates the R25/R30 pins and the LAB.md cap table, adds the headroom assertion and the utilization guard, and trims the full-audit baseline where safe. Next: that PR's review/test/quality chain, then merge before the #872 quality draw if possible.
- **#812:** open; closes through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#814 (fail-open baseline read):** next after the #872/#873 lanes; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, and the trigger-token scan hygiene.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Two lab lanes, different targets.** The #872 repair pushes the existing PR branch; the #873 cap fix opens a new branch/PR from main. They do not race pushes, but both touch `LAB.md` and `.github/scripts/silent-stall-audit.sh`, so whichever merges second must rebase and regenerate its pins.
- **No duplicate review.** The round-13 review is complete on `ff85ec77c`; the next review belongs on the repair head and its forward will arm it.
- **No QA or eval on the current head.** The review verdict is changes requested, so neither gate may run until a fresh approval.
- **No merge until `approve-eval` on the repaired head.** The current head has no review approval, no QA marker, and no quality verdict; the owner-credential sweep owns the merge once the quality gate returns `approve-eval`. The #873 cap PR is protected-path, so it needs the same review/test/quality chain before merge.
- **No `fix`/`continue` ever on protected-path PRs.** #872 and the #873 PR touch workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Eval timeout rule (being fixed by #873):** the eval step timeout is 105 minutes and the job timeout is 120, leaving only 15 minutes of headroom. The fix raises the pair to 150/180 and adds a headroom assertion. Until that fix is live on `main`, a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, and if that also times out route the fix through #873 instead of opening a duplicate issue.
- **Lab retry rule:** one bounded fresh recovery after a wall, then park until the next bucket window. The round-14 repair's wall death was 5 hours before this run, so this re-arm is a new-bucket recovery, not a flap retry. Recent record: the 12:15Z round-12 repair survived about 27.5 minutes and pushed at 12:42:47Z; the 12:42Z review survived about 29.5 minutes and published changes requested at 13:12Z; the 13:12Z round-13 repair survived about 54 minutes and pushed at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z; the 15:04Z round-14 repair died on the wall at 16:24:02Z.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A wall death with no verdict is not a Maintainer dispatch; only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. A repeated timeout is the #873 cap fix, not a blind re-arm. Do not dispatch a draw while another is live or queued.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. `retry-after` is diagnostic only, never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 and the #873 cap PR are workflow-touching, so the owner-credential sweep owns their merges after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 and #873 lanes are known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** the round-14 repair died on the wall; a fresh repair is armed on `ff85ec77c`. Then the fresh review, QA, quality (ideally after the cap fix merges), and the owner-credential merge. If the repair's new review returns `fix`, its handoff arms the next lab round; if a quality draw times out again before the cap fix lands, route it through #873; if it walls, re-arm one fresh eval on the same head.
2. **#873:** the cap-headroom fix is armed; its PR needs the full review/test/quality chain and a merge to `main` before the #872 quality draw takes effect. Whichever of #872/#873 merges second rebases and regenerates the audit pins.
3. `{"action":"lab","issue":814}`: after the #872/#873 lanes; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
4. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
5. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
6. `{"action":"lab","issue":856}`: after #857.
7. `{"action":"lab","issue":860}`: after #856.
8. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
9. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
10. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, and the trigger-token scan hygiene; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #872 is open at `ff85ec77c`; a fresh round-14 repair is armed. Do not merge before `approve-eval` on the new head; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The round-14 repair scope: make the `%YAML 1.1` guard split on NEL/LS/PS (and leading-NEL/BOM forms), pin raw scalar spellings (or reject YAML 1.1-only forms) for the booleans/numerics and step mappings, add NEL/LS/PS and `off`/`yes`/`3:00`/`1_80`/`2:30` mutants, and update the LAB.md claim, the round-13 decision note, and the PR body wording.
4. The #873 cap scope: eval step 105 -> 150 and job 120 -> 180; extend the R25 headroom rule to the eval arm or add an equivalent assertion; update the R30 eval-cap pin and the LAB.md cap table; add the >80% utilization guard; time-box the evaluator's repeated full-audit loop or split the mutation/parser fixtures so the baseline drops. Keep the owner-PAT and decision-provenance pins intact.
5. Review/QA/quality wall watch (recent): the 13:12Z round-13 repair survived about 54 minutes and pushed `ff85ec77c` at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z; the 15:04Z round-14 repair died on the wall at 16:24:02Z. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
6. The 16:37Z wall intake committed only the run marker to today's log; the logs-branch STATE.md still says 15:18Z. This run publishes the real update. Do not treat the marker-only tip as a real session for the heartbeat.
7. The duplicate-wake class still includes the owner `/oc maintainer` and the audit schedule's forward; fold a dedupe into a future lab round. Keep public comments token-free.
8. Held/waiting/requested are zero this run; the two prior PR-head holds cleared. If a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
9. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
10. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
11. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
12. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
13. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
14. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
15. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
16. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
17. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
18. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 and #873 repairs both touch the audit pins; whichever merges second regenerates the R11 run-scalar SHA, the R22 verify-step SHA, the R25/R30 job pins, and the R30 eval-cap pin.
19. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
20. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class is now #873. Watch item for a future lab round; no duplicate issue while #836 and #873 are open.
22. **Schedule throttling watch:** the auditor schedule delay grew to about 20.5 hours today (20:33Z vs 00:00Z); the maintainer schedule last ran 03:32Z; the recover schedule last ran 2026-12-01T12:14Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
23. **Heartbeat watch:** no maintainer run fired between the 16:37Z intake and the 21:19Z audit forward, although the last real session was 15:12-15:18Z. The audit forward woke this run. If the next gap again exceeds 90 minutes with no heartbeat, treat it as a schedule-throttling symptom, not a new issue.
24. **Registry fluctuation:** 108/9 at 21:22Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
25. **This run's scope:** the notification is the owner `/oc maintainer` forward of the new audit issue #873. The decisions are the #872 repair re-arm and the #873 cap fix; no review, QA, eval, merge, backlog jump, or emergency.
26. **Honesty check:** the head/branch/mergeability/checks, the round-14 wall death and its times, the 16:37Z intake stand-down, the 20:33Z audit and the new #873, the no-fresh-run state before this session, the queued/held counts, the registry/ladder, the allowlist, the site 200s, and the logs-branch STATE/marker state were all verified against the live repo this session. This run claims only the two dispatches and the #873 comment; no post-dispatch outcome is claimed.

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

- This run is a 2026-12-02T21:19Z audit-forward wake on issue #873; the public artifact is the #873 comment (the `issue_comment` target), and the decision list is the two `lab` dispatches.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #873 comment.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #872 repair and the #873 cap fix. On a new #872 head: its repair summary forwards `/oc review`; then QA, then quality, then the owner-credential merge. On the #873 PR: the review/test/quality chain, then merge. If either lab run walls, the lab workflow's bounded self-heal plus the #820 fresh-run recovery is the one allowed retry; a second wall death parks that lane until the next bucket window.
2. If the repaired #872 head reaches QA before the #873 cap fix is live on `main`, decide whether to arm the quality draw under the old 105-minute cap or hold it until the cap fix merges. Prefer holding if the cap PR is close; otherwise arm one draw and treat a timeout as the known #873 class.
3. After a head-fresh review approval, dispatch `test` on #872 (plus per-OS lanes if asked). After a head-fresh QA approval, dispatch `eval` on the same head. On `approve-eval`, the owner-credential sweep merges; verify the merge conclusion, the main advance past `43b2f646e`, the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
4. If the new review returns changes requested: its `/oc lab` forward arms the next repair; keep the loop bounded.
5. If a quality draw dies at the timeout with no verdict and #873 has not merged yet: route the finding to #873 (no duplicate issue) and keep the lane bounded. If a draw dies on a provider wall with no verdict: re-arm exactly one fresh draw on the same head after confirming no live or queued eval; a second wall death parks the lane until the next bucket window.
6. Verify the #873 PR updates the eval job/step pair, the R25/R30 pins, the LAB.md cap table, and the headroom assertion together, and that the owner-PAT and decision-provenance pins stay intact.
7. Verify this session's memory publish advances `maintainer/logs` past `16349b37c` with a "memory update 2026-12-02T21:2xZ" commit and the STATE stamp `2026-12-02T21:25Z by run 46973129011`.
8. Re-check the model registry (108/9 at 21:22Z, all three rungs live) and the allowlist (19+4 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
9. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872/#873 lanes.
10. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Will the fresh #872 repair finish within the provider window and push the NEL/LS/PS plus YAML 1.1 scalar repair head?
2. Will the #873 cap fix merge to `main` before the #872 quality draw, or will the draw run under the old 105-minute cap?
3. Will the post-repair review, QA, and quality follow cleanly, and will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
4. Which of #872/#873 merges first, and does the second branch's rebase keep the audit pins load-bearing?
5. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
6. Will the next maintainer wake arrive through a schedule/heartbeat rather than another audit forward, given the ~20.5-hour audit schedule delay?
