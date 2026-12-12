"""Unit tests for lab/bin/lab.py and lab/bin/run-agent.sh.

Run: python3 -m unittest discover -s lab/tests
"""

import json
import os
import subprocess
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
LAB_PY = HERE.parent / "bin" / "lab.py"
RUN_AGENT = HERE.parent / "bin" / "run-agent.sh"
REAL_ROLES = HERE.parent / "roles"

CHARTER = """---
title: {title}
kind: {kind}
status: {status}
priority: {priority}
goal: Make the number go down.
workdir: work/{slug}
check: true
{bench}sessions_per_day: {spd}
---

Body text.
"""


def make_repo(tmp: Path, programmes: dict) -> Path:
    root = tmp / "repo"
    (root / "lab" / "roles").mkdir(parents=True)
    for role in REAL_ROLES.glob("*.md"):
        (root / "lab" / "roles" / role.name).write_text(role.read_text())
    for slug, opts in programmes.items():
        pdir = root / "lab" / "programmes" / slug
        (pdir / "notes").mkdir(parents=True)
        bench = ""
        if opts.get("bench"):
            bench = "bench: true\nmetric: bpp\ndirection: lower\nbaseline: 2.0\n"
            if opts.get("start") is not None:
                bench += f"start: {opts['start']}\n"
        (pdir / "CHARTER.md").write_text(CHARTER.format(
            title=slug.title(), kind=opts.get("kind", "research"), status=opts.get("status", "active"),
            priority=opts.get("priority", 5), slug=slug, bench=bench, spd=opts.get("spd", 1)))
        (root / "work" / slug).mkdir(parents=True)
        (root / "work" / slug / "code.txt").write_text("v1\n")
        if opts.get("results"):
            (pdir / "results.jsonl").write_text("".join(json.dumps(r) + "\n" for r in opts["results"]))
    subprocess.run(["git", "init", "-q", "-b", "main", str(root)], check=True)
    subprocess.run(["git", "-C", str(root), "add", "-A"], check=True)
    subprocess.run(["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@t",
                    "commit", "-qm", "init"], check=True)
    return root


def lab(root: Path, *args, data: Path | None = None, check=True):
    env = dict(os.environ, LAB_ROOT=str(root), LAB_DATA=str(data or root))
    p = subprocess.run([sys.executable, "-I", str(LAB_PY), *args], cwd=root, env=env,
                       capture_output=True, text=True)
    if check and p.returncode != 0:
        raise AssertionError(f"lab {args} failed: {p.stderr}")
    return p


def kv(text: str) -> dict:
    return dict(line.split("=", 1) for line in text.splitlines() if "=" in line)


class SelectTests(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())

    def test_spreads_sessions_across_programmes(self):
        root = make_repo(self.tmp, {
            "alpha": {"priority": 1, "spd": 2,
                      "results": [{"date": "2026-12-12T03:17:00Z", "outcome": "accepted"}]},
            "beta": {"priority": 2},
        })
        out = kv(lab(root, "select", "--now", "2026-12-12T11:17:00Z").stdout)
        self.assertEqual(out["slug"], "beta", "a programme with no session today goes first")

    def test_priority_breaks_ties(self):
        root = make_repo(self.tmp, {"alpha": {"priority": 2}, "beta": {"priority": 1}})
        self.assertEqual(kv(lab(root, "select").stdout)["slug"], "beta")

    def test_budget_and_status(self):
        root = make_repo(self.tmp, {
            "alpha": {"results": [{"date": "2026-12-12T03:17:00Z", "outcome": "rejected-check"}]},
            "beta": {"status": "paused"},
        })
        out = kv(lab(root, "select", "--now", "2026-12-12T15:00:00Z").stdout)
        self.assertEqual(out["slug"], "")
        out = kv(lab(root, "select", "--now", "2026-12-13T03:17:00Z").stdout)
        self.assertEqual(out["slug"], "alpha", "budget resets the next UTC day")

    def test_owner_dispatch_overrides_budget_and_pause(self):
        root = make_repo(self.tmp, {"beta": {"status": "paused"}})
        self.assertEqual(kv(lab(root, "select", "--programme", "beta").stdout)["slug"], "beta")
        self.assertNotEqual(lab(root, "select", "--programme", "../x", check=False).returncode, 0)

    def test_need_base_bench(self):
        root = make_repo(self.tmp, {"a": {"bench": True}, "b": {"bench": True, "start": 3.0}})
        self.assertEqual(kv(lab(root, "select", "--programme", "a").stdout)["need_base_bench"], "true")
        self.assertEqual(kv(lab(root, "select", "--programme", "b").stdout)["need_base_bench"], "false")

    def test_bad_charter_is_an_error(self):
        root = make_repo(self.tmp, {"a": {}})
        charter = root / "lab/programmes/a/CHARTER.md"
        charter.write_text(charter.read_text().replace("workdir: work/a", "workdir: ."))
        self.assertEqual(lab(root, "select", check=False).returncode, 2)


