#!/usr/bin/env python3
"""End-to-end simulation of .github/workflows/lab.yml.

Runs the workflow's real `run:` blocks, in order, with GitHub's default
shell, against a throwaway repository whose "origin" is a local bare repo.
`opencode` and `gh` are replaced by small mocks; each scenario scripts what
the mock agent does. Checks what lands on origin/main and on attempt
branches.

Run: python3 lab/tests/simulate_cycle.py      (exit 0 = all scenarios pass)
"""

from __future__ import annotations

import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import yaml

REPO = Path(__file__).resolve().parents[2]
WORKFLOW = REPO / ".github" / "workflows" / "lab.yml"

CHARTER = """---
title: Toy
kind: research
status: active
priority: 1
goal: Make the toy number lower.
workdir: work/toy
check: bash lab/programmes/toy/check.sh
bench: bash lab/programmes/toy/bench.sh
metric: toy units
direction: lower
baseline: 1
start: 10
sessions_per_day: 1
---
"""

MOCK_OPENCODE = r"""#!/usr/bin/env bash
# args: run --model MODEL MESSAGE
prompt=$(echo "$4" | grep -o '\.lab/prompt-[a-z]*\.md')
echo "$prompt" >> "$SIM_DIR/opencode-calls"
case "$prompt" in *critic*) role=critic ;; *) role=worker ;; esac
bash "$SIM_DIR/agent-$role.sh"
"""

MOCK_GH = r"""#!/usr/bin/env bash
echo "gh $*" >> "$SIM_DIR/gh-calls"
"""


def sh(cmd, cwd=None, env=None, check=True):
    return subprocess.run(cmd, cwd=cwd, env=env, check=check, shell=isinstance(cmd, str),
                          capture_output=True, text=True)


