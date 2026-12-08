#!/usr/bin/env bash
# setup.sh - one-command setup/validation for the Random lab.
# Idempotent and safe: it never deletes anything. Run from the repo root.
#
#   bash setup.sh              # check/print status, guided prompts
#   bash setup.sh --secrets    # also write the required repo secrets (asks for values)
#   bash setup.sh --dispatch   # also dispatch the Maintainer once (first run)
#   bash setup.sh --check      # read-only status report, exit 0/1
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$REPO_ROOT"

MODE="${1:-interactive}"
DO_SECRETS=0
DO_DISPATCH=0
for arg in "$@"; do
  case "$arg" in
    --secrets) DO_SECRETS=1 ;;
    --dispatch) DO_DISPATCH=1 ;;
    --check) MODE=check ;;
  esac
done

need() { command -v "$1" >/dev/null 2>&1 || { echo "MISSING: $1 - install it first."; return 1; }; }
status() { printf '%-34s %s\n' "$1" "$2"; }

echo "== Random Lab setup =="
echo

ok=1

# 1. Tools
for tool in git gh; do
  if need "$tool"; then status "$tool" "ok"; else ok=0; fi
done

# 2. Repo files (the lab body). Agent prompts are derived from the
# REGISTRY.md roster (the prompt-file column) so a new agent cannot drift out
# of the validation set; the shared protocol docs are listed explicitly
# because they carry no roster row (issue #774).
REGISTRY_FILE=".github/agents/REGISTRY.md"
LAB_FILES=(
  "LAB.md"
  "AGENTS.md"
  "progress"
  ".github/agents/REGISTRY.md"
  ".github/agents/CREATING_AGENTS.md"
  ".github/agents/delegation.md"
  ".github/agents/skills.md"
  ".github/agents/quality-gates.md"
  ".github/agents/continuous-improvement.md"
  ".github/agents/decisions/README.md"
)

is_protocol_doc() {
  case "$1" in
    .github/agents/CREATING_AGENTS.md|.github/agents/delegation.md|.github/agents/skills.md|.github/agents/quality-gates.md|.github/agents/continuous-improvement.md)
      return 0 ;;
  esac
  return 1
}

