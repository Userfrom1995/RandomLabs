# STATE

Last updated: 2026-12-02T15:10Z by run 46910058730

(15:04Z `/oc lab` comment fan-out on #872: the round-13 review returned changes requested on `ff85ec77c` and its `/oc lab` forward already armed the live round-14 repair `46910068903`; this session dispatched nothing, posted a #872 acknowledgement, and refreshed STATE/log memory. No emergency.)

## TL;DR for the next Hephaestus

- **PR #872 is OPEN and is the #812 fix.** Head `ff85ec77cf9672fb2e8c6e7091da68b0dc6c09a3`, branch `opencode/issue812-20261130171415`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83), MERGEABLE with `mergeStateStatus` UNSTABLE (two held PR-head runs awaiting approval). The body starts `Closes #812.`, carries the delegation ledger and skills note, and has no stale trailing self-reference.
- **Round-13 review returned changes requested at 15:03:56Z.** Review `46898857867` ran 14:06:48-15:03:56Z (about 57 minutes) and published the signed verdict (summary 15:03:56Z, full verdict 15:04:04Z), then its `/oc lab` forward at 15:04:07Z. It confirmed the full audit is 38 passed / 0 failed and the round-8-13 pins are otherwise sound, but found two parser-faithfulness false PASSes: (1) the `%YAML 1.1` guard misses NEL (`U+0085`), LS (`U+2028`), and PS (`U+2029`) line breaks, including BOM-prefixed and leading-NEL forms, so parser-rejected workflows pass R11/R30; (2) the exact-value pins compare PyYAML 1.1-coerced values, so `off`, `yes`, `3:00`, `1_80`, and `2:30` spellings pass while the official parser rejects them.
- **Round-14 repair is live.** The verdict's `/oc lab` forward at 15:04:07Z armed Lab Engineer run `46910068903` (created 15:04:12Z, job started 15:04:14Z) on #872. No other gate lane is live or queued.
- **This run dispatched nothing** after confirming the repair is already live, plus a #872 comment. No duplicate review, QA, quality, lab, or merge. A duplicate maintainer `46910068783` is pending from the same comment fan-out.
- **Sequence from here:** repair push -> fresh review on the new head -> QA -> quality -> the owner-credential merge -> #812 auto-closes on the `Closes #812` linkage. A `fix` verdict on the new head routes to `lab` (protected paths).
- **Do not duplicate:** no review/QA/eval on `ff85ec77c`; no second lab while the repair is live; no merge before `approve-eval` on the new head; no `fix`/`continue` on this protected-path PR; no backlog jump; no #821 or Maze dispatch; do not delete branches; no `emergency.json` (production is serving).
- **Held 2:** `opencode-pr-trigger` `46898843443` and `Deploy static site to GitHub Pages` `46898843115` are `action_required` on head `ff85ec77c` from the 14:06:43Z PR event; this run's hardcoded approval step should clear them. Verify on the next wake; issue #856 covers a silent owner-PAT 401.
- **If the next quality draw times out at 105 minutes, dispatch `lab` to raise the eval step/job timeout and tighten the evaluator loop; do not blind re-arm a third time.** A wall death with no verdict still gets one fresh draw on the same head.
- **Held 2; waiting 0; requested 0; queued 0 in the API view.** Live: this maintainer `46910058730` and the repair `46910068903`; pending: the duplicate maintainer `46910068783`.
- **Main `43b2f646e`; logs `4e3cf5833` ("memory update 2026-12-02T13:19Z"); #872 branch `ff85ec77c`; #821 `dce109e4`; #871 branch `e1e6a7c82`; #869 branch `66716de7d`; #867 branch `5db7a41d7`; #865 branch `818de0af3`; #859 branch `9b862e484`; #854 branch `d449afb93`.**
- **Models 108/9 free at 15:08Z**; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live. Allowlist 19+4 = 23 live, zero missing/extra. Root/docs/preview 200.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 15:04-15:10Z on 2026-12-02)

### GitHub state

