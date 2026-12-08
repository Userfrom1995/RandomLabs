"""Regression tests for issue #774: setup.sh --check coverage.

Verifies against the shipped setup.sh and REGISTRY.md:
- --check validates every agent prompt registered in REGISTRY.md plus the
  shared protocol docs, so the pre-#743 roster snapshot cannot pass again
- --check validates the full core workflow set (test, eval, recover, per-OS
  test, lab, curator, auditor) alongside the original workflows
- removing evaluator.md or opencode-eval.yml (and every other registered
  prompt or core workflow) makes --check exit 1 with a MISSING marker
- a prompt file without a roster row (hidden files, well-known dot names, and
  symlinks included), or a roster data row without exactly one prompt path in
  its last rendered cell (indented, outer-pipe-less, zero-pipe, two-path,
  duplicate-path, stray middle-cell, short, extra-column, escaped-pipe, or
  malformed-backtick rows), makes --check exit 1 with the registry
  consistency marker, while a
  valid extra table, a later roster-shaped table, a block-level line after
  the table, an extra cell after the prompt cell, and the GFM outer-pipe-less
  table style are accepted
- the roster continuation boundary matches the markdown-it GFM table row set:
  ordinary rows that merely look like block starts (`<http://...>`, `<foo |`,
  `<foo>`, mixed-character breaks such as `*-_`, 10-digit ordered markers, and
  7+ hash runs) still count as rows and fail closed, while genuine GFM block
  starts (indented code, ATX heading, blockquote, fence, same-character
  thematic break, list item, HTML block types 1-6) end the table and are
  accepted; the oracle shapes and the valid leading-pipe-less twins are
  pinned below
- a CRLF registry and an escaped-pipe cell are accepted like GFM
- the onboarding text lists the live /oc trigger surface with no stale
  entries, the mock gh provably intercepts before the matrix runs, and
  setup.sh itself reaches the mock for its secret listing
- setup.sh carries zero em dashes (lab formatting invariant)

Stdlib only, no extra runtime dependencies.
Run: python3 tests/landing/test_pr774_setup_check_coverage.py
"""
import json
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
import json
import os
import sys

with open(os.environ["MOCK_GH_LOG"], "a", encoding="utf-8") as handle:
    handle.write(json.dumps(sys.argv[1:]) + "\\n")
try:
    sys.stdin.buffer.read()
except Exception:
    pass
