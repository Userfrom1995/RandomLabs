# Decision: trusted post-checkout project-plugin guard (issue #831)

- **Decider:** the Lab Engineer (CTO)
- **Date:** 2026-12-11T22:30:19Z
- **Applies to:** issue #831
- **Supersedes:** the plugin-channel analysis in
  `2026-11-07T04-29-04-831-project-config-optout.md`; that record's
  config/instruction canary remains valid, but its "the plugin loader runs
  before the checkout" and command-specific-boundary conclusions are wrong.

## What was decided

Install a trusted `post-checkout` hook from the maintained default-branch
commit before any CLI process starts, on both the Maintainer inline arm and
the vendored composite runner. The hook bakes in the trusted SHA and no-ops
when the new HEAD equals it. On every other checkout it removes a project
`.opencode` symlink or its `plugin`/`plugins` directories, strips top-level
`plugin`/`plugins` declarations from the root and `.opencode` JSON/JSONC
configs, marks every touched tracked path skip-worktree so the session
auto-commit cannot stage the sanitization, and fails closed on enumeration,
parse, marking, or write failure. The hook is installed and invoked once by
the existing staging steps, so the step sequence is unchanged. The existing
pre-CLI/per-attempt sanitizers stay as defense in depth for a
pre-checked-out PR tree, the global-home scan, loader drift, and retries.

## Empirical evidence

- Live run `48877506780` (PR #895, `pull_request`): the trusted commit was
  checked out at 21:16:48Z; the CLI checked out the canary head at
  21:16:54Z; both project plugin modules executed at 21:16:55.4Z with
  `OPENCODE_DISABLE_PROJECT_CONFIG=true`. The opencode log shows the v2
  config load at 21:16:52.5Z (before the checkout) but the plugin scan at
  21:16:55.4Z (after it), so the old "loader runs before the checkout"
  claim was false.
- Local `opencode run` with the opt-out reproduced both v2 channels:
  `.opencode/plugin/*.js` plus `.opencode/plugins/*.js` modules, and
  `plugin` declarations in root `opencode.json` and
  `.opencode/opencode.json`.
- `OPENCODE_PURE=true` did not stop either channel.
- The guard prototype, and then the shipped script, sanitized tracked
  plugin directories, symlinked project configs, and JSONC configs with
  comments/trailing commas; `git status` stayed clean via skip-worktree,
  a later real-binary run wrote no sentinel, and a malformed config failed
  the checkout closed.

## Accepted limitations

- A PR that adds project-config plugin declarations has its config
  rewritten and skip-worktree-marked; a later `git checkout` of another
  branch in the same worktree can fail ("local changes would be
  overwritten"). This is fail-closed and only affects PRs that declare
  project plugins; normal configs are byte-untouched.
- The hook requires `node` on the runner (present in production) and a
  writable git hooks path. A `core.hooksPath=/dev/null` lane fails closed
  unless the pre-CLI sanitizer already covers its tree.
- The eval post-agent memory push builds a fresh temp repo and disables
  hooks with `core.hooksPath /dev/null`; that is separate from the agent
  arms and is not changed here.

## Follow-ups

- R31 gains the guard source SHA-256, installation markers in both staging
  steps, and functional/mutation fixtures.
- A fresh canary after merge must use a PR head carrying both plugin
  module directories and config plugin declarations, and must show no
  sentinel and a clean post-run tree.