class GateTests(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.root = make_repo(self.tmp, {"a": {}, "b": {}})
        self.base = subprocess.run(["git", "-C", str(self.root), "rev-parse", "HEAD"],
                                   capture_output=True, text=True, check=True).stdout.strip()

    def gate(self):
        return lab(self.root, "gate", "a", "--base", self.base, check=False)

    def test_in_scope_changes_pass(self):
        (self.root / "work/a/code.txt").write_text("v2\n")
        (self.root / "work/a/new.txt").write_text("new\n")
        (self.root / "lab/programmes/a/notes/n.md").write_text("note\n")
        self.assertEqual(self.gate().returncode, 0)

    def test_out_of_scope_changes_fail(self):
        trusted = self.tmp / "trusted"
        subprocess.run(["cp", "-a", str(self.root), str(trusted)], check=True)
        for path in ("work/b/code.txt", "lab/programmes/a/CHARTER.md", "lab/programmes/a/results.jsonl",
                     "lab/bin/x.py", ".github/workflows/x.yml", "README.md"):
            with self.subTest(path=path):
                f = self.root / path
                f.parent.mkdir(parents=True, exist_ok=True)
                original = f.read_text() if f.exists() else None
                f.write_text("tampered\n")
                try:
                    p = lab(self.root, "gate", "a", "--base", self.base, data=trusted, check=False)
                    self.assertEqual(p.returncode, 1)
                    self.assertIn(path, p.stderr)
                finally:
                    if original is None:
                        f.unlink()
                    else:
                        f.write_text(original)

    def test_deleting_out_of_scope_fails(self):
        (self.root / "work/b/code.txt").unlink()
        self.assertEqual(self.gate().returncode, 1)

    def test_committed_out_of_scope_change_fails(self):
        (self.root / "README.md").write_text("x\n")
        subprocess.run(["git", "-C", str(self.root), "add", "-A"], check=True)
        subprocess.run(["git", "-C", str(self.root), "-c", "user.name=t", "-c", "user.email=t@t",
                        "commit", "-qm", "sneaky"], check=True)
        self.assertEqual(self.gate().returncode, 1)

    def test_large_files_and_symlinks_fail(self):
        (self.root / "work/a/big.bin").write_bytes(b"0" * (2 * 1024 * 1024 + 1))
        self.assertEqual(self.gate().returncode, 1)
        (self.root / "work/a/big.bin").unlink()
        (self.root / "work/a/link").symlink_to("/etc/passwd")
        self.assertEqual(self.gate().returncode, 1)

    def test_trusted_charter_wins_over_tampered_one(self):
        trusted = self.tmp / "trusted"
        subprocess.run(["cp", "-a", str(self.root), str(trusted)], check=True)
        charter = self.root / "lab/programmes/a/CHARTER.md"
        charter.write_text(charter.read_text().replace("workdir: work/a", "workdir: work"))
        (self.root / "work/b/code.txt").write_text("v2\n")
        p = lab(self.root, "gate", "a", "--base", self.base, data=trusted, check=False)
        self.assertEqual(p.returncode, 1)


class DecideRecordTests(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())

    def write(self, name, obj):
        p = self.tmp / name
        p.write_text(json.dumps(obj) if not isinstance(obj, str) else obj)
        return str(p)

    def decide(self, root, slug="a", changed=1, gate=0, check=0, bench=None, verdict=None, base=None):
        args = ["decide", slug, "--changed", str(changed), "--gate-rc", str(gate), "--check-rc", str(check)]
        if bench is not None:
            args += ["--bench-file", self.write("bench.json", bench)]
        if verdict is not None:
            args += ["--verdict-file", self.write("verdict.json", verdict)]
        if base is not None:
            args += ["--base-bench-file", self.write("base.json", base)]
        return kv(lab(root, *args).stdout)

    def test_outcome_ladder(self):
        root = make_repo(self.tmp, {"a": {"bench": True, "start": 3.0}})
        ok = {"verdict": "accept", "notes": "fine"}
        self.assertEqual(self.decide(root, changed=0)["outcome"], "no-change")
        self.assertEqual(self.decide(root, gate=1, verdict=ok)["outcome"], "rejected-scope")
        self.assertEqual(self.decide(root, check=1, verdict=ok)["outcome"], "rejected-check")
        self.assertEqual(self.decide(root, bench="garbage", verdict=ok)["outcome"], "rejected-check")
        self.assertEqual(self.decide(root, bench={"value": 3.1}, verdict=ok)["outcome"], "regressed")
        self.assertEqual(self.decide(root, bench={"value": 2.9})["outcome"], "rejected-critic")
        self.assertEqual(self.decide(root, bench={"value": 2.9}, verdict={"verdict": "reject"})["outcome"],
                         "rejected-critic")
        d = self.decide(root, bench={"value": 2.9}, verdict=ok)
        self.assertEqual((d["outcome"], d["metric"], d["best_before"]), ("accepted", "2.9", "3.0"))

    def test_first_experiment_compares_against_measured_main(self):
        root = make_repo(self.tmp, {"a": {"bench": True}})
        ok = {"verdict": "accept"}
        self.assertEqual(self.decide(root, bench={"value": 3.1}, verdict=ok, base={"value": 3.0})["outcome"],
                         "regressed")
        self.assertEqual(self.decide(root, bench={"value": 2.95}, verdict=ok, base={"value": 3.0})["outcome"],
                         "accepted")

    def test_product_without_bench_needs_critic(self):
        root = make_repo(self.tmp, {"a": {"kind": "product"}})
        self.assertEqual(self.decide(root)["outcome"], "rejected-critic")
        self.assertEqual(self.decide(root, verdict={"verdict": "accept"})["outcome"], "accepted")

    def test_record_writes_ledger_and_tracks_best(self):
        root = make_repo(self.tmp, {"a": {"bench": True, "start": 3.0}})
        report = self.write("report.json", {"title": "Try \u2014 mixing", "hypothesis": "h", "next": "n"})
        verdict = self.write("v.json", {"verdict": "accept", "notes": "solid", "blocking": []})
        lab(root, "record", "a", "--outcome", "accepted", "--report-file", report, "--verdict-file", verdict,
            "--metric", "2.9", "--commit", "abc123", "--now", "2026-12-12T03:17:00Z")
        lab(root, "record", "a", "--outcome", "regressed", "--report-file", report,
            "--verdict-file", "/nonexistent", "--metric", "2.95", "--attempt-branch", "lab/attempts/a/x")
        rows = [json.loads(l) for l in (root / "lab/programmes/a/results.jsonl").read_text().splitlines()]
        self.assertEqual([r["id"] for r in rows], ["e0001", "e0002"])
        self.assertEqual(rows[1]["best_before"], 2.9)
        self.assertNotIn("\u2014", rows[0]["title"])
        ledger = (root / "lab/programmes/a/LEDGER.md").read_text()
        self.assertIn("e0001", ledger)
        self.assertIn("lab/attempts/a/x", ledger)
        status = json.loads(lab(root, "status", "--json").stdout)["programmes"][0]
        self.assertEqual((status["best"], status["experiments"], status["accepted"]), (2.9, 2, 1))
        self.assertNotEqual(lab(root, "record", "a", "--outcome", "bogus", check=False).returncode, 0)


class PromptTests(unittest.TestCase):
    def test_prompt_has_contract_history_and_directive(self):
        tmp = Path(tempfile.mkdtemp())
        root = make_repo(tmp, {"a": {"bench": True, "start": 3.0, "results": [
            {"id": "e0001", "date": "2026-12-11T03:17:00Z", "outcome": "regressed", "title": "Tried X",
             "hypothesis": "X helps", "metric": 3.2}]}})
        (root / "lab/programmes/a/notes/README.md").write_text("notes\n")
        path = lab(root, "prompt", "a", "researcher", "--directive", "Focus on Y").stdout.strip()
        text = (root / path).read_text()
        for needle in ("Role: Researcher", "Make the number go down.", "Tried X", "Focus on Y",
                       "Work ONLY inside `work/a/`", ".lab/report.json", "lab/programmes/a/notes/README.md",
                       "Baseline to beat: 2.0"):
            self.assertIn(needle, text)
        critic = (root / lab(root, "prompt", "a", "critic").stdout.strip()).read_text()
        self.assertIn(".lab/verdict.json", critic)
        self.assertNotIn("Work ONLY inside", critic)


class RunAgentTests(unittest.TestCase):
    """run-agent.sh against a fake opencode executable."""

    def run_agent(self, script: str, models=("m/one", "m/two")):
        tmp = Path(tempfile.mkdtemp())
        fake = tmp / "opencode"
        fake.write_text("#!/usr/bin/env bash\n" + textwrap.dedent(script))
        fake.chmod(0o755)
        (tmp / "models.txt").write_text("# ladder\n" + "\n".join(models) + "\n")
        (tmp / "prompt.md").write_text("brief\n")
        out = tmp / "out.json"
        env = dict(os.environ, OPENCODE_BIN=str(fake), LAB_MODELS_FILE=str(tmp / "models.txt"),
                   SESSION_MINUTES="1", OUT=str(out), CALLS=str(tmp / "calls"))
        p = subprocess.run(["bash", str(RUN_AGENT), str(tmp / "prompt.md"), str(out), str(tmp / "log")],
                           env=env, capture_output=True, text=True, timeout=120)
        calls = (tmp / "calls").read_text().split() if (tmp / "calls").exists() else []
        return p.returncode, calls, out

    def test_success(self):
        rc, calls, out = self.run_agent('echo "$3" >> "$CALLS"; echo "{}" > "$OUT"')
        self.assertEqual((rc, calls), (0, ["m/one"]))
        self.assertEqual(Path(str(out) + ".model").read_text().strip(), "m/one")

    def test_output_counts_even_if_cli_fails(self):
        rc, _, _ = self.run_agent('echo "{}" > "$OUT"; exit 3')
        self.assertEqual(rc, 0)

    def test_provider_limit_falls_through_then_succeeds(self):
        rc, calls, _ = self.run_agent('''
            echo "$3" >> "$CALLS"
            if [ "$3" = m/one ]; then echo "AI_APICallError: Free usage limit reached."; exit 1; fi
            echo "{}" > "$OUT"''')
        self.assertEqual((rc, calls), (0, ["m/one", "m/two"]))

    def test_all_providers_unavailable_is_skip(self):
        rc, calls, _ = self.run_agent('echo "$3" >> "$CALLS"; echo "Error: Model not found: $3"; exit 1')
        self.assertEqual((rc, calls), (75, ["m/one", "m/two"]))

    def test_real_failure_does_not_burn_other_models(self):
        rc, calls, _ = self.run_agent('echo "$3" >> "$CALLS"; echo "TypeError: boom"; exit 1')
        self.assertEqual((rc, calls), (1, ["m/one"]))

    def test_exit_zero_without_output_is_failure(self):
        rc, _, _ = self.run_agent('echo done')
        self.assertEqual(rc, 1)


if __name__ == "__main__":
    unittest.main()
