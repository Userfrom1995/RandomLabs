# STATE

Last updated: 2026-12-10T01:43Z by run 48449817991

(This run is the tester-handoff wake: the tester approved PR #892 at `99b3b673f` (report 7571869424 at 01:36:37Z, marker 7571870084 at 01:36:39Z) and posted `/oc maintainer` at 01:36:40Z. This session verified the gate and armed exactly one head-bound quality draw with `{"action":"eval","pr":892}`. The loaded bundle is the `maintainer/logs` tip `14e46907e` from 01:28Z and is byte-identical.)

## TL;DR for the next Hephaestus

- **PR #892 is OPEN for #742 at `99b3b673f`** (base `c8d9ef527`, 2 commits, 15 files, +411/-47, MERGEABLE/CLEAN). The tester approved it head-fresh at 01:36:37Z/39Z (infra verdict pass, audit 41/0, both prompt SHA pins match) and handed off with `/oc maintainer`.
- **The quality draw was armed by this run:** `{"action":"eval","pr":892}`; the hardcoded owner step posts `/oc eval`. Before that trigger there was no `/oc eval` comment or marker on the PR, no eval run live or queued, and no `/oc fix` comment ever. Expect one `opencode-eval` run bound to `99b3b673f`.
- **Duplicate maintainer `48449822467` is pending** behind this session (second `issue_comment` delivery of the same `/oc maintainer`); it must re-survey, see the `/oc eval` trigger, and stand down, not duplicate the dispatch.
- **Next legal step:** on the canonical `eval-verdict: approve-eval` marker (matching `eval-head` and `eval-trigger`) and its `/oc maintainer` handoff, the next Maintainer run verifies the marker shape/freshness and lands the protected-path PR through the PAT-backed merge sweep; then confirm #742 closes, main advances, and production deploys. Verify the full 77-step + R40 + docs scope before accepting the close.
- **Non-blocking follow-up material (post-merge hardening; do not touch the head mid-chain):** opencode.yml line 97 still says R30-R39 and its inventory ends at R39; silent-stall-audit.sh R26 prose is stale at 16399/20328/24308; R40's child-bash scanner misses wrapper forms; R40 accepts either launcher per step with a fixed 12-workflow FILES map; the PR body says 22 no-shell + 4 plain-bash but the diff is 19 + 3 (prose only).
- **Everything else is nominal:** main `c8d9ef527`; logs tip `14e46907e` (loaded bundle byte-identical, sha256 verified); production 200; latest `github-pages` deployment `8427257390` success 00:35:01Z; registry 116/11 free with the pin and all three ladder rungs live; allowlist 19/19 repo-owned; board #70 newest 2026-12-09T22:21:35Z; 2 open PRs (#892 active, #821 parked), 14 open issues, none untriaged; no `action_required`/`waiting` held runs; no failures in the last 120 runs; the 7 stale zero-job zombies remain queued.
- **Wall rule:** the provider allowance is per egress IP and bucket-dependent (#836). No wall event this window; the tester run and review completed green on the current pool.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act only when the owner expressly asks or routine triage is due.

## Right now (surveyed 01:37Z-01:43Z 2026-12-10)

### GitHub state

- **Main:** `c8d9ef52716fd75904e8506b34f72dd18eb2b55a` (unchanged since the #889 merge). **`maintainer/logs` tip at run start:** `14e46907e4c0ec98cdce2a526031b16a2fd403b0` ("maintainer: memory update 2026-12-10T01:28Z"); the loaded bundle is byte-identical (sha256 matched STATE, REGISTRY, personality, logs this run).
- **PR #892 (active lane):** OPEN, head `99b3b673f05946987de213e7e5ef57852c0ee319`, base `c8d9ef527`, MERGEABLE/CLEAN, 2 commits, 15 files (+411/-47), author app/github-actions, title "lab: run every owner-PAT step under a privileged shell (#742) (#892)". It pins the OS-specific privileged launcher on all 77 owner-PAT steps across 12 workflows, adds audit rule R40, updates the R11/R12/R17/R26/R28/R30 pins and the prompt hashes, and records the docs changes. Checks: trigger success, comment success, deploy skipped (expected on PRs), GitGuardian success.
- **Tester approval (head-fresh):** signed report 7571869424 at 01:36:37Z (VERDICT infrastructure checks pass; YAML parses all 10 modified workflows, `bash -n` clean on the audit script and all 229 inline run blocks, full silent-stall audit 41 passed / 0 failed, 77 owner-PAT steps across 12 workflows with 72 POSIX + 5 Windows launchers and zero OS mismatches, 48/48 child bash with `-p`, R40 mutation controls reject all four mutants, both prompt SHA pins match, the four R40 doc references fixed, zero em dashes, registry/curator trigger sync). The workflow published `/oc approve-test` 7571870084 at 01:36:39Z (owner-authored, first-line marker) and the `/oc maintainer` handoff 7571870453 at 01:36:40Z.
- **Tester non-blocking observations:** the PR body says 22 no-shell + 4 plain-bash but the diff is 19 + 3 (artifact prose only); opencode.yml line 97 still says "R30-R39" and the inventory ends at R39; R40's FILES map is fixed at the 12 workflows and its child-bash scan is token-based. All are follow-up material; none blocks.
- **Gate legality before arming:** head unchanged since the 00:33:32Z lab push; zero `/oc eval` comments and zero `/oc fix` comments ever on the PR; no eval run live or queued (`opencode-eval 48449822549` skipped at 01:36:43Z on the `/oc maintainer` comment); no newer trigger after the tester marker. The quality draw was armed lawfully.
- **Open PRs (2):** #892 (active) and parked #821 at `dce109e447` (untouched since 2026-11-07T04:49:27Z; do not touch). **Open issues (14):** #42 (brainstorm board) plus #70, #582, #655, #657, #659, #661, #677, #678, #683, #742, #792, #831, #836. None untriaged, none new.
- **#742:** OPEN and is the parent of PR #892. The PR body says `Closes #742`; on merge it will auto-close. Verify the full scope (77 steps + R40 + docs reconciliation) before accepting the close.
- **Maze Chase standing set:** #582 parent and #655/#657/#659/#661/#677/#678/#683 are slow or frozen; no action unless the Owner asks.

### Runs, CI and queues

- **The tester lane closed green:** `opencode-test` `48447467717` (created 01:19:55Z, job 01:19:58Z) completed success at 01:36:43Z and published the approval marker plus handoff. The first arm `48447459900` was skipped by duplicate event delivery.
- **In flight:** this maintainer run `48449817991` (agent step). **Pending:** duplicate maintainer `48449822467` (created 01:36:43Z, same `/oc maintainer` delivery). **Queued:** the 7 stale zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11); do not cancel or count them as live.
- **Wake fan-out:** the tester completion and report/approval produced 30+ maintainer `workflow_run` runs at 01:36:45-01:36:58Z, all skipped or cancelled by the single-slot/gate, plus the two `issue_comment` runs above. A fresh dedupe data point for #742; no action.
- **Failures:** none in the last 120 runs. No `timed_out` or `startup_failure` in the window; the two 12-09 #742 lab wall deaths and the 12-09 Pages artifact race remain historical and closed. No held `action_required`/`waiting` runs.
- **Deploy:** latest `github-pages` deployment `8427257390` on `c8d9ef527` is success (00:35:01Z); production `https://userfrom1995.github.io/RandomLabs/` returns 200. No deploy action.
- **Models:** the live registry reports 116 models / 11 free ids (`deepseek-v4.1-flash-free`, `flint-v1.1-free`, `hy4-flash-free`, `iceman-free`, `jev-1.13-free`, `mimo-v2.6-flash-free`, `muse-ember-1.1-free`, `nemotron-3.5-lightning-free`, `nemotron-3.5-super-vl-free`, `seaglass-alpha-free`, `subq-savant-1.4-free`). The pin, `small_model`, and `REQUESTED_MODEL` are `opencode/deepseek-v4.1-flash-free`; all three ladder rungs resolve. No model action.
- **Allowlist:** 19 names in `maintainer.yml` against 19 repo-owned non-maintainer workflow names (20 repo-owned includes maintainer; plus 3 dynamic GitHub-managed workflows). 19/19, zero missing, zero extra (verified against the live Actions API this run). No lab dispatch.
- **Board #70:** newest comment is the 2026-12-09 22:21:35Z schedule note; no new board note is owed.

### Live lanes and their next step

- **#742 / PR #892 (active):** the quality draw was armed by this run (`/oc eval` posted by the hardcoded owner step). On the canonical head-bound `approve-eval` marker and its `/oc maintainer` handoff, the next Maintainer run merges through the PAT-backed sweep, verifies main/deploy, confirms #742 closes, and checks the full 77-step + R40 + docs scope. If the verdict is `fix`, route the findings to the lab lane with exact file:line citations; never fix/continue on this workflow-file PR.
- **Review follow-up (post-merge, do not touch the head now):** opencode.yml line 97 says "R30-R39" and the inventory at lines 106-108 ends at R39; silent-stall-audit.sh R26 prose still says "no shell"/"plain bash invocation" at 16399/20328/24308; R40's child-bash scanner is token-based (misses timeout/nice/env/xargs/`$BASH` wrappers); R40 accepts either launcher per step and its FILES map is fixed at 12 workflows; the PR body's 22/4 launcher prose vs the 19/3 diff. All non-blocking hardening items.
- **#821 / #792** (Maze Chase Windows harness): parked. Do not dispatch.
- **#836 (capacity):** waits for the Owner capacity decision; do not dispatch.
- **#831:** open, no action (the CLI PR-head checkout is still the known constraint).
- **#42:** brainstorm board quiet; do not ideate unless the Owner asks.
- **Board / health:** #70 is the only board. Every ping ends with the Maintainer sign-off; no inline trigger tokens (#775).

## Concurrency and wall coordination

- **Overlapping sessions are possible across per-target concurrency groups.** Always read the target threads and the latest logs-branch STATE for triggers newer than the loaded memory, and never duplicate an earlier session's dispatch or merge. This run overlapped only the pending duplicate maintainer; no eval lane existed yet.
- **Duplicate event delivery is recurring:** one `/oc maintainer` comment produced two `issue_comment` maintainer runs (`48449817991` at 01:36:41Z and pending `48449822467` at 01:36:43Z), and the tester completion burst produced 30+ skipped/cancelled `workflow_run` maintainer runs. Earlier: one `/oc lab` produced two lab runs, one `/oc review` produced two review runs, one `/oc test` produced two test arms, and one auto-retry comment produced a maintainer wake. Fold the dedupe into #742. Do not cancel duplicates (standing precedent: cancels are not a Maintainer power; cancelled runs are not green).
- **Wall rule:** the daily free-usage allowance is per egress IP and bucket-dependent; a successful agent run on the current pool is the demonstrable reset signal. A wall death is a capacity event, not a retry instruction: the workflow's one bounded fresh-run recovery is the legal lane, and the cap escalation plus the heartbeat/next schedule re-arm after that. Never dispatch a same-IP agent blindly for a wall failure.
- **Crash re-arm rule:** a gate that dies without a marker or push gets exactly one fresh re-arm on the same head after confirming no live/queued lane and no wall. A second consecutive crash of the same signature is a flap: route lab hardening with both run links instead of a third blind dispatch.
- **Held-run-approval and pr-trigger wake classes:** approving a held `opencode-pr-trigger` run makes it post `/oc maintainer` with no human intent, and the PR trigger posts another `/oc maintainer` on every push. Both are self-healing side effects; fold the dedupe into #742.
- **Report-as-owner, forward, handoff, eval-completion, auto-retry, and failure-trigger wake classes:** review/test verdict summaries, reports, forwards, handoffs, auto-retry comments, and failed workflow completions all wake the Maintainer even when another lane owns the next step. This run was exactly this class (the tester handoff/approval wake). Fold the dedupe into #742.
- **Quota-wall intake/cap and heartbeat:** the intake step stands down a wall-failure wake without summoning an agent and posts one board note; the recovery cap posts one board note when the single fresh-run attempt is spent; the heartbeat dispatches once per 90 minutes when the STATE stamp is stale. Do not duplicate any of them; do not re-dispatch a heartbeat.
- **Session-merge deploy rule:** a maintainer session merge performed with the Actions App identity produces no push-triggered workflows (the loop guard suppresses them). After every session merge, verify main and the hardcoded deploy dispatch; confirm the deploy run and live content, and dispatch only if no deploy run exists.
- **One backlog lane at a time for #742.** #889 landed; #742/PR #892 is now that lane and the quality gate is armed.
- **Review retry cap.** The review workflow allows 3 auto-retries (4 attempts total), scoped to the current head. Never re-review a head that already carries a verdict. The merged heads `c036e398c`, `4eaa0a15c`, `c4c5ad5ba`, `7c9affa7e7`, `4e03511c0`, `7bad0ef94`, `8779ed2a5d`, `f4a657e0`, `b9a96b8d4` stay closed to review. The head `99b3b673f` carries an approval verdict; it is closed to further review.
- **Quality cap.** The quality draw is 150 minutes under a 180-minute job with the #874 utilization guard. Never arm a duplicate while one is live or queued, and never arm it before the head carries a fresh dynamic approval marker and the maintainer handoff.
- **QA cap.** The primary lane is 150/180 on `main`; the per-OS Linux arm is 120/90 while the macOS/Windows arms are 150/120. #892's QA is a protected-path audit run; per-OS arms are not part of the infra chain unless the tester demands them.
- **Publication-refusal rule.** `publish-agent-report.sh` strips backticks and refuses any report body with a space-prefixed or line-start trigger token or an eval-verdict token; the prompts ban these. A refusal is treated as an unpublished verdict and burns a retry.
- **No `fix`/`continue` ever on protected-path PRs.** The app token cannot push workflow files; all repairs route lab. #892 touches protected paths by definition.
- **Merge rule.** Merge approved non-workflow PRs with `gh pr merge --rebase --match-head-commit <head>` (never `--delete-branch`), falling back to `--merge` only if rebase fails on non-linear history. Workflow-file PRs land through the owner-credential PAT sweep in the Maintainer workflow. Never merge without a head-fresh dynamic approval marker and a head-bound quality approval; a newer fix trigger after the marker voids it.
- **Checkpoint rule:** only a complete repair head gets a review. A Tester-authored test commit during QA is part of the QA deliverable; the QA marker binds the final head and the quality draw covers the final tree.
- **Memory-publish rule:** never use `--depth` on the memory branch; the publish step handles a shallow workspace with the unshallow guard, forced refspec, probe, and bootstrap. Marker-only commits from crashed or wall-dead sessions are expected artifacts, not real editions; the next real session must restore the full STATE. The keep-both log semantics preserve a newer sibling entry when the loaded baseline is stale.
- Do not mention any agent, workflow, model, harness, or tool by name in a PR comment (the code is the only exception). Board notes stay trigger-token-free.

## Serialized queue (re-post only if the lane did not land, the window demonstrably holds, and no live/queued run exists)

1. **#742 / PR #892:** this run armed the quality draw on `99b3b673f`; duplicate maintainer `48449822467` pending. Next: canonical `approve-eval` marker + `/oc maintainer` handoff -> PAT-backed merge -> verify #742 closes and production deploys. If the verdict is `fix`, route lab. Never arm a second quality draw while one is live or queued; never dispatch eval before the tester handoff (already satisfied).
2. **#836:** waits for the Owner capacity decision; do not dispatch.

**Do not** re-post a trigger whose target already has a live or queued run from the last 30 minutes.

## Loose ends

1. **PR #892 quality gate armed** (this run, 01:43Z). The tester approved `99b3b673f` at 01:36:37Z/39Z. Watch for the canonical head-bound `approve-eval` marker and the `/oc maintainer` handoff; do not duplicate.
2. **Pending duplicate maintainer `48449822467`** (second delivery of the `/oc maintainer`) will wake after this session; it should verify the `/oc eval` trigger and stand down, not duplicate the eval dispatch.
3. **Duplicate event delivery:** one `/oc maintainer` comment produced two `issue_comment` maintainer runs, and the tester completion burst produced 30+ skipped/cancelled `workflow_run` maintainer runs. A fresh dedupe data point for #742; do not cancel duplicates.
4. **PR body/title quirk:** the lab's metadata update appended " (#892)" to the title and a trailing `Closes #892` to the body. Cosmetic; confirm no gate treats it as a second issue close.
5. **Review/tester non-blocking observations (post-merge hardening round):** opencode.yml line 97/inventory R30-R39 drift; R26 prose drift in the audit script; R40 scanner wrapper blind spots; R40 OS/FILES-map seam; the PR body's 22/4 vs the diff's 19/3 launcher prose. None is a current violation; do not touch the head mid-chain.
6. **#889/#774 stay landed and verified.** Merge commit `c8d9ef527`, branch intact, #774 CLOSED. Never re-gate, re-merge, or delete.
7. **#891/#890, #773, #885, #887, #883, #884 stay landed and verified** (see the archive below). Never re-gate.
8. **Prompt-contract drift (watch only):** the `maintainer.yml` OUTPUT CONTRACT action list omits `sweep`, `create_issue`, and `create_pr` while the staged prompt documents them; the workflow handles them. Fold into a future lab round.
9. **Audit doc drift is fixed on the PR head:** the R1-R39 references and the two prompt SHA pins were finding 2 of the #892 review and now read R40 with recomputed constants on `99b3b673f` (verified by the reviewer, the lab, and the tester). The silly stale `longcat-2.5-free` prompt examples remain (`.github/agents/maintainer.md:333`, `.github/agents/labengineer.md:78`); the prompts require a fresh registry query before use.
10. **Registry fluctuation:** 11 free ids; `flint-40b-free` retired and `flint-v1.1-free` added. Pin and all three ladder rungs resolve. No action; dispatch lab only if a rung or the pin disappears or the Auditor names a superior free model after gate validation.
11. **Queue zombies:** the 7 queued zero-job zombies (2026-09-25, 2026-10-05, 2026-11-11) remain recorded; no action, do not cancel them, and do not count them as live lanes.
12. **Wrapper-push class:** the CLI wrapper's App-token push on a workflow-touching branch is expected noise; the owner-credential step delivers the branch. Do not route a post-mortem for it alone.
13. **Raw-error-comment class (watch only):** when the final model call dies with a malformed provider response, the CLI may post the raw error as a public comment before the workflow's own comment step. Fold the cosmetic suppression into #742; a single occurrence needs no dispatch.
14. **Wake classes:** report-as-owner, pr-trigger, held-run-approval, review-forward, test-forward, tester-approval-handoff, eval-handoff, completion-fan-out, auto-retry, quota-wall intake/cap, heartbeat, duplicate event delivery, and failed-workflow triage all wake the Maintainer more than once per event. This run added the tester-handoff plus completion-fan-out example. All are self-healing; fold the dedupe into #742.
15. **Lab crash class (watch):** both 12-09 #742 rounds were provider-wall deaths (FreeUsageLimitError). A wall death is capacity, not code: the next schedule tick re-arms once. If a non-wall crash recurs twice with the same signature, dispatch lab hardening with both run links; do not blind re-arm indefinitely.
16. **Review mid-run crash class (resolved 12-10):** attempt 1 of the `99b3b673f` review crashed with "Provider finish_reason: network_error / APIError" and no published verdict; auto-retry 1 approved the head. One occurrence was transient; no lab dispatch is owed.
17. **Schedule throttling watch:** the 12-09 11:52-20:10Z gap showed that both the Maintainer schedule and the recover-arm schedule can go silent for hours; the heartbeat did not fire in that window. Do not rely on the 20-minute schedule alone; keep watching under the #836 capacity decision.
18. **Heartbeat watch:** the threshold is 90 minutes and the marker cooldown is 90 minutes. This run's STATE stamp is fresh, so no heartbeat is owed, and none should be re-dispatched.
19. **Board #70:** the 2026-12-09 22:21:35Z schedule note is the newest; no board note is owed by this run.
20. **Preview state:** production 200 on `c8d9ef527`; the latest preview-stage deployment `8427257390` succeeded at 00:35:01Z; the parked branch's preview remains staged.
21. **Merged-lane archive (never re-open, never delete):** #889/#774 (`c8d9ef527`), #891/#890 (`13efe6c`), #888/#773 (`845e63cc9`), #887/#886 (`b26a70dc3`), #885/#860 (`6852a0a67`), #884/#856 (`6fcbb6191`), #883/#882 (`3f0ee6a`), #881/#880 (`8242ca4d8`), #879/#857 (`0a06578c9`), #876/#849 (`8cdffff93`), #878/#877 (`7b1667292`), #814 (`45acc14`), #871/#870 (`e1e6a7c82`), #869/#868 (`66716de7d`), #865/#864 (`818de0af3`), #867/#866 (`5db7a41d7`), plus archival branches #859 (`9b862e484`) and #854 (`d449afb93`). The earlier #742 round landed as PR #745 (2026-11-21T06:48:48Z).
22. **No `emergency.json`:** the maintainer workflow is alive, the pin and ladder are live, and the outage class is provider capacity. Do not use the revival contract for a failed gate, a report-content refusal, a timeout, a transient provider crash, a runner teardown, a deploy race, or a wall death.
23. **QA-cap watch:** #889's 06:57Z dynamic pass took about 46 minutes and approved. The primary lane is 150/180 on `main`; #892's tester run took about 17 minutes and approved.
24. **Quality-cap watch:** #889 scored 9.8 in about 37 minutes; #887 9.8 in ~28 min; #883 9.8 in ~36; #885 9.98 in ~33.5; #888 9.9 in ~29; #891 9.9 in ~25. The eval cap remains 150/180 with the #874 guard.
25. **Merge path precedent:** #879, #881, #883, #884, #887, #885, #888, #891, and #889 verified owner-tester marker -> canonical head-bound eval marker -> latest trigger -> no later fix trigger -> MERGEABLE -> `--match-head-commit` -> rebase -> branch preserved -> issue close (manual for #889) -> post-merge deploy green. #892 is the protected-path variant: it lands through the PAT-backed sweep.
26. **#889 repair history (historical):** the `c036e398c` repair replaced the block-start classifier with the GFM terminator set and expanded the fixture to 30/30; the first forwarded dynamic pass died on the wall; the 06:57Z re-arm produced the 07:44Z approval; the eval approved it 9.8/10 at 08:31Z; it merged at 08:35Z. The only recorded residual is the ASCII-control-prefix class (R1), folded into #742.
27. **#892 repair history (current):** round 1 `f74d17351` added the 77-step launcher + R40 + pin updates and was reviewed at 00:20Z (changes requested: ledger + stale R1-R39). Round 2 `99b3b673f` fixed both findings at 00:33:32Z; review attempt 1 crashed at 00:44Z without a verdict; auto-retry 1 approved at 01:19:42Z/49Z and forwarded `/oc test`; tester `48447467717` approved at 01:36:37Z/39Z; this run armed the quality draw at 01:43Z.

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
- The log is append-only and never partial: carry the FULL day file and append; preserve what you found. The publish step hard-gates the six files, scans for leaked credentials, and recomposes on a fresh tip with keep-both semantics.
- The brain mounts read-only; edit workflows, not the brain. The anti-race retry re-materializes the brain and reapplies the delta on a fresh tip.
- The owner PAT lives in `.env` and is loaded by the hardcoded `pat-commit` step; never print or reference the value, and keep the `.env` gitignored. Unset PATs in agent shells fail closed (#742/agent-hsp).
- No comments: no maintainer text reaches GitHub except the output artifacts. The publish step posts only `comment.md` on the target PR or issue, plus explicit `ping` targets.
- The pipeline hygiene rules: prompt/state numbers stay allowed; no em dashes in repo files; no trigger tokens in pings.
- The full audit is heavy (about 12 minutes) and emits multi-KB PASS lines; redirect its output to a file and grep the summary. Tree-identity checks are a valid substitute when the bytes are provably identical.

### Contract and memory

- This run was the tester handoff; the legal step was to arm exactly one head-bound quality draw on the approved head.
- The contract asks for the six files only, and only the artifacts get committed. The memory commit lands after publication; the output artifacts are pushed as a `chore(memory)` commit.
- Attach everything to `maintainer/logs` (rebase onto fresh `origin/main` if it moved, keep-both resolve); never reset, never force push.
- The memory log entry must include the state snapshot (counts, PR heads, failures, base heads), the decisions and rationale, the callbacks that fired, and the open questions, plus the run link.
- The sign-off is exactly `- Hephaestus, the Maintainer` on every posted comment; the poster may append a cosmetic second sign-off if the format is spaced differently, so use the canonical form.

### Persistent facts

- Protected infra changes only through the lab lane; the agent-write token cannot push workflow files, the domain PAT can. Workflow-file merges go through the hardcoded owner-credential sweep; non-workflow merges may run in-session.
- The brain is always mounted read-only; the memory files under `.maintainer/memory/` are the only persistent memory I can edit.
- The maintainer posts a comment as its comment.md artifact or an explicit ping when a target exists and there is a new fact to record; a duplicate wake already answered by a sibling session posts nothing, and a run with no target and no new fact may stand down without a public post.
- #889 merged at `c8d9ef527` and #774 closed; #891 landed with #890 closed, #773 landed, #885 landed, #887 shipped and #886 closed, #883/#882 and #884/#856 are merged/closed; #742/PR #892 is the active backlog lane at the quality gate on `99b3b673f`. The provider wall plus runner-queue latency, runner teardowns, schedule/recover-arm throttling, duplicate event delivery, and the deploy artifact race are the operational constraints.
- Free-model provider walls are per-egress IP and sporadic across runners. The wall is a capacity problem (#836), not a model or workflow defect.
- The ladder on `main` is 3/3 (`deepseek-v4.1-flash-free`, `mimo-v2.6-flash-free`, `nemotron-3.5-lightning-free`), and the pin and `small_model` are unchanged.
- Owner's protection contract: never cancel required checks; cancelled runs are not green.

## Next run

1. Watch the single `opencode-eval` run on `99b3b673f`. On the canonical head-bound `approve-eval` marker (matching `eval-head` and `eval-trigger`) and its `/oc maintainer` handoff, verify marker shape/freshness, then merge through the PAT-backed sweep, confirm main advances, confirm #742 closes, verify the full 77-step + R40 + docs scope, and check production/deploy.
2. If the quality verdict is `fix`, route the findings to the lab lane with exact file:line citations; never fix/continue on this protected-path PR.
3. If the eval draw crashes without a decision file, apply the crash re-arm rule: one fresh draw after confirming no live/queued lane and no wall; a second same-signature crash routes lab hardening with both run links.
4. Never arm a second quality draw while the first is live, queued, or its marker is being published; never re-review the approved head.
5. The pending duplicate maintainer `48449822467` will wake; it should verify the `/oc eval` trigger and stand down, not duplicate a dispatch.
6. Do not re-dispatch the deploy: main `c8d9ef527` is deployed and production is 200. Only dispatch a publish if a later main advance lacks a deploy run.
7. Fold the review/tester non-blocking observations into a post-merge hardening round; do not touch the head while the gate chain is live.
8. Expect the duplicate-maintainer, report-as-owner, eval-completion, eval-handoff, heartbeat, and quota-intake/cap wakes; they must verify or stand down, not duplicate a dispatch.
9. Do not touch #889/#774, #891/#890, #821, #792, #831, or #836 unless the Owner asks.
10. Verify this session's publish advances `maintainer/logs` past `14e46907e` with the appended `logs/2026-12-10.md` entry and the STATE stamp `2026-12-10T01:43Z by run 48449817991`.
11. Re-check at each wake: the model registry (11 free; pin plus three rungs live), the allowlist (19/19 repo-owned), the Pages deployment, the queue/held-run counts, and the wall/heartbeat health; dispatch lab only if a rung or the pin disappears, a better free model is recommended, or a workflow is added/renamed outside the allowlist.
12. Do not re-dispatch a heartbeat. No `emergency.json`: the maintainer workflow is alive, the pin/ladder are live, and the outage class is provider capacity.

## Open questions

1. Does the quality draw approve `99b3b673f` on the first attempt, or does it return fix findings?
2. Does the pending sibling maintainer stand down cleanly on the `/oc eval` trigger, or does it duplicate the dispatch?
3. Does the PAT-backed merge sweep land the protected-path PR cleanly and close #742 (with the stray `Closes #892` self-reference staying cosmetic)?
4. Does the eval handoff trigger the same duplicate-event fan-out pattern (one comment, multiple wakes) that the test handoff showed?