REGISTRY_PROMPTS=()
registry_rows=0
registry_path_rows=0
registry_unique_rows=0
if [ -f "$REGISTRY_FILE" ]; then
  # Parse the roster table row by row. GFM makes leading and trailing pipes
  # optional, so header, delimiter, and data rows are recognized with or
  # without them; a data row may be indented. Each row must carry exactly one
  # agent prompt path and it must be the row's last cell. The parser stops at
  # the first blank line or block-level line after the table, so an unrelated
  # later table is never counted as roster rows (review round 1 findings
  # F3/F4, Tester findings F1/F2/F4).
  while IFS="$(printf '\t')" read -r tag value; do
    case "$tag" in
      PROMPT)
        REGISTRY_PROMPTS+=("$value")
        LAB_FILES+=("$value")
        ;;
      COUNT) registry_rows="$value" ;;
      PATHS) registry_path_rows="$value" ;;
      UNIQUE) registry_unique_rows="$value" ;;
    esac
  done < <(awk '
    BEGIN { state = 0; finished = 0; rows = 0; path_rows = 0; unique = 0 }
    function trim(s) {
      gsub(/^[[:space:]]+|[[:space:]]+$/, "", s)
      return s
    }
    function is_separator(line,    s, n, i, cells) {
      s = line
      sub(/^[[:space:]]+/, "", s)
      sub(/^\|/, "", s)
      sub(/[[:space:]]+$/, "", s)
      sub(/\|$/, "", s)
      sub(/[[:space:]]+$/, "", s)
      if (s == "") return 0
      n = split(s, cells, /\|/)
      for (i = 1; i <= n; i++) {
        if (trim(cells[i]) !~ /^:?-+:?$/) return 0
      }
      return 1
    }
    function is_header(line) {
      return index(line, "|") > 0 && tolower(line) ~ /prompt[[:space:]]+file/
    }
    function starts_block(line) {
      if (line ~ /^[[:space:]]*\|/) return 0
      return line ~ /^[[:space:]]*(#|>|```|~~~|<|\*[[:space:]]|-[[:space:]]|\+[[:space:]]|[0-9]+[.)][[:space:]])/
    }
    function count_paths(cell,    rest, n) {
      rest = cell
      n = 0
      while (match(rest, /\.github\/agents\/[A-Za-z0-9_.-]+\.md/)) {
        n++
        rest = substr(rest, RSTART + RLENGTH)
      }
      return n
    }
    {
      if (finished) next
      if (state == 0) {
        if (is_header($0)) state = 1
        next
      }
      if (state == 1) {
        if (is_separator($0)) {
          state = 2
          next
        }
        state = is_header($0) ? 1 : 0
        next
      }
      if ($0 ~ /^[[:space:]]*$/) { finished = 1; next }
      if (starts_block($0)) { finished = 1; next }
      if (index($0, "|") == 0) { finished = 1; next }
      rows++
      line = $0
      sub(/^[[:space:]]*\|/, "", line)
      sub(/[[:space:]]+$/, "", line)
      sub(/\|[[:space:]]*$/, "", line)
      n = split(line, cells, /\|/)
      row_paths = 0
      row_path = ""
      for (i = 1; i <= n; i++) {
        cell = trim(cells[i])
        gsub(/`/, "", cell)
        cell = trim(cell)
        row_paths += count_paths(cell)
      }
      last = trim(cells[n])
      gsub(/`/, "", last)
      last = trim(last)
      if (last ~ /^\.github\/agents\/[A-Za-z0-9_.-]+\.md$/) {
        row_path = last
      }
      if (row_paths == 1 && last == row_path) {
        path_rows++
        if (!(row_path in seen)) {
          seen[row_path] = 1
          unique++
          print "PROMPT\t" row_path
        }
      }
      next
    }
    END {
      print "COUNT\t" rows
      print "PATHS\t" path_rows
      print "UNIQUE\t" unique
    }
  ' "$REGISTRY_FILE")
fi

for f in "${LAB_FILES[@]}"; do
  if [ -e "$f" ]; then
    status "$f" "ok"
  else
    status "$f" "MISSING (lab incomplete)"
    ok=0
  fi
done

# 2b. Registry consistency: every prompt file on disk (hidden files included)
# must carry a roster row and therefore be validated, and every roster table
# data row must carry exactly one distinct prompt path in its last cell (a
# stray path in any other cell is rejected).
if [ -f "$REGISTRY_FILE" ]; then
  for prompt_file in .github/agents/*.md .github/agents/.[!.]*.md .github/agents/..?*.md; do
    [ -e "$prompt_file" ] || continue
    if [ "$prompt_file" = "$REGISTRY_FILE" ]; then
      continue
    fi
    if is_protocol_doc "$prompt_file"; then
      continue
    fi
    registered=0
    if [ "${#REGISTRY_PROMPTS[@]}" -gt 0 ]; then
      for known in "${REGISTRY_PROMPTS[@]}"; do
        if [ "$known" = "$prompt_file" ]; then
          registered=1
          break
        fi
      done
    fi
    if [ "$registered" -eq 0 ]; then
      status "$prompt_file" "UNREGISTERED (add a REGISTRY.md roster row)"
      ok=0
    fi
  done
  if [ "$registry_rows" -ne "$registry_path_rows" ] \
     || [ "$registry_path_rows" -ne "$registry_unique_rows" ]; then
    status "$REGISTRY_FILE" "INCONSISTENT (roster rows need exactly one distinct prompt path each)"
    ok=0
  fi
fi

# 3. Workflows
LAB_WORKFLOWS=(
  ".github/workflows/maintainer.yml"
  ".github/workflows/ideate.yml"
  ".github/workflows/opencode.yml"
  ".github/workflows/opencode-review.yml"
  ".github/workflows/opencode-test.yml"
  ".github/workflows/opencode-eval.yml"
  ".github/workflows/opencode-recover.yml"
  ".github/workflows/opencode-peros-test.yml"
  ".github/workflows/opencode-pr-trigger.yml"
  ".github/workflows/lab.yml"
  ".github/workflows/curator.yml"
  ".github/workflows/auditor.yml"
  ".github/workflows/pages.yml"
)
for f in "${LAB_WORKFLOWS[@]}"; do
  if [ -e "$f" ]; then
    status "$f" "ok"
  else
    status "$f" "MISSING (workflow missing)"
    ok=0
  fi
done

echo
if [ "$ok" -eq 0 ]; then
  echo "Lab files/workflows are incomplete - fix the MISSING items before continuing."
  [ "$MODE" = "check" ] && exit 1
fi

# 4. Secrets
# Resolve the target repository from GITHUB_REPOSITORY or a recognized
# github.com origin URL only. Local paths, file:// remotes, and non-GitHub
# hosts are rejected so a secret write or dispatch can never silently target
# an unrelated repository (issue #799 evaluator finding F1).
valid_repo_slug() {
  local slug="$1" owner
  [[ "$slug" =~ ^[A-Za-z0-9._-]+/[A-Za-z0-9._-]+$ ]] || return 1
  # GitHub owners cannot start with a dot, so dot-leading owners such as
  # `.git` and `...` are path-like text, not repositories.
  owner="${slug%%/*}"
  case "$owner" in
    .*) return 1 ;;
  esac
  case "$slug" in
    */.|*/..) return 1 ;;
  esac
  return 0
}

resolve_github_repo() {
  local url="$1" scheme rest authority path owner repo
  url="${url%/}"
  case "$url" in
    git@github.com:*)
      path="${url#git@github.com:}"
      ;;
    *://*)
      scheme="${url%%://*}"
      rest="${url#*://}"
      authority="${rest%%/*}"
      path="${rest#*/}"
      # Validate the whole unstripped authority in one anchored match. A
      # query or fragment must never smuggle an `@github.com` suffix past the
      # host check: `https://evil.invalid?x@github.com/owner/repo` is not
      # github.com, and stripping to the last `@` would accept it (review
      # round-4 finding F1).
      case "$scheme" in
        https|http)
          # Credentialed HTTP(S) userinfo is not percent-decoded by curl, so
          # the host stays github.com and the existing form is safe.
          if ! [[ "$authority" =~ ^([^@/?#[:space:]]+@)?github\.com(:[0-9]{1,5})?$ ]]; then
            return 1
          fi
          ;;
        ssh)
          # Git percent-decodes the SSH authority before it splits user and
          # host, so `ssh://evil.com%2f@github.com/owner/repo` reaches the
          # host `evil.com` while the raw text still ends in `@github.com`.
          # Only a plain safe username is accepted here (review round-7
          # finding F1).
          if ! [[ "$authority" =~ ^([A-Za-z0-9._-]+@)?github\.com(:[0-9]{1,5})?$ ]]; then
            return 1
          fi
          ;;
        git)
          # git:// has no userinfo: git treats `user@github.com` as the whole
          # hostname, so `git://evil.invalid@github.com/owner/repo` is not a
          # github.com origin (review round-5 finding F1).
          if ! [[ "$authority" =~ ^github\.com(:[0-9]{1,5})?$ ]]; then
            return 1
          fi
          ;;
        *) return 1 ;;
      esac
      ;;
    *)
      return 1
      ;;
  esac
  case "$path" in
    */*) ;;
    *) return 1 ;;
  esac
  # The single trailing slash was already stripped from `url` above. Do not
  # strip a second one here: `github.com/a//` would otherwise collapse to the
  # plausible but wrong slug `a/a` (review finding F1, 2026-11-03).
  owner="${path%/*}"
  repo="${path##*/}"
  repo="${repo%.git}"
  valid_repo_slug "$owner/$repo" || return 1
  printf '%s/%s\n' "$owner" "$repo"
}