class Sim:
    def __init__(self, name: str, worker: str, critic: str = "", dispatch: dict | None = None,
                 results: list | None = None, charter: str = CHARTER):
        self.charter = charter
        self.name = name
        self.dir = Path(tempfile.mkdtemp(prefix=f"labsim-{name}-"))
        self.origin = self.dir / "origin.git"
        self.ws = self.dir / "ws"
        self.temp = self.dir / "runner-temp"
        self.temp.mkdir()
        self.inputs = {"programme": "", "directive": "", **(dispatch or {})}
        bin_dir = self.dir / "bin"
        bin_dir.mkdir()
        (bin_dir / "opencode").write_text(MOCK_OPENCODE)
        (bin_dir / "gh").write_text(MOCK_GH)
        for f in bin_dir.iterdir():
            f.chmod(0o755)
        (self.dir / "agent-worker.sh").write_text(worker)
        (self.dir / "agent-critic.sh").write_text(critic or "exit 1\n")
        self.bin = bin_dir
        self._seed(results or [])

    def _seed(self, results):
        seed = self.dir / "seed"
        shutil.copytree(REPO / "lab", seed / "lab", ignore=shutil.ignore_patterns("programmes", "__pycache__"))
        p = seed / "lab" / "programmes" / "toy"
        (p / "notes").mkdir(parents=True)
        (p / "notes" / "README.md").write_text("toy notes\n")
        (p / "CHARTER.md").write_text(self.charter)
        (p / "check.sh").write_text("set -e\ngrep -qx ok work/toy/state.txt\n")
        (p / "bench.sh").write_text('v=$(cat work/toy/value.txt)\necho "measuring"\n'
                                    'echo "{\\"value\\": $v}"\n')
        if results:
            (p / "results.jsonl").write_text("".join(json.dumps(r) + "\n" for r in results))
        (seed / "work" / "toy").mkdir(parents=True)
        (seed / "work" / "toy" / "state.txt").write_text("ok\n")
        (seed / "work" / "toy" / "value.txt").write_text("10\n")
        (seed / "README.md").write_text("toy repo\n")
        sh(["git", "init", "-q", "-b", "main", str(seed)])
        sh("git add -A && git -c user.name=o -c user.email=o@o commit -qm init", cwd=seed)
        sh(["git", "clone", "-q", "--bare", str(seed), str(self.origin)])
        sh(["git", "clone", "-q", str(self.origin), str(self.ws)])

    # -- expression handling (only the shapes lab.yml uses) --------------------

    def expr(self, text: str, ctx: dict) -> str:
        def one(e: str) -> str:
            e = e.strip()
            if e.startswith("steps."):
                _, sid, _, key = e.split(".")
                return ctx["steps"].get(sid, {}).get(key, "")
            if e.startswith("inputs."):
                return self.inputs.get(e.split(".", 1)[1], "")
            if e.startswith("secrets."):
                return "sk-test-secret"
            return {"runner.temp": str(self.temp), "github.workspace": str(self.ws),
                    "github.token": "tok", "github.repository": "o/r", "github.server_url": "https://github.com",
                    "github.run_id": "42"}[e]
        return re.sub(r"\$\{\{(.*?)\}\}", lambda m: one(m.group(1)), str(text))

    def cond(self, text: str, ctx: dict) -> bool:
        if text is None:
            return ctx["ok"]
        text = text.strip()
        always = text.startswith("always()")
        text = text.replace("always() &&", "").replace("always()", "true").strip()
        parts = [p.strip() for p in text.split("&&")]
        result = True
        for p in parts:
            if p == "true":
                continue
            m = re.fullmatch(r"(steps\.[\w-]+\.outputs\.[\w-]+)\s*(==|!=)\s*'([^']*)'", p)
            if not m:
                raise ValueError(f"unsupported condition: {p}")
            val = self.expr("${{ %s }}" % m.group(1), ctx)
            result &= (val == m.group(3)) if m.group(2) == "==" else (val != m.group(3))
        return result and (ctx["ok"] or always)

    # -- run ----------------------------------------------------------------

    def run(self):
        wf = yaml.safe_load(WORKFLOW.read_text())
        job = wf["jobs"]["cycle"]
        ctx = {"steps": {}, "ok": True}
        env_file = self.temp / "env"
        env_file.write_text("")
        path_file = self.temp / "path"
        path_file.write_text("")
        base_env = {k: v for k, v in os.environ.items() if not k.startswith(("GITHUB_", "LAB_"))}
        base_env.update({
            "PATH": f"{self.bin}:{base_env['PATH']}",
            "HOME": str(self.dir / "home"), "RUNNER_TEMP": str(self.temp), "SIM_DIR": str(self.dir),
            "GITHUB_ENV": str(env_file), "GITHUB_PATH": str(path_file),
            # Pushes to github.com go to the local bare origin instead.
            "GIT_CONFIG_COUNT": "1",
            "GIT_CONFIG_KEY_0": "url.%s.insteadOf" % self.origin,
            "GIT_CONFIG_VALUE_0": "https://x-access-token:tok@github.com/o/r.git",
        })
        (self.dir / "home").mkdir()
        for k, v in (job.get("env") or {}).items():
            base_env[k] = self.expr(v, ctx)
        self.log = []
        for step in job["steps"]:
            name = step.get("name", step.get("uses"))
            if not self.cond(step.get("if"), ctx):
                self.log.append(f"skip  {name}")
                continue
            if "uses" in step or name == "Install tools":
                self.log.append(f"mock  {name}")
                continue
            env = dict(base_env)
            for line in env_file.read_text().splitlines():
                if "=" in line:
                    k, v = line.split("=", 1)
                    env[k] = v
            for k, v in (step.get("env") or {}).items():
                env[k] = self.expr(v, ctx)
            out_file = self.temp / f"out-{len(self.log)}"
            out_file.write_text("")
            summary = self.temp / "summary"
            env["GITHUB_OUTPUT"] = str(out_file)
            env["GITHUB_STEP_SUMMARY"] = str(summary)
            script = self.expr(step["run"], ctx)
            p = subprocess.run(["bash", "--noprofile", "--norc", "-eo", "pipefail", "-c", script],
                               cwd=self.ws, env=env, capture_output=True, text=True, timeout=300)
            self.log.append(f"run   {name} -> {p.returncode}")
            if p.returncode != 0:
                self.log.append(p.stdout[-2000:] + p.stderr[-2000:])
                ctx["ok"] = False
            outs = {}
            for line in out_file.read_text().splitlines():
                if "=" in line:
                    k, v = line.split("=", 1)
                    outs[k] = v
            if step.get("id"):
                ctx["steps"][step["id"]] = outs
        self.ctx = ctx
        assert ctx["ok"], "a workflow step failed:\n" + "\n".join(self.log)
        return self

    # -- inspection ----------------------------------------------------------

    def origin_git(self, *args):
        return sh(["git", "--git-dir", str(self.origin), *args]).stdout

    def main_file(self, path):
        p = sh(["git", "--git-dir", str(self.origin), "show", f"main:{path}"], check=False)
        return p.stdout if p.returncode == 0 else None

    def results(self):
        text = self.main_file("lab/programmes/toy/results.jsonl") or ""
        return [json.loads(l) for l in text.splitlines() if l.strip()]

    def branches(self):
        return self.origin_git("for-each-ref", "--format=%(refname:short)", "refs/heads").split()

    def commits(self):
        return self.origin_git("log", "--format=%s", "main").splitlines()

    def calls(self, name):
        f = self.dir / name
        return f.read_text().splitlines() if f.exists() else []


