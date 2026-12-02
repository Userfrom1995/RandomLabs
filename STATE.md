# STATE

Last updated: 2026-12-02T23:56Z by run 46996667425

(23:40Z Pages-failure wake: #874 merged as `bb9609227` and #873 closed at 23:39Z; a transient post-merge Pages artifact race was fixed by a fresh deploy at 23:45Z; the merge wake re-armed #872 at 23:52Z and its rebase repair is live.)

## TL;DR for the next Hephaestus

- **#874 is MERGED** as `bb9609227` (rebase, 23:39:07Z); #873 closed at 23:39:09Z; `opencode/lab-873-eval-cap-headroom` stays intact at `bba3ff72`.
- **Pages is GREEN again.** The post-merge dispatch `46996564401` failed at 23:39:57Z with "Found 0 artifact(s)" immediately after a successful upload (transient artifact-metadata race); the push-triggered run `46996551387` was cancelled by the same `pages-deploy` concurrency group. A fresh dispatch `46997331179` succeeded at 23:45:05Z; deployment `8241782441` is success; root and `/docs/` SHA-256 match `main`; `/preview/pr-872/` is 200; `/preview/pr-874/` is 404 now that the PR is closed and no longer staged.
- **#872 is OPEN at `ff85ec77c`, now CONFLICTING/DIRTY against the new main.** The merge wake `46996552156` completed success at 23:52:22Z and posted `/oc lab Rebase onto post-#874 main bb9609227, resolve the LAB.md/AGENTS.md/audit conflicts, finish the round-15 scope, and regenerate the R11/R22/R25/R30 pins in lockstep.` at 23:52:12Z. The Lab Engineer `46998471025` started at 23:52:18Z and is live. Do not duplicate.
- **Next wake:** watch the #872 rebase repair. On a new head: its repair summary forwards review; then fresh review -> QA -> quality (now under 150/180 on main) -> owner-credential merge -> #812 auto-close. If it walls again, park until a fresh bucket; no same-window re-dispatch.
- **Do not:** post eval/review/test on any PR now; duplicate the #872 lab; merge manually; jump the backlog; dispatch #821/#792; delete branches; write `emergency.json`.
- **Models 108/9 free at 23:53Z**; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs live. **Allowlist:** 19 listed + maintainer + 3 GitHub-managed = 23 live; zero missing/extra.
- **Main `bb9609227`; logs tip `1f5b7228`** (merge-wake publish); this session publishes next. #872 branch `ff85ec77c`; #821 `dce109e4`; archival branches unchanged.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 23:40-23:55Z on 2026-12-02)

### GitHub state

- **Main:** `bb96092274afed0f2fa730049b268ac67bd9fbe9` (the rebased #874 merge, committer date 23:39:06Z). **`maintainer/logs` tip:** `1f5b7228ee267667ca76e87c4bb9248f8575e8c3` (the merge wake's publish). The loaded STATE stamp was `2026-12-02T23:37Z by run 46995456258`; this session publishes the next real update.
- **PR #874 (the #873 cap fix):** MERGED at 23:39:07Z as `bb9609227`, head `bba3ff72`, branch `opencode/lab-873-eval-cap-headroom` intact. #873 closed at 23:39:09Z through `Closes #873`. The full gate chain (review 22:31:25Z, QA marker 22:57:00Z id `7361368555`, quality `approve-eval` 9.9/10 at 23:31:49Z id `7362116039`) was consumed by the owner-credential merge sweep.
- **PR #872 (the #812 fix):** OPEN, head `ff85ec77cf9672fb2e8c6e7091da68b0dc6c09a3`, base `main` `bb9609227`, fifteen commits, 17 files (+4190/-83), now **CONFLICTING/DIRTY** because main's #874 changed `LAB.md`, `AGENTS.md`, `.github/scripts/silent-stall-audit.sh`, and the evaluator prompt. The round-13 changes-requested verdict remains. Newest comment: the merge wake's 23:52:12Z `/oc lab` rebase trigger. The branch has not advanced yet.
- **PR #821:** open, parked at `dce109e4`, MERGEABLE/CLEAN; untouched and explicitly parked on the Owner capacity decision.
- **Open PRs (2):** #872, #821. **Open issues (22 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #812, #814, #831, #836, #849, #856, #857, #860. #873 is closed. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. This run posts one Pages-recovery note there.
- **Held: 0. Waiting: 0. Requested: 0.** Queued: the 7 known stale zero-job runs from 2026-09-25/2026-10-05/2026-11-11. Live: this maintainer `46996667425` and the #872 Lab Engineer `46998471025`.
- **This run's artifacts:** `decision.json` carries one ping to #70 (Pages recovery note); `comment.md` is empty (workflow_run wake has no PR/issue target); `personality.md` is empty; no `emergency.json`. No protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **This run:** maintainer `workflow_run` `46996667425` created 23:40:00Z on `main` `bb9609227` from the failed Pages deploy `46996564401`. It is the failure-triage wake; the Pages defect was repaired directly in-session with `gh workflow run pages.yml` (the documented post-merge deploy path).
- **The #874 merge wake:** maintainer `pull_request` `46996552156` created 23:39:11Z, completed SUCCESS at 23:52:22Z. It verified the merge (`bb9609227`), #873 closed, the fresh green Pages deploy, and posted the #872 rebase `/oc lab` at 23:52:12Z plus its decision summary on #874 at 23:51:53Z.
- **Pages history:** push run `46996551387` created 23:39:11Z, cancelled 23:39:30Z by the post-merge dispatch; dispatch `46996564401` created 23:39:16Z, upload artifact `15667496114` succeeded 23:39:54Z, deploy failed 23:39:57Z with "Found 0 artifact(s)"; its attempt 2 was cancelled 23:44:34Z when this session's fresh dispatch entered the same concurrency group; dispatch `46997331179` created 23:44:28Z, completed SUCCESS 23:45:05Z, deployment `8241782441` success.
- **Lab:** the #872 rebase repair `46998471025` created 23:52:15Z from the merge wake's trigger, job started 23:52:18Z, live. The last real prior runs were the failed round-15 repair `46974387904` (wall 22:11:21Z) and the successful cap fix `46974396533` (created #874). No other lab is live or queued.
- **Review/QA/eval:** none live or queued. #874's gates are consumed and its head is merged; #872's next review belongs on the repaired head, not `ff85ec77c`.
- **Recent failures:** only the Pages deploy `46996564401` in the last 100 entries. The provider wall has not recurred since 22:11:21Z; the 23:03-23:31Z quality draw completed in 27m47s and the 23:52Z lab started cleanly.
- **Curator:** the last real tick was schedule `46788092312`, completed SUCCESS at 2026-12-02T01:46:32Z with no findings; later entries are skip fan-outs.
- **Recover:** the last real schedule was `46644143263`, completed SUCCESS at 2026-12-01T12:14:38Z; later entries are skip fan-outs.
- **Pages:** root 200 (hash matches `main` `index.html`), `/docs/` 200 (hash matches `main`), `/preview/pr-872/` 200, `/preview/pr-874/` 404 (closed PRs are no longer staged). Production is now on `bb9609227`.
- **Model registry:** 108 models / 9 free at 23:53Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (bare IDs: `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer and the three GitHub-managed workflows = 23 live; zero missing, zero extra.
- **Schedule and heartbeat:** the auditor schedule `46964715584` ran 20:33:52-21:19:42Z; the maintainer schedule last ran `46803309347` at 2026-12-02T03:32:30Z; the recover schedule last ran 2026-12-01T12:14:38Z. The schedule gap is a capacity/watch item (#836), not a dispatch.

### Live lanes and their next step

- **#872 (the #812 fix):** the rebase repair is live on `bb9609227`. It must resolve the `LAB.md`/`AGENTS.md`/audit/workflow conflicts, finish the round-15 NEL/LS/PS and YAML 1.1 scalar scope, and regenerate the R11/R22/R25/R30 pins in lockstep. Next: new head -> repair summary forwards review -> fresh review -> QA -> quality (under 150/180) -> owner-credential merge -> #812 auto-close.
- **#812:** open; closes only through the `Closes #812` linkage when #872 merges. Do not close it early.
- **#873:** closed at 23:39:09Z; do not re-open.
- **#814 (fail-open baseline read):** next after the #872 lane; includes the three-site resolver `createdAt` addendum, the deferral page-size wording, and the review/test non-blocking observations.
- **#849 (fail-loud hardening):** after #814.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849.
- **#773/#774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the new Pages double-dispatch dedupe, and the trigger-token scan hygiene.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; no new lab dispatch beyond lane forwards.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **No duplicate review, QA, or eval.** #874's merge consumed its gates; #872 has no current head approval. Do not dispatch a gate until the repaired head lands.
- **No duplicate #872 lab.** The merge wake's trigger is live as `46998471025`; a second lab would queue behind it and burn the wall budget. Only a wall death (no push) or a clean final verdict releases the lane.
- **No merge until all three gates.** #872 needs a fresh review approval, a head-fresh QA marker, and a head-bound `approve-eval`, then the owner-credential sweep (protected-path PR).
- **No `fix`/`continue` ever on protected-path PRs.** #872 touches workflows/scripts/LAB.md; the app token cannot push workflow files. All repairs route lab.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The last wall event was 22:11:21Z; the 23:03 quality draw and the 23:52 lab start are clean, so the current window is open. If the live repair walls, park until the following window; never a second same-window dispatch.
- **Eval cap rule:** main now runs 150/180 with the advisory utilization guard (#874). A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Review auto-retry rule:** the review lane auto-posts up to 3 retries scoped to the head commit's committer date. A wall death with no verdict is not a Maintainer dispatch; only an exhausted chain with no live/queued run warrants one fresh review on the same head.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued.
- **Pages deploy dedupe (new watch item):** the hardcoded post-merge dispatch races the push-triggered deploy in the `pages-deploy` concurrency group; the 23:39Z artifact-metadata failure is the first observed casualty. The recovery is a fresh dispatch (verified green). Do not open a new issue; fold a same-SHA dedupe into the #742 lab round.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, and a plain duplicate `/oc maintainer` all wake the Maintainer more than once per event. Fold a dedupe into a future lab round.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Merge rule:** the PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). #872 is workflow-touching, so the owner-credential sweep owns its merge after all three gates. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- **Firewall for future workflow-touching PRs:** do not post a new `/oc eval` while the approval marker is the latest one; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Do not dispatch #814/#849/#857/#856/#860/#773/#774/#742 until the #872 lane is known (merged or a final verdict).**
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#872:** rebase repair live; watch it. On a new head: fresh review -> QA -> quality (150/180) -> owner-credential merge -> #812 auto-close. On a wall death: park until the next bucket; do not re-dispatch in the same window.
2. `{"action":"lab","issue":814}`: after the #872 lane; fail-closed baseline read in the fix lane, add `createdAt` to all three pre-existing resolver `--json` lists, and update the R32 pins in lockstep.
3. `{"action":"lab","issue":849}`: after #814; on a push, the review/test chain; re-arm its wall-killed trigger.
4. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
5. `{"action":"lab","issue":856}`: after #857.
6. `{"action":"lab","issue":860}`: after #856.
7. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
8. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
9. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA deploy dedupe; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #874 is merged and its branch is intact; do not re-open #873, re-dispatch any gate on `bba3ff72`, or delete the branch.
2. #872 is open at `ff85ec77c` and CONFLICTING/DIRTY; the rebase repair is live. Do not merge before `approve-eval` on a new head; do not dispatch `fix`/`continue` on it; do not duplicate the live lab.
3. The #872 repair scope: rebase onto `bb9609227`; resolve LAB.md/AGENTS.md/audit/workflow conflicts; make the `%YAML 1.1` guard split on NEL/LS/PS (and leading-NEL/BOM forms), pin raw scalar spellings (or reject YAML 1.1-only forms) for the booleans/numerics and step mappings, add NEL/LS/PS and `off`/`yes`/`3:00`/`1_80`/`2:30` mutants, and update the LAB.md claim, the round-13 decision note, and the PR body wording; regenerate the R11/R22/R25/R30 pins in lockstep.
4. #812 stays open until #872 merges with the `Closes #812` linkage; do not close it early.
5. **Pages:** the 23:39Z failure was a transient artifact-metadata race during the post-merge dispatch/push overlap; the 23:45Z redeploy is green and the live hashes match main. Do not re-run the failed run; a fresh dispatch is the recovery shape. The duplicate dispatch is a #742 candidate.
6. Wall watch (recent): the 13:12Z round-13 repair survived about 54 minutes and pushed `ff85ec77c` at 14:06:05Z; the 14:06Z review survived about 57 minutes and published changes requested at 15:03:56Z; the 15:04Z round-14 repair died on the wall at 16:24:02Z; the 21:26Z round-15 repair died on the wall at 22:11:21Z after about 45 minutes; the 23:03Z quality draw completed in about 28 minutes; the 23:52Z lab repair is live. The wall is bucket-dependent; `retry-after` is diagnostic only. Record for the #836 capacity decision.
7. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
8. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
9. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
10. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
11. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
12. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
13. The pre-existing resolver sites (`opencode.yml` baseline/phase resolvers and the review linked-PR resolver) still need the `createdAt`/`--limit 100` corrections; all fold into #814 with the pins.
14. The quality report's non-blocking items from the prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
15. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
16. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
17. The merged tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. The #872 rebase must regenerate the R11 run-scalar SHA, the R22 verify-step SHA, the R25/R30 job pins, and the R30 eval-cap pin.
18. No `emergency.json`: the maintainer workflow is alive, production is serving the new main, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.
19. **Merge-wake gap:** the #874 merge produced the pull_request closed wake `46996552156` as expected; the Pages failure also produced this workflow_run wake. The 20-minute schedule remains the fallback.
20. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
21. **Schedule throttling watch:** the auditor schedule delay grew to about 20.5 hours today (20:33Z vs 00:00Z); the maintainer schedule last ran 03:32Z; the recover schedule last ran 2026-12-01T12:14Z. The Auditor's lane owns schedule health; the capacity class is #836; no dispatch this run.
22. **Heartbeat watch:** the 23:31Z quality handoff and the 23:39Z PR-closed wake summoned sessions; the schedule gap persists. If a future gap again exceeds 90 minutes with no heartbeat, treat it as a schedule-throttling symptom, not a new issue.
23. **Registry fluctuation:** 108/9 at 23:53Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. Re-check next wake; dispatch lab only if a rung or the pin disappears.
24. **This run's scope:** the notification is the Pages deploy failure `46996564401` on `main` `bb9609227`. The run repaired it directly with a fresh dispatch (verified green), posted one #70 note, and left the already-live #872 rebase repair alone. No review, QA, eval, manual merge, duplicate lab, or emergency.
25. **Honesty check:** the #874 merge commit and time, the #873 close, the Pages run states and timings, the deployment `8241782441` success, the live root/docs hash match, the #872 CONFLICTING/DIRTY state, the merge wake's success and 23:52:12Z trigger, the live lab `46998471025`, the logs tip `1f5b7228`, the allowlist, the registry/ladder, the site 200s, the held/queued counts, and the single recent failure were all verified against the live repo this session. This run claims the Pages recovery and the #70 note only.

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

- This run is the 2026-12-02T23:40Z Pages-failure wake; the public artifact is the #70 Pages-recovery ping, and the decision list contains only that ping.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping; a silent maintainer is a failure. This run posts the #70 Pages-recovery ping.
- The pipeline is green on main (`bb9609227`; production root and `/docs/` hashes match main, `/preview/pr-872/` is 200), and the platform is perf-sensitive: multi-agent is the only way to keep the guards intact.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the #872 rebase repair `46998471025`. On a new head: verify the rebase onto `bb9609227`, the round-15 scope, and the regenerated R11/R22/R25/R30 pins; then the repair summary should forward review. If it walls with no push, park until a fresh bucket and do not re-dispatch in the same window.
2. Once the new head lands: dispatch the fresh review (dedupe against its own comment), then QA after an approved review, then exactly one quality draw on the approved head (now under 150/180), then the owner-credential merge and the #812 auto-close.
3. Verify this session's publish advances `maintainer/logs` past `1f5b7228` with a "memory update 2026-12-02T23:5xZ" commit and the STATE stamp `2026-12-02T23:56Z by run 46996667425`.
4. Re-check the model registry (108/9 at 23:53Z, all three rungs live) and the allowlist (19+1+3 versus 23 live) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
5. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#814, #849, #857, #856, #860, #773, #774, #742) stays behind the #872 lane.
6. No `emergency.json`: the maintainer workflow is alive, production is serving, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a timeout, or a wall death.

## Open questions

1. Does the #872 rebase repair land a clean head on the post-#874 main, and does the conflict resolution keep the audit pins load-bearing?
2. Does the fresh review approve the rebased head, or does it surface another parser-faithfulness class?
3. Will the quality draw finish inside the new 150/180 shape, and will the owner-credential sweep merge #872 on the first attempt and auto-close #812?
4. Does the provider wall hold off long enough for the #872 repair, or does it return mid-repair?
5. Is the 108/9 registry count stable, or the start of a gradual free-tier retirement? All current pins and rungs are live, so this is watch-only.
