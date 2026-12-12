#!/usr/bin/env python3
"""Random Lab controller.

One small, deterministic program that does everything the lab needs that is
not creative work: pick the next programme, assemble agent prompts, enforce
the scope gate, decide an experiment's outcome from measured evidence, and
append the result to the programme ledger.

No GitHub issues, pull requests or comments are ever created by the lab.
Memory lives in files on main:

    lab/programmes/<slug>/CHARTER.md     owner-owned goal, metric, budget
    lab/programmes/<slug>/results.jsonl  one JSON object per experiment
    lab/programmes/<slug>/LEDGER.md      the same history, human readable
    lab/programmes/<slug>/notes/         agent-maintained research notes

Subcommands (all paths are relative to the repository root):

    select   [--programme SLUG] [--now ISO]      -> key=value lines
    prompt   SLUG ROLE [--directive TEXT]        -> writes .lab/prompt-ROLE.md
    gate     SLUG --base SHA                     -> exit 1 on scope violation
    decide   SLUG --check-rc N [--bench-file F] [--verdict-file F] [--gate-rc N]
                                                 -> key=value lines
    record   SLUG --outcome O [...]              -> appends ledger + results
    status   [--json]                            -> lab overview (site data)
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import os
import re
import subprocess
import sys
from pathlib import Path

# ROOT is the working checkout (git operations, outputs, ledger writes).
# DATA is where charters, roles, results and harness scripts are READ from.
# In CI, DATA is a copy of the repository's lab/ taken before the agent runs,
# so an agent that edits charters, results or this file cannot change how its
# own work is judged.
ROOT = Path(os.environ.get("LAB_ROOT") or Path(__file__).resolve().parents[2])
DATA = Path(os.environ.get("LAB_DATA") or ROOT)
PROGRAMMES = DATA / "lab" / "programmes"
ROLES = DATA / "lab" / "roles"
OUT_PROGRAMMES = ROOT / "lab" / "programmes"
SCRATCH = ROOT / ".lab"

VALID_KINDS = {"research", "product"}
VALID_STATUS = {"active", "paused", "done"}
OUTCOMES = {
    "accepted",          # merged to main
    "regressed",         # measured metric got worse; code kept on attempt branch
    "rejected-check",    # programme check command failed
    "rejected-scope",    # touched files outside the programme's workdir
    "rejected-critic",   # critic found a blocking problem
    "no-change",         # the session produced no diff
    "error",             # the agent session crashed (not a provider limit)
}
MAX_NEW_FILE_BYTES = 2 * 1024 * 1024
HISTORY_IN_PROMPT = 8


# --------------------------------------------------------------------------
# charters


class CharterError(ValueError):
    pass


def parse_charter(path: Path) -> dict:
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()
    if not lines or lines[0].strip() != "---":
        raise CharterError(f"{path}: missing front matter")
    meta: dict = {}
    end = None
    for i, line in enumerate(lines[1:], start=1):
        if line.strip() == "---":
            end = i
            break
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        if ":" not in line:
            raise CharterError(f"{path}:{i + 1}: expected 'key: value'")
        key, value = line.split(":", 1)
        meta[key.strip()] = value.strip()
    if end is None:
        raise CharterError(f"{path}: unterminated front matter")
    meta["body"] = "\n".join(lines[end + 1:]).strip()
    meta["slug"] = path.parent.name

    for required in ("title", "kind", "status", "workdir", "check", "goal"):
        if not meta.get(required):
            raise CharterError(f"{path}: missing '{required}'")
    if meta["kind"] not in VALID_KINDS:
        raise CharterError(f"{path}: kind must be one of {sorted(VALID_KINDS)}")
    if meta["status"] not in VALID_STATUS:
        raise CharterError(f"{path}: status must be one of {sorted(VALID_STATUS)}")
    wd = meta["workdir"].strip("/")
    if not wd or wd.startswith(".") or ".." in wd.split("/") or wd.startswith("lab"):
        raise CharterError(f"{path}: workdir '{meta['workdir']}' is not allowed")
    meta["workdir"] = wd
    meta["sessions_per_day"] = int(meta.get("sessions_per_day", "1") or 1)
    direction = meta.get("direction", "")
    if meta.get("bench"):
        if direction not in ("lower", "higher"):
            raise CharterError(f"{path}: a bench needs direction: lower|higher")
        for num in ("baseline", "start"):
            if meta.get(num):
                meta[num] = float(meta[num])
    return meta


def load_programmes() -> list[dict]:
    out = []
    if not PROGRAMMES.is_dir():
        return out
    for charter in sorted(PROGRAMMES.glob("*/CHARTER.md")):
        out.append(parse_charter(charter))
    return out


def get_programme(slug: str) -> dict:
    path = PROGRAMMES / slug / "CHARTER.md"
    if not re.fullmatch(r"[a-z0-9][a-z0-9-]*", slug) or not path.is_file():
        raise SystemExit(f"unknown programme: {slug}")
    return parse_charter(path)


# --------------------------------------------------------------------------
# results


def load_results(slug: str) -> list[dict]:
    path = PROGRAMMES / slug / "results.jsonl"
    if not path.is_file():
        return []
    rows = []
    for n, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if line.strip():
            try:
                rows.append(json.loads(line))
            except json.JSONDecodeError as exc:
                raise SystemExit(f"{path}:{n}: corrupt results line: {exc}")
    return rows


def best_value(meta: dict, rows: list[dict]):
    """Best measured value so far: the charter's start value, improved by
    every accepted experiment that carried a measurement."""
    if not meta.get("bench"):
        return None
    lower = meta["direction"] == "lower"
    best = meta.get("start") if isinstance(meta.get("start"), float) else None
    for r in rows:
        v = r.get("metric")
        if r.get("outcome") == "accepted" and isinstance(v, (int, float)):
            if best is None or (v < best if lower else v > best):
                best = float(v)
    return best


def is_improvement(meta: dict, value: float, best) -> bool:
    if best is None:
        return True
    tol = float(meta.get("tolerance", 0) or 0)
    if meta["direction"] == "lower":
        return value <= best + tol
    return value >= best - tol


def now_utc(override: str | None = None) -> dt.datetime:
    if override:
        return dt.datetime.fromisoformat(override.replace("Z", "+00:00")).astimezone(dt.timezone.utc)
    return dt.datetime.now(dt.timezone.utc)


# --------------------------------------------------------------------------
# select


def cmd_select(args) -> int:
    now = now_utc(args.now)
    today = now.date().isoformat()
    if args.programme:
        meta = get_programme(args.programme)
        if meta["status"] == "done":
            print(f"reason=programme {meta['slug']} is done")
            print("slug=")
            return 0
        chosen = meta
    else:
        candidates = []
        for meta in load_programmes():
            if meta["status"] != "active":
                continue
            rows = load_results(meta["slug"])
            used = sum(1 for r in rows if str(r.get("date", "")).startswith(today))
            if used >= meta["sessions_per_day"]:
                continue
            last = max((r.get("date", "") for r in rows), default="")
            priority = int(meta.get("priority", "5") or 5)
            candidates.append((used, priority, last, meta["slug"], meta))
        if not candidates:
            print("reason=no active programme has budget left today")
            print("slug=")
            return 0
        # Spread sessions: fewest sessions today first, then priority, then
        # the programme that waited longest.
        candidates.sort(key=lambda c: (c[0], c[1], c[2], c[3]))
        chosen = candidates[0][4]
    print(f"slug={chosen['slug']}")
    print(f"kind={chosen['kind']}")
    print(f"workdir={chosen['workdir']}")
    print(f"has_bench={'true' if chosen.get('bench') else 'false'}")
    need_base = bool(chosen.get("bench")) and best_value(chosen, load_results(chosen["slug"])) is None
    print(f"need_base_bench={'true' if need_base else 'false'}")
    print(f"role={'researcher' if chosen['kind'] == 'research' else 'builder'}")
    print(f"check={chosen['check']}")
    print(f"bench={chosen.get('bench', '')}")
    print(f"reason=selected {chosen['slug']}")
    return 0


# --------------------------------------------------------------------------
# prompt


def history_block(slug: str, meta: dict) -> str:
    rows = load_results(slug)
    best = best_value(meta, rows)
    lines = []
    if meta.get("bench"):
        lines.append(f"- Metric: {meta.get('metric', 'value')} ({meta['direction']} is better)")
        if meta.get("baseline") is not None:
            lines.append(f"- Baseline to beat: {meta['baseline']} ({meta.get('baseline_name', 'baseline')})")
        lines.append(f"- Best accepted so far: {best if best is not None else 'not measured yet'}")
    if not rows:
        lines.append("- No experiments recorded yet. Start by reading the code and the notes.")
    else:
        lines.append(f"- Experiments so far: {len(rows)} (last {min(len(rows), HISTORY_IN_PROMPT)} below, newest last)")
        for r in rows[-HISTORY_IN_PROMPT:]:
            metric = f" metric={r['metric']}" if r.get("metric") is not None else ""
            lines.append(f"  - {r.get('date', '?')[:16]} {r.get('id', '?')} {r.get('outcome')}{metric}: "
                         f"{r.get('title', '')} | hypothesis: {r.get('hypothesis', '')}"
                         + (f" | critic: {r['critic']}" if r.get("critic") else ""))
    return "\n".join(lines)


WORKER_CONTRACT = """\
## Session contract (binding)

