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
3. **Extend R32 with the regression fixture and mutants.** R32 now pins the
   baseline body whole, executes the real capture body against a failing
   `gh` read and an empty head (both must exit nonzero and publish no
   `head_before`), executes the real verify body with an empty baseline and a
   successful head read (it must exit 1 with no retry, no `skip_forward`, and
   no forward), and adds `fix-baseline-fail-open` plus
   `fix-verify-empty-baseline-guard` mutants. The existing whole-body pins
   remain as defense in depth.
4. **Document the incident.** `LAB.md` records the failure class and the R32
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
- No em dashes and no `Co-authored-by:` trailers were introduced.

## Delegation ledger

- `general` (independent diff review): returned no findings after reviewing
  all four changed files, running the full audit, and proving the new
  baseline and verify fixtures fail independently of the body pins when the
  guards are reverted or removed.
- Primary: implemented the workflow fix, the R32 pins, fixtures, and mutants,
  and the LAB/AGENTS documentation, then ran the full audit to 38 passed,
  0 failed.

## Skills

No skill fits; the `customize-opencode` skill covers opencode configuration
and agent/plugin files, not lab workflow, audit, or documentation edits.

- the Lab Engineer
