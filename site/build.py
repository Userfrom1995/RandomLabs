#!/usr/bin/env python3
"""Build the Random Lab website into _site/.

The landing page is generated from the lab's own data (charters and
results.jsonl via lab/bin/lab.py), so it is always current after every
experiment. Project folders are copied through unchanged.

Usage: python3 site/build.py [--out _site] [--no-copy]
"""

from __future__ import annotations

import argparse
import datetime as dt
import html
import json
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REPO_URL = "https://github.com/Userfrom1995/RandomLabs"
SCHEDULE = "03:17, 11:17 and 19:17 UTC"
COPY_DIRS = ["research", "archive"]

OUTCOME_LABEL = {
    "accepted": ("Accepted", "good", "✓"),
    "regressed": ("Regressed", "serious", "↘"),
    "rejected-check": ("Check failed", "critical", "✕"),
    "rejected-scope": ("Out of scope", "critical", "✕"),
    "rejected-critic": ("Critic rejected", "warning", "!"),
    "no-change": ("No change", "neutral", "–"),
    "error": ("Session error", "critical", "✕"),
}


def e(text) -> str:
    return html.escape(str(text if text is not None else ""), quote=True)


def lab_status() -> dict:
    out = subprocess.run([sys.executable, "-I", str(ROOT / "lab" / "bin" / "lab.py"), "status", "--json"],
                         check=True, capture_output=True, text=True, cwd=ROOT).stdout
    return json.loads(out)


def fmt_num(v) -> str:
    if v is None:
        return "-"
    return f"{v:.4f}".rstrip("0").rstrip(".") if isinstance(v, float) else str(v)


def fmt_date(iso: str) -> str:
    try:
        d = dt.datetime.fromisoformat(iso.replace("Z", "+00:00"))
    except (ValueError, AttributeError):
        return e(iso)
    return d.strftime("%d %b %Y, %H:%M UTC").lstrip("0")


def chip(outcome: str) -> str:
    label, tone, icon = OUTCOME_LABEL.get(outcome, (outcome, "neutral", "•"))
    return f'<span class="chip chip-{tone}"><span aria-hidden="true">{icon}</span> {e(label)}</span>'


# ---------------------------------------------------------------- charts


def sparkline(p: dict) -> str:
    """Single-series trend of the best accepted value, with the baseline as a
    labelled reference line. No legend (one series); every point has a
    tooltip; the values are also in the experiments table."""
    series = [s for s in p["series"] if isinstance(s.get("metric"), (int, float))]
    start = p.get("start") if isinstance(p.get("start"), (int, float)) else None
    base = p.get("baseline") if isinstance(p.get("baseline"), (int, float)) else None
    pts = ([{"date": "start", "metric": start}] if start is not None else []) + series
    if len(pts) < 2:
        return ('<p class="chart-empty">The trend appears after the first accepted experiments. '
                'Every number here is measured by the harness, not reported by an agent.</p>')
    w, h, pad_l, pad_r, pad_t, pad_b = 320, 96, 8, 96, 10, 12
    vals = [x["metric"] for x in pts] + ([base] if base is not None else [])
    lo, hi = min(vals), max(vals)
    span = (hi - lo) or 1.0
    lo, hi = lo - span * 0.08, hi + span * 0.08

    def X(i):
        return pad_l + (w - pad_l - pad_r) * (i / (len(pts) - 1))

    def Y(v):
        return pad_t + (h - pad_t - pad_b) * (1 - (v - lo) / (hi - lo))

    path = " ".join(f"{'M' if i == 0 else 'L'}{X(i):.1f},{Y(x['metric']):.1f}" for i, x in enumerate(pts))
    parts = [f'<svg class="spark" viewBox="0 0 {w} {h}" role="img" '
             f'aria-label="{e(p["title"])} {e(p["metric"])} over accepted experiments, from '
             f'{fmt_num(pts[0]["metric"])} to {fmt_num(pts[-1]["metric"])}">']
    if base is not None:
        y = Y(base)
        parts.append(f'<line class="ref" x1="{pad_l}" x2="{w - pad_r}" y1="{y:.1f}" y2="{y:.1f}"/>')
        parts.append(f'<text class="ref-label" x="{w - pad_r + 6}" y="{y + 4:.1f}">target {fmt_num(base)}</text>')
    parts.append(f'<path class="line" d="{path}"/>')
    for i, x in enumerate(pts):
        when = "starting value" if x["date"] == "start" else fmt_date(x["date"])
        last = " last" if i == len(pts) - 1 else ""
        parts.append(f'<g class="pt{last}"><circle class="hit" cx="{X(i):.1f}" cy="{Y(x["metric"]):.1f}" r="10"/>'
                     f'<circle class="dot" cx="{X(i):.1f}" cy="{Y(x["metric"]):.1f}" r="4"/>'
                     f'<title>{fmt_num(x["metric"])} ({e(when)})</title></g>')
    lx, ly = X(len(pts) - 1), Y(pts[-1]["metric"])
    parts.append(f'<text class="end-label" x="{lx + 8:.1f}" y="{ly + 4:.1f}">{fmt_num(pts[-1]["metric"])}</text>')
    parts.append("</svg>")
    return "".join(parts)


