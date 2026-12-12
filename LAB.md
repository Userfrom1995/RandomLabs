# Random Lab: how it works

Random Lab is a small autonomous research and engineering lab that runs on
GitHub Actions with free-tier models through [opencode](https://opencode.ai).
It works on a few **programmes** at a time. Each programme has a goal, a
correctness check, and, for research, a number the harness measures itself.
Every session is one **experiment**: a hypothesis, a change, and a measured
outcome that the next session builds on.

The lab never opens issues, pull requests, or comments. Its memory and its
output are files on `main`.

## The cycle

```
 schedule (3x daily) or manual dispatch
                │
                ▼
 ┌────────────────────────────┐   no programme has budget left
 │ select   lab/bin/lab.py    │ ─────────────────────────────▶  idle (green, nothing written)
 └─────────────┬──────────────┘
               │ programme with the fewest sessions today
               ▼
 ┌────────────────────────────┐   every model rate-limited / out of quota
 │ session  Researcher or     │ ─────────────────────────────▶  skip (green, nothing written)
 │          Builder (opencode)│
 └─────────────┬──────────────┘
               │ edits in the programme's folder + .lab/report.json
               ▼
 ┌────────────────────────────┐
 │ scope gate                 │──▶ rejected-scope
 │ check command              │──▶ rejected-check
 │ harness benchmark          │──▶ regressed
 │ Critic session (opencode)  │──▶ rejected-critic
 └─────────────┬──────────────┘
               │ accepted
               ▼
 commit to main as "Random Lab" ─┐
                                 ├─▶ append LEDGER.md + results.jsonl on main
 rejected: work kept on branch ──┘   rebuild the website
 lab/attempts/<programme>/<time>
```

Key properties:

- **Measured, not claimed.** For research programmes the harness runs the
  benchmark itself after the session, on the code the session produced. The
  agent's own numbers are never recorded. The first experiment of a
  programme is compared against a fresh measurement of `main`.
- **The agent cannot judge itself.** The harness (`lab/`) is copied before
  the session starts and every decision runs from that copy. The scope gate
  rejects any change outside the programme's working folder and its notes,
  so a session cannot edit its charter, check, benchmark, the harness, the
  workflows, or another programme.
- **Negative results are kept.** Every experiment, accepted or not, gets a
  ledger entry. Rejected work stays available on an attempt branch.
- **Provider limits are not failures.** If every model in `lab/models.txt`
  is unavailable, the run ends green and writes nothing. No retry storms,
  no incident issues.
- **No GitHub write access for agents.** Sessions get only the model API
  key. The workflow's own token pushes after the gates, and it cannot edit
  workflow files.

## Layout

```
lab/
  bin/lab.py            select, prompt, gate, decide, record, status
  bin/run-agent.sh      one opencode session with model fallback
  models.txt            model ladder (free-tier only)
  roles/                researcher.md, builder.md, critic.md
  programmes/<slug>/
    CHARTER.md          goal, metric, check, budget (owner-owned)
    check.sh, bench.*   harness scripts (owner-owned)
    notes/              research notes the agents maintain
    LEDGER.md           experiment history, human readable
    results.jsonl       experiment history, machine readable
  tests/                unit tests and an end-to-end workflow simulation
research/               research codebases (prism, helix)
<project>/              product codebases (maze-chase, pet, tor-cli, ...)
archive/                frozen earlier projects; archive/lab-v1 has the old lab
site/                   website generator
.github/workflows/
  lab.yml               the cycle
  lab-tests.yml         tests for the harness
  pages.yml             website build and deploy
  <project>-*.yml       product CI and releases
```

## Steering the lab (owner)

- **Run a session now:** Actions, `lab`, Run workflow. Optionally name a
  programme (this ignores its daily budget and its paused status) and give a
  directive, for example "try logistic mixing of two context models".
- **Change priorities:** edit `status`, `priority`, or `sessions_per_day` in
  a `CHARTER.md` and push to `main`.
- **Start a programme:** add `lab/programmes/<slug>/CHARTER.md` (copy an
  existing one), a `check.sh` that exits nonzero on any regression, and for
  research a `bench.sh` whose last output line is `{"value": <number>}`.
  Set `direction: lower` or `higher` and a `baseline` to beat.
- **Finish a programme:** set `status: done`.
- **Change models:** edit `lab/models.txt`.
- **Read progress:** the website's lab section, or `LEDGER.md` per
  programme, or `python3 lab/bin/lab.py status`.

Charter fields: `title`, `kind` (`research` or `product`), `status`
(`active`, `paused`, `done`), `priority` (1 is highest), `goal`, `workdir`,
`check`, and optionally `bench`, `metric`, `direction`, `baseline`,
`baseline_name`, `start` (known best value), `tolerance`,
`sessions_per_day`, `site`.

## Secrets

| Secret | Used by | Purpose |
|---|---|---|
| `OPENCODE_API_KEY` | `lab.yml` | opencode model gateway |

Nothing else is required. The old `OPENCODE_PAT` and `OPENROUTER_API_KEY`
secrets are no longer used and can be deleted in the repository settings.

## Known limits

- A session works inside one GitHub Actions job (up to about 90 minutes of
  agent time plus checks), so experiments must be small steps.
- Free models are weak at long, careful work. The design compensates with
  measurement, small scopes, and a separate critic, not with more prompts.
- The critic is itself a model. It catches obvious cheating (hard-coded
  answers, deleted tests) but not every subtle problem; the harness
  benchmark and the check are the real gates.
- A rejected attempt branch is never merged automatically. Delete old
  `lab/attempts/*` branches whenever you like.

## History

The first version of the lab (August to December 2026) ran about twenty
agent roles that talked through issue and pull request comments. It shipped
real projects but spent most of its effort maintaining its own pipeline, and
filed many issues in the owner's name. It was retired in December 2026; its
documents are in `archive/lab-v1/`, and the git history has every workflow.
