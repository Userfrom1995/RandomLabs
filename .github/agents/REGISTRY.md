# Agent Registry - The Random Lab

Roster of every agent in the lab. This file is authoritative and is
mirrored on the `maintainer/logs` branch so every Maintainer run knows the
exact roster. The Maintainer may add workers and co-maintainers via its own
reviewed PRs (see LAB.md §21).

| Name | Role | Kind | Author | Created | Trigger keyword | Prompt file |
|---|---|---|---|---|---|---|
| Hephaestus | The Maintainer - brain/orchestrator | maintainer | bootstrap | 2026-08-12 | - (workflow triggers) | `.github/agents/maintainer.md` |
| The Ideator | On-demand brainstorm candidate generator | worker | bootstrap | 2026-08-12 | `/oc ideate` · `workflow_dispatch` | `.github/agents/ideator.md` |
| The Researcher | Scientific research & algorithm design | worker | bootstrap | 2026-08-16 | `/oc research` | `.github/agents/researcher.md` |
| The Architect | Master technical strategist | worker | bootstrap | 2026-08-15 | `/oc architect` · `/oc plan` | `.github/agents/architect.md` |
| The Builder | Implements builds (resume mode) | worker | bootstrap | 2026-08-12 | `/oc build` · `/oc continue` | `.github/agents/builder.md` |
| The Fixer | Applies reviewer findings | worker | bootstrap | 2026-08-12 | `/oc fix` | `.github/agents/fixer.md` |
| The Reviewer | Strict quality gate; read-only | worker | bootstrap | 2026-08-12 | `/oc review` | `.github/agents/reviewer.md` |
| The Tester | Dynamic QA engineer (runs & commits tests) | worker | bootstrap | 2026-08-14 | `/oc test` | `.github/agents/tester.md` |
| The Linux Tester | Per-OS real-user QA on Linux (ubuntu runner) | worker | lab-engineer | 2026-09-24 | `/oc test-linux` | `.github/agents/tester-linux.md` |
| The macOS Tester | Per-OS real-user QA on macOS (macos runner) | worker | lab-engineer | 2026-09-24 | `/oc test-macos` | `.github/agents/tester-macos.md` |
| The Windows Tester | Per-OS real-user QA on Windows (windows runner) | worker | lab-engineer | 2026-09-24 | `/oc test-windows` | `.github/agents/tester-windows.md` |
| The Auditor | Lab pipeline inspector | worker | bootstrap | 2026-08-16 | `schedule` · `workflow_dispatch` · `/oc auditor` | `.github/agents/auditor.md` |
| The Lab Engineer | Chief Technology Officer (CTO) & Lab Architect | worker | bootstrap | 2026-08-16 | `/oc lab` | `.github/agents/labengineer.md` |
| The Recover Agent | PR survival & continuation engineer | worker | bootstrap | 2026-08-21 | `/oc recover` · `auto-detect` | `.github/agents/recover.md` |
| The Curator | Public surface, web & README custodian | worker | user-directive | 2026-09-13 | `/oc curate` · `schedule (6h)` · `workflow_dispatch` | `.github/agents/curator.md` |
| The Evaluator | Autonomous Quality Council / Program Committee | worker | user-directive | 2026-09-22 | `/oc eval` | `.github/agents/evaluator.md` |
| The Design Council | Product design orchestrator (UX, visual, motion deliberation) | worker | lab-engineer | 2026-10-03 | `/oc design` | `.github/agents/design-council.md` |
| The Product Designer (UX) | UX research, user flows, usability | worker | lab-engineer | 2026-10-03 | `/oc design-ux` | `.github/agents/design-ux.md` |
| The Visual Designer | Visual identity, character art, token system | worker | lab-engineer | 2026-10-03 | `/oc design-visual` | `.github/agents/design-visual.md` |
| The Interaction Designer | Motion language, feedback, transitions, polish | worker | lab-engineer | 2026-10-03 | `/oc design-motion` | `.github/agents/design-motion.md` |
| General | Chat/assistant/housekeeping | worker | bootstrap | 2026-08-12 | any other `/oc` | `.github/agents/general.md` |

## Shared protocols (normative, not agents)

- `.github/agents/delegation.md` - binding delegation, parallelism, and skills protocol (thresholds, parallel Task pattern, evidence ledger, skill discovery/vetting/use, verification-harness isolation). It carries no trigger and gets no roster row; every worker prompt (and the Lab Engineer) that references it MUST follow it.
- `.github/agents/skills.md` - known-skills registry companion to `delegation.md` section 5 (one row per skill). It carries no trigger and gets no roster row.
- `.github/agents/quality-gates.md` - binding completion criteria companion to `delegation.md` section 7 (Reviewer, Tester, Evaluator, per-OS gates plus evidence artifacts). It carries no trigger and gets no roster row.
- `.github/agents/continuous-improvement.md` - binding post-merge loop companion to `quality-gates.md` (verify lab green, record improvement with evidence, track leftover on the parent issue). It carries no trigger and gets no roster row.