# ---------------------------------------------------------------- sections


def programme_card(p: dict) -> str:
    status = {"active": "Running", "paused": "Paused", "done": "Complete"}[p["status"]]
    code_href = f"{p['site'] or p['workdir'] + '/'}"
    ledger = f"{REPO_URL}/blob/main/lab/programmes/{p['slug']}/LEDGER.md"
    head = (f'<div class="card-head"><span class="kind">{e(p["kind"].capitalize())}</span>'
            f'<span class="status status-{e(p["status"])}">{status}</span></div>'
            f'<h3>{e(p["title"])}</h3><p class="goal">{e(p["goal"])}</p>')
    body = ""
    if p["metric"]:
        best = p["best"]
        if best is not None and p["baseline"] is not None:
            gap = (best - p["baseline"]) / p["baseline"] * 100
            ahead = gap <= 0 if p["direction"] == "lower" else gap >= 0
            gap_txt = ("Beats the target" if ahead else f"{abs(gap):.1f}% from the target")
        else:
            gap_txt = "Not measured yet"
        body = (f'<div class="tile"><div class="tile-label">{e(p["metric"])} · {e(p["direction"])} is better</div>'
                f'<div class="tile-value">{fmt_num(best) if best is not None else "Pending"}</div>'
                f'<div class="tile-delta">{e(gap_txt)} · target {fmt_num(p["baseline"])} '
                f'({e(p["baseline_name"])})</div></div>{sparkline(p)}')
    last = p["last"]
    last_html = (f'<p class="last">Latest: {chip(last["outcome"])} {e(last.get("title", ""))}</p>'
                 if last else '<p class="last">No experiments yet.</p>')
    counts = f'{p["experiments"]} experiments · {p["accepted"]} accepted'
    links = (f'<p class="links"><a href="{e(code_href)}">Project page</a>'
             f'<a href="{e(ledger)}">Ledger</a><span class="muted">{counts}</span></p>')
    return f'<article class="card programme">{head}{body}{last_html}{links}</article>'


def experiments_table(programmes: list[dict]) -> str:
    rows = []
    for p in programmes:
        for r in p["recent"]:
            rows.append((r.get("date", ""), p, r))
    rows.sort(key=lambda x: x[0], reverse=True)
    if not rows:
        return (f'<p class="empty">No experiments recorded yet. The lab runs at {SCHEDULE}; '
                'the first results will appear here automatically.</p>')
    out = ['<div class="table-wrap"><table><thead><tr><th>When</th><th>Programme</th>'
           '<th>Experiment</th><th>Outcome</th><th class="num">Measured</th></tr></thead><tbody>']
    for date, p, r in rows[:12]:
        hyp = f'<div class="muted small">{e(r.get("hypothesis", ""))}</div>' if r.get("hypothesis") else ""
        out.append(f'<tr><td class="nowrap">{fmt_date(date)}</td><td>{e(p["title"])}</td>'
                   f'<td>{e(r.get("title", ""))}{hyp}</td><td>{chip(r.get("outcome", ""))}</td>'
                   f'<td class="num">{fmt_num(r.get("metric"))}</td></tr>')
    out.append("</tbody></table></div>")
    return "".join(out)


def projects_grid(projects: list[dict]) -> str:
    cards = []
    for pr in projects:
        if not (ROOT / pr["path"] / "index.html").is_file():
            continue
        tags = "".join(f'<li>{e(t)}</li>' for t in pr["tags"])
        cards.append(f'<a class="card project" href="{e(pr["path"])}/"><h3>{e(pr["name"])}</h3>'
                     f'<p>{e(pr["blurb"])}</p><ul class="tags">{tags}</ul>'
                     f'<span class="cta">{e(pr["action"])} <span aria-hidden="true">→</span></span></a>')
    return f'<div class="grid">{"".join(cards)}</div>'


def archive_list() -> str:
    items = []
    for d in sorted((ROOT / "archive").iterdir()):
        if not d.is_dir() or d.name == "lab-v1":
            continue
        href = f"archive/{d.name}/" if (d / "index.html").is_file() else f"{REPO_URL}/tree/main/archive/{d.name}"
        items.append(f'<li><a href="{e(href)}">{e(d.name.capitalize())}</a></li>')
    return f'<ul class="archive">{"".join(items)}</ul>'


def page(status: dict, projects: list[dict]) -> str:
    progs = status["programmes"]
    order = {"active": 0, "paused": 1, "done": 2}
    progs_sorted = sorted(progs, key=lambda p: (order[p["status"]], p["title"]))
    active = sum(1 for p in progs if p["status"] == "active")
    total = sum(p["experiments"] for p in progs)
    accepted = sum(p["accepted"] for p in progs)
    built = dt.datetime.now(dt.timezone.utc).strftime("%d %b %Y, %H:%M UTC").lstrip("0")
    css = (Path(__file__).parent / "style.css").read_text()
    return f"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Random Lab</title>
<meta name="description" content="An autonomous research lab: measured experiments, a public ledger, and the projects it builds.">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Crect width='32' height='32' rx='8' fill='%23257de0'/%3E%3Cpath d='M9 22V10h7a4 4 0 0 1 0 8h-7m7 0 5 4' stroke='white' stroke-width='2.6' fill='none' stroke-linecap='round' stroke-linejoin='round'/%3E%3C/svg%3E">
<style>{css}</style>
</head>
<body>
<a class="skip" href="#programmes">Skip to content</a>
<header class="top">
  <div class="wrap nav">
    <a class="brand" href="./"><span class="logo" aria-hidden="true">R</span> Random Lab</a>
    <nav aria-label="Sections">
      <a href="#programmes">Programmes</a><a href="#experiments">Experiments</a>
      <a href="#projects">Projects</a><a href="#archive">Archive</a>
      <a href="{REPO_URL}/blob/main/LAB.md">How it works</a>
    </nav>
  </div>
</header>
<main>
  <section class="hero wrap">
    <h1>An autonomous lab that measures<br>everything it claims.</h1>
    <p class="lede">Agents run one small experiment at a time on a few long-running programmes.
    The harness checks and benchmarks every change itself, an independent critic reviews it,
    and every result, positive or negative, goes into a public ledger.</p>
    <dl class="stats">
      <div><dt>Active programmes</dt><dd>{active}</dd></div>
      <div><dt>Experiments run</dt><dd>{total}</dd></div>
      <div><dt>Accepted</dt><dd>{accepted}</dd></div>
    </dl>
  </section>

  <section id="programmes" class="wrap section">
    <div class="section-head"><h2>Programmes</h2>
    <p class="muted">Each programme has a goal, a correctness check, and for research a number the harness measures on every change.</p></div>
    <div class="grid programmes">{"".join(programme_card(p) for p in progs_sorted)}</div>
  </section>

  <section id="experiments" class="wrap section">
    <div class="section-head"><h2>Latest experiments</h2>
    <p class="muted">The lab runs at {SCHEDULE}. Rejected work is kept on an attempt branch, never thrown away.</p></div>
    {experiments_table(progs)}
  </section>

  <section id="projects" class="wrap section">
    <div class="section-head"><h2>Projects</h2>
    <p class="muted">Things the lab has built. Each one runs or is documented right here.</p></div>
    {projects_grid(projects)}
  </section>

  <section id="archive" class="wrap section">
    <div class="section-head"><h2>Archive</h2>
    <p class="muted">Earlier projects, frozen as they were. <a href="{REPO_URL}/blob/main/archive/README.md">Catalogue</a></p></div>
    {archive_list()}
  </section>
</main>
<footer class="wrap foot">
  <p>Built {built} from <a href="{REPO_URL}">Userfrom1995/RandomLabs</a>. Powered by <a href="https://opencode.ai">opencode</a>. MIT licensed.</p>
</footer>
</body>
</html>
"""


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "_site"))
    ap.add_argument("--no-copy", action="store_true", help="only write the landing page and lab.json")
    args = ap.parse_args()
    out = Path(args.out)
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    status = lab_status()
    projects = json.loads((Path(__file__).parent / "projects.json").read_text())
    (out / "index.html").write_text(page(status, projects), encoding="utf-8")
    (out / "lab.json").write_text(json.dumps(status, indent=2), encoding="utf-8")
    (out / ".nojekyll").write_text("")
    if not args.no_copy:
        patterns = shutil.ignore_patterns(".git", "target", "build", "node_modules", "__pycache__", "*.pyc")

        def ignore(directory, names):
            # Symlinks are never published: one could point outside the repository.
            skipped = set(patterns(directory, names))
            skipped.update(n for n in names if (Path(directory) / n).is_symlink())
            return skipped

        for pr in projects:
            if (ROOT / pr["path"]).is_dir():
                shutil.copytree(ROOT / pr["path"], out / pr["path"], ignore=ignore, symlinks=False,
                                ignore_dangling_symlinks=True)
        for d in COPY_DIRS:
            shutil.copytree(ROOT / d, out / d, ignore=ignore, symlinks=False, ignore_dangling_symlinks=True)
    print(f"site written to {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