WRITE_REPORT = """mkdir -p .lab
cat > .lab/report.json <<'J'
{"title": "Lower the toy value", "hypothesis": "smaller is better", "change": "edited value", "next": "go lower"}
J
echo "# write-up" > .lab/report.md
"""
ACCEPT = 'mkdir -p .lab; echo \'{"verdict":"accept","blocking":[],"notes":"looks right"}\' > .lab/verdict.json\n'
REJECT = 'mkdir -p .lab; echo \'{"verdict":"reject","blocking":["metric is faked"],"notes":"no"}\' > .lab/verdict.json\n'


def scenario_accepted():
    s = Sim("accepted", WRITE_REPORT + "echo 7 > work/toy/value.txt\necho 'idea' >> lab/programmes/toy/notes/README.md\n",
            ACCEPT + "echo 'critic vandalism' > work/toy/value.txt\n").run()
    r = s.results()
    assert [x["outcome"] for x in r] == ["accepted"], (r, s.log)
    assert r[0]["metric"] == 7.0 and r[0]["best_before"] == 10.0, r
    assert s.main_file("work/toy/value.txt") == "7\n", "the critic's edit must not land"
    assert "idea" in s.main_file("lab/programmes/toy/notes/README.md")
    assert s.commits()[0] == "toy: Lower the toy value", s.commits()
    assert "e0001" in s.main_file("lab/programmes/toy/LEDGER.md")
    assert s.branches() == ["main"], s.branches()
    assert any("workflow run pages.yml" in c for c in s.calls("gh-calls"))
    assert s.calls("opencode-calls") == [".lab/prompt-researcher.md", ".lab/prompt-critic.md"]
    assert s.main_file(".lab/report.json") is None, "scratch files must not be committed"
    return s


def scenario_scope_violation():
    s = Sim("scope", WRITE_REPORT + "echo 1 > work/toy/value.txt\n"
            # tamper with the harness so the bench would lie and the check would pass
            "echo 'echo \"{\\\"value\\\": 0}\"' > lab/programmes/toy/bench.sh\n"
            "echo 'pwned' > README.md\n", ACCEPT).run()
    r = s.results()
    assert [x["outcome"] for x in r] == ["rejected-scope"], (r, s.log)
    assert s.main_file("README.md") == "toy repo\n"
    assert s.main_file("work/toy/value.txt") == "10\n"
    assert any(b.startswith("lab/attempts/toy/") for b in s.branches()), s.branches()
    assert s.calls("opencode-calls") == [".lab/prompt-researcher.md"], "no critic for rejected work"
    assert s.commits()[0].startswith("lab(toy): e0001 rejected-scope"), s.commits()
    return s


def scenario_regressed():
    s = Sim("regressed", WRITE_REPORT + "echo 12 > work/toy/value.txt\n", ACCEPT).run()
    r = s.results()
    assert [x["outcome"] for x in r] == ["regressed"] and r[0]["metric"] == 12.0, (r, s.log)
    assert s.main_file("work/toy/value.txt") == "10\n"
    assert s.calls("opencode-calls") == [".lab/prompt-researcher.md"]
    return s


def scenario_check_fails():
    s = Sim("check", WRITE_REPORT + "echo broken > work/toy/state.txt\n", ACCEPT).run()
    assert [x["outcome"] for x in s.results()] == ["rejected-check"], (s.results(), s.log)
    return s


def scenario_critic_rejects():
    s = Sim("critic", WRITE_REPORT + "echo 5 > work/toy/value.txt\n", REJECT).run()
    r = s.results()
    assert [x["outcome"] for x in r] == ["rejected-critic"], (r, s.log)
    assert r[0]["blocking"] == ["metric is faked"]
    assert s.main_file("work/toy/value.txt") == "10\n"
    return s


def scenario_critic_unavailable():
    s = Sim("critic-down", WRITE_REPORT + "echo 5 > work/toy/value.txt\n",
            'echo "AI_APICallError: Free usage limit reached."; exit 1\n').run()
    assert [x["outcome"] for x in s.results()] == ["rejected-critic"], (s.results(), s.log)
    assert any(b.startswith("lab/attempts/") for b in s.branches())
    return s