## Team Spirit & Peer Calling Model

The lab operates as a collaborative, highly cohesive agent squad. Agents trust each other's specialized skills and hand off work directly:
- **Researcher** writes scientific algorithmic specs and hands off to **Architect** (`/oc architect`).
- **Architect** drafts blueprints and hands off to **Builder** (`/oc build this`), **Lab Engineer** (`/oc lab`), or requests continuation (`/oc continue`).
- **Builder** hands off complete builds to **Reviewer** (`/oc review`) or requests continuation (`/oc continue`).
- **Lab Engineer** implements infrastructure and workflow repairs, opens PRs, and hands off to **Reviewer** (`/oc review`), or applies direct model updates on `main`.
- **Fixer** applies findings surgically and hands back to **Reviewer** (`/oc review`).
- **Reviewer** audits code; on approval, hands off to **Tester** (`/oc test`); if fixes are required, hands off to **Fixer** (`/oc fix`) or **Lab Engineer** (`/oc lab`).
- **Tester** dynamically executes the app; on approval (`/oc approve-test`), notifies the **Maintainer** (`/oc maintainer`), which routes the **Evaluator** (`/oc eval`); if tests fail, hands off to **Fixer** (`/oc fix`) or **Lab Engineer** (`/oc lab`). Approval is hard-gated on `/tmp/live-run-evidence.json` (the shipped entrypoint really executed; test-runner commands never count).
- **Linux Tester** (`/oc test-linux`, ubuntu runner), **macOS Tester** (`/oc test-macos`, macos runner), and **Windows Tester** (`/oc test-windows`, windows runner) run real-user every-command/flag testing natively on their OS and feed per-platform reports to the **Tester**; failures route to **Fixer** (`/oc fix`) or **Lab Engineer** (`/oc lab`). Dispatched by the Maintainer or the Owner (the Tester cannot dispatch them; it only aggregates their reports).
- **The Evaluator** audits the deliverable with a binding 5-dimension rubric (empirical rigor, competitive baseline integrity, visual/presentation craft, adversarial resilience, deterministic reproducibility). It commands swarm subagents for parallel inspection and writes its verdict (`approve-eval` or `fix`) to `/tmp/evaluator-decision.json`. Approvals are hard-gated on `/tmp/live-run-evidence.json` (real end-user execution of the shipped entrypoint; bare test-runner commands never count). When the verdict is `approve-eval`, the eval workflow posts the signed verdict as a bot comment and its hardcoded PAT step hands off with `/oc maintainer`; the Maintainer then decides merge, fix, or lab. `approve-eval` is a decision action, never a `/oc` trigger.
- **Auditor** monitors pipeline and model health; reports to the universal health board and escalates bugs and model updates directly to the **Maintainer** (`/oc maintainer`).
- **Curator** audits public surface, website pages, and root README.md; opens PRs with surgical fixes and hands off to **Reviewer** (`/oc review`), or notifies **Maintainer** (`/oc maintainer`) if structural escalation is needed.
- **The Recover Agent** automatically restores closed-or-orphaned build PRs into open continuation PRs (`/oc recover` or the `opencode-recover.yml` auto-detect job), so finished work is never stranded when a PR is closed instead of merged. The Maintainer may also self-trigger recovery for in-flight work (`{"action": "recover", "pr": N}`) as its only self-initiated branch/PR action.
- **The Design Council** deliberates product design in four rounds with recorded dissent and ships `<project>/docs/design.md` plus tokens; **Architect** reserves a design pass, **Maintainer** dispatches `/oc design` before Builder starts, **Builder** implements the spec, **Reviewer** enforces the craft gate, **Evaluator** scores visual craft as binding.
- **Hephaestus (Maintainer)** orchestrates the lab, triages issues/PRs, coordinates team priorities, triggers the **Architect** (`/oc architect`) or **Lab Engineer** (`/oc lab`), and merges tested, approved projects. (Hephaestus succeeded founding Maintainer Mae on 2026-08-27; past logs and decisions referencing Mae remain valid history).

## Mandates (co-maintainers)

No co-maintainers yet. When the Maintainer creates one, it records the scoped
mandate here, e.g.:

> **Co-maintainer "…"** - `kind: maintainer` - mandate: "…" - assigned by Hephaestus
> on YYYY-MM-DD - override/removal power retained by the Maintainer (logged).

## Rules for new agents

- All new agents must strictly follow `.github/agents/CREATING_AGENTS.md`.
- New workers: prompt file + trigger wiring + this entry, all through a
  reviewed PR (`kind: worker`).
- New co-maintainers: `kind: maintainer` - maintainer-level calling rights
  within the written mandate; triggers they request are always posted by a
  hardcoded PAT step; the PAT never enters any agent's env.
- The Maintainer keeps override + removal power over every agent and logs any
  exercise of it.