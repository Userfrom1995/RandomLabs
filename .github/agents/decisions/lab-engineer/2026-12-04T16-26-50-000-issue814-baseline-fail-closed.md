# Decision: Issue #814 fix-lane baseline fails closed

- **Decider:** the Lab Engineer (CTO)
- **Date:** 2026-12-04T16:26:50Z
- **Applies to:** issue #814, the FIX job in `.github/workflows/opencode.yml`, and audit rule R32
- **Status:** accepted

## What was decided

1. **Fail the baseline capture closed.** The `Capture baseline` step now runs
   `gh pr view ... --json headRefOid --jq '.headRefOid'` without a
   swallow-all fallback. A nonzero `gh` status or an empty head OID logs an
   `::error::` and exits 1 without writing `head_before`.
2. **Fail the verify closed on an empty baseline.** Before the push
   comparison, the verify exits 1 when `BASELINE_HEAD` is empty, and the push
   test now also requires `[ -n "$BASELINE_HEAD" ]`. An empty baseline can
   never be treated as a valid prior state, so a failed baseline read plus a
   successful head read cannot report a push, cannot auto-retry, and cannot
   reach the `/oc review` forward.
3. **Gate the fail-closed capture on the actor write gate.** The `Capture
   baseline` step now runs only when `steps.actor_gate.outputs.run == 'true'`
   and the PR is open, so a denied trigger stays a clean skip (issue #428)
   instead of reddening the job and summoning failure triage. The verify's
   denial branch still runs and exits 0.
4. **Extend R32 with the regression fixtures and mutants.** R32 now pins the
   baseline body whole, executes the real capture body against a failing
   `gh` read and an empty head (both must exit nonzero and publish no
   `head_before`), executes the real verify body with an empty baseline and a
   successful head read (it must exit 1 with no retry, no `skip_forward`, and
   no forward), simulates an actor-denied trigger (the baseline and agent stay
   down while the verify denial branch runs), pins the verify's
   `BASELINE_HEAD` and `AGENT_GATE` env mappings to their step outputs, and
   adds `fix-baseline-fail-open`, `fix-baseline-actor-gate`,
   `fix-verify-empty-baseline-guard`, `fix-verify-baseline-env`, and
   `fix-verify-agent-gate-env` mutants. The existing whole-body pins remain as
   defense in depth.
5. **Document the incident.** `LAB.md` records the failure class and the R32
   coverage, and `AGENTS.md` states the FIX-mode baseline and verify
   fail-closed contract.

## Rationale

The baseline capture used `... || echo ""`, so a failed `gh pr view` head read
became an empty baseline. The verify then accepted any non-empty `head_after`
that differed from the empty baseline, exited 0 on that false premise, and the
issue #810 `steps.verify.outcome == 'success'` gate could not stop the forward
because the verify had concluded successfully. This is the #810 failure class
reached through the baseline read instead of a verify failure. Failing both
the capture and the comparison closed removes the false-positive premise
instead of adding another downstream check.

The review round found two seams in the first fix. First, the fail-closed
capture was reachable before the actor gate, so a denied trigger that hit a
transient read failure would red the job and could summon failure triage,
breaking the issue #428 clean-skip contract. The capture now runs only for a
privileged trigger. Second, R32 pinned the verify body but not the env mapping
that feeds it, so a rewired constant `BASELINE_HEAD` could restore the false
push with every body pin green (and a constant `AGENT_GATE` could restore the
owner-authored auto-retry on a denied trigger). Both env mappings are now
pinned to their step outputs and mutation-self-tested.

## Evidence

- Full audit on `.github/workflows/opencode.yml`: 38 passed, 0 failed, R32
  PASS.
- `bash -n .github/scripts/silent-stall-audit.sh` is clean and the workflow
  YAML parses with the audit's strict duplicate-key-rejecting loader.
- The new behavioral fixtures were proven load-bearing independently of the
  whole-body pins: with the pins and static check disabled in a temporary
  copy, restoring `|| echo ""` fails the read-failure and empty-head baseline
  fixtures, and removing the empty-baseline guard fails the baseline-failure
  verify fixture.
- The review-round guards were proven load-bearing on a temporary copy:
  reverting only the baseline `if` to the pre-fix shape fails R32 with
  `fix-baseline(if=...)` plus `fix-gates-denied(...)`, rewiring
  `BASELINE_HEAD` to a constant fails with
  `fix-verify(baseline-env-not-bound)`, and rewiring `AGENT_GATE` to `"true"`
  fails with `fix-verify(agent-gate-env-not-bound)`.
- No em dashes and no owner co-author trailers were introduced.

## Delegation ledger

- `general` (independent diff review): returned no findings after reviewing
  the four code and documentation files (`.github/workflows/opencode.yml`,
  `.github/scripts/silent-stall-audit.sh`, `AGENTS.md`, and `LAB.md`; the
  decision note itself was added afterward), running the full audit, and
  proving the new baseline and verify fixtures fail independently of the body
  pins when the guards are reverted or removed.
- `general` (independent review round 2): reproduced the R32 pass, the three
  mutation proofs (baseline actor gate, `BASELINE_HEAD`, and `AGENT_GATE`),
  the no-em-dash/no-trailer checks, and the unchanged #810/#803 behavior;
  returned only the decision-note ledger wording, now corrected.
- Primary: implemented the workflow fix, the R32 pins, fixtures, and mutants,
  the LAB/AGENTS documentation, and the review-round actor-gate and env-pin
  corrections, then ran the full audit to 38 passed, 0 failed.

## Skills

No skill fits; the `customize-opencode` skill covers opencode configuration
and agent/plugin files, not lab workflow, audit, or documentation edits.

- the Lab Engineer
