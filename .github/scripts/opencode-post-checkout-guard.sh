#!/bin/bash
# Trusted post-checkout guard for issue #831.
#
# The opencode CLI's GitHub bootstrap checks out the PR head after the
# workflow's trusted checkout. On CLI 1.19.6 the v2 config/plugin layer scans
# AFTER that checkout, and OPENCODE_DISABLE_PROJECT_CONFIG does not gate
# project plugin modules or project-config `plugin`/`plugins` declarations.
# This hook runs inside `git checkout`, before the CLI can reach that scan:
#   * it no-ops when the new HEAD is the trusted commit baked in below;
#   * it removes a project `.opencode` symlink or its `plugin`/`plugins`
#     directories;
#   * it strips top-level `plugin`/`plugins` declarations from the root and
#     `.opencode` JSON/JSONC configs (comments and trailing commas handled);
#   * it marks every touched tracked path skip-worktree so the session
#     auto-commit cannot stage the sanitization onto the PR branch;
#   * it fails closed on any enumeration, parse, marking, or write failure.
#
# The installer replaces __TRUSTED_SHA__ with the trusted default-branch
# commit, installs this file as <hooks>/post-checkout, and invokes it once
# for the current tree. OPENCODE POST-CHECKOUT PROJECT-PLUGIN GUARD (issue #831)
set -euo pipefail

trusted_sha="__TRUSTED_SHA__"
new_head="${2:-}"

if [ "$new_head" = "$trusted_sha" ]; then
  exit 0
fi

case "$trusted_sha" in
  ''|*[!0-9a-f]*)
    echo "::error::post-checkout project-plugin guard was installed without a valid trusted SHA; refusing the checkout (issue #831)." >&2
    exit 1
    ;;
esac
if [ "${#trusted_sha}" -ne 40 ]; then
  echo "::error::post-checkout project-plugin guard trusted SHA is not a full 40-character commit; refusing the checkout (issue #831)." >&2
  exit 1
fi

top=$(git rev-parse --show-toplevel 2>/dev/null) || {
  echo "::error::post-checkout project-plugin guard could not resolve the repository root; refusing the checkout (issue #831)." >&2
  exit 1
}
cd "$top"

mark_skip_worktree() {
  tracked=$(mktemp)
  if ! git ls-files -z -- "$1" > "$tracked" 2>/dev/null; then
    echo "::error::Could not enumerate tracked project plugin paths; refusing to remove them without protecting the session's auto-commit (issue #831)." >&2
    rm -f -- "$tracked"
    exit 1
  fi
  failed=0
  while IFS= read -r -d '' tracked_path; do
    if ! git update-index --skip-worktree -- "$tracked_path"; then
      failed=1
    fi
  done < "$tracked"
  rm -f -- "$tracked"
  if [ "$failed" -ne 0 ]; then
    echo "::error::Could not mark every tracked project plugin path skip-worktree; refusing to remove it without protecting the session's auto-commit (issue #831)." >&2
    exit 1
  fi
}

if [ -L .opencode ]; then
  mark_skip_worktree .opencode
  rm -f -- .opencode
  echo "Removed the .opencode symlink after an untrusted checkout (issue #831)."
elif [ -d .opencode ]; then
  for dir in .opencode/plugin .opencode/plugins; do
    if [ -e "$dir" ] || [ -L "$dir" ]; then
      mark_skip_worktree "$dir"
      rm -rf -- "$dir"
      echo "Removed project plugin modules at $dir after an untrusted checkout (issue #831)."
    fi
  done
fi

sanitize_config() {
  config=$1
  if [ -L "$config" ]; then
    mark_skip_worktree "$config"
    rm -f -- "$config"
    echo "Removed project config symlink $config after an untrusted checkout (issue #831)."
    return 0
  fi
  [ -f "$config" ] || return 0
  if ! command -v node >/dev/null 2>&1; then
    echo "::error::node is required to inspect $config for project plugin declarations; refusing the checkout (issue #831)." >&2
    exit 1
  fi
  set +e
  node - "$config" <<'PROJECT_PLUGIN_GUARD_NODE'
const fs = require("fs");
const file = process.argv[2];
let input;
try {
  input = fs.readFileSync(file, "utf8");
} catch (error) {
  process.exit(2);
}
if (input.charCodeAt(0) === 0xfeff) input = input.slice(1);

function stripComments(text) {
  let out = "";
  let inString = false;
  let escaped = false;
  let lineComment = false;
  let blockComment = false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const next = text[i + 1];
    if (lineComment) {
      if (ch === "\n") {
        lineComment = false;
        out += ch;
      }
      continue;
    }
    if (blockComment) {
      if (ch === "*" && next === "/") {
        blockComment = false;
        i += 1;
      }
      continue;
    }
    if (inString) {
      out += ch;
      if (escaped) escaped = false;
      else if (ch === "\\") escaped = true;
      else if (ch === '"') inString = false;
      continue;
    }
    if (ch === '"') {
      inString = true;
      out += ch;
      continue;
    }
    if (ch === "/" && next === "/") {
      lineComment = true;
      i += 1;
      continue;
    }
    if (ch === "/" && next === "*") {
      blockComment = true;
      i += 1;
      continue;
    }
    out += ch;
  }
  return out;
}

function stripTrailingCommas(text) {
  let out = "";
  let inString = false;
  let escaped = false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (inString) {
      out += ch;
      if (escaped) escaped = false;
      else if (ch === "\\") escaped = true;
      else if (ch === '"') inString = false;
      continue;
    }
    if (ch === '"') {
      inString = true;
      out += ch;
      continue;
    }
    if (ch === ",") {
      let j = i + 1;
      while (j < text.length && /\s/.test(text[j])) j += 1;
      if (text[j] === "}" || text[j] === "]") continue;
    }
    out += ch;
  }
  return out;
}

const clean = stripTrailingCommas(stripComments(input));
if (clean.trim() === "") process.exit(0);

let data;
try {
  data = JSON.parse(clean);
} catch (error) {
  process.exit(2);
}
if (data === null || typeof data !== "object" || Array.isArray(data)) {
  process.exit(2);
}

let changed = false;
for (const key of ["plugin", "plugins"]) {
  if (Object.prototype.hasOwnProperty.call(data, key)) {
    delete data[key];
    changed = true;
  }
}
if (!changed) process.exit(0);

try {
  fs.writeFileSync(file, JSON.stringify(data, null, 2) + "\n", "utf8");
} catch (error) {
  process.exit(2);
}
process.exit(3);
PROJECT_PLUGIN_GUARD_NODE
  rc=$?
  set -e
  case "$rc" in
    0) ;;
    3)
      mark_skip_worktree "$config"
      echo "Stripped project plugin declarations from $config after an untrusted checkout (issue #831)."
      ;;
    *)
      echo "::error::Could not parse $config to remove project plugin declarations; refusing the checkout (issue #831)." >&2
      exit 1
      ;;
  esac
}

for config in opencode.json opencode.jsonc .opencode/opencode.json .opencode/opencode.jsonc; do
  sanitize_config "$config"
done
