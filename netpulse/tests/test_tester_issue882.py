#!/usr/bin/env python3
"""Tester regression pins for issue #882: Netpulse Connection profile copy.

The Network Information empty state is the only thing Firefox and Safari
users see in the Connection profile panel. It must point at the shipped
Quality tab probes, never at unimplemented later-phase work. Static pins
only (the copy is shipped source text); the rendered empty state is driven
in a real browser by the live QA pass.

Run: python3 netpulse/tests/test_tester_issue882.py
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FAILURES = []


def fail(msg):
    FAILURES.append(msg)


def main():
    src = (ROOT / "js/netinfo.js").read_text(encoding="utf-8", errors="replace")

    if "Quality tab probes" not in src:
        fail("netinfo.js empty state must point at the shipped Quality tab probes")
    for stale in ["later phases", "active probes"]:
        if re.search(re.escape(stale), src, re.IGNORECASE):
            fail("netinfo.js still carries stale phase language: " + stale)
    if "missing: Network Information API" not in src:
        fail("netinfo.js must keep the honest missing-API badge")
    if "online indicator" not in src.lower():
        fail("netinfo.js must keep the online-indicator fallback guidance")

    # The shipped copy must live in the missing-connection branch, not in a
    # dead path: locate renderConnectionPanel and its !conn empty state.
    at = src.find("function renderConnectionPanel")
    if at == -1:
        fail("netinfo.js lost renderConnectionPanel")
    else:
        body = src[at:]
        branch = body.find("if (!conn)")
        copy_at = body.find("Quality tab probes")
        if branch == -1:
            fail("netinfo.js lost the missing-connection empty state")
        elif copy_at == -1 or copy_at < branch:
            fail("quality-probe copy is not inside the missing-connection empty state")

    # No public-surface phase placeholder should survive anywhere in the
    # shipped Netpulse source tree.
    for path in sorted((ROOT / "js").glob("*.js")):
        text = path.read_text(encoding="utf-8", errors="replace")
        if re.search(r"later phases", text, re.IGNORECASE):
            fail("stale later-phases copy in js/" + path.name)

    if FAILURES:
        print("NETPULSE ISSUE 882 GATE: %d FAILING" % len(FAILURES))
        for f in FAILURES:
            print("FAIL " + f)
        return 1
    print("NETPULSE ISSUE 882 GATE: ALL PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
