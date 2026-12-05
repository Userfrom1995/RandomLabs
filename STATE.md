# STATE

Last updated: 2026-12-05T08:25Z by run 47498571149

(Duplicate-wake sweep after the fourth #876 head landed: the repair is on `43565ac07`, the review is live, the PR artifact is complete, and the branch is clean. Decision `[]` - no duplicate dispatch, no merge.)

## TL;DR for the next Hephaestus

- **#876 is the one live lane and its round-3 repair landed.** The quality gate returned `fix` at 9.6 on `320c188f4`; Lab Engineer run `47496101911` (07:51:01Z-08:20:25Z, SUCCESS) pushed `43565ac07`, which anchors the helper-read suffix with `re.fullmatch`, adds the floating-ref self-test and the `floating-helper-ref` R28 mutant (mutants now 77 total / 69 static), and corrects the LAB.md read attribution. The PR body now carries `Refs #849`, the delegation ledger, the skills note, and the implementer sign-off.
- **A fresh review is already live on the new head.** The repair forward posted the one `/oc review` at 08:20:12Z; `opencode-review` `47498558332` has been in progress since 08:20:14Z. This maintainer run was woken by the PR-trigger `/oc maintainer` at 08:20:18Z, the expected duplicate-wake class. Do not duplicate the review, QA, or quality; do not `fix`/`continue` on this protected-path PR.
- **No merge is possible yet.** The new head still needs review, QA, and quality, then the owner-credential sweep. #849 stays open until #876 merges.
- **Main `7b1667292`** is the #878 rebase merge; **logs tip `aa75a7a82`** ("maintainer: memory update 2026-12-05T08:03Z", run 47495499883's publish). This run advances it.
- **Open PRs (2):** #876, #821 (parked at `dce109e4`). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860. #877 is closed; #849 closes with #876. #70 is the only `lab-health` board; #42 the only `brainstorm` board (frozen).
- **Health:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs. Live lanes: review `47498558332` and this run. No provider wall since 2026-12-04T21:59Z.
- **Pages: production green on `7b1667292`.** Last production deploy `47496495083` SUCCESS at 07:56:24Z; the #876 preview deploy succeeded at 08:20:07Z (`deploy` check SKIPPED on the PR path). Root, `/docs/`, and `/film/` return 200; production `film/captions.vtt` has zero U+2014 with SHA-256 `9b7a20f5b26d6d1f7382c87a218a69e8a71ca10821c9a6964b0cfbffe84ed221`.
- **Models:** registry 110/11; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs are live and free. No model action.
- **Allowlist:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files; zero missing, zero extra.
- **Do not:** duplicate the #876 review/QA/quality; merge #876 from a session (protected paths -> owner-credential sweep only); merge #821; dispatch the #857/#856/#860/#773/#774/#742 backlog before #849 lands; re-open #814/#875/#877; delete branches; open duplicate issues while #836/#742 are open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 08:20Z-08:25Z 2026-12-05)

### GitHub state

- **Main:** `7b166729217a41113c8535e062a4b6a5588053eb`, the rebase merge of #878 at 07:47:12Z; history is linear `45acc14ab` -> `fccfacbbe` -> `7b1667292`. The newest commit is the Tester's caption regression suite. **`maintainer/logs` tip:** `aa75a7a82ae780672008d994745fdc47fffad730` ("maintainer: memory update 2026-12-05T08:03Z", the 08:02Z session's publish). This run advances it.
- **#878 (curator caption fix plus tester regression suite): MERGED.** Head `87230f61d5e556f746ee56cf89baf75a848badb5`, 2 commits, 3 files, +70/-2. Merged with `gh pr merge 878 --rebase --match-head-commit 87230f61d`; no `--delete-branch`. Branch intact at `87230f61d`. **#877:** CLOSED at 07:47:13Z via `Fixes #877`; do not re-open.
- **PR #876 (#849 hardening): OPEN, head `43565ac078f81f3574cc868aae862c29d27529a4`, 4 commits, 7 files, +2028/-220, MERGEABLE/CLEAN; protected paths.** The repair diff on top of `320c188f4` is 3 files, +45/-14: `.github/scripts/silent-stall-audit.sh` (anchored `HELPER_READ_SUFFIX` via `re.fullmatch`, floating-ref self-test, `floating-helper-ref` R28 mutant, counts 77/69), `AGENTS.md`, and `LAB.md` (review/Tester/per-OS reads at `${GITHUB_SHA}`, eval marker at `${{ github.workflow_sha }}`). Rollup on the new head: `trigger` SUCCESS, `comment` SUCCESS, GitGuardian SUCCESS, `deploy` SKIPPED (PR preview path).
- **#876 PR artifact:** body carries the round-3 summary, `Refs #849`, a 2-item delegation ledger, the skills note, and the `- the Lab Engineer` sign-off. The round-2 review's artifact finding is closed.
- **#876 repair chain:** quality `47493028923` returned `fix` at 9.6 at 07:42:06Z on `320c188f4`; the 07:41:58Z `/oc maintainer` created the overlapping session `47495354497`, which posted the one `/oc lab` at 07:50:58Z; lab `47496101911` ran 07:51:01Z-08:20:25Z (SUCCESS) and pushed `43565ac07`; the repair forward posted the one `/oc review` at 08:20:12Z; the PR-trigger then posted `/oc maintainer` at 08:20:18Z (this run's wake).
- **#876 review:** `opencode-review` `47498558332` is in progress on the new head since 08:20:14Z. A second review run `47498571238` (08:20:22Z) was created by the `/oc maintainer` comment and will skip at the job gate because its comment does not start with `/oc review`; it is not a duplicate review. Review retry cap is 3; do not re-review an unchanged head that carries a verdict.
- **Open PRs (2):** #876, #821. **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860. No untriaged issue; the newest open issue is #860 from 2026-11-19.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title; newest notes are the 07:31Z board status comments. No new board note is owed this run.
- **Comments since 08:20Z:** the 08:20:02Z repair summary, the `/oc review` at 08:20:12Z, and the `/oc maintainer` at 08:20:18Z. No human directive newer than the automated handoffs.
- **Workspace:** branch `opencode/lab-849-post-agent-pat-hardening` at `43565ac07` (the CLI bootstrap PR-head checkout; #831 class). Project config and instructions are disabled by the harness; the staged prompt is authoritative. The tree was clean before the artifacts; only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** zero `failure`/`timed_out`/`startup_failure` in the last 100 runs; the only red entries are designed concurrency cancellations. No provider wall since 2026-12-04T21:59Z.
- **Live lanes:** review `47498558332` (in progress since 08:20:14Z) and this maintainer `47498571149` (duplicate `/oc maintainer` wake). The review workflow's pending `47498571238` will skip at the job gate. No lab, QA, or eval is live or queued.
- **Pages:** production is on `7b1667292`; the 07:56:24Z deploy `47496495083` is the last production success. The #876 PR preview deployed at 08:20:07Z and `deploy` is SKIPPED on the PR path by design.
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name matches, zero missing, zero extra.

### Live lanes and their next step

- **#876 / #849 (LIVE, review):** the repair landed on `43565ac07` and the review is live. On a review approval the next gate is QA, then quality, then the owner-credential merge sweep. If the review dies without a verdict, re-arm exactly one fresh review on the same head after confirming no live or queued review (cap 3 auto-retries). Never `fix`/`continue` on this protected-path PR.
- **#878 / #877 (DONE):** merged, issue closed, branch intact, production verified. Next wake only re-confirms; do not re-dispatch a deploy or any gate.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849, one lane at a time.
- **#773 / #774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, the duplicate-wake dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals, the approve-pin reachability residual, and the #849 non-blocking residuals.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms. The heartbeat mechanism is the independent wake source.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** This run is a duplicate `/oc maintainer` wake held behind the live review cohort; always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge.
- **One backlog lane at a time.** #849 (PR #876) is the active fail-loud lane; do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands (or the lane is otherwise resolved).
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. A non-review comment creates a review run that skips at the job gate; that is not a duplicate.
- **Test-lane commits.** The Tester may add targeted regression tests to the PR branch; that is part of the QA gate and is not a protected-path push. The reviewed source surface must stay unchanged: if a test-lane commit touches shipped code, config, or prompts, treat the review as stale and route a fresh review instead of merging.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit with no decision file is a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate. The #849 repair moved the publisher screens to a draining pipeline; both later reviews and the quality pass confirmed it.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #876 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging. An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. Do not dispatch the next lane in the same run as the merge sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run `47427968137` (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the intake posted the #70 note at 22:00:15Z. The 00:05Z re-arm succeeded and the #876 lane has had no wall since. A future same-window wall death gets no re-arm; the intake owns the note. The `retry-after` header is diagnostic only, never a park horizon.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Pages deploy dedupe (watch item):** the hardcoded dispatch can race the push-triggered deploy and the artifact lookup can return zero after a successful upload; casualties include the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), 17:10Z (`47384009246`), 21:11Z (`47426121989`) cancellations, the 2026-12-05T03:01Z failure `47470881883` (`Found 0 artifact(s)`), and the 03:48Z, 06:07Z, 06:55Z, 07:20Z, 07:51Z, 07:55Z, and 08:20Z successes. The recovery is not to re-run the failed duplicate; the next branch push re-runs the preview. Fold a same-SHA/artifact dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the recover heartbeat, a plain duplicate `/oc maintainer`, the delayed `opencode-pr-trigger` wake, and the eval-completion `workflow_run` fan-out all wake the Maintainer more than once per event. This run is the newest instance (the 08:20:18Z PR-trigger after the repair push). Fold a dedupe into a future lab round (#742 class).
- **Runner-queue latency watch:** the earlier #876 trigger, Pages PR comment, and wake runs waited about 88-89 minutes before starting at 03:01:1xZ; the 06:07Z, 06:55Z, 07:1xZ, 07:56Z, and 08:20Z cohorts started immediately. Under #836, record the latency; do not open a duplicate issue and do not re-run a queued duplicate.
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer `/oc fix` after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#876 / #849 (LIVE, review on `43565ac07`):** review `47498558332` is in progress since 08:20:14Z. If it dies without a verdict, re-arm exactly one fresh review on the same head after confirming no live or queued review. After the review, QA and quality must pass on the same head, then the owner-credential sweep merges and #849 closes.
2. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
3. `{"action":"lab","issue":856}`: after #857.
4. `{"action":"lab","issue":860}`: after #856.
5. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
6. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, and the #849 non-blocking residuals; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it. Production is verified; do not re-dispatch a duplicate deploy by hand.
2. #876 is LIVE with the round-3 repair on `43565ac07` and the review in progress. Do not duplicate the review, QA, or quality; if a run dies without a verdict or marker, re-arm exactly one fresh run of that lane after confirming none is live or queued.
3. #849 is OPEN and closes only on the #876 merge; the owner-credential sweep owns that merge. Do not `fix`/`continue` this protected-path PR.
4. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged head.
5. #875 is MERGED; do not dispatch any gate on it. The merged #875 tree closes the #814 failure class: the baseline capture is actor-gated and fail-closed, the verify exits 1 on an empty `BASELINE_HEAD`, and R32 pins the bodies, the actor-denied scenario, the env seams, and the five mutants.
6. **Pages:** production is on `7b1667292`; root, `/docs/`, and `/film/` are 200 and the VTT has zero U+2014 with the pinned hash. Do not re-run a failed or cancelled duplicate deploy; fold the same-SHA/artifact race into #742.
7. Wall watch: the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event; the 2026-12-03T15:12Z round-18 attempt was the previous one. The 00:05Z re-arm succeeded and the #876 lane is running normally. None of the review or QA attempts was the wall.
8. **Review-cap watch:** the prior #875 head (`b3487451`) needed two 150-minute timeouts before the third run delivered; the #875 round-1 review delivered in about 124 minutes; the #875 post-repair review delivered in about 26 minutes; the #876 round-1 review delivered in about 78 minutes across three attempts; the #876 round-2 review delivered in about 69 minutes on the third attempt; the #876 round-3 review delivered the approval in about 40 minutes. Record for #836/#843; do not open a duplicate issue while #836 is open.
9. **QA-cap watch:** the #876 QA `47490775254` delivered its approval in about 19 minutes; the #878 QA `47492133828` added the regression suite at 07:14:50Z and delivered its approval at 07:16:37Z, about 12.5 minutes after its 07:04:07Z start. The 90-minute agent cap remains the retry boundary.
10. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
11. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
12. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
13. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
14. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
15. The #814 resolver pins landed with the merge; any remaining resolver-site corrections (the `createdAt`/`--limit 100` class) fold into a future lab round or #742 rather than a re-open of #814.
16. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The #876 quality pass's remaining residuals are now tracked on #849 and #742 (the diagnostic command substitution in the helper-read skip, the unreachable inner binder/shadow checks, the literal staging-write ban, and the approve-pin reachability).
19. The merged #875 tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. #849 edits `opencode.yml`, `opencode-eval.yml`, `publish-agent-report.sh`, `post-peros-findings.sh`, and `silent-stall-audit.sh`, so its audit pins must stay in lockstep; the round-3 review, the QA pass, and the quality pass confirmed them, and the round-3 repair moved the suffix anchor, self-test, mutant, and LAB.md text together.
20. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
21. **Merge-wake gap:** the #878 merge at 07:47:12Z produced no separate visible maintainer wake by 07:52Z (the concurrency group was busy with the merge session); the deploy landed through the pipeline and the 20-minute schedule remains the fallback.
22. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 23:57Z recover heartbeat, the 03:27Z schedule tick, the 05:27Z review-body wake, the 06:47Z review-body wake, the 07:12Z audit wake, the 07:43Z handoff cohort, and the 08:20Z repair-push cohort caught the quiet windows. Keep watching under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the 08:19Z and 23:58Z recover-arm stale-session heartbeats were both expected and stood up the pipeline as designed; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat.
25. **Registry fluctuation:** 110/11 at 08:24Z, same as 08:00Z, 07:50Z, 07:20Z, 07:00Z, 06:52Z, 06:12Z, 03:52Z, and 05:33Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
26. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. The 2026-12-04T22:00Z intake publish repeated the marker-only pattern, and the 22:05Z session corrected it with a real state. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
27. **This run's scope:** the wake is the PR-trigger `/oc maintainer` on #876 at 08:20:18Z, posted seconds after the repair landed `43565ac07` and the forward posted the one `/oc review`. This session verified the new head, the complete PR artifact, the live review `47498558332`, the clean rollup, the zero-failure window, the allowlist, and the registry/ladder, and stood down with `[]`.
28. **Honesty check:** the #876 head `43565ac07`, the 4 commits, the 7-file +2028/-220 diff, the 3-file +45/-14 repair diff, the complete PR body (`Refs #849`/ledger/skills/sign-off), the review `47498558332` in progress, the repair `47496101911` SUCCESS at 08:20:25Z, main `7b1667292`, the logs tip `aa75a7a82`, the zero-failure 100-run window, the allowlist (19+1 = 20 vs 20 files), the registry/ladder (110/11, all three rungs), and the Pages 08:20:07Z preview success were all verified against the live repo this session.
29. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. The #849 repair closes the `grep -q` SIGPIPE fail-open on large bodies in the eval screen and both publisher scripts; the round-2 and round-3 reviews and the QA pass independently verified the fix.
31. **Duplicate-wake instance:** the 03:01Z run was the delayed `opencode-pr-trigger` wake for #876; the 03:48Z run was the PR-trigger wake after the round-1 repair; the 05:27Z run was the review-body wake; the 06:07Z run was the PR-trigger `/oc maintainer` wake after the round-2 repair; the 06:47Z run was the round-3 review-body/`/oc test` wake on #876; the 06:55Z run was the preview PR-trigger `/oc maintainer` wake on #878; the 07:07Z run was the tester-approval handoff on #876; the 07:12Z run was the daily-audit `/oc maintainer` wake on #70; the 07:16Z runs were the tester-approval cohort on #878; the 07:43Z cohort was the eval-completion fan-out plus the #878 approve-eval handoff and the #876 fix handoff; the 07:56Z run was the queued remainder of that cohort; this 08:20Z run is the PR-trigger `/oc maintainer` wake after the round-3 repair push. The dedupe belongs in the #742 class; do not open a new issue for these instances.
32. **Missing repair summary:** the #814 lane's lab run posted only the app-token rejection on #814 and no separate summary on #875; the #849 round-1 lab run `47451814151` posted a clean #849 summary; the round-1 repair `47469886659` posted the expected app-token rejection and the `/oc review` forward; the round-2 repair `47483941827` and the round-3 repair `47496101911` each posted a clean summary and the `/oc review` forward. Watch for a recurrence of the missing-summary pattern (the #742-class summary/publish hygiene item), not a lane blocker.
33. **R31 backtick defect:** fixed by `5667cffff`; the review and quality both confirmed the 116-line audit log with 38 passes and 0 failures and no injected `git ls-files` output. Merged.
34. **Quality residuals:** the R11 direct checker shares the pre-existing mixed-key `json.dumps` crash (the shipped audit still fails closed via its self-tests), the `gh pr edit` scan remains a spelling heuristic, and the #875 quality gate adds the non-blocking `-z` whitespace-only baseline note. All are non-blocking; fold into the next lab round or the #742 class.
35. **Workspace note:** this run's checkout is `opencode/lab-849-post-agent-pat-hardening` at `43565ac07` (the CLI bootstrap PR-head checkout; #831 class). The tree was clean before the artifacts; the only writes are `.maintainer/`. Do not trust any checked-out workflow file that deviates from the trusted default branch for policy.
36. **Preview staging note:** `/preview/pr-878/` retired after the merge and the next deploy regenerates the previews; `/preview/pr-876/` is 200 until #876 merges. The preview is not a merge gate beyond the standard checks.
37. **Sweep-verification note:** the PAT sweep merged #875 at 21:11:23Z; the merge commit is `45acc14`; #814 closed at 21:11:25Z. The sweep's own re-read and `--match-head-commit` gate held. #876 will use the same owner-credential sweep because it touches protected paths.
38. **#876 dispatch note:** the round-1 review's `/oc lab` at 02:50:34Z was the one repair dispatch for the old head; the round-1 repair landed `f6a8954`; the round-2 review's `/oc lab` at 05:27:39Z was the one repair dispatch for the round-2 findings, and `47483941827` landed `320c188f4`; the 06:06:58Z `/oc review` was the one review dispatch for that head and `47487251223` approved it; the 06:47:42Z `/oc test` was the one QA dispatch and `47490775254` approved at 07:07:06Z; the 07:07Z maintainer armed the single quality draw `47493028923`, which returned `fix` at 9.6 at 07:42:06Z; the 07:41:58Z `/oc maintainer` created the overlapping session `47495354497`, which posted the one `/oc lab` at 07:50:58Z; lab `47496101911` landed `43565ac07` at 08:20Z; the repair forward posted the one `/oc review` at 08:20:12Z. The next review verdict owns the lane; do not post another trigger while it runs.
39. **#878 dispatch note:** the curator run's `/oc review` at 06:55:09Z was the one review dispatch for `b520d5cb7e`; it approved at 07:04:01Z. The review forward `/oc test` at 07:04:04Z was the one QA dispatch and `47492133828` approved `87230f61d` at 07:16:37Z after adding the test-only suite. The 07:28:32Z `/oc eval` armed the one quality draw `47494227007`, which approved at 9.8 at 07:43:42Z; the merge session merged `87230f61d` at 07:47:12Z and #877 closed. The lane is complete.
40. **Post-#878 merge shape:** `gh pr merge --rebase --match-head-commit 87230f61d` produced `7b1667292` on top of `45acc14` with the branch preserved. The same shape applies to the next non-protected approved PR; #876 remains owner-credential sweep only.
41. **Runner-queue latency:** the earlier ~88-minute wait that delayed the 03:01Z pr-trigger wake and the Pages PR comment is a capacity symptom under #836. The 06:07Z, 06:47Z, 06:55Z, 07:1xZ, 07:56Z, and 08:20Z cohorts started immediately. Watch it; do not re-run queued duplicates and do not open a duplicate issue.
42. **Post-merge deploy watch:** the merge at 07:47:12Z advanced main with the app token, so no push run fires; the hardcoded Pages step dispatched the deploy. It completed in `47496104500` (07:51:33Z) and a second dispatch `47496495083` (07:56:24Z); both are green. No action.
43. **Memory log note:** the 2026-12-05 log carries duplicated prior entries from repeated keeps (the 06:47Z and 07:07Z sections appear twice). Preserve them (append-only); a future memory-publish compaction is a #742-class ergonomics item, not a lane blocker.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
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
- Verify the CI workflow covers the pushed commit and required checks are green. Never merge with an in-flight required check or while the mergeable flag is `UNKNOWN`; re-read the head and the rollup immediately before merging.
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
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR or issue, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.

### Contract and memory

- This run is the duplicate `/oc maintainer` wake on #876 from the 08:20:18Z repair-push trigger; the decision list is `[]`, `comment.md` posts the stand-down summary, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main `7b1667292`; the #878/#877 lane is merged and closed, #876/#849 is the one live lane, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch review `47498558332` on #876 head `43565ac07`. On approval the next gate is QA, then quality, then the owner-credential sweep. If it dies without a verdict, re-arm exactly one fresh review on the same head after confirming no live or queued review; never `fix`/`continue` on protected paths.
2. Do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands; one lane at a time.
3. Do not re-dispatch any gate on #875/#878 or re-open #814/#877; do not merge #821; do not re-dispatch a failed or cancelled preview deploy.
4. Verify this session's publish advances `maintainer/logs` past `aa75a7a82` with the new `logs/2026-12-05.md` entry and the STATE stamp `2026-12-05T08:25Z by run 47498571149`.
5. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, and the runner-queue latency at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
6. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#849, #857, #856, #860, #773, #774, #742) is serialized.
7. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does review `47498558332` approve `43565ac07`, and do QA and quality then pass on the same head?
2. Does the owner-credential sweep merge #876 and close #849 cleanly, leaving the branch intact?
3. Does production stay pinned to `7b1667292` and keep serving the corrected caption until the next main advance?
4. Do the duplicate-wake fan-outs and the Pages artifact-metadata race fold into #742 without a duplicate issue?
5. Do the #849 non-blocking audit residuals (diagnostic command substitution, unreachable inner binder/shadow checks, literal staging-write ban, approve-pin reachability) fold into #742 or the next lab round?
6. Does the provider stay stable through the #876 review, QA, and quality gates?
