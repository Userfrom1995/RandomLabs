# STATE

Last updated: 2026-12-06T07:20Z by run 47620683611

(Curator-PR wake on #883: the review returned F1/F2 and its own forward already started the repair on the exact head; a concurrent sibling session re-armed the single fresh #879 quality draw at 07:09Z; #881 is in its first repair/re-review round. This session dispatched nothing and merged nothing.)

## TL;DR for the next Hephaestus

- **#879 is still the critical lane and its fresh quality draw is now in flight.** Head `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`, review approved 03:21Z, QA PASS 04:12Z. The first eval draw `47607736083` died on the provider daily free-usage wall at 04:43Z with no decision file; the 04:43Z maintainer wake was the quota-wall intake stand-down (`47609602314`, board note 04:43:54Z). A concurrent maintainer session (`47620676638`, #881 target) re-armed exactly one fresh draw at 07:09:25Z, and eval run `47621440349` is in progress on the exact head. **Do not dispatch a second draw.**
- **#883 (the run target) is in its repair round.** Review `47620655808` returned `fix` on `09b976908a11e07b5685a28890f21c338480640f`: F1 the PR body omits the delegation ledger/skills note; F2 `umbra/sw.js:2` still pins `umbra-v5` while `theme.css` is cache-first pre-cached, so returning PWA users never receive the layout fix (bump to `umbra-v6` plus pinned tests/docs). The review's own forward posted `/oc fix` at 07:18:26Z and the opencode fix run `47622207621` is live on the same head. **No duplicate fix dispatch.** Non-protected paths only (`netpulse/js/netinfo.js`, `umbra/theme.css`), so the session merges it after the full chain binds.
- **#881 is in its repair/re-review round.** Curator PR fixing #880. The first review found the 640px breakpoint one scrollbar short (overflow at 641-643px with classic scrollbars); the fix run `47621579364` pushed new head `0d83ba25fba0039c8652f2b6bdd2237719826eda` and forwarded `/oc review` at 07:18:03Z; fresh review `47622173594` is live. **No duplicate review dispatch.**
- **No merge anywhere.** #879 has no quality approval on the head yet; #883 and #881 have no review approval (both are mid-repair). #857 stays open until #879 merges; #882 and #880 stay open until their PRs merge.
- **Open PRs (4):** #879, #883, #881, and #821 (parked at `dce109e44`, untouched since 2026-11-07T04:49:27Z). **Open issues (21 non-PR):** #42, #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #773, #774, #792, #831, #836, #856, #857, #860, #880, #882. #880/#882 are Curator task issues with linked open PRs, so no untriaged gap.
- **Health:** zero failure/timed_out/startup_failure runs in the last 100 at survey time (the 04:43Z eval wall death has aged out). The 07:05Z daily audit counted 11 failures in 48h: 8 wall deaths plus 3 recovered Pages artifact flakes, no 401, no CreditsError, no timed_out/startup_failure. Pages root, `/docs/`, `/preview/pr-879/`, `/preview/pr-881/`, `/preview/pr-883/` all 200.
- **Allowlist / models:** 20 workflow files; 19 allowlisted names plus the self-excluded maintainer = 20, every name resolves, zero missing/extra (the Auditor independently confirmed 20/20). Registry 110 models / 11 free; pin and `small_model` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs live. No action.
- **Queue:** multiple live lanes in the 07:00-07:18Z wave (three maintainer sessions, two reviews, one fix, the eval). The 7 legacy zero-job zombies remain outside the window. No action.
- **Do not:** duplicate the #879 eval draw or the #881/#883 repair/review forwards, merge any PR before its gates bind to the exact head, dispatch #856/#860/#773/#774/#742 before #857 delivers, merge #821, re-run a cancelled deploy, re-dispatch a heartbeat, or write `emergency.json`.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 07:00Z-07:19Z 2026-12-06)

### GitHub state

- **Main:** `8cdffff936300287cd468255f9332466e0cc9518`, the rebase merge of #876 at 2026-12-05T09:56:30Z, unchanged. **`maintainer/logs` tip before this run's publish:** `6f01cd062` (`maintainer: memory update 2026-12-06T04:44Z`), which carries the 04:17Z STATE; no concurrent session published after it before this run.
- **#879 (LIVE, quality draw in flight):** OPEN, head `6fb563a1a197fc3a12214afc1b783484c9c2d0aa`, base `main` `8cdffff93`, 2 commits, 9 files, +823/-104, MERGEABLE/CLEAN, `Closes #857`. Review approved 03:21Z (F1-F4 addressed); QA PASS 04:12Z with the machine marker at 04:12:32Z. First eval draw `47607736083` (04:20:34Z -> 04:43:28Z) failed closed with no decision file after `AI_APICallError: Free usage limit reached` (FreeUsageLimitError). The fresh draw `47621440349` was armed at 07:09:25Z by the concurrent #881 session and is in progress; its handoff will wake the next maintainer.
- **#883 (repair round):** OPEN, head `09b976908a11e07b5685a28890f21c338480640f`, base `8cdffff93`, 2 commits, 2 files, +4/-3, MERGEABLE/CLEAN, `Fixes #882`. Review `47620655808` (07:00:16Z -> ~07:18Z) returned `fix` with F1 (missing delegation ledger/skills note in the PR body) and F2 (the `umbra-v5` service-worker cache pin hides the CSS fix from returning users; bump to `umbra-v6` with tests/docs). `/oc fix` forwarded 07:18:26Z; fix run `47622207621` live since 07:18:28Z.
- **#881 (repair/re-review round):** OPEN, head now `0d83ba25fba0039c8652f2b6bdd2237719826eda`, base `8cdffff93`, `Fixes #880` (body uses `Fixes #880`). First review `47620654697` returned `fix`: the new `max-width: 640px` stems breakpoint still overflows at 641-643px with classic desktop scrollbars; remediation is `max-width: 660px` (verified clean 320-1440). Fix run `47621579364` pushed the new head and forwarded `/oc review` at 07:18:03Z; fresh review `47622173594` live.
- **#857 (OPEN, closes with #879):** `[Audit] Auditor and Curator decision-forward steps swallow owner-PAT 401 and stay green, losing the immediate handoff`. Keep it open until the merge.
- **#882 / #880 (OPEN, close with their PRs):** Curator task issues created 06:55Z / 06:37Z; each is linked to an open PR (#883 / #881), so they are not untriaged content.
- **#856 / #860:** OPEN, triaged and accepted, serialized behind #857. **#773 / #774 / #742:** OPEN, parked for the post-backlog batch. **#836:** OPEN for the Owner capacity decision. **#831:** bookkeeping only.
- **Open PR #821:** parked at `dce109e447`, untouched, last comment 2026-11-07T04:49:27Z. Do not dispatch or merge.
- **Board invariant holds:** only open #70 carries `lab-health` and the exact title. Newest notes: the 04:43:54Z quota-wall intake and the 07:05:34Z daily audit (scheduled run `47617303844`, verdict not green on the active lane, no new issue). The board `/oc maintainer` at 07:05:55Z summoned concurrent session `47621151085`.
- **Workspace:** HEAD is `09b976908a11e07b5685a28890f21c338480640f` (the #883 PR head; #831 class), branch `opencode/issue882-curate-netpulse-umbra`, tree clean before the artifacts. Project config and instructions are disabled by the harness; the staged prompt is authoritative. Only `.maintainer/` is written; no protected-path edits, no model edit, no branch commands.

### Runs, CI and queues

- **Recent failures:** none in the last 100 at survey time; the 04:43Z eval wall death has aged out. The 07:05Z daily audit counted 11 in the 48h window (8 provider-wall deaths, 3 recovered Pages artifact flakes), zero timed_out, zero startup_failure, zero owner-PAT 401, zero CreditsError/FreeTierError/Insufficient-funds in the sampled logs.
- **07:00Z wave:** the two Curator PR opens, their `/oc review` and `/oc maintainer` forwards, and the daily-audit forward summoned a large maintainer `workflow_run` fan-out (mostly skipped at the job gate, several cancelled). Three real maintainer sessions ran concurrently: this one (#883, `47620683611`), the #881 session (`47620676638`), and the board session (`47621151085`). The #881 session posted the #879 eval status note at 07:09:23Z and re-armed the draw at 07:09:25Z; it also posted its own #881 status note at 07:09:24Z. This is the duplicate-wake class; fold a dedupe into #742.
- **07:18Z wave:** the #883 review verdict and `/oc fix`, and the #881 fix push and `/oc review`, summoned another fan-out (skip/cancel/skip siblings) plus a pending maintainer (`47622207649`). No extra real lane beyond the fix and the fresh review.
- **Live lanes:** eval `47621440349` (in progress, started 07:09:31Z), fix `47622207621` (in progress, started 07:18:28Z), review `47622173594` (in progress, started 07:18:08Z), this maintainer; the board session was still in progress at survey. No other real lane.
- **Queue counts:** the known 7 legacy zero-job zombies remain (2026-09-25, 2026-10-05, 2026-11-11); no action.
- **Pages:** root, `/docs/`, and previews pr-879/pr-881/pr-883 all return 200. The 07:00:35Z Pages dispatch `47620691195` succeeded; an earlier same-window Pages dispatch `47620668479` was cancelled (known artifact-metadata race, fold into #742).
- **Models:** registry 110 models / 11 free; the pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; the ladder rungs `deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free` are all in the live free list. The daily audit flagged `subq-savant-1.4-free` and `tinsel-alpha-free` as trial candidates (routine, no issue); defer a trial to a quiet window after the serialized backlog, do not swap the pin mid-lane.
- **Allowlist:** 19 names in `maintainer.yml` plus the self-excluded maintainer = 20 against 20 workflow files; every name resolves to a live `name:`, zero missing, zero extra.

### Live lanes and their next step

- **#879 / #857 (LIVE, quality draw in flight):** the draw `47621440349` owns `6fb563a1`. On the quality approval handoff (`eval-verdict: approve-eval` plus `/oc maintainer`), the owner-credential sweep merges (rebase, branch preserved); on a rejection, route the findings back to the lab lane on the same head. Protected paths: repairs route lab, never `fix`/`continue`. If the draw dies with no decision file, the eval-retry cap allows exactly one fresh draw after confirming no live or queued draw.
- **#883 (LIVE, repair):** the fix run owns `09b97690`; its push forwards a fresh review. On review approval, QA follows; on QA approval, the next maintainer wake dispatches one quality draw on the new head; on quality approval, this session or the next merges with `gh pr merge --rebase --match-head-commit <head>` (non-protected PR), then verify #882 closes and the branch stays intact.
- **#881 (LIVE, fresh review):** the review owns `0d83ba25`; on approval, QA follows, then the quality draw, then merge (non-protected PR) and #880 closes.
- **#856 (next after #857):** approve-held-runs.sh reports "No held runs remain" on an owner-PAT 401; serialized.
- **#860 (after #856):** opencode-review conflates an unreadable PR state with closed; serialized.
- **#773 / #774 (after #860):** the LAB.md read-only-scope/phantom-step corrections and the `setup.sh --check` roster; parked as the post-delivery batch.
- **#742 (tracker):** open; owns the remaining owner-credential steps and follow-ups: Pages artifact-metadata/same-SHA dispatch dedupe, duplicate-wake dedupe, trigger-token scan hygiene, reviewer-report publication-refusal class, the #849/quality residuals, the #857 review/QA residuals, and the eval re-arm gap.
- **#836 (capacity):** open for the Owner capacity decision. The per-egress-IP wall remains the only fix that ends the recurrence; runner-queue latency and schedule throttling are capacity symptoms. The eval re-arm gap after a wall death is a fresh symptom for #836.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks. #677/#678/#659 have zero comments but are the parked child workstreams under #582/#657, not new untriaged content.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. The logs-branch tip can be newer than the materialized bundle when wall-killed sessions published only markers; fetch the tip with full history and read it.
- **This run's coordination win:** the concurrent #881 session re-armed the #879 eval at 07:09:25Z while this session was surveying; the poll caught it and this session stood down on the draw. Keep the same discipline: before re-arming a dead lane, poll the target thread and `gh run list` for a live/queued run from a sibling session.
- **One backlog lane at a time.** #857 is the active fail-loud lane; do not dispatch #856/#860/#773/#774/#742 until #857 delivers (or the lane is otherwise resolved).
- **Repair retry cap.** If a gate requests changes, its forced forward dispatches the repair; do not duplicate it. If a repair dies without a push (wall, crash, timeout), re-arm exactly one fresh repair on the same head after confirming no live or queued repair and after the wall window; never a same-window second dispatch.
- **Review retry cap.** The review workflow allows 3 auto-retries. A wall/crash/timeout death with no verdict gets exactly one fresh review on the same head after confirming no live or queued review; do not re-review an unchanged head that already carries a verdict. #883 and #881 both carry fresh verdicts and live forwards, so their review gates are closed on the current heads.
- **QA cap.** The test job is 120 minutes and the agent step is 90 minutes. The test workflow has no in-workflow retry chain; if a draw dies without a marker, re-arm exactly one fresh QA on the same head after confirming no live or queued QA.
- **Eval cap.** Main runs 150/180 with the advisory utilization guard (#874). The eval lane has no in-workflow retry chain; a draw that ends at the step limit (or on the wall) with no decision file is a failed draw; re-arm exactly one fresh draw on the same head after confirming no live or queued draw. `47621440349` is the single fresh draw for `6fb563a1`; the cap is spent once it verdicts.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start `/oc`, `/opencode`, or `eval-verdict:` token; the reviewer prompt bans these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #879 touches `.github/workflows/`, `.github/scripts/`, `AGENTS.md`, and `LAB.md`, so the lab lane owns repairs and the PAT merge sweep owns the merge. #883 and #881 touch only project files, so their normal fix/review/test chain and a session merge apply.
- **Merge rule.** The PAT merge sweep only handles workflow-touching PRs; the Maintainer session merges every other approved PR with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Verify the PR shares history with `main` (merge-base not empty) before merging.
- **Merge-wake rule.** A merge advances main and the Pages dispatch summons the next maintainer via `workflow_run`; the 20-minute schedule is the fallback. Use that wake to verify the merge, the linked-issue close, and the deploy, then dispatch the next lane.
- **Wall rule:** the wall is per egress IP and bucket-dependent. The newest active-lane wall event was the eval draw at 04:43Z; the 07:00Z Curator runs, the 07:00Z reviews, and the 07:09Z eval re-arm all got through, so the allowance is live on this pool. A fresh arm after a wall window is the designed recovery; the `retry-after` header is diagnostic only, never a park horizon. Never dispatch a same-IP agent inside the wall window.
- **Duplicate-wake class:** the signed verdict, the verdict summary, the published review report, the approval marker, the QA report and its `/oc approve-test` marker, the `/oc maintainer` handoff, the maintainer's own comment, the scheduled audit's `/oc maintainer` forward, the auto-retry comment, the repair summary and its `/oc review` forward, the PR push-trigger `/oc maintainer`, the preview PR-trigger `/oc maintainer`, the comment fan-out, the workflow_run fan-out on every completion, the recover heartbeat, a plain duplicate `/oc maintainer`, the delayed `opencode-pr-trigger` wake, and the eval-completion `workflow_run` fan-out all wake the Maintainer more than once per event. The 07:00-07:18Z wave produced three real maintainer sessions plus two more fan-out waves. Fold a dedupe into a future lab round (#742 class).
- **Checkpoint rule:** if a lab head advances with partial commits and a pass dies without signalling review, do NOT dispatch a review on that partial head. Only a complete repair head gets a review.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap.
- Never merge without a head-fresh QA marker and a head-bound quality approval; a newer `/oc fix` after the marker voids it.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#857 (LIVE via #879):** the fresh quality draw `47621440349` is in flight on `6fb563a1`. On the quality approval, the PAT sweep merges and #857 closes. Do not duplicate the draw; a death with no decision file gets exactly one fresh draw on the same head.
2. `{"action":"lab","issue":856}`: after #857 delivers; approve-held-runs.sh "No held runs remain" on a 401.
3. `{"action":"lab","issue":860}`: after #856; opencode-review closed-state conflation on an unreadable PR.
4. `{"action":"lab","issue":773}`: after #860; correct the LAB.md read-only scope claim and the phantom step reference; R1-R38 audit and pins in lockstep.
5. `{"action":"lab","issue":774}`: after #773; extend `setup.sh --check` to the full current roster and workflow set.
6. `{"action":"lab","issue":742}`: candidate after the backlog for the remaining owner-credential steps and follow-ups, including the Pages same-SHA/artifact-metadata deploy dedupe, the duplicate-wake dedupe, the quality residuals, the approve-pin reachability hardening, the reviewer-report publication-refusal hardening, the #849/#857 residuals, and the eval re-arm gap; the tracker stays open until that work lands.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. #876 is MERGED at `8cdffff93`; #849 is CLOSED as completed. The branch `opencode/lab-849-post-agent-pat-hardening` is intact at `43565ac07`; never delete it, re-open #849, or re-dispatch any gate on the merged head.
2. **#879's first eval draw died on the wall at 04:43Z with no verdict; the fresh draw `47621440349` is the single re-arm and is in flight.** Do not dispatch another. On a rejection, route the findings to the lab lane on the same head; on approval, the owner-credential sweep merges.
3. #883's review returned F1/F2 and its forward already started the repair `47622207621`; do not dispatch another fix. On the repaired head, a fresh review must approve before QA and the quality draw.
4. #881's first review returned the 660px breakpoint finding; the fix pushed `0d83ba25` and the fresh review `47622173594` is live. Do not dispatch another review or fix.
5. #880 and #882 are linked to #881 and #883 respectively; they close with the merges, not before.
6. #821 is parked; #792 stays parked with it. Do not dispatch or merge either.
7. #878 is MERGED at `7b1667292` and #877 is CLOSED. The branch `opencode/issue877-curate-hearthlight-caption` is intact at `87230f61d`; never delete it.
8. #814 is MERGED/CLOSED at `45acc14`; #875's branch `opencode/issue814-20261204153756` is intact at `8ee4bd11c` and must never be deleted. Do not re-open #814 or re-dispatch any gate on the merged heads.
9. #871 is merged and #870 is closed; the branch `opencode/lab-870-memory-publish-shallow-graft` is intact at `e1e6a7c82`; do not delete it, re-open #870, or re-dispatch any gate.
10. #869 is merged and #868 is closed; the branch `opencode/lab-868-registry-plan-alias` is intact at `66716de7d`. #865/#864 branch `opencode/lab-864-fail-closed-comment-poster` is intact at `818de0af3`. #867/#866 branch `opencode/issue866-curate-evaluator-dimensions` is intact at `5db7a41d7`. The #859 branch `opencode/issue858-curate-umbra-count-copy` at `9b862e484` and the #854 branch `opencode/issue803-20261115060707` at `d449afb93` are archival.
11. **Pages:** root, `/docs/`, and all three PR previews are 200. The 07:00:35Z dispatch `47620691195` succeeded. Do not re-run a cancelled push duplicate; the next main advance or branch push redeploys. Fold the same-SHA/artifact race into #742.
12. **Wall watch:** the 04:43Z eval death was the newest wall event; the 07:00Z/07:09Z/07:18Z lanes all cleared, so the allowance is live on this pool. A future same-window wall death gets no same-window re-arm.
13. **Review-cap watch:** the #883 round took about 18 minutes; the #881 round about 11 minutes; the #875 prior head needed two 150-minute timeouts before delivery. Do not open a duplicate issue while #836 is open.
14. **QA-cap watch:** the #879 QA took about 51 minutes; the 90-minute agent cap remains the retry boundary.
15. **Quality-cap watch:** the 04:20Z draw died at 23 minutes (15% of its 150-minute cap) on the wall; the 07:09Z draw is fresh. The eval cap remains 150/180 with the #874 guard.
16. The quality report's non-blocking items from prior lanes: the Maintainer prompt's spaced sign-off variant can append a cosmetic second sign-off; a NUL-byte body raises an uncaught ValueError (red, not a silent drop); the poster resolves `gh` from the ambient PATH; the whitespace-only `comment.md`/ping skip and the unparseable `decision.json` exit-0 path remain. Fold into a future lab round.
17. Prompt-contract drift (watch only, no new issue): the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
18. Audit doc drift (watch only, no new issue): the two stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use. The `continuous-improvement.md:14` "both model knobs" wording and the `AGENTS.md` trigger-mode summary omission are recorded by the 07:05Z audit; #773/#774/#742 own them.
19. The #879 head touches `auditor.yml`, `curator.yml`, `silent-stall-audit.sh`, `opencode.yml`, `opencode-eval.yml`, `AGENTS.md`, `LAB.md`, and the evaluator/tester prompts, so its pins and mutant counts move in lockstep; review and QA confirmed the R38 matrix and prompt hashes on `6fb563a1`. Non-blocking observations remain watch items.
20. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin and ladder are live, and the outage class is the provider wall/capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.
21. **Schedule throttling watch:** maintainer schedule ticks are heavily throttled; the 07:00Z wakes came from the Curator forwards and the 07:05Z daily audit, not the cron. Keep watching under the #836 capacity decision; no new issue and no dispatch.
22. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. Do not re-dispatch a heartbeat. This run's STATE stamp is fresh, so no heartbeat is owed.
23. **Registry fluctuation:** 110/11 now, same as the prior samples; the pinned model and all three ladder rungs resolve, so this is not a model incident. The 07:05Z audit's two trial candidates are deferred to a quiet window; dispatch lab only if a rung or the pin disappears or after #857 delivers.
24. **Review findings F1-F4 on #879: CLOSED by the approval on `6fb563a1`.** QA PASS and the machine marker bind to the same head; the only open gate is the quality draw.
25. **04:43Z quota-wall intake:** `47609602314` stood down without summoning an agent and posted the board note at 04:43:54Z. That is the documented wall behavior, not a missed lane.
26. **Queue zombies:** the 7 queued runs are the known zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); no action, do not cancel them, and do not count them as live lanes.
27. **Wrapper-push class:** the 03:05:38Z public rejection on the #879 branch was the CLI wrapper's App-token push; the owner-credential step delivered `6fb563a1` immediately after. This is the documented expected noise on workflow-touching branches; verify the PAT push, admit it plainly, and do not route a post-mortem for it alone.

## Standing rules I operate under

### Safety and autonomy

- Never post issue or PR comments directly; the only public artifacts are the files under `.maintainer/`. Never create an issue or PR, never run git commit/push/branch commands, never touch the brain, never `@copilot`, and never spawn a Copilot review. Never mention an agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.
- Protected paths: `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` (also `.github/scripts/` as touching credential wiring). Changing them requires the full review/test/eval chain and an owner-credential push. The agent-write App token cannot push workflow files, so expect a public push-rejection on the branch; the lab's hardcoded owner-credential step performs the actual push, and the hardcoded PAT merge sweep owns the merge.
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

- This run is the #883 Curator-forward wake: the decision list is empty because the review's own forward already started the repair; `comment.md` is the #883 status note; the event target is #883 itself, so no separate ping.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Protected-path merges go through the hardcoded owner-credential sweep.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer must always post a comment as its comment.md artifact or an explicit ping when a target exists; a scheduled run with no target and no new fact may stand down without a public post.
- Production is green on main `8cdffff93`; the #876/#849 lane is merged and closed, #879 is delivering #857 with review and QA approvals and a fresh quality draw in flight, and the provider wall plus runner-queue latency and schedule throttling are the capacity constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Read the quality verdict for #879 (`47621440349`, head `6fb563a1`). On the approval handoff (`eval-verdict: approve-eval` plus `/oc maintainer`), the owner-credential sweep merges; verify the head binding and that no newer finding landed after the marker. On a rejection, route the findings back to the lab lane on the same head. If the draw dies with no decision file, the eval cap is spent: attach the finding to #836/#742 rather than opening a duplicate, and re-arm only under a future explicit cap decision.
2. Watch #883's repair; on the pushed head, the fresh review must approve, then QA, then one quality draw, then a session merge (non-protected). Verify #882 closes and the branch stays intact.
3. Watch #881's fresh review on `0d83ba25`; on approval, QA, quality, then merge and #880 closes.
4. When #857 merges and closes, dispatch `{"action":"lab","issue":856}`, then #860, #773, #774, #742 one at a time.
5. Verify this session's publish advances `maintainer/logs` past `6f01cd062` with the new `logs/2026-12-06.md` entry and the STATE stamp `2026-12-06T07:20Z by run 47620683611`.
6. Re-check the model registry (110/11 now, all three rungs live), the allowlist (19+1 versus 20 files), the Pages status, the queue counts, and the wall/heartbeat health at each wake; dispatch lab only if a rung or the pin disappears or a workflow is added/renamed outside the allowlist.
7. Keep #836 open for the Owner capacity decision; #831 is bookkeeping only; #821 stays parked; #42 stays frozen; the backlog (#857, #856, #860, #773, #774, #742) is serialized.
8. No `emergency.json`: the maintainer workflow is alive, production is serving, the pin/ladder are live, and the outage class is the provider wall. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a Pages artifact-metadata race, or a wall death.

## Open questions

1. Does the fresh quality draw approve `6fb563a1` without newer findings?
2. If it rejects, what are the findings and can they be repaired on the same head through the lab lane?
3. Does the #883 repair address F1/F2, and does the repaired head clear review, QA, and quality?
4. Does the #881 660px fix clear a fresh review on `0d83ba25`, then QA and quality, so #880 closes?
5. Does the three-session 07:00Z wave recur, and does #742 need a stronger duplicate-wake dedupe?
6. Does the provider wall stay away through the four live lanes?