- Work ONLY inside `{workdir}/` and `lab/programmes/{slug}/notes/`. Any other
  edit makes the whole experiment fail the scope gate.
- Never edit `.github/`, `lab/` (outside your notes folder), `AGENTS.md`,
  `LAB.md`, `opencode.json`, or another programme.
- Do NOT run `git commit`, `git push`, `gh issue`, `gh pr` or post anything
  to GitHub. The harness commits accepted work itself.
- Run the programme check yourself before you finish: `{check}`
  It must pass, or the experiment is rejected.
{bench_line}
- Finish by writing `.lab/report.json` (create the folder if needed):

  {{"title": "short imperative summary, under 70 characters",
    "hypothesis": "what you expected and why, one or two sentences",
    "change": "what you changed",
    "expected": "the result you expect the harness to measure",
    "next": "the most promising next step for a future session"}}

- Also write `.lab/report.md` with the full write-up: method, observations,
  numbers you measured locally, and what you ruled out. Negative results are
  valuable: record them honestly.
- Keep `lab/programmes/{slug}/notes/` current: it is the only memory the next
  session gets besides the ledger summary above. Prefer updating existing
  notes to adding new files.
- One experiment per session. Small, measurable, reversible.
- If there is genuinely nothing worth doing, write report.json with title
  "No experiment" and explain why in report.md. That is a valid outcome.