REPO="${GITHUB_REPOSITORY:-}"
if [ -n "$REPO" ] && ! valid_repo_slug "$REPO"; then
  echo "warning: GITHUB_REPOSITORY is not a valid owner/repo slug; ignoring it and trying the origin remote."
  REPO=""
fi
origin_url="$(git remote get-url origin 2>/dev/null || true)"
if [ -z "$REPO" ] && [ -n "$origin_url" ]; then
  REPO="$(resolve_github_repo "$origin_url" || true)"
  if [ -z "$REPO" ]; then
    echo "warning: could not determine the GitHub repo from the origin remote (only github.com HTTPS/HTTP, SSH, and git URLs are recognized; set GITHUB_REPOSITORY for other hosts). Target repo unknown; secret and dispatch steps will be skipped."
  fi
elif [ -z "$REPO" ]; then
  echo "warning: could not determine the GitHub repo (no GITHUB_REPOSITORY and no origin remote). Target repo unknown; secret and dispatch steps will be skipped."
fi

if [ -n "$REPO" ]; then
  echo "Target repo: $REPO"
  if command -v gh >/dev/null 2>&1; then
    echo "-- secrets currently set (names only) --"
    if secret_list="$(gh secret list --repo "$REPO" 2>&1)"; then
      printf '%s\n' "$secret_list" | awk 'NR==1 || $1 ~ /OPENCODE|BOT/'
    else
      echo "warning: could not list secrets for $REPO (check gh auth and repo access)."
      printf '%s\n' "$secret_list" | sed 's/^/  /'
    fi
    echo
  fi