"""

GENERAL_FALLBACK_TRIGGERS = {"/oc help"}


def read(path):
    return path.read_text(encoding="utf-8")


def insert_after_roster_row(text, row):
    lines = text.splitlines(keepends=True)
    for index, line in enumerate(lines):
        if line.startswith("| General |"):
            lines.insert(index + 1, row)
            return "".join(lines)
    raise AssertionError("General roster row not found in REGISTRY.md")


def strip_outer_pipes(row):
    body = row.strip()
    if body.startswith("|"):
        body = body[1:]
    if body.endswith("|"):
        body = body[:-1]
    return body.strip() + "\n"


def make_outer_pipe_less_table(text):
    lines = text.splitlines(keepends=True)
    result = []
    in_table = False
    for line in lines:
        stripped = line.strip()
        if not in_table and "Prompt file" in stripped and "|" in stripped:
            in_table = True
        if in_table:
            result.append(strip_outer_pipes(line))
            if stripped.startswith("| General |"):
                in_table = False
            continue
        result.append(line)
    return "".join(result)


def listed_paths(name):
    match = re.search(r"%s=\((.*?)\n\)" % name, read(SETUP), re.DOTALL)
    if match is None:
        raise AssertionError("%s array not found in setup.sh" % name)
    return re.findall(r'"([^"]+)"', match.group(1))


def registry_prompts():
    paths = []
    for line in read(REGISTRY).splitlines():
        if not line.lstrip().startswith("|"):
            continue
        cells = [cell.strip() for cell in line.strip().strip("|").split("|")]
        last = cells[-1].strip("` ") if cells else ""
        if re.fullmatch(r"\.github/agents/[A-Za-z0-9_.-]+\.md", last):
            paths.append(last)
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
        self.log = Path(self.tempdir.name) / "gh.log"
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
        self.env["MOCK_GH_LOG"] = str(self.log)
        self.assertEqual(shutil.which("gh", path=self.env["PATH"]), str(gh))
        probe = subprocess.run(
            ["gh", "interception-probe"],
            cwd=self.tree,
            env={"PATH": self.env["PATH"], "MOCK_GH_LOG": str(self.log)},
            stdin=subprocess.DEVNULL,
            capture_output=True,
            text=True,
            timeout=60,
        )
        self.assertEqual(probe.returncode, 0, probe.stderr)
        self.assertEqual(self.gh_calls(), [["interception-probe"]])
        self.log.unlink()

    def gh_calls(self):
        if not self.log.exists():
            return []
        return [
            json.loads(line)
            for line in self.log.read_text(encoding="utf-8").splitlines()
            if line.strip()
        ]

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
        self.assertNotIn("INCONSISTENT", result.stdout)
        self.assertEqual(
            self.gh_calls(),
            [["secret", "list", "--repo", "example/random-labs"]],
            "setup.sh did not reach the mock gh secret listing",
        )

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
        original = registry.read_text(encoding="utf-8")
        for row in (
            "| Rogue | x | worker | x | x | x |\n",
            "Rogue | x | worker | x | x | x\n",
            "|Rogue|x|worker|x|x|x|\n",
            " | Rogue | x | worker | x | x | x |\n",
            "\t| Rogue | x | worker | x | x | x |\n",
        ):
            with self.subTest(row=row.strip()):
                registry.write_text(
                    insert_after_roster_row(original, row), encoding="utf-8"
                )
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn("INCONSISTENT", result.stdout)

    def test_registry_row_with_two_prompt_paths_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        modified = original.replace(
            "| `.github/agents/maintainer.md` |",
            "| `.github/agents/maintainer.md` `.github/agents/evaluator.md` |",
            1,
        )
        self.assertNotEqual(modified, original)
        registry.write_text(modified, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("INCONSISTENT", result.stdout)

    def test_middle_cell_prompt_path_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        rogue = self.tree / ".github" / "agents" / "rogue.md"
        rogue.write_text("# Rogue agent\n", encoding="utf-8")
        try:
            for middle in (
                "`.github/agents/ghost.md`",
                "see `.github/agents/ghost.md` now",
            ):
                with self.subTest(middle=middle):
                    row = (
                        "| Rogue | %s | worker | x | x | x |"
                        " `.github/agents/rogue.md` |\n" % middle
                    )
                    registry.write_text(
                        insert_after_roster_row(original, row), encoding="utf-8"
                    )
                    try:
                        result = self.run_check()
                    finally:
                        registry.write_text(original, encoding="utf-8")
                    self.assertEqual(
                        result.returncode, 1, result.stdout + result.stderr
                    )
                    self.assertIn("INCONSISTENT", result.stdout)
        finally:
            rogue.unlink()

    def test_duplicate_roster_path_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        rows = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(rows), 1)
        registry.write_text(
            insert_after_roster_row(original, rows[0]), encoding="utf-8"
        )
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("INCONSISTENT", result.stdout)

    def test_pipe_less_duplicate_roster_path_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        rows = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(rows), 1)
        registry.write_text(
            insert_after_roster_row(original, strip_outer_pipes(rows[0])),
            encoding="utf-8",
        )
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("INCONSISTENT", result.stdout)

    def test_zero_pipe_roster_row_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        for row in (
            "Rogue\n",
            "`.github/agents/general.md`\n",
        ):
            with self.subTest(row=row.strip()):
                registry.write_text(
                    insert_after_roster_row(original, row), encoding="utf-8"
                )
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn("INCONSISTENT", result.stdout)

    def test_block_like_roster_rows_fail_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        for row in (
            "<http://example.com> | x | worker | x | x | x",
            "<foo | x",
            "*-_",
            "-_-",
            "*_*",
            "_*_",
            "1234567890. note",
            "1234567890) item",
            "####### heading",
            "<foo>",
            "<span>",
            '<a href="x">',
            "</foo>",
            "<x-custom>",
            "``` `",
        ):
            with self.subTest(row=row):
                registry.write_text(
                    insert_after_roster_row(original, row + "\n"),
                    encoding="utf-8",
                )
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn("INCONSISTENT", result.stdout)

    def test_block_like_duplicate_roster_rows_fail_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        for prefix in (
            "<http://example.com>",
            "<foo",
            "*-_",
            "1234567890. note",
            "####### heading",
            "<foo>",
            "<span>",
        ):
            row = (
                "%s | x | worker | x | x | x"
                " | `.github/agents/general.md`" % prefix
            )
            with self.subTest(row=row):
                registry.write_text(
                    insert_after_roster_row(original, row + "\n"),
                    encoding="utf-8",
                )
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn("INCONSISTENT", result.stdout)

    def test_outer_pipe_less_rows_with_ordinary_prefixes_are_accepted(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        general = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(general), 1)
        for replacement in (
            "General | Chat/assistant/housekeeping | worker | bootstrap"
            " | 2026-08-12 | any other `/oc` | `.github/agents/general.md`",
            "<foo | x | worker | x | x | x"
            " | `.github/agents/general.md`",
            "<http://example.com> | x | worker | x | x | x"
            " | `.github/agents/general.md`",
            "1234567890. note | x | worker | x | x | x"
            " | `.github/agents/general.md`",
            "<foo> | x | worker | x | x | x | `.github/agents/general.md`",
            "<span> x | worker | x | x | x | x"
            " | `.github/agents/general.md`",
        ):
            with self.subTest(row=replacement):
                modified = original.replace(
                    general[0].rstrip("\n"), replacement, 1
                )
                self.assertNotEqual(modified, original)
                registry.write_text(modified, encoding="utf-8")
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 0, result.stdout + result.stderr
                )
                self.assertNotIn("INCONSISTENT", result.stdout)

    def test_escaped_pipe_cell_is_accepted_like_gfm(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        general = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(general), 1)
        replacement = (
            "| General | see \\| note | worker | x | x | x"
            " | `.github/agents/general.md` |"
        )
        modified = original.replace(general[0].rstrip("\n"), replacement, 1)
        self.assertNotEqual(modified, original)
        registry.write_text(modified, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("INCONSISTENT", result.stdout)

    def test_crlf_registry_is_accepted(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_bytes()
        registry.write_bytes(original.replace(b"\n", b"\r\n"))
        try:
            result = self.run_check()
        finally:
            registry.write_bytes(original)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("INCONSISTENT", result.stdout)

    def test_block_level_line_after_the_table_is_not_a_row(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        for line in (
            "---\n",
            "***\n",
            "___\n",
            "* * *\n",
            "- - -\n",
            "_ _ _\n",
            "# heading\n",
            "######\n",
            "> quote\n",
            "> quote | x\n",
            "```\n",
            "~~~\n",
            "```x\n",
            "- item\n",
            "+ item\n",
            "* item\n",
            "-\n",
            "*\n",
            "1. note\n",
            "2. note\n",
            "1.\n",
            "1)\n",
            "<div>\n",
            "<div> x\n",
            "</div> x\n",
            "<pre>\n",
            "<script>alert(1)</script>\n",
            "<style>\n",
            "<textarea>\n",
            "<base href=x>\n",
            "<link>\n",
            "<p>x\n",
            "<hr>\n",
            "<table>\n",
            "<title>\n",
            "<!-- comment\n",
            "<?php\n",
            "<!DOCTYPE html>\n",
            "<![CDATA[x]]>\n",
            "  <div> x\n",
            "   <div> x\n",
            "    echo a | sed s/x/y/\n",
            "\tcode with a | pipe\n",
        ):
            with self.subTest(line=line.strip()):
                registry.write_text(
                    insert_after_roster_row(original, line), encoding="utf-8"
                )
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 0, result.stdout + result.stderr
                )
                self.assertNotIn("INCONSISTENT", result.stdout)

    def test_un_normalized_roster_rows_fail_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        general = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(general), 1)
        for replacement in (
            "| General | `.github/agents/general.md` |",
            "| General | x | worker | x | x | x | x |"
            " `.github/agents/general.md` |",
            "| General | x | worker | x | x | x | see \\|"
            " `.github/agents/general.md` |",
        ):
            with self.subTest(row=replacement):
                modified = original.replace(
                    general[0].rstrip("\n"), replacement, 1
                )
                self.assertNotEqual(modified, original)
                registry.write_text(modified, encoding="utf-8")
                try:
                    result = self.run_check()
                finally:
                    registry.write_text(original, encoding="utf-8")
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn("INCONSISTENT", result.stdout)

    def test_extra_column_after_the_prompt_cell_is_ignored_like_gfm(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        general = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(general), 1)
        replacement = (
            "| General | x | worker | x | x | x |"
            " `.github/agents/general.md` | note |"
        )
        modified = original.replace(general[0].rstrip("\n"), replacement, 1)
        self.assertNotEqual(modified, original)
        registry.write_text(modified, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("INCONSISTENT", result.stdout)

    def test_delimiter_that_does_not_match_the_header_fails_closed(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        modified = original.replace(
            "|---|---|---|---|---|---|---|",
            "|---|---|---|---|---|---|",
            1,
        )
        self.assertNotEqual(modified, original)
        registry.write_text(modified, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("UNREGISTERED", result.stdout)

    def test_hidden_prompt_file_fails_the_consistency_check(self):
        for name in (".hidden.md", "..hidden.md", ".md", "..md"):
            with self.subTest(name=name):
                hidden = self.tree / ".github" / "agents" / name
                hidden.write_text("# Hidden agent\n", encoding="utf-8")
                try:
                    result = self.run_check()
                finally:
                    hidden.unlink()
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn(".github/agents/" + name, result.stdout)
                self.assertIn("UNREGISTERED", result.stdout)

    def test_symlinked_prompt_file_fails_the_consistency_check(self):
        agents = self.tree / ".github" / "agents"
        for name in ("rogue-link.md", ".rogue-link.md"):
            with self.subTest(name=name):
                link = agents / name
                link.symlink_to(agents / "general.md")
                try:
                    result = self.run_check()
                finally:
                    link.unlink()
                self.assertEqual(
                    result.returncode, 1, result.stdout + result.stderr
                )
                self.assertIn(".github/agents/" + name, result.stdout)
                self.assertIn("UNREGISTERED", result.stdout)

    def test_malformed_backticked_prompt_cell_fails_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        general = [
            line
            for line in original.splitlines(keepends=True)
            if line.startswith("| General |")
        ]
        self.assertEqual(len(general), 1)
        replacement = (
            "| General | x | worker | x | x | x |"
            " `.github/agents/gen`eral.md` |"
        )
        modified = original.replace(general[0].rstrip("\n"), replacement, 1)
        self.assertNotEqual(modified, original)
        registry.write_text(modified, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("INCONSISTENT", result.stdout)

    def test_outer_pipe_less_gfm_table_style_is_supported(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        modified = make_outer_pipe_less_table(original)
        self.assertIn("Prompt file\n", modified)
        self.assertIn("---|---|---|---|---|---|---\n", modified)
        self.assertNotIn("| General |", modified)
        registry.write_text(modified, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("INCONSISTENT", result.stdout)

    def test_valid_extra_table_does_not_break_the_consistency_check(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        extra = (
            "\n\n| Co-maintainer | Mandate |\n"
            "|---|---|\n"
            "| Example | Scoped duty |\n"
        )
        registry.write_text(original + extra, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("INCONSISTENT", result.stdout)

    def test_second_roster_shaped_table_is_ignored(self):
        registry = self.tree / ".github" / "agents" / "REGISTRY.md"
        original = registry.read_text(encoding="utf-8")
        extra = (
            "\n\n| Name | Prompt file |\n"
            "|---|---|\n"
            "| Rogue | TBD |\n"
        )
        registry.write_text(original + extra, encoding="utf-8")
        try:
            result = self.run_check()
        finally:
            registry.write_text(original, encoding="utf-8")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("INCONSISTENT", result.stdout)


class OnboardingTest(unittest.TestCase):
    def onboarding_text(self):
        text = read(SETUP)
        if "== Onboarding ==" in text:
            return text.split("== Onboarding ==", 1)[1]
        raise AssertionError("onboarding block not found in setup.sh")

    def test_onboarding_lists_the_live_trigger_surface(self):
        registered = set(
            re.findall(r"`(/oc [a-z][a-z0-9|-]*)`", read(REGISTRY))
        )
        self.assertTrue(registered, "REGISTRY.md lists no backticked triggers")
        self.assertIn("/oc eval", registered)
        self.assertIn("/oc test", registered)
        listed = set(
            re.findall(r"/oc [a-z][a-z0-9|-]*", self.onboarding_text())
        )
        self.assertEqual(
            sorted(registered - listed),
            [],
            "onboarding omits registered triggers: %s"
            % sorted(registered - listed),
        )
        self.assertEqual(
            sorted(listed - registered - GENERAL_FALLBACK_TRIGGERS),
            [],
            "onboarding lists stale or unknown triggers: %s"
            % sorted(listed - registered - GENERAL_FALLBACK_TRIGGERS),
        )

    def test_onboarding_marks_the_tester_marker_and_pr_only_modes(self):
        text = " ".join(self.onboarding_text().split())
        self.assertIn("/oc approve-test", text)
        self.assertIn("Tester approval marker", text)
        self.assertIn("published by the test workflow", text)
        self.assertIn("Review, test, and eval require an open PR", text)

    def test_setup_has_no_em_dashes(self):
        self.assertNotIn("\u2014", read(SETUP))


if __name__ == "__main__":
    unittest.main()
