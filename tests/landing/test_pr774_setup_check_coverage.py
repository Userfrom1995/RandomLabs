"""Regression tests for issue #774: setup.sh --check coverage.

Verifies against the shipped setup.sh and REGISTRY.md:
- --check validates every agent prompt registered in REGISTRY.md plus the
  shared protocol docs, so the pre-#743 roster snapshot cannot pass again
- --check validates the full core workflow set (test, eval, recover, per-OS
  test, lab, curator, auditor) alongside the original workflows
- removing evaluator.md or opencode-eval.yml (and every other registered
  prompt or core workflow) makes --check exit 1 with a MISSING marker
- a prompt file without a roster row, or a roster row without a prompt path,
  makes --check exit 1 with the registry consistency marker
- the onboarding text lists the live /oc trigger surface
- setup.sh carries zero em dashes (lab formatting invariant)

Stdlib only, no extra runtime dependencies.
Run: python3 tests/landing/test_pr774_setup_check_coverage.py
"""
import os
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SETUP = ROOT / "setup.sh"
REGISTRY = ROOT / ".github" / "agents" / "REGISTRY.md"

CORE_WORKFLOWS = (
    ".github/workflows/opencode-test.yml",
    ".github/workflows/opencode-eval.yml",
    ".github/workflows/opencode-recover.yml",
    ".github/workflows/opencode-peros-test.yml",
    ".github/workflows/lab.yml",
    ".github/workflows/curator.yml",
    ".github/workflows/auditor.yml",
)

SCRUB_ENV = (
    "GITHUB_TOKEN",
    "GH_TOKEN",
    "GITHUB_EVENT_PATH",
    "GITHUB_RUN_ID",
    "GITHUB_ACTIONS",
    "GITHUB_REPOSITORY",
)

MOCK_GH = """#!/usr/bin/env python3
import sys

try:
    sys.stdin.buffer.read()
except Exception:
    pass
"""


def read(path):
    return path.read_text(encoding="utf-8")


def listed_paths(name):
    match = re.search(r"%s=\((.*?)\n\)" % name, read(SETUP), re.DOTALL)
    if match is None:
        raise AssertionError("%s array not found in setup.sh" % name)
    return re.findall(r'"([^"]+)"', match.group(1))


def registry_prompts():
    paths = re.findall(r"`(\.github/agents/[^`]+\.md)`", read(REGISTRY))
    return sorted(set(paths))


def make_lab_tree(destination):
    shutil.copy2(SETUP, destination / "setup.sh")
    for relative in listed_paths("LAB_FILES") + listed_paths("LAB_WORKFLOWS"):
        source = ROOT / relative
        target = destination / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        if source.is_dir():
            target.mkdir(exist_ok=True)
        else:
            shutil.copy2(source, target)
    for source in (ROOT / ".github" / "agents").glob("*.md"):
        target = destination / ".github" / "agents" / source.name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)


class SetupCheckCoverageTest(unittest.TestCase):
    def setUp(self):
        self.tempdir = tempfile.TemporaryDirectory()
        self.addCleanup(self.tempdir.cleanup)
        self.tree = Path(self.tempdir.name) / "lab"
        self.tree.mkdir()
        make_lab_tree(self.tree)
        mock_bin = Path(self.tempdir.name) / "bin"
        mock_bin.mkdir()
        gh = mock_bin / "gh"
        gh.write_text(MOCK_GH, encoding="utf-8")
        gh.chmod(0o755)
        self.env = os.environ.copy()
        for name in SCRUB_ENV:
            self.env.pop(name, None)
        self.env["PATH"] = "%s%s%s" % (
            mock_bin,
            os.pathsep,
            self.env.get("PATH", ""),
        )
        self.env["GITHUB_REPOSITORY"] = "example/random-labs"

    def run_check(self):
        return subprocess.run(
            ["bash", str(self.tree / "setup.sh"), "--check"],
            cwd=self.tree,
            env=self.env,
            stdin=subprocess.DEVNULL,
            capture_output=True,
            text=True,
            timeout=120,
        )

    def remove_and_check(self, relative):
        path = self.tree / relative
        original = path.read_bytes()
        path.unlink()
        try:
            return self.run_check()
        finally:
            path.write_bytes(original)

    def test_check_passes_on_a_complete_lab(self):
        result = self.run_check()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("MISSING", result.stdout)
        self.assertNotIn("UNREGISTERED", result.stdout)
        self.assertNotIn("UNVALIDATED", result.stdout)
        self.assertNotIn("INCONSISTENT", result.stdout)

    def test_check_fails_when_evaluator_prompt_is_removed(self):
        relative = ".github/agents/evaluator.md"
        result = self.remove_and_check(relative)
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn(relative, result.stdout)
        self.assertIn("MISSING", result.stdout)

    def test_check_fails_when_eval_workflow_is_removed(self):
        relative = ".github/workflows/opencode-eval.yml"
        result = self.remove_and_check(relative)
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn(relative, result.stdout)
        self.assertIn("MISSING", result.stdout)

    def test_check_covers_every_registered_agent_prompt(self):
        prompts = registry_prompts()
        self.assertIn(".github/agents/evaluator.md", prompts)
        for relative in prompts:
            with self.subTest(missing=relative):
                result = self.remove_and_check(relative)
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn(relative, result.stdout)
                self.assertIn("MISSING", result.stdout)

    def test_check_covers_every_core_workflow(self):
        for relative in CORE_WORKFLOWS:
            with self.subTest(missing=relative):
                self.assertIn(relative, listed_paths("LAB_WORKFLOWS"))
                result = self.remove_and_check(relative)
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn(relative, result.stdout)
                self.assertIn("MISSING", result.stdout)

    def test_unregistered_prompt_fails_the_consistency_check(self):
        rogue = self.tree / ".github" / "agents" / "rogue.md"
        rogue.write_text("# Rogue agent\n", encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            rogue.unlink()
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn(".github/agents/rogue.md", result.stdout)
        self.assertIn("UNREGISTERED", result.stdout)

    def test_registry_row_without_a_prompt_path_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_bytes()
        for row in (
            b"\n| Rogue | x | worker | x | x | x |\n",
            b"\n|Rogue|x|worker|x|x|x|\n",
        ):
            with self.subTest(row=row):
                registry.write_bytes(original + row)
                try:
                    result = self.run_check()
                finally:
                    registry.write_bytes(original)
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn("INCONSISTENT", result.stdout)


class OnboardingTest(unittest.TestCase):
    def onboarding_text(self):
        text = read(SETUP)
        if "== Onboarding ==" in text:
            return text.split("== Onboarding ==", 1)[1]
        raise AssertionError("onboarding block not found in setup.sh")

    def test_onboarding_lists_the_live_trigger_surface(self):
        registered = set(re.findall(r"`(/oc [a-z|-]+)`", read(REGISTRY)))
        listed = set(re.findall(r"/oc [a-z][a-z|-]*", self.onboarding_text()))
        self.assertEqual(
            sorted(registered - listed),
            [],
            "onboarding omits registered triggers: %s"
            % sorted(registered - listed),
        )

    def test_setup_has_no_em_dashes(self):
        self.assertNotIn("\u2014", read(SETUP))


if __name__ == "__main__":
    unittest.main()