"""

CRITIC_CONTRACT = """\
## Critic contract (binding)

You are reviewing one experiment. Read `.lab/review/diff.patch`,
`.lab/review/report.md`, `.lab/review/check.log` and `.lab/review/bench.json`
(if present). You may read any file in the repository and run read-only
commands (builds and tests are fine). Do not edit tracked files.

Write `.lab/verdict.json`:

  {"verdict": "accept" or "reject",
   "blocking": ["each blocking problem, one line each"],
   "notes": "one short paragraph for the ledger"}

Reject only for real problems: incorrect results, broken invariants, tests
weakened or deleted to pass, faked or hard-coded metrics, security problems,
fake or placeholder features presented as real, or changes the write-up
misrepresents. Style preferences are notes, not blocking.
"""


def cmd_prompt(args) -> int:
    meta = get_programme(args.slug)
    role = args.role
    role_file = ROLES / f"{role}.md"
    if not role_file.is_file():
        raise SystemExit(f"unknown role: {role}")
    parts = [role_file.read_text(encoding="utf-8").strip(), ""]
    parts.append(f"# Programme: {meta['title']} (`{meta['slug']}`, {meta['kind']})")
    parts.append(f"\n**Goal:** {meta['goal']}\n")
    if meta["body"]:
        parts.append(meta["body"])
    parts.append("\n## Where things stand\n")
    parts.append(history_block(args.slug, meta))
    notes = PROGRAMMES / args.slug / "notes"
    if notes.is_dir():
        files = sorted(p.relative_to(DATA).as_posix() for p in notes.rglob("*") if p.is_file())
        if files:
            parts.append("\nResearch notes (read them first): " + ", ".join(f"`{f}`" for f in files))
    if args.directive:
        parts.append("\n## Owner directive for this session (highest priority)\n")
        parts.append(args.directive.strip())
    parts.append("")
    if role == "critic":
        parts.append(CRITIC_CONTRACT)
    else:
        bench_line = (f"- The harness measures the metric itself with `{meta['bench']}`; you may run it "
                      "to check your idea, but your own numbers are never recorded as results."
                      if meta.get("bench") else "")
        parts.append(WORKER_CONTRACT.format(workdir=meta["workdir"], slug=meta["slug"],
                                            check=meta["check"], bench_line=bench_line))
    SCRATCH.mkdir(exist_ok=True)
    out = SCRATCH / f"prompt-{role}.md"
    out.write_text("\n".join(parts) + "\n", encoding="utf-8")
    print(out.relative_to(ROOT).as_posix())
    return 0


# --------------------------------------------------------------------------
# gate


def git(*cmd: str) -> str:
    safe = ["-c", "core.fsmonitor=false", "-c", "core.hooksPath=/dev/null", "-c", "core.quotePath=false"]
    return subprocess.run(["git", *safe, *cmd], cwd=ROOT, check=True, capture_output=True,
                          text=True).stdout


def changed_paths(base: str) -> list[str]:
    tracked = git("diff", "--name-only", "-z", base, "--").split("\0")
    untracked = git("ls-files", "--others", "--exclude-standard", "-z").split("\0")
    return sorted({p for p in tracked + untracked if p})


def scope_violations(meta: dict, paths: list[str]) -> list[str]:
    allowed = (meta["workdir"] + "/", f"lab/programmes/{meta['slug']}/notes/")
    problems = []
    for p in paths:
        if not p.startswith(allowed):
            problems.append(f"outside scope: {p}")
            continue
        full = ROOT / p
        if full.is_symlink():
            problems.append(f"symlink not allowed: {p}")
        elif full.is_file() and full.stat().st_size > MAX_NEW_FILE_BYTES:
            problems.append(f"file larger than {MAX_NEW_FILE_BYTES // 1024 // 1024} MB: {p}")
    return problems


def cmd_gate(args) -> int:
    meta = get_programme(args.slug)
    paths = changed_paths(args.base)
    problems = scope_violations(meta, paths)
    print(f"changed={len(paths)}")
    for p in problems:
        print(p, file=sys.stderr)
    return 1 if problems else 0


# --------------------------------------------------------------------------
# decide


def read_json(path: str | None):
    if not path:
        return None
    p = Path(path)
    if not p.is_file():
        return None
    try:
        return json.loads(p.read_text(encoding="utf-8"))
    except (json.JSONDecodeError, UnicodeDecodeError):
        return None


def cmd_decide(args) -> int:
    meta = get_programme(args.slug)
    rows = load_results(args.slug)
    best = best_value(meta, rows)
    bench = read_json(args.bench_file)
    verdict = read_json(args.verdict_file)
    base = read_json(args.base_bench_file)
    if best is None and isinstance(base, dict) and isinstance(base.get("value"), (int, float)):
        best = float(base["value"])  # first experiment: compare against main as measured now
    metric = None
    if isinstance(bench, dict) and isinstance(bench.get("value"), (int, float)):
        metric = float(bench["value"])

    if args.changed == 0:
        outcome = "no-change"
    elif args.gate_rc != 0:
        outcome = "rejected-scope"
    elif args.check_rc != 0:
        outcome = "rejected-check"
    elif meta.get("bench") and metric is None:
        outcome = "rejected-check"   # a bench that cannot measure is a failed check
    elif meta.get("bench") and not is_improvement(meta, metric, best):
        outcome = "regressed"
    elif not isinstance(verdict, dict) or verdict.get("verdict") not in ("accept", "reject"):
        outcome = "rejected-critic"  # no review, no merge
    elif verdict["verdict"] != "accept":
        outcome = "rejected-critic"
    else:
        outcome = "accepted"
    print(f"outcome={outcome}")
    print(f"metric={'' if metric is None else metric}")
    print(f"best_before={'' if best is None else best}")
    return 0


# --------------------------------------------------------------------------
# record


def clean(text, limit: int = 400) -> str:
    text = " ".join(str(text or "").split())
    text = text.replace("\u2014", "-")
    return text[:limit]


def cmd_record(args) -> int:
    meta = get_programme(args.slug)
    if args.outcome not in OUTCOMES:
        raise SystemExit(f"unknown outcome: {args.outcome}")
    rows = load_results(args.slug)
    report = read_json(args.report_file) or {}
    verdict = read_json(args.verdict_file) or {}
    metric = float(args.metric) if args.metric not in (None, "") else None
    best_before = best_value(meta, rows)
    if best_before is None and args.best_before not in (None, ""):
        best_before = float(args.best_before)
    when = now_utc(args.now)
    exp_id = f"e{len(rows) + 1:04d}"
    critic = clean(verdict.get("notes", ""), 300)
    blocking = [clean(b, 200) for b in verdict.get("blocking", []) if str(b).strip()][:5]
    row = {
        "id": exp_id,
        "date": when.isoformat(timespec="seconds").replace("+00:00", "Z"),
        "outcome": args.outcome,
        "title": clean(report.get("title") or "Untitled experiment", 120),
        "hypothesis": clean(report.get("hypothesis")),
        "change": clean(report.get("change")),
        "next": clean(report.get("next")),
        "metric": metric,
        "best_before": best_before,
        "critic": critic,
        "blocking": blocking,
        "commit": args.commit or "",
        "attempt_branch": args.attempt_branch or "",
        "run": args.run_url or "",
        "model": args.model or "",
    }
    pdir = OUT_PROGRAMMES / args.slug
    pdir.mkdir(parents=True, exist_ok=True)
    with (pdir / "results.jsonl").open("a", encoding="utf-8") as fh:
        fh.write(json.dumps(row, ensure_ascii=False) + "\n")

    ledger = pdir / "LEDGER.md"
    if not ledger.exists():
        ledger.write_text(f"# {meta['title']} ledger\n\nOne entry per experiment, newest last. "
                          "Written by the lab harness; do not edit by hand.\n", encoding="utf-8")
    lines = [f"\n## {exp_id} · {row['date'][:16].replace('T', ' ')} UTC · {args.outcome}",
             "", f"**{row['title']}**", ""]
    for label, key in (("Hypothesis", "hypothesis"), ("Change", "change"), ("Next", "next")):
        if row[key]:
            lines.append(f"- {label}: {row[key]}")
    if metric is not None:
        extra = f" (best before: {best_before})" if best_before is not None else ""
        lines.append(f"- Measured {meta.get('metric', 'metric')}: {metric}{extra}")
    if critic:
        lines.append(f"- Critic: {critic}")
    for b in blocking:
        lines.append(f"  - blocking: {b}")
    if row["commit"]:
        lines.append(f"- Commit: {row['commit']}")
    if row["attempt_branch"]:
        lines.append(f"- Attempt kept on branch `{row['attempt_branch']}`")
    if row["run"]:
        lines.append(f"- Run: {row['run']}")
    with ledger.open("a", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")
    print(f"id={exp_id}")
    return 0


# --------------------------------------------------------------------------
# status


def cmd_status(args) -> int:
    out = []
    for meta in load_programmes():
        rows = load_results(meta["slug"])
        accepted = [r for r in rows if r.get("outcome") == "accepted"]
        out.append({
            "slug": meta["slug"],
            "title": meta["title"],
            "kind": meta["kind"],
            "status": meta["status"],
            "goal": meta["goal"],
            "workdir": meta["workdir"],
            "metric": meta.get("metric", ""),
            "direction": meta.get("direction", ""),
            "baseline": meta.get("baseline"),
            "baseline_name": meta.get("baseline_name", ""),
            "start": meta.get("start"),
            "best": best_value(meta, rows),
            "experiments": len(rows),
            "accepted": len(accepted),
            "last": rows[-1] if rows else None,
            "recent": rows[-6:][::-1],
            "series": [{"date": r["date"], "metric": r["metric"]} for r in rows
                       if r.get("outcome") == "accepted" and r.get("metric") is not None],
            "site": meta.get("site", ""),
        })
    if args.json:
        print(json.dumps({"programmes": out}, indent=2, ensure_ascii=False))
    else:
        for p in out:
            best = f" best={p['best']}" if p["best"] is not None else ""
            print(f"{p['slug']:<14} {p['status']:<7} {p['kind']:<9} "
                  f"experiments={p['experiments']} accepted={p['accepted']}{best}")
    return 0


# --------------------------------------------------------------------------


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("select")
    s.add_argument("--programme", default="")
    s.add_argument("--now")
    s.set_defaults(fn=cmd_select)

    s = sub.add_parser("prompt")
    s.add_argument("slug")
    s.add_argument("role", choices=["researcher", "builder", "critic"])
    s.add_argument("--directive", default="")
    s.set_defaults(fn=cmd_prompt)

    s = sub.add_parser("gate")
    s.add_argument("slug")
    s.add_argument("--base", required=True)
    s.set_defaults(fn=cmd_gate)

    s = sub.add_parser("decide")
    s.add_argument("slug")
    s.add_argument("--changed", type=int, required=True)
    s.add_argument("--gate-rc", type=int, required=True)
    s.add_argument("--check-rc", type=int, required=True)
    s.add_argument("--bench-file")
    s.add_argument("--verdict-file")
    s.add_argument("--base-bench-file", help="bench of main, used when no best is known yet")
    s.set_defaults(fn=cmd_decide)

    s = sub.add_parser("record")
    s.add_argument("slug")
    s.add_argument("--outcome", required=True)
    s.add_argument("--report-file", default=".lab/report.json")
    s.add_argument("--verdict-file", default=".lab/verdict.json")
    s.add_argument("--metric")
    s.add_argument("--commit")
    s.add_argument("--attempt-branch")
    s.add_argument("--run-url")
    s.add_argument("--model")
    s.add_argument("--best-before")
    s.add_argument("--now")
    s.set_defaults(fn=cmd_record)

    s = sub.add_parser("status")
    s.add_argument("--json", action="store_true")
    s.set_defaults(fn=cmd_status)

    args = ap.parse_args(argv)
    try:
        return args.fn(args)
    except CharterError as exc:
        print(f"charter error: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