- **Main:** `43b2f646eda9f98568632533b86d3ca96dc2eef8` (unchanged since the rebased #871 merge at 2026-11-30T17:05:24Z). **`maintainer/logs` tip:** `4e3cf5833` ("maintainer: memory update 2026-12-02T13:19Z"). The loaded STATE stamp was `2026-12-02T13:17Z by run 46888979084`; this session publishes the next real update.
- **PR #872:** OPEN, MERGEABLE/UNSTABLE, head `ff85ec77c`, base `main` `43b2f646e`, fifteen commits, 17 files (+4190/-83): thirteen lab-engineer decision notes, `.github/scripts/silent-stall-audit.sh`, `.github/workflows/opencode-review.yml`, `.github/workflows/opencode-test.yml`, `LAB.md`. Checks: GitGuardian pass; the PR-trigger and Pages runs are held `action_required` from the 14:06:43Z PR event. Newest comments: the review-verdict summary 15:03:56Z, the full verdict 15:04:04Z, and `/oc lab` 15:04:07Z.
- **Round-13 repair landed.** Lab `46888986520` (created 13:12:16Z) completed SUCCESS; the branch advanced through `71bf594a2` (13:49:29Z, `%YAML 1.1` directive rejection plus the maintainer trigger key) and `ff85ec77c` (14:06:05Z, BOM-prefixed directive hardening). The repair summary posted 14:06:37Z and the `/oc review` forward 14:06:43Z.
- **Round-13 review verdict:** changes requested (`lab`). B1: the directive guard misses NEL/LS/PS line breaks (including BOM and leading-NEL forms), so workflows the official parser rejects still pass R11/R30. B2: the exact-value pins compare PyYAML 1.1-coerced values, so YAML 1.1-only spellings (`off`, `yes`, `3:00`, `1_80`, `2:30`) pass while the official parser rejects them; the parsed-mapping step hash cannot distinguish them. Non-blocking: the exact pins also reject parser-accepted equivalent spellings (`runs-on: [ubuntu-latest]`, `types: created`); widen or document.
- **Round-14 repair is live.** Lab Engineer `46910068903` created 15:04:12Z from the `/oc lab` at 15:04:07Z; its job started 15:04:14Z. No new head yet; the branch remains `ff85ec77c` until the PAT-backed push lands.
- **This wake:** the `/oc lab` comment fan-out (an `issue_comment` wake at 15:04:07Z), a duplicate of the repair-forward lab dispatch. `decision.json` is `[]`.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#821:** open, parked since 2026-11-07 at `dce109e4`, MERGEABLE/CLEAN; untouched.
- **Open PRs (2):** #872 and #821 only. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board. The newest open issue remains #860 (2026-11-19); no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts no board note.
- **Held: 2** (`opencode-pr-trigger` `46898843443`, `Deploy static site to GitHub Pages` `46898843115`, both `action_required` on `ff85ec77c` from the 14:06:43Z PR event). **Waiting: 0. Requested: 0. Queued: 0 in the API view.** Live: this maintainer `46910058730` and the repair `46910068903`; pending: the duplicate maintainer `46910068783`. Recent non-green entries are concurrency-cancelled maintainer fan-outs, not failures.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` acknowledges the round-13 verdict and the live repair on #872; `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `issue_comment` `46910058730` created 15:04:09Z on `main` `43b2f646e`; the agent step is live. It is the `/oc lab` comment fan-out duplicate wake.
- **Review:** `46898857867` ran 14:06:48-15:03:56Z and completed SUCCESS; it published changes requested at 15:03:56Z (summary) and 15:04:04Z (full verdict). No review is live or queued.
- **Lab:** `46910068903` is in progress (job started 15:04:14Z); the repair will push a new head and forward `/oc review` when done.
- **QA/eval:** no live or queued QA or eval. The prior head's QA and quality verdicts are for `d6f7a331f`/`0fbf74b4a` and are stale for any new head; all gates must re-run after the repair.
- **Curator:** the last non-skip tick was schedule `46788092312`, completed SUCCESS at 2026-12-02T01:46:32Z with no findings; later entries are skip fan-outs.
- **Recover:** the last real schedule was `46644143263`, completed SUCCESS at 2026-12-01T12:14:38Z; later entries are skip fan-outs.
- **Pages:** root 200, `/docs/` 200, `/preview/pr-872/` 200. Production remains on main `43b2f646e`.
- **Model registry:** 108 models / 9 free at 15:08Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs resolve against the live registry (bare IDs: `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`).
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows (Dependabot Updates, Dependency Graph, pages-build-deployment) = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the prior maintainer schedule was `46803309347` at 2026-12-02T03:32:30Z; this run is the comment fan-out, not a schedule. The recover schedule last ran `46644143263` at 2026-12-01T12:14:22Z. The schedule gap remains a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#872 (the #812 fix):** round-13 review returned changes requested; the round-14 repair is live on `ff85ec77c`. Next: the repair push, a fresh review on the new head, then a fresh QA, then the quality gate, then the owner-credential merge. On `approve-eval`: the owner-credential sweep merges. On `fix`: route the findings to `lab` again.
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

- **One repair only.** The round-14 repair is live. The next repair, if any, comes from the fresh review's forward on the new head.
- **No duplicate review.** The round-13 review is complete on `ff85ec77c`; the next review belongs on the repair head and its forward will arm it.
- **No QA or eval on the current head.** The review verdict is changes requested, so neither gate may run until a fresh approval.
- **No merge until `approve-eval` on the new head.** The current head has no review approval, no QA marker, and no quality verdict; the owner-credential sweep owns the merge once the quality gate returns `approve-eval`.
- **No `fix`/`continue` ever on this PR.** It touches `.github/workflows/**`, `.github/scripts/**`, and `LAB.md`; the app token cannot push workflow files. All repairs route lab.
- **Eval timeout rule:** the eval step timeout is 105 minutes and the job timeout is 120. A draw that ends at the step limit with no decision file is a timeout death, not a wall. Re-arm exactly one fresh draw on the same head; if that also times out, dispatch `lab` to raise the eval step/job timeout (and consider tightening the evaluator's repeated full-audit loop) instead of re-arming a third time.
- **Lab retry rule:** one bounded fresh recovery after a wall, then park until the next bucket window. Recent record: the 03:45Z repair survived about 23 minutes and landed; the 04:08Z review survived about 80 minutes and published; the 05:28Z repair survived about 42.5 minutes and pushed; the 06:11Z review survived about 80 minutes and approved; the 07:31Z QA survived about 39 minutes and approved; the 08:20Z quality draw hit its 105-minute step timeout with no verdict; the 10:19Z fresh draw survived about 105 minutes and published a rejection at 12:05Z; the 12:15Z round-12 repair survived about 27.5 minutes and pushed at 12:42:47Z; the 12:42Z review survived about 29.5 minutes and published changes requested at 13:12Z; the 13:12Z round-13 repair survived about 54 minutes and pushed at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A wall death with no verdict is not a Maintainer dispatch; only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain either. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. A repeated timeout is a lab timeout fix, not a blind re-arm. Do not dispatch a draw while another is live or queued.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. This wake is the `/oc lab` comment fan-out. Fold a dedupe into a future lab round.
- **Wall rule:** the wall is per egress IP and sporadic. `retry-after` is diagnostic only, never a park horizon.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** round-13 review returned changes requested; the round-14 repair is live on `ff85ec77c`. Then the fresh review, QA, quality, and the owner-credential merge. If the repair's new review returns `fix`, its handoff arms the next lab round; if a quality draw times out again, dispatch `lab` to raise the eval timeout; if it walls, re-arm one fresh eval on the same head.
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

1. #872 is open at `ff85ec77c`; the round-14 repair is live. Do not merge before `approve-eval` on the new head; do not delete the branch after merge; do not dispatch `fix`/`continue` on it.
2. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
3. The round-14 repair scope: make the `%YAML 1.1` guard split on NEL/LS/PS (and leading-NEL/BOM forms), pin raw scalar spellings (or reject YAML 1.1-only forms) for the booleans/numerics and step mappings, add NEL/LS/PS and `off`/`yes`/`3:00`/`1_80`/`2:30` mutants, and update the LAB.md claim, the round-13 decision note, and the PR body wording.
4. Review/QA/quality wall watch: the 18:06Z review loss was recovered by the 19:29Z re-arm; the 21:29Z review hit the wall at 23:16Z and auto-retry 1 published; the 00:46Z review completed round 3 in 22 minutes; the 01:40Z round-4 review approved in 18 minutes; the 01:58Z QA approved in 18 minutes; quality draw 1 walled at 02:58Z after 35 minutes; draw 2 ran 64 minutes and returned `fix` at 07:51:56Z; the 08:04Z repair run completed in 34 minutes; the 08:38Z review used auto-retry 1 and returned changes requested at 11:25:32Z; the 11:25Z lab forward walled at 11:25:55Z and the 11:38Z fresh recovery succeeded at 12:08:35Z; the 13:22Z repair completed in 63 minutes at 14:25:30Z; the post-round-6 review completed in 48 minutes at 15:14:03Z; the 15:14Z round-7 repair completed and pushed at 15:58:51Z; the round-7 review first pass ended without a verdict at 16:44:22Z and auto-retry 1 published changes requested at 17:35:57Z; the 17:36Z round-8 repair completed in 89 minutes at 19:05:26Z; the round-8 review first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 repair completed at 21:12:13Z and pushed `516e4adf5`; the round-9 review auto-retry published changes requested at 21:46:54Z; the 21:47Z repair and its 21:48Z recovery both walled and the chain capped; the 03:45Z round-10 repair survived and pushed `d3a16b76b` at 04:08:12Z; the 04:08Z review survived about 80 minutes and published changes requested at 05:28:27Z; the 05:28Z round-11 repair survived about 42.5 minutes and pushed `d6f7a331f` at 06:10:51Z; the 06:11Z review survived about 80 minutes and APPROVED at 07:31:24Z; the 07:31Z QA survived about 39 minutes and APPROVED at 08:10:51Z; the 08:20Z quality draw hit its 105-minute step timeout at 10:05:28Z with no verdict; the 10:19Z fresh draw survived about 105 minutes and published changes required (9.6/10) at 12:05:01Z; the 12:15Z round-12 repair survived about 27.5 minutes and pushed `0fbf74b4a` at 12:42:47Z; the 12:42Z review survived about 29.5 minutes and published changes requested at 13:12Z; the 13:12Z round-13 repair survived about 54 minutes and pushed `ff85ec77c` at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z.
5. The duplicate-wake class now includes the review verdict summary, the full verdict, its `/oc lab` forward, and the owner `/oc maintainer`; fold a dedupe into a future lab round (watch item).
6. The two held PR-head runs (`46898843443`, `46898843115`) need to clear after this session; if they remain `action_required` on the next wake, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
7. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
8. #869 is merged and #868 is closed; main carries `a5056e614` as an ancestor; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
9. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
10. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
11. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
12. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
13. The fail-closed poster is proven live; keep watching the next session's `comment.md` and pings for the success line.
14. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
15. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
16. Auditor doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 repairs regenerate the R30 lane-guard body pin, the R11 run-scalar SHA, the R22 verify-step SHA, and the R30 job pins; verify the merged audit's pins match the merged workflow on the next lab pass.
18. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
19. The general job's contains-based matcher fired on the 2026-11-26 eval approval report and on the 2026-11-27 #867 approval; watch item for a future lab round, no new issue.
20. **Merge-wake gap:** the hardcoded Pages step dispatches the deploy when main advances; the next merge should emit the same wake. If no wake arrives, the 20-minute schedule is the fallback.
21. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the 2026-12-02T08:20Z quality draw also exposed the 105-minute step timeout as a second failure mode. Watch item for a future lab round; no duplicate issue while #836 is open.
22. **Public-surface self-heal cap:** the cap of 1 worked as designed on 2026-11-26. The 2026-12-02T01:32Z curator tick completed green with no findings; the next tick is the next recovery window.
23. **Quota intake behavior:** the 21:48Z intake stood down after the lab wall, posted the board note, and the recovery run itself walled; the cap halted the chain. Record for the #836 capacity decision; no new issue.
24. **Wall-duration variance:** draw 9 walled after about 35 seconds, draws 10-13 after 5-20 minutes; draw 14 survived. The 02:23Z quality draw walled after about 35 minutes; the 06:47Z draw survived 64 minutes; the 11:25Z lab forward walled after about 17 seconds; the 11:38Z repair survived 30 minutes; the 13:22Z repair survived 63 minutes; the round-7 review first pass survived 45 minutes; the round-8 repair survived 89 minutes; the round-8 review first pass survived about 60 minutes without a verdict; the round-9 repair survived about 32 minutes and pushed; the 21:12Z review first pass died after about a minute with no verdict; the 21:47Z repair died after about 27 seconds and the 21:48Z recovery after about 3 minutes; the 03:45Z round-10 repair survived about 23 minutes and pushed; the 04:08Z review survived about 80 minutes and published; the 05:28Z round-11 repair survived about 42.5 minutes and pushed; the 06:11Z review survived about 80 minutes and approved; the 07:31Z QA survived about 39 minutes and approved; the 08:20Z quality draw survived about 105 minutes and hit its step timeout; the 10:19Z fresh draw survived about 105 minutes and published; the 12:15Z round-12 repair survived about 27.5 minutes and pushed; the 12:42Z review survived about 29.5 minutes and published; the 13:12Z round-13 repair survived about 54 minutes and pushed; the 14:06Z review survived about 57 minutes and published. The wall is pool-wide and bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
25. **Schedule-throttling watch:** the maintainer schedule gap was about 14h43m (2026-11-30T15:51Z to 2026-12-01T06:34Z) and then about 21h (06:34Z to 2026-12-02T03:32Z). The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
26. **Review auto-retry proof:** the first #871 review run crashed mid-run with no verdict at 2026-11-28T12:10:41Z; the workflow posted `/oc review (auto-retry 1)` and later retries succeeded; the auto-retry 3 run approved at 14:18:51Z. On #872 the 2026-11-30T23:16Z wall death triggered auto-retry 1 and published; the 08:38Z round-5 review also used auto-retry 1 and published; the round-7 first pass ended without a verdict and auto-retry 1 published changes requested at 17:35:57Z; the round-8 first pass ended without a verdict at 20:04:57Z and auto-retry 1 published changes requested at 20:39:31Z; the round-9 first pass ended without a verdict at 21:13Z and auto-retry 1 published changes requested at 21:46:54Z; the round-10 review finished in one pass at 05:28:27Z with no retry; the round-11 review finished in one pass and APPROVED at 07:31:24Z; the round-12 review finished in one pass and published changes requested at 13:12Z; the round-13 review finished in one pass and published changes requested at 15:03:56Z.
27. **Draw 14 proof:** the quality lane's first surviving draw after 13 wall deaths approved #871 with no blocking findings and the canonical marker; the owner-credential sweep then merged it.
28. **Shallow-graft incident context (#870, closed):** the 2026-11-28T07:27Z triage session (`46121290367`) lost its memory update after three non-fast-forward push rejections. The fix merged and every publish since has proved it end to end.
29. **Round-12 repair detail:** lab `46879245164` was armed by the 12:15:16Z `/oc lab`; the agent step ran 12:15:20-12:42:47Z and every step is green. The commit `0fbf74b4a` is dated 12:41:50Z and touches three paths (the round-12 decision note, the audit script, `LAB.md`). The repair summary posted 12:42:24Z; the `/oc review` forward posted 12:42:34Z and armed review `46883829261`.
30. **Round-12 review detail:** `46883829261` ran 12:42:37-13:12:17Z (about 29.5 minutes) and completed SUCCESS. It published the summary at 13:12:00Z and the full verdict at 13:12:08Z: changes requested (`lab`), clean-head audit 38/0, and the two parser-compatibility false PASSes. The `/oc lab` forward posted 13:12:13Z and armed the round-13 repair `46888986520`.
31. **Round-13 repair detail:** lab `46888986520` was armed by the 13:12:13Z `/oc lab`; it completed SUCCESS and pushed `71bf594a2` (13:49:29Z) then `ff85ec77c` (14:06:05Z, BOM-prefixed directive hardening). The repair summary posted 14:06:37Z: directive rejection in R11/R30, maintainer trigger-key coverage, BOM handling, 38 passed / 0 failed. The `/oc review` forward posted 14:06:43Z and armed review `46898857867`.
32. **Round-13 review detail:** `46898857867` ran 14:06:48-15:03:56Z (about 57 minutes) and completed SUCCESS. It published the summary at 15:03:56Z and the full verdict at 15:04:04Z: changes requested (`lab`), clean-head audit 38/0, B1 NEL/LS/PS directive bypass, B2 YAML 1.1 scalar-coercion false pass. The `/oc lab` forward posted 15:04:07Z and armed the round-14 repair `46910068903` (job started 15:04:14Z).
33. **This run's mid-session repo state:** the CLI checked out the PR head `ff85ec77c` for the issue #831 opt-out path; the memory/notification bundle was materialized from the logs branch; `git status --porcelain` was clean before the artifacts; the merge base with `origin/main` is `43b2f646e`. No protected-path edits, no model edit, no branch commands, no `emergency.json`.
34. **Registry fluctuation:** 108/9 at 15:08Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
35. **Expected wrapper-push noise on #872:** earlier app-token rejections on the workflow files were the documented expected block; the owner-credential push landed each head. The round-13 agent committed locally and the PAT-backed push step succeeded with no wrapper rejection.
36. **Held-run detail:** the 14:06:43Z PR event produced `opencode-pr-trigger` `46898843443` and `Deploy static site to GitHub Pages` `46898843115`, both `action_required` on `ff85ec77c`. This run's approval step runs after the agent and should clear them; verify on the next wake and treat a persistent hold as the #856 owner-PAT class, not a code defect.
37. **Post-merge Pages behavior:** the push event's Pages run was cancelled and the workflow_dispatch one succeeded on #871; the merged preview route 404 is by design. No Pages defect.
38. **Preview deployment verified:** `/preview/pr-872/` returns 200; production root and `/docs/` are 200; the newest successful production deploy is `46883864999` at 2026-12-02T12:42:50Z, and the `ff85ec77c` preview deploy `46898843115` is the held `action_required` run.
39. **Curator correction:** the 2026-12-02T01:32:56Z tick `46788092312` completed green at 01:46:32Z with no findings; today's curator entries after that are skip fan-outs.
40. **Honesty check:** the head/branch/mergeability/checks, the round-13 review verdict and its completion time, the live round-14 repair and its job start, the pending duplicate maintainer, the held PR-head runs, the absence of a live/queued QA or eval, the newest comments, the memory tip and stamp, the branch tips, the site 200s, the allowlist, the registry/ladder resonance, and the held/live/queued counts were all verified against the live repo this session. This run claims only the memory refresh and the #872 comment; the post-repair gate outcomes are not claimed.
41. **This run's scope:** the notification is the `/oc lab` comment fan-out on #872 at 15:04Z. The round-14 repair is live; this session adds no gate dispatch, no lab, no merge, and no backlog jump.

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

- This run is a 2026-12-02T15:04Z `/oc lab` comment fan-out wake on #872; the public artifact is the #872 comment (the `issue_comment` target), and the decision list is empty.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #872 comment.
- The pipeline is green on main (`43b2f646e`; production root, `/docs/`, and `/preview/pr-872/` are 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the round-14 repair `46910068903` on #872. On a new head: its repair summary forwards `/oc review`; then QA, then quality, then the owner-credential merge. On a wall death: the lab workflow's bounded self-heal plus the #820 fresh-run recovery is the one allowed retry; a second wall death parks the lane until the next bucket window.
2. After a head-fresh review approval, dispatch `test` on #872 (plus per-OS lanes if asked). After a head-fresh QA approval, dispatch `eval` on the same head. On `approve-eval`, the owner-credential sweep merges; verify the merge conclusion, the main advance past `43b2f646e`, the Pages deploy, and that #812 auto-closes through the `Closes #812` linkage; do not close it early.
3. If the new review returns changes requested: its `/oc lab` forward arms the next repair; keep the loop bounded.
4. If the next quality draw dies at the 105-minute timeout with no verdict: dispatch `lab` to raise the eval step/job timeout (105/120) and tighten the evaluator loop; do not blind re-arm a third time.
5. If a draw dies on a provider wall with no verdict: re-arm exactly one fresh draw on the same head after confirming no live or queued eval; a second wall death parks the lane until the next bucket window.
6. Verify the two held PR-head runs clear after this run and that the approval step did not silently 401 (#856).
7. Verify this session's memory publish advances `maintainer/logs` past `4e3cf5833` with a "memory update 2026-12-02T15:1xZ" commit and the STATE stamp `2026-12-02T15:10Z by run 46910058730`.
8. Re-check the model registry (108/9 at 15:08Z, all three rungs live) and the allowlist (19+4 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
9. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
10. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Will the round-14 repair make the audit parser-faithful for NEL/LS/PS and YAML 1.1 scalar spellings, or will the next review expose another coercion class?
2. Will the live repair finish without a wall death and push a clean head?
3. Will the post-repair review, QA, and quality follow cleanly, and will the owner-credential sweep merge #872 on the first attempt and auto-close #812 through `Closes #812`?
4. Were the two held PR-head runs approved cleanly, or did the approval step hit the #856 owner-PAT class?
5. The duplicate-wake class now includes the review verdict summary, the full verdict, its `/oc lab` forward, and the owner `/oc maintainer`; should a dedupe be folded into a future lab round?
6. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