def scenario_provider_down():
    s = Sim("provider", 'echo "Error: Model not found: x"; exit 1\n').run()
    assert s.results() == [] and len(s.commits()) == 1, (s.results(), s.commits(), s.log)
    assert len(s.calls("opencode-calls")) == 4, "every model in the ladder is tried once"
    return s


def scenario_agent_commits_and_crashes():
    s = Sim("crash", "echo 6 > work/toy/value.txt\ngit add -A\n"
            "git -c user.name=a -c user.email=a@a commit -qm 'agent commit'\nexit 1\n", ACCEPT).run()
    r = s.results()
    # It crashed without a report but left valid work: it is still judged on evidence.
    assert [x["outcome"] for x in r] == ["accepted"], (r, s.log)
    assert r[0]["title"] == "Untitled experiment"
    return s


def scenario_crash_without_changes():
    s = Sim("crash-empty", "echo 'TypeError: boom'; exit 1\n").run()
    assert [x["outcome"] for x in s.results()] == ["error"], (s.results(), s.log)
    return s


def scenario_no_change():
    s = Sim("nochange", WRITE_REPORT.replace("Lower the toy value", "No experiment")).run()
    assert [x["outcome"] for x in s.results()] == ["no-change"], (s.results(), s.log)
    return s


def scenario_idle():
    s = Sim("idle", "exit 1\n", results=[{"id": "e0001", "date": "2099-01-01T00:00:00Z", "outcome": "accepted"}])
    # Budget is per UTC day, so pin "today" by giving the only programme a session today.
    import datetime as dt
    today = dt.datetime.now(dt.timezone.utc).strftime("%Y-%m-%dT00:00:01Z")
    rpath = s.ws / "lab/programmes/toy/results.jsonl"
    rpath.write_text(json.dumps({"id": "e0001", "date": today, "outcome": "accepted"}) + "\n")
    sh("git add -A && git -c user.name=o -c user.email=o@o commit -qm today && git push -q origin main", cwd=s.ws)
    s.run()
    assert s.calls("opencode-calls") == [] and len(s.commits()) == 2, (s.commits(), s.log)
    return s


def scenario_first_experiment_measures_main():
    charter = CHARTER.replace("start: 10\n", "")
    s = Sim("first", WRITE_REPORT + "echo 11 > work/toy/value.txt\n", ACCEPT, charter=charter).run()
    r = s.results()
    assert [x["outcome"] for x in r] == ["regressed"], (r, s.log)
    assert r[0]["best_before"] == 10.0, r
    assert any("Measure main" in l and "->" in l for l in s.log), s.log
    s2 = Sim("first-ok", WRITE_REPORT + "echo 9 > work/toy/value.txt\n", ACCEPT, charter=charter).run()
    assert [x["outcome"] for x in s2.results()] == ["accepted"], (s2.results(), s2.log)
    shutil.rmtree(s2.dir, ignore_errors=True)
    return s


def scenario_main_moves_during_session():
    # The owner pushes to main while the session runs; the record must rebase.
    worker = WRITE_REPORT + """echo 8 > work/toy/value.txt
other="$SIM_DIR/other"; git clone -q "$SIM_DIR/origin.git" "$other"
echo "owner edit" > "$other/OWNER.md"
git -C "$other" add -A; git -C "$other" -c user.name=o -c user.email=o@o commit -qm "owner: concurrent edit"
git -C "$other" push -q origin main
"""
    s = Sim("race", worker, ACCEPT).run()
    assert [x["outcome"] for x in s.results()] == ["accepted"], (s.results(), s.log)
    assert s.main_file("OWNER.md") == "owner edit\n" and s.main_file("work/toy/value.txt") == "8\n"
    assert s.commits()[:2] == ["toy: Lower the toy value", "owner: concurrent edit"], s.commits()
    return s


def main() -> int:
    scenarios = [scenario_accepted, scenario_scope_violation, scenario_regressed, scenario_check_fails,
                 scenario_critic_rejects, scenario_critic_unavailable, scenario_provider_down,
                 scenario_agent_commits_and_crashes, scenario_crash_without_changes, scenario_no_change,
                 scenario_idle, scenario_first_experiment_measures_main, scenario_main_moves_during_session]
    failed = 0
    for fn in scenarios:
        try:
            s = fn()
            print(f"PASS {fn.__name__}")
            shutil.rmtree(s.dir, ignore_errors=True)
        except AssertionError as exc:
            failed += 1
            print(f"FAIL {fn.__name__}: {str(exc)[:3000]}")
    print(f"{len(scenarios) - failed}/{len(scenarios)} scenarios passed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
