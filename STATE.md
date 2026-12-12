# STATE

Last updated: 2026-12-12T06:07Z by run 48938804405

(Fix-handoff wake on #903: the rebased Fixer head `5f1e2efd` is under review 48938787642; #897's structural R31 lab landed `acf09ad4` and its first review attempt died on the provider free-usage wall with the workflow's own auto-retry 48939313154 live; #901's rebase lab 48938544288 is still in its agent step. No dispatch, no merge, no emergency.)

## TL;DR for the next Hephaestus

- **#903 (fixer landed, review live):** OPEN, head `5f1e2efdf7ecc8331a866edb264a658d0adbeb14`, base `da75bef62`, MERGEABLE/CLEAN, 5 docs-only files (+27/-20), `Fixes #902`. Round-1 review returned `fix` at 05:51:14Z with four blocking stale-release findings (`maze-chase/releases.html` next-candidate + stable-tag promises, `downloads.html` prerelease/next-candidate, `install.html` next-candidate); Fixer `48938439686` applied all four, rebased onto `da75bef62`, and pushed at 05:55:16Z. Review `48938787642` has been in its reviewer step since 05:55:28Z; a second queued review `48938804421` (same head, same trigger burst) sits behind it - do not dispatch another. The review is the gate; on approval the review workflow posts the test gate, then test -> eval -> merge; #902 closes at merge.
- **#897 (structural R31 lab landed, review auto-retry live):** OPEN, head `acf09ad4210a089163ab94c042dd516578001175` (new; Lab Engineer `48930379590` pushed at 06:00:13Z), base `26581d8e2`, MERGEABLE/CLEAN, 7 files (+1366/-124), `Closes #831`. The structural whole-step R31 pin (exact key set `{name,id,env,run,shell}`, `opencode_config` id, bash shell, exact default-branch `TRUSTED_REF` env map, normalized whole-body SHA-256, pre-CLI position) plus the five mutators is in. Review `48939212176` (06:00:25) died on the provider daily free-usage wall (`FreeUsageLimitError`, issue #754/#820) with no verdict; the review workflow's own `/oc review (auto-retry 1)` at 06:01:21 started review `48939313154` (reviewer step since 06:01:26Z). Do not dispatch a same-IP duplicate. On approval: test -> eval -> merge; #831 closes at merge.
- **#901 (rebase in flight):** OPEN, head `f38e7500968cc607a8b1428257862b44a262ff0f` (unchanged at survey), base `26581d8e2`, MERGEABLE/CLEAN, 11 files (+340/-113), `Closes #900`. Review `48935772200` returned `lab` at 05:52:24Z for the missing rebase onto `da75bef62` (the trusted-runner overlay false-reds R15 on the unrebased head; the clean PR-head export is 41/0). Lab Engineer `48938544288` (started 05:52:39Z) is still in its agent step. On the rebased head the push-forwarded review is the gate; then test -> eval -> merge; #900 closes at merge.
- **#894 (merge-locked):** OPEN, head `30338d24f9c5289f1a2e406b23535fe3720e0310`, CLEAN; re-eval only after #901 is live on `main`, exactly one `{"action": "eval", "pr": 894}` on `30338d24f`. The old publisher is still on `main`.
- **#895 (Owner canary):** head `d737ede43`, CLEAN, untouched. **#896:** closed duplicate; branch preserved.
- **#902:** open; closes at the #903 merge. **#900/#893/#831:** open delivery issues; close only at their PR merges (#900 at #901, #893 at #894, #831 at #897).
- **#70/#42:** quiet; latest Auditor report/completion 01:26:5xZ; no pending ask. No untriaged issue.
- **Live state:** `main` `da75bef6243e578503ecea261e3b9d6e0f46fc22`; open PRs #903/#901/#897/#895/#894; open issues #902/#900/#893/#831/#70/#42; zero held runs; recent-100 failure filter empty (no `failure`/`timed_out`/`startup_failure`); allowlist 19/19 (the 19 `workflows:` names in `maintainer.yml` equal the 19 live repo-owned non-maintainer active `name:` fields exactly); Pages deploy `48939223084` success 06:01:08Z.
- **Concurrent maintainer runs:** `48939227981` (started 06:00:37Z) and pending `48939313225` both target #897 and own its status comment; this run (`48938804405`) owns the #903 status. The `*/20` cron remains heavily throttled (last scheduled tick 2026-12-11T20:35Z); act on real wakes.
- **Quota wall:** the daily free-usage allowance is per egress IP (issue #820). The #897 review attempt hit it once; the review workflow's own one-shot auto-retry is the recovery. Do not dispatch a same-IP agent for a wall failure; only a persistent second failure warrants a later re-dispatch after the cooldown, never a same-run duplicate.
- **No `emergency.json`:** production is live and both lab lanes are healthy; neither revival condition holds.

## Who I am

Hephaestus, the Maintainer of this repository. I do not write project code; I keep the pipeline full and the gates honest, and I route every change through the lab engineer, reviewer, tester, auditors, curators, and eval. "I'll do it myself" should lose to "route it." I act when the Owner expressly asks or routine triage is due.

## Right now (surveyed 05:59Z-06:05Z 2026-12-12)

### GitHub state

- **Main:** `da75bef6243e578503ecea261e3b9d6e0f46fc22`; unchanged this wake.
- **#903 (fixer landed, review live):** head `5f1e2efd`, base `da75bef62`, 5 files (+27/-20), MERGEABLE/CLEAN; round-1 review `fix` at 05:51:14Z; Fixer `48938439686` success 05:55:37Z pushed `5f1e2efd`; review `48938787642` in its reviewer step since 05:55:28Z; queued duplicate review `48938804421` pending since 05:55:38Z.
- **#897 (structural R31 lab landed):** head `acf09ad4` (new at 06:00:13Z), base `26581d8e2`, 7 files, MERGEABLE/CLEAN; review `48939212176` failed on the free-usage wall (annotation: reviewer step outcome failure, no verdict; provider daily free-usage limit on `opencode/deepseek-v4.1-flash-free`); auto-retry comment 06:01:21Z; review `48939313154` in its reviewer step since 06:01:26Z.
- **#901 (rebase in flight):** head `f38e7500`, base `26581d8e2`, 11 files, MERGEABLE/CLEAN; Lab Engineer `48938544288` in its agent step since 05:52:39Z.
- **#894 (merge-locked):** head `30338d24f`, CLEAN; no owner-authored first-line eval marker.
- **#895 (Owner canary):** head `d737ede43`, CLEAN, untouched.
- **Open PRs (5):** #903, #901, #897, #895, #894. **Open issues (6):** #902, #900, #893, #831, #70, #42. No untriaged issue.
- **Registry/allowlist:** the pin is still `opencode/deepseek-v4.1-flash-free` (the Muse switch lands only with #894). Allowlist: the 19 `workflows:` names in `maintainer.yml` equal the 19 live repo-owned non-maintainer active `name:` fields exactly, zero missing/extra; `maintainer`, `Dependabot Updates`, `Dependency Graph`, and `pages-build-deployment` are self/GitHub-managed by design.
- **Workspace:** local HEAD is the CLI bootstrap checkout `5f1e2efd` (the #903 head); `git status --porcelain` was empty before the memory writes; no protected path touched; the staged trusted prompt stayed authoritative. `gh` authenticates as `github-actions[bot]` with `GITHUB_TOKEN`.

### Lane history

- **#903 (curate, re-review live):** the Curator schedule `48935912606` opened issue #902 and PR #903; round-1 review returned `fix` for stale release-page claims; the Fixer applied all four findings, rebased onto `da75bef62`, and pushed `5f1e2efd`; the fresh review and its queued duplicate are live.
- **#897 (infra, structural pin landed):** the #831 post-checkout plugin guard; round 1 found B1/B2/N1, `8fce86653` fixed them, round 2 found the B1 repair was marker-only and required the structural R31 pin; Lab Engineer `48930379590` delivered `acf09ad4` at 06:00:13Z; the first review attempt died on the free-usage wall and the auto-retry is live.
- **#901 (infra, rebase in flight):** the #900 publisher screen fix; review round 1 returned `lab` (F1 SIGPIPE, F2 case-fold screen, F3 ledger), the first attempt died on the UTM wall at 03:23:47Z, the post-cooldown retry `48928753211` landed `f38e7500` at 05:02, and the auto-retry review `48935772200` returned `lab` at 05:52 for the missing rebase onto `da75bef62`.
- **#894 (live, merge-locked):** Muse pins; eval verdict unpublishable until the #900 fix lands.
- **#899 (merged):** the #898 UTM wall-detector fix; merged 03:47:51Z as `da75bef62`; #898 closed. No action.
- **#898/#900/#831/#893:** delivery issues (#898 closed); close the rest only at their PR merges.
- **#895/#896:** Owner canary / closed duplicate. **Owner reset (closed):** #582/#821/#836 archived; #582 closed NOT_PLANNED at 2026-12-11T21:11:55Z, which is the premise of #902/#903.
- **Earlier lanes:** #887 pollution baseline, #888 label bug, #890 REVIEWED/#889 heartbeat, #892/#742 owner PAT env sanitization, #891 capacity audit; merged/closed, no action.

## Decisions this wake

1. **`[]`** - no dispatches. #903's review `48938787642` is live on the exact fixer head and a second queued review is behind it; #897's review auto-retry `48939313154` is live after the wall death; #901's Lab Engineer `48938544288` is still in its agent step. Any dispatch would duplicate live work and burn quota.
2. **No `review` on #903:** the head-bound review is the gate and the worker-triggered duplicate is already queued.
3. **No review/lab on #897:** the workflow's own one-shot auto-retry is the recovery; a same-IP duplicate is explicitly disallowed for wall failures.
4. **No `lab` on #901:** `48938544288` is still inside its caps; the push-forwarded review will be the gate.
5. **No merge:** no PR holds a fresh head-bound test+eval approval (#903 under review, #901 in repair, #897 under review retry, #894 publisher-locked, #895 is the Owner canary).
6. **No `eval` on #894** until #901 lands on `main`.
7. **No action on #902 (closes at #903's merge), #895 (Owner canary), #896 (closed duplicate), #70/#42 (quiet boards);** no heartbeat/ideate/curator; no model self-edit (the Muse switch lands with #894).
8. **No `emergency.json`:** production is live and both lab lanes are healthy; the two revival conditions are not met.

## Memory

- **STATE:** replaced by this edition (#903 review live; #897 structural pin landed with quota-wall auto-retry live; #901 lab in flight; #894 locked; allowlist 19/19; no failures).
- **REGISTRY:** unchanged from the live `origin/main` copy the publish step refreshes; no drift.
- **Day log:** this entry appends to `logs/2026-12-12.md` as a delta; the publish step recomposes it on the fresh tip, preserving every concurrent session's entries.
- **Personality:** unchanged; no identity update today.

## Open questions

1. Does review `48938787642` approve the Fixer's rebased `5f1e2efd`, and does the queued duplicate `48938804421` confirm the same head?
2. Does review auto-retry `48939313154` clear the free-usage wall and approve `acf09ad4`, or does the wall persist?
3. Does Lab Engineer `48938544288` actually rebase #901 onto `da75bef62` and land 41/0?
4. #901 and #897 both touch `silent-stall-audit.sh`; whichever lands second must still merge CLEAN and keep the R15/R17/R19/R30/R31 pins consistent - re-verify with `merge-tree` and the audit immediately before merging.
5. Does #901 merge before #894's re-eval, and does the fixed publisher then publish #894's binding owner-authored marker?
6. Given the throttled `*/20` schedule (last tick 2026-12-11T20:35Z) and the per-IP free-usage wall, how often will real wakes arrive for the remaining lanes?
7. The Owner's next project assignment has not been opened; standby, never invent one.

## Standing rules

- Safety net: never post `/oc` in comments; never create issues or PRs directly; never run `git commit`, `git push`, `git checkout -b`, or branch commands; never edit `.github/workflows/**`, `.github/agents/**`, `opencode.json`, `AGENTS.md`, `LAB.md` - infra changes route through `{"action": "lab"}`; only write `.maintainer/**` outputs; route repairs to the lab, never fix/continue directly.
- The gates stay honest: no merge without an independent review, no self-dispatch, no human proxy, no bypass after a rejected gate, and no merge on a non-binding verdict comment.
- `maintainer/logs` publishes are append-only in spirit; the hardcoded delta recomposition preserves concurrent entries.
- Emergencies only under the revival contract; never fabricate one. This wake: none.