fi

if [ "$DO_SECRETS" -eq 1 ]; then
  if [ -n "$REPO" ]; then
    echo "== Writing required secrets =="
    set_gh_secret() {
      local name="$1" desc="$2" value
      if [ -n "${!name:-}" ]; then
        value="${!name}"
      else
        read -r -s -p "$desc: " value
        echo
        [ -z "$value" ] && { echo "skipped (empty)"; return; }
      fi
      printf '%s' "$value" | gh secret set "$name" --repo "$REPO"
      echo "$name set."
    }
    set_gh_secret OPENCODE_API_KEY "opencode API key (OPENCODE_API_KEY)"
    set_gh_secret OPENCODE_PAT "GitHub PAT for /oc triggers (OPENCODE_PAT)"
  else
    echo "Skipping secrets: the target repo is unresolved (see the warning above)."
  fi
else
  echo "Skipping secrets (pass --secrets to set OPENCODE_API_KEY and OPENCODE_PAT)."
fi

# 5. Branch protection guidance (needs admin; print, don't apply)
echo
echo "== Branch protection on main (requires admin - apply manually or via API) =="
echo "  • Require a pull request before merging"
echo "  • Require approvals: the Reviewer's clean report is the gate (the bot merges only reviewed, approved PRs)"
echo "  • Do NOT require status checks on bot runs you want to stay auto (held runs are auto-approved)"
echo

# 6. First run
if [ "$DO_DISPATCH" -eq 1 ]; then
  if [ -z "$REPO" ]; then
    echo "Skipping dispatch: the target repo is unresolved (see the warning above)."
  elif ! command -v gh >/dev/null 2>&1; then
    echo "Skipping dispatch: gh is not installed."
  else
    echo "== Dispatching the Maintainer (first run - approval-exempt) =="
    gh workflow run maintainer.yml --repo "$REPO"
    echo "Dispatched. Watch it at https://github.com/$REPO/actions"
  fi
fi

echo
echo "== Onboarding =="
echo "• GitHub holds workflow runs on the bot's PRs; approve them when asked."
echo "  opencode.yml auto-approves held runs after every push; if it cannot, a"
echo "  comment asks you to click Approve - do that once and the loop resumes."
echo "• Trigger the lab from issue or PR comments: /oc build …, /oc continue,"
echo "  /oc fix, /oc architect, /oc plan, /oc research, /oc ideate, /oc review,"
echo "  /oc test, /oc test-linux, /oc test-macos, /oc test-windows, /oc eval,"
echo "  /oc lab, /oc auditor, /oc curate, /oc design, /oc design-ux,"
echo "  /oc design-visual, /oc design-motion, /oc maintainer, /oc recover,"
echo "  /oc approve-test, or /oc help (see AGENTS.md and REGISTRY.md)."
echo "  Review, test, and eval require an open PR; /oc approve-test is the"
echo "  Tester approval marker published by the test workflow."
echo "• Undo anytime: bash shutdown.sh"
echo
echo "Setup/validation done."