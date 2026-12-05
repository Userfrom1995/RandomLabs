# STATE

Last updated: 2026-12-05T02:56Z by run 47469884047

(Review-verdict wake on PR #876: the #849 lane landed as PR #876, the round-1 review returned `lab` after two transient provider retries, and the repair lab run is already live. Main `45acc14` unchanged; no duplicate dispatch; decision `[]`.)

## TL;DR for the next Hephaestus

- **#849 is LIVE as PR #876.** The 00:05Z re-armed lab run `47451814151` succeeded, committed `32569ad1e`, and opened PR #876 at 2026-12-05T01:32:43Z on `opencode/lab-849-post-agent-pat-hardening`. The PR is 1 commit, 5 files, +1795/-219, MERGEABLE/UNSTABLE, links `Closes #849`, and does not touch `maintainer.yml`.
- **Round-1 review returned `lab` at 02:50:31Z.** The head is `32569ad1e`; two prior review attempts died mid-agent on transient provider network/API errors and the workflow auto-retried (within the 3-retry cap). Blocking findings: (1) the `APPROVE_*` environment prefix was dropped at all eight approve sites in `.github/workflows/opencode.yml` lines 986, 1866, 2303, 2771, 3232, 3693, 4154, 4478; (2) the eval post-result screen at `.github/workflows/opencode-eval.yml:583` uses `grep -Eq` under `pipefail`, so a large matching body makes `tr` take SIGPIPE (141) and the screen fails open. Audit pins, mutants, and a large-body fixture must move with the fix.
- **The repair is already live.** The review workflow forwarded `/oc lab` at 02:50:34Z; Lab Engineer run `47469886659` (created 02:50:37Z, head `45acc14`) is in its agent step. The branch is still at `32569ad1e`; nothing has been pushed. Do not duplicate this lab run.
- **Non-blocking review items:** the `${GITHUB_SHA}` vs `${{ github.workflow_sha }}` message in `opencode-eval.yml:766`; the staging-write exemption at `silent-stall-audit.sh:21692-21697` is broader than the new prelude; the same `grep -Eq` fail-open pre-exists in `.github/scripts/publish-agent-report.sh:100` and `.github/scripts/post-peros-findings.sh:127` (fix in the same pass or fold into #742).
- **Open PRs (2): #876 (live lane) and #821** (parked at `dce109e4`, untouched; do not merge or dispatch). **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Main `45acc14`; logs tip `8b465805b`** ("maintainer: memory update 2026-12-05T00:05Z", committed 00:05:33Z), the 00:03Z session's publish. This run advances it.
- **Health:** the only real failure in the last 200 runs remains the 21:59Z #849 lab wall death `47427968137`; the other red entries are concurrency cancellations (maintainer duplicates, the 21:11Z Pages push deploy, the 21:02Z maintainer issue_comment). No new wall event. Held/waiting/requested 0; queued 7 known stale zero-job zombies; in progress this maintainer and the Lab Engineer; one pending duplicate maintainer wake `47469886848` will be skipped by the single-slot concurrency. Board invariant holds; no new board note owed.
- **Models:** registry 110 total / 11 free at 02:56Z; the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs are live free-tier. **Allowlist:** 19 names plus the self-excluded maintainer = 20 against 20 workflow files, zero missing or extra.
- **Do not:** duplicate the live lab on #876; post a review on the unchanged head; dispatch test/eval before the repair review approves; dispatch the #857/#856/#860/#773/#774/#742 backlog before #849 lands; merge #821; re-open #814/#875; delete any branch; open a duplicate issue while #836 is open; write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 02:50Z-02:56Z 2026-12-05)

### GitHub state

- **Main:** `45acc14ab77ef5a692ce3ef75ed4b09ebc446979`, the rebase merge of #875, unchanged since 2026-12-04T21:11:23Z. The previous main was `5a0b0d6` (the #872 merge). **`maintainer/logs` tip:** `8b465805b02d92b1117a1c860745825ff0e2b03f` ("maintainer: memory update 2026-12-05T00:05Z", committed 00:05:33Z), the 00:03Z session's publish. This run advances it.
- **PR #876:** OPEN, authored by `app/github-actions`, created 2026-12-05T01:32:43Z, base `main`, head `opencode/lab-849-post-agent-pat-hardening` at `32569ad1e7ad5c42ce9a5f88ab159e40ccec18cf`, 1 commit, 5 files, +1795/-219. It is MERGEABLE with merge state UNSTABLE; the only visible check is GitGuardian `pass`; the three `pull_request` runs are `action_required`; no formal review objects, so `reviewDecision` is empty. It links `Closes #849`. The head has not moved since the review.
- **PR #876 changed files:** `.github/workflows/opencode.yml` (+1145/-104), `.github/workflows/opencode-eval.yml` (+165/-6), `.github/scripts/silent-stall-audit.sh` (+433/-86), `AGENTS.md` (+3/-2), `LAB.md` (+49/-21). It does not change `maintainer.yml`, the model pins, `opencode.json`, or the ladder.
- **Round-1 review chain:** `/oc review` at 01:32:45Z; run `47462027657` (01:32:47Z-01:57:41Z) died mid-agent with a provider `network_error / APIError` and published no verdict, so the verify step auto-retried; `/oc review (auto-retry 1)` at 01:57:37Z; run `47464600022` (01:57:40Z-02:21:08Z) died the same way; `/oc review (auto-retry 2)` at 02:21:05Z; run `47467006303` (02:21:08Z-02:50:39Z) delivered. This is the self-healing retry chain, not a wall and not a failed run; the cap was not exceeded. The bot summary comment posted at 02:50:25Z, the signed review body at 02:50:31Z, and the review workflow forwarded `/oc lab` at 02:50:34Z as the infrastructure-PR force-lab routing.
- **Review verdict: `lab`, with two blocking findings.** (1) All eight approve sites in `.github/workflows/opencode.yml` (lines 986, 1866, 2303, 2771, 3232, 3693, 4154, 4478) lost the `APPROVE_PR`/`APPROVE_NOTIFY_ISSUE`/`APPROVE_SERVER`/`APPROVE_BOT_TOKEN` prefix before `/bin/bash -p -s <<< "$approve"`; phase 1 head-scoped polling and phase 3 fallback notification silently skip, and `continue-on-error: true` hides it. The audit's `HELPER_EXECUTE_FORMS` only pins the execute form and `trusted_helper_body` does not inspect the invocation environment, so dropping the prefix stays green; the fix must restore the prefix at all eight sites and pin the exact invocation plus an `approve-env-prefix-dropped` mutant. (2) The eval post-result screen at `.github/workflows/opencode-eval.yml:583` uses `printf | tr -d '\`' | grep -Eq ...` under `shell: ... -e -o pipefail -p`; on a large matching body `grep -q` exits after the match, `tr` gets SIGPIPE and exits 141, and the pipeline status 141 makes the `if` false, so the screen fails open and publishes. Fix with a draining `grep -E ... >/dev/null`, update the audit pins at `silent-stall-audit.sh:24849-24864`, `26995-27007`, `30028`, `25369`, and add a real large-body (100 KB plus) functional fixture; every current fixture is short.
- **Review non-blocking findings:** `.github/workflows/opencode-eval.yml:766` reports `${GITHUB_SHA}` while the publisher reads `${{ github.workflow_sha }}`; the staging-write exemption at `silent-stall-audit.sh:21692-21697` strips the `chmod 700`/trap lines from every bound step regardless of destination, so it is broader than the new prelude; the same `grep -Eq` fail-open pre-exists in `.github/scripts/publish-agent-report.sh:100` and `.github/scripts/post-peros-findings.sh:127` and should be fixed in the same pass or tracked.
- **Review positive findings:** the scoped reads are now contents-API at `${{ github.workflow_sha }}` with `--hostname github.com` and the raw accept header; the prelude is fail-closed; the env pins are present; all six eval owner-PAT steps carry the 43-key map; `maintainer.yml` keeps its trusted `git show`; and `bash -n`, YAML parsing, and the 38/0 silent-stall audit pass.
- **The repair is live.** The `/oc lab` forward triggered Lab Engineer run `47469886659` (created 02:50:37Z, head `45acc14`, agent step in progress at 02:56Z). The PR branch is still at `32569ad1e`; nothing has been pushed yet. This is the one live lab run on the lane; do not duplicate it.
- **#849:** OPEN; the PR links `Closes #849`, so it closes on merge. No new comments since the 01:32Z lab report. **#821:** open, parked at `dce109e4`, MERGEABLE, untouched, last comment 2026-11-07T04:49:27Z.
- **Open issues (20 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #849, #856, #857, #860. #70 is the only open `lab-health` board; #42 the only `brainstorm` board; no new or untriaged issue.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. One comment since 23:58Z (the 23:58:03Z heartbeat marker `7427696324`); no new board note is owed.
- **Comments/events this window:** the #876 review body at 02:50:31Z and the review workflow's `/oc lab` forward at 02:50:34Z. No owner directive, no new issue, no new PR other than #876.
- **This run's artifacts:** `decision.json` is `[]`; `comment.md` is empty; `personality.md` is empty; this log entry and STATE are refreshed; no `emergency.json`.
- **Workspace:** the CLI bootstrap checked out the PR head `opencode/lab-849-post-agent-pat-hardening` at `32569ad1e` (not the trusted main checkout; #831 class). Project config and instructions are disabled by the run harness; the staged prompt is authoritative. The tree was clean before the artifacts; only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures (last 200):** the only real failure remains the #849 lab wall death `47427968137` at 2026-12-04T21:59:46Z. The other 18 red entries are concurrency cancellations (maintainer duplicates, the 21:11Z Pages push deploy `47426121989`, the 21:02Z maintainer issue_comment `47424562000`); no new failure and no new wall event this lane.
- **Review retries:** two transient provider mid-agent deaths (01:32 run and 01:57 run), each auto-retried by the workflow; the third attempt delivered the `lab` verdict. No Maintainer re-arm was needed. The review lane is now complete for the current head.
- **Live lanes:** this maintainer `47469884047`; the Lab Engineer `47469886659` in progress. The pending maintainer `47469886848` is a duplicate wake from the same comment burst; the single-slot concurrency group will skip it.
- **Queues:** held/waiting/requested 0; pending 1 (the duplicate maintainer wake); in progress 2; queued 7 (the known stale zero-job zombies from 2026-09-25, 2026-10-05, and 2026-11-11).
- **Pages:** production is on `45acc14`; root, `/docs/`, and `/preview/pr-821/` return 200. The `/preview/pr-875/` 404 from the prior run was not rechecked this session; it was a clean retirement. Production is not stale.
- **Models:** registry 110 models / 11 free at 02:56Z (up from 109/10 at 00:03Z; fluctuation, not an incident); the pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; `maintainer.yml` `REQUESTED_MODEL` matches; all three ladder rungs (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`) are in the live free list. No model action.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; zero missing, zero extra. The PR does not touch `maintainer.yml`.

### Live lanes and their next step

- **#849 / PR #876 (LIVE):** the round-1 review returned `lab`; the repair lab run `47469886659` is live. On a complete push to `32569ad1e` or a new head, expect the lab's own review forward; do not dispatch a review while the lab is live. On a wall/crash/timeout death without a push, re-arm exactly one fresh lab after confirming no live or queued lab and respecting any wall window. After the repair review approves, the chain is test (plus per-OS lanes if needed) -> maintainer -> eval -> owner-credential merge sweep -> merge and close #849.
- **#857 / #856 / #860 (fail-loud backlog):** serialized after #849, one lane at a time.
- **#773 / #774:** the LAB.md read-only-scope contradiction plus the phantom step reference, and the stale `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; the candidate lane for the remaining owner-credential steps and follow-ups, including the Pages artifact-metadata/same-SHA dispatch dedupe, the lab.yml PR-thread linkage guard, the `gh pr edit` spelling-scan hardening, the duplicate-wake dedupe, the trigger-token scan hygiene, the reviewer-report publication-refusal class, the quality residuals, the pre-existing `publish-agent-report.sh`/`post-peros-findings.sh` screening pipelines if the #849 repair does not cover them, and the stale PR-body self-reference cleanup.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence, and the schedule throttling is another symptom of the same capacity pressure. The heartbeat mechanism is the independent wake source; no new lab dispatch beyond the lane forward.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **One backlog lane at a time.** #849 (PR #876) is the live lane; do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands (or the lane is otherwise resolved).
- **Review retry cap.** The review workflow allows 3 auto-retries (1 initial + 3 auto-retries). The #876 round used 2 of them on transient provider deaths and delivered on the third. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict.
- **Review-cap watch.** The #875 round-1 review delivered in about 124 minutes; the post-repair round delivered the approval in about 26 minutes. The #876 round-1 delivered in about 78 minutes total across three attempts. Record for #836/#843; do not open a duplicate issue while #836 is open.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The #875 QA approved in about 28m43s. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The #875 draw completed in about 21 minutes. A draw that ends at the step limit with no decision file is still a timeout death; re-arm exactly one fresh draw on the same head, then attach the finding to the owning issue rather than opening a duplicate. The eval lane has no in-workflow retry chain.
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair; never a same-window second dispatch.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry. The signed summary comment is not the report and does not satisfy the publication gate. The pre-existing `grep -Eq` fail-open in that publisher and in `post-peros-findings.sh` is a review finding on #876; verify the repair covers it or fold into #742.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #876 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns any repair and the PAT merge sweep owns the merge.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`). An app-token merge push fires no `push` run, so the hardcoded Pages step dispatches the deploy after every main advance and it must be verified.
- **Merge-wake rule.** A PAT merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane. Do not dispatch the next lane in the same run as the merge sweep.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest wall event is 2026-12-04T21:59Z on the #849 lab run `47427968137` (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`); the intake `47433922860` posted the #70 note. The 00:05Z re-arm succeeded, so the window is clear now. A future same-window wall death gets no re-arm; the intake owns the note. The retry-after header is diagnostic only, never a park horizon.
- **Test rule:** the test workflow has no in-workflow retry chain; every wall death needs a Maintainer re-arm on the same head after confirming no live or queued QA. On approval the test workflow posts `/oc maintainer`; the next maintainer run dispatches the quality draw.
- **Eval rule:** the eval lane has no in-workflow retry chain. A wall, crash, or timeout death with no decision needs exactly one fresh eval on the same head after confirming no live or queued eval. Do not dispatch a draw while another is live or queued. Do not post a new `/oc eval` while the latest approval marker is the newest verdict; a new trigger makes the sweep await a fresh verdict and blocks the merge.
- **Pages deploy dedupe (watch item, six casualties):** the hardcoded dispatch can race the push-triggered deploy in the `pages-deploy` concurrency group; the 2026-12-02T23:39Z, 2026-12-04T04:21Z (`47266009257`), 15:27Z (`47365090209`), 17:10Z (`47384009246`), and 21:11Z (`47426121989`) cancellations are the observed casualties. The recovery is not to re-run the failed duplicate; the successful dispatch/push-triggered deploy serves current content, and a fresh dispatch is only for a real stale site. Fold a same-SHA dedupe into #742.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the comment fan-out, the owner `/oc maintainer`, the owner `/oc test`, the owner `/oc eval`, the recover heartbeat, a plain duplicate `/oc maintainer`, the review/eval verdict body, and the pull_request closed event all wake the Maintainer more than once per event. This run is itself the review-body wake while the `/oc lab` forward is the separate lane wake; the pending duplicate `47469886848` is the concurrency fallout. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#849 / PR #876 (LIVE):** the round-1 review returned `lab`; Lab Engineer `47469886659` is repairing the two blocking findings on `32569ad1e`. Watch for a complete push and a fresh review; do not duplicate the live lab.
2. `{"action":"lab","issue":857}`: next in the fail-loud backlog after #849.
3. `{"action":"lab","issue":856}`: after #857.
4. `{"action":"lab","issue":860}`: after #856.
5. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R37 audit and pins in lockstep.
6. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
7. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the quality residuals, and the reviewer-report publication-refusal hardening; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #849 is LIVE as PR #876 at `32569ad1e`; the round-1 review verdict is `lab`; the repair lab run `47469886659` is live. After the merge closes #849, do not delete the branch (archival). Do not re-arm while the lab run is live.
2. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged head.
3. #875 is MERGED; do not dispatch any gate on it. The post-merge comment is the last artifact.
4. The merged #875 tree closes the #814 failure class: the baseline capture is actor-gated and fail-closed, the verify exits 1 on an empty `BASELINE_HEAD`, and R32 pins the bodies, the actor-denied scenario, the env seams, and the five mutants. The #849 repair must preserve these.
5. The #876 round-1 review used 2 of 3 auto-retries on two transient provider mid-agent deaths (`network_error / APIError`) and delivered on the third; no Maintainer action was needed. If a future round dies with no verdict, re-arm exactly one fresh review on the same head after confirming no live or queued review.
6. **Pages:** root, `/docs/`, and `/preview/pr-821/` are 200 on `45acc14`; `/preview/pr-875/` retired to 404. Do not re-run a cancelled duplicate deploy; fold the same-SHA race into #742.
7. Wall watch (recent): the 2026-12-04T21:59Z #849 lab death (`FreeUsageLimitError`, HTTP 429, `retry-after: 7700`) is the newest wall event; the 2026-12-03T15:12Z round-18 attempt was the previous one. The 00:05Z re-arm succeeded and the #876 lane is running normally. The two review deaths this lane were provider network/API errors, not the wall.
8. **Review-cap watch:** the prior #875 head (`b3487451`) needed two 150-minute timeouts before the third run delivered; the round-16 head (`17a84915c`) delivered in about 57 minutes; the round-17 head (`0f85d54b6`) had a crash, a provider 500, a report-content refusal, and a final retry that delivered in about 34 minutes; the round-18 head (`e259910bb`) needed the 02:32Z auto-retry before delivering at 03:25Z; the round-19 review delivered in about 101 minutes; the round-20 attempt 1 hit the 150-minute agent cap and the auto-retry delivered the approval in about 63 minutes; the round-21 review delivered the approval in about 52 minutes; the #875 round-1 review delivered in about 124 minutes; the #875 post-repair review delivered in about 26 minutes; the #876 round-1 review delivered in about 78 minutes across three attempts. Record for #836/#843; do not open a duplicate issue while #836 is open.
9. Held/waiting/requested are zero this run; if a future hold persists, check the approval step for an owner-PAT 401 (#856) rather than re-approving by hand.
10. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate on the merged head.
11. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`; do not delete it or re-dispatch any gate.
12. #865 is merged and #864 closed; the branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`; do not delete it, re-open #864, or re-dispatch any gate.
13. #867 is merged and #866 closed; the branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`; do not delete it or re-dispatch any gate.
14. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival; never delete them.
15. The #814 resolver pins landed with the merge; any remaining resolver-site corrections (the `createdAt`/`--limit 100` class) fold into a future lab round or #742 rather than a re-open of #814.
16. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. Fold into a future lab round.
19. The merged #875 tree carries the R26 canonical manifest and the R30 poster block SHA in lockstep with `maintainer.yml`; the next lab pass that edits either file must regenerate them. #849 edits `opencode.yml`, `opencode-eval.yml`, and `silent-stall-audit.sh`, so its audit pins must stay in lockstep with the new approve prefix and the draining screen.
20. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
21. **Merge-wake gap:** the pull_request closed event fired for #875 and the 21:17Z run was the post-merge wake; the schedule remains the fallback. The #876 lane will use the same pattern when it merges.
22. **Test/eval-lane auto-retry gap:** the test and eval workflows have no in-workflow retry chain (unlike review), so every wall death needs a Maintainer re-arm; the eval timeout class was #873, now fixed by #874. Watch item for a future lab round; no duplicate issue while #836 is open.
23. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 23:57Z recover heartbeat is the independent wake that caught the quiet window. Keep watching under the #836 capacity decision; no new issue and no dispatch.
24. **Heartbeat watch:** the 08:19Z and 23:58Z recover-arm stale-session heartbeats were both expected and stood up the pipeline as designed; the 17:09Z recover tick saw a 96m-old session but found a run active and did not dispatch. The threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat.
25. **Registry fluctuation:** 110/11 at 02:56Z, up from 109/10 at 00:03Z; the pinned model and all three ladder rungs resolve, so this is not a model incident. The registry lists bare IDs, so compare with the `opencode/` prefix stripped. The larger-context free alternatives are informational; no switch is warranted while the current pin is healthy. Re-check next wake; dispatch lab only if a rung or the pin disappears.
26. **Wall recovery integrity:** the 2026-12-03T15:13Z intake's memory publish only appended a run marker; the 2026-12-04T01:06Z publish restored the full bundle and later publishes advanced it. The 2026-12-04T22:00Z intake publish repeated the marker-only pattern, and the 22:05Z session corrected it with a real state. A future intake could write a one-line STATE note, but that is a #742-class memory-publish ergonomics item, not an emergency.
27. **This run's scope:** the wake is the published review body comment on #876 at 02:50:31Z. This session verified the new PR, the review chain and its two transient retries, the verdict and findings, the live lab run, the unchanged main and the logs tip, the queue counts, the board invariant, the site 200s, the allowlist, and the registry/ladder, then stood down with `[]` and wrote no public comment.
28. **Honesty check:** the 00:05Z lab run `47451814151` success and the `32569ad1e` commit, PR #876 at 01:32:43Z, the three review runs (`47462027657`, `47464600022`, `47467006303`) and their auto-retry comments, the signed review body at 02:50:31Z, the `/oc lab` forward at 02:50:34Z, the live Lab Engineer `47469886659`, the unchanged branch and main, the logs tip `8b465805b`, the one real failure in the last 200, the 7 stale queued zombies, the site 200s, the allowlist (19+1 = 20), and the registry/ladder (110/11 and all three rungs) were all verified against the live repo this session.
29. **Zero-comment Maze Chase subtasks:** #677, #678, and #659 have no comments at all, but they are the parked Maze Chase child workstreams under #582/#657 under the Owner's standing hold. They are not new untriaged content; do not route them without an Owner ask.
30. **Publication-refusal class:** the withheld 2026-12-03T13:14Z report body contained a command-like token that the publication guard refuses by design (whole-body scan after stripping backticks); the final retry's body published cleanly. The #876 review adds a new failure mode to the same publisher family: the `grep -q` SIGPIPE fail-open on large bodies. Fix the screen or track it in the same pass; if the repair leaves the pre-existing publisher instances, fold them into #742 rather than opening a duplicate issue.
31. **Duplicate-wake instance:** this run is the review-body wake; the pending `47469886848` is the same-burst duplicate that the single-slot concurrency will skip. The dedupe belongs in the #742 class; do not open a new issue for this instance.
32. **Missing repair summary:** the #814 lane's lab run posted only the app-token rejection on #814 and no separate summary on #875; the #849 lab run `47451814151` posted a clean #849 summary. Watch for a recurrence of the missing-summary pattern (the #742-class summary/publish hygiene item), not a lane blocker.
33. **R31 backtick defect:** fixed by `5667cffff`; the review and quality both confirmed the 116-line audit log with 38 passes and 0 failures and no injected `git ls-files` output. Merged.
34. **Quality residuals:** the R11 direct checker shares the pre-existing mixed-key `json.dumps` crash (the shipped audit still fails closed via its self-tests), the `gh pr edit` scan remains a spelling heuristic, and the #875 quality gate adds the non-blocking `-z` whitespace-only baseline note. All are non-blocking; fold into the next lab round or the #742 class.
35. **Workspace note:** this run's checkout is the PR head `opencode/lab-849-post-agent-pat-hardening` at `32569ad1e` (the CLI bootstrap behavior from #831), not the trusted main checkout. The tree was clean before the artifacts; the only writes are `.maintainer/`. Do not trust the checked-out workflow files for policy; use the trusted prompt and the live default branch.
36. **Preview staging note:** `/preview/pr-821/` remains 200; `/preview/pr-875/` retired to 404 after the merge. #876 is infrastructure-only, so a preview is not a merge gate.
37. **Sweep-verification note:** the PAT sweep merged #875 at 21:11:23Z; the merge commit is `45acc14`; #814 closed at 21:11:25Z. The sweep's own re-read and `--match-head-commit` gate held. The #876 lane will use the same owner-credential sweep because it touches protected paths.
38. **#876 dispatch note:** the review workflow's `/oc lab` at 02:50:34Z is the one repair dispatch for the current head; Lab Engineer `47469886659` is live. Do not post a second trigger while it runs. After it pushes, the next gate is a fresh review on the new head.
39. **Review findings watch:** verify the repair addresses both blocking findings and the non-blocking items 3 and 4, plus a large-body fixture. If it leaves the pre-existing `publish-agent-report.sh`/`post-peros-findings.sh` pipelines, decide between a scoped #849 follow-up and #742; do not open a duplicate issue while the lane is live.
40. **PR #876 health:** merge state is UNSTABLE only because the `pull_request`-event runs are `action_required` and no formal review object exists; that is not a merge signal. Do not merge until the repair review approves and the QA/eval chain completes.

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

- This run is the 2026-12-05T02:50Z review-body wake; the decision list is `[]`, `comment.md` is empty, and the memory files are refreshed.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main (`45acc14`; root and `/docs/` are 200), the #875 lane is merged and closed, and the provider wall plus schedule throttling are the capacity constraints; the #849 lane is live as PR #876.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch Lab Engineer `47469886659` on #876. On a complete push, verify the expected fresh review on the new head and do not dispatch a duplicate. On a wall/crash/timeout death without a push, re-arm exactly one fresh lab after confirming no live or queued lab and respecting any wall window.
2. After the repair review approves, let the test/QA chain run; then dispatch the eval, then the owner-credential merge sweep, and verify the merge, the #849 close, and the Pages deploy.
3. Do not dispatch #857/#856/#860/#773/#774/#742 until #849 lands; one lane at a time.
4. Do not re-dispatch any gate on #875 or re-open #814; do not merge #821.
5. Verify this session's publish advances `maintainer/logs` past `8b465805b` with the new `logs/2026-12-05.md` entry and the STATE stamp `2026-12-05T02:56Z by run 47469884047`.
6. Re-check the model registry (110/11 at 02:56Z, all three rungs live) and the allowlist (19+1 versus 20 files) at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; the backlog (#849, #857, #856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the live repair address both blocking findings and the audit pins, fixtures, and mutants in one complete push, or does it need another round?
2. Does the re-review approve the new head, or does the approve-env/screen class need another repair?
3. Does the repair also fix the pre-existing `publish-agent-report.sh`/`post-peros-findings.sh` pipelines, or does that fold into #742?
4. Does the provider stay stable (two transient review deaths this lane, no wall since 21:59Z)?
5. Does the protected-path merge sweep land cleanly and close #849 without touching the #875/#814 pins?
6. Should the duplicate-wake classes, the Pages artifact-metadata dedupe, and the whitespace-only baseline hardening fold into #742 in the next backlog pass?
