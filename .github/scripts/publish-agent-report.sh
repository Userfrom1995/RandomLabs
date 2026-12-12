#!/usr/bin/env bash
#
# publish-agent-report.sh - publish an agent's signed report as an
# owner-authored comment and verify it persisted (issue #713).
#
# Why this exists: the tester, reviewer, and per-OS agent sessions execute
# PR-controlled code, so they must not hold an issues:write token. Their
# tokens are read-only for issues; the hardcoded workflow steps own every
# comment post with the owner PAT, which is never exposed to the agent. This
# script is the shared poster: it validates the report contract, posts the
# LF-normalized body with the owner PAT, and re-fetches the comment by id to
# verify authorship and the exact body before the workflow may conclude green
# or forward a verdict.
#
# Usage: publish-agent-report.sh <target-number> <report-file> <signoff>
# Env:   GH_TOKEN           required; owner PAT (never exposed to the agent)
#        GITHUB_REPOSITORY  repo slug (owner/name), set by Actions
#
# Exit 0 only when the report exists, is signed, was posted by the owner, and
# re-fetches with the same body. Every other path exits 1 loudly.

set -u

target="${1:-}"
report="${2:-}"
signoff="${3:-}"
repo="${GITHUB_REPOSITORY:-}"
owner="${GITHUB_REPOSITORY_OWNER:-${repo%%/*}}"

if [ -z "$repo" ] || [ -z "$owner" ]; then
  echo "::error::publish-agent-report.sh: GITHUB_REPOSITORY is empty; cannot resolve the repo slug."
  exit 1
fi

case "$target" in
  ''|*[!0-9]*)
    echo "::error::publish-agent-report.sh: target '$target' is not a numeric issue/PR number."
    exit 1
    ;;
esac

if [ -z "$signoff" ]; then
  echo "::error::publish-agent-report.sh: no sign-off argument supplied; refusing to post an unverified report."
  exit 1
fi

if [ ! -s "$report" ]; then
  echo "::error::publish-agent-report.sh: report '$report' is missing or empty; the agent must write it before ending the run (issue #713)."
  exit 1
fi

normalized_report=$(mktemp) || true
if [ -z "$normalized_report" ] || [ ! -f "$normalized_report" ]; then
  echo "::error::publish-agent-report.sh: could not create the LF-normalized report copy; refusing to post without the exact-body verification (issue #713)."
  exit 1
fi
trap 'rm -f "$normalized_report"' EXIT
tr -d '\r' < "$report" > "$normalized_report"
# Issue #713 round 17: read the report once and use that exact value for both
# the post and the re-fetch comparison, so a writer racing the file after the
# post can never satisfy the exact-body check.
expected_body="$(cat "$normalized_report")"

# Issue #713 round 18: bind the report to this run's contract nonce. A blind
# or stale replacement cannot know LAB_RUN_NONCE; the publisher verifies the
# standalone line, strips it from the posted body, and never republishes the
# nonce. A process spawned by the agent can read the environment and forge
# this, so it rejects a blind replacement, not a determined in-session writer.
expected_nonce="${LAB_RUN_NONCE:-}"
nonce_count=$(printf '%s\n' "$expected_body" | awk '/^[[:space:]]*run-nonce:[[:space:]]*/ { c++ } END { print c+0 }')
nonce_value=$(printf '%s\n' "$expected_body" | awk '/^[[:space:]]*run-nonce:[[:space:]]*/ { line=$0; sub(/^[[:space:]]*run-nonce:[[:space:]]*/, "", line); print line; exit }')
if [ -n "$expected_nonce" ]; then
  if [ "$nonce_count" -ne 1 ]; then
    echo "::error::publish-agent-report.sh: report '$report' must carry exactly one 'run-nonce: <value>' line for this run (found ${nonce_count}); refusing an unbound or ambiguous report (issue #713 round 18)."
    exit 1
  fi
  if [ "$nonce_value" != "$expected_nonce" ]; then
    echo "::error::publish-agent-report.sh: report '$report' carries a run nonce that does not match this run; refusing a stale or blind replacement report (issue #713 round 18)."
    exit 1
  fi
  expected_body=$(printf '%s\n' "$expected_body" | awk '! /^[[:space:]]*run-nonce:[[:space:]]*/')
else
  if [ "$nonce_count" -ne 0 ]; then
    echo "::error::publish-agent-report.sh: report '$report' carries a run nonce but this workflow lane did not issue one; refusing an unbound report (issue #713 round 18)."
    exit 1
  fi
fi

# Issue #849/#900: screen only the shapes the real consumers read. A command
# trigger is a raw line-start or whitespace-prefixed /oc or /opencode token
# matched case-insensitively (the event lanes use GitHub's case-insensitive
# startsWith/contains predicates; a backtick is not whitespace, so a trigger
# followed by punctuation such as `/oc:` or `/opencode/foo` still matches,
# while an inline quoted marker in mid-body prose is inert). The merge gate
# reads its markers only from the first line, optionally wrapped in backticks
# (maintainer.yml tester and eval predicates), so normalize just that line.
# The old whole-body backtick-stripping scan refused legitimate signed reports
# that quoted a marker (issue #900). The first line is taken by parameter
# expansion, never a `head` pipeline, for consistency with the eval post step.
if printf '%s\n' "$expected_body" | grep -Ei '(^|[[:space:]])/(oc|opencode)' >/dev/null; then
  echo "::error::publish-agent-report.sh: report '$report' contains a command trigger; refusing to publish a report that could be consumed as a trigger (issues #713, #849, #900)."
  exit 1
fi
first_line=${expected_body%%$'\n'*}
marker_line=$(printf '%s\n' "$first_line" | sed -E 's/^[[:space:]]*`?//; s/`?[[:space:]]*$//')
if printf '%s\n' "$marker_line" | grep -E '^(eval-verdict:|/oc approve-test)' >/dev/null; then
  echo "::error::publish-agent-report.sh: report '$report' opens with the merge-gate marker; refusing to publish a report that could be consumed as a verdict (issues #713, #849, #900)."
  exit 1
fi

last_line=$(awk 'NF { line=$0 } END { print line }' <<< "$expected_body")
if [ "$last_line" != "$signoff" ]; then
  echo "::error::publish-agent-report.sh: report '$report' does not end with the required sign-off '$signoff' (last non-blank line: '$last_line'); refusing to post an unsigned report (issue #713)."
  exit 1
fi

response=$(gh api --hostname github.com "repos/${repo}/issues/${target}/comments" --raw-field body="$expected_body" 2>&1) || {
  echo "::error::publish-agent-report.sh: posting the signed report to #${target} failed: ${response}"
  exit 1
}

comment_id=$(printf '%s' "$response" | jq -r '.id // empty' 2>/dev/null || true)
if [ -z "$comment_id" ]; then
  echo "::error::publish-agent-report.sh: the GitHub API accepted the comment but returned no id; cannot verify it persisted (response head: $(printf '%s' "$response" | head -c 300))."
  exit 1
fi

fetched=$(gh api --hostname github.com "repos/${repo}/issues/comments/${comment_id}" 2>&1) || {
  echo "::error::publish-agent-report.sh: could not re-fetch posted report comment ${comment_id}: ${fetched}"
  exit 1
}
author=$(printf '%s' "$fetched" | jq -r '.user.login // empty' 2>/dev/null || true)
html_url=$(printf '%s' "$fetched" | jq -r '.html_url // empty' 2>/dev/null || true)
fetched_body=$(printf '%s' "$fetched" | jq -r '.body // empty' 2>/dev/null | tr -d '\r' || true)
fetched_last=$(printf '%s' "$fetched_body" | awk 'NF { line=$0 } END { print line }')

if [ "$author" != "$owner" ]; then
  echo "::error::publish-agent-report.sh: posted report comment ${comment_id} is authored by '${author}', not the repository owner '${owner}'; the workflow must publish with the owner PAT (issue #713)."
  exit 1
fi
if [ "$fetched_last" != "$signoff" ]; then
  echo "::error::publish-agent-report.sh: posted report comment ${comment_id} does not end with the sign-off '$signoff' (issue #713)."
  exit 1
fi
if [ "$fetched_body" != "$expected_body" ]; then
  echo "::error::publish-agent-report.sh: posted report comment ${comment_id} body differs from the LF-normalized report content (expected $(printf '%s' "$expected_body" | wc -c | tr -d ' ') bytes, stored $(printf '%s' "$fetched_body" | wc -c | tr -d ' ') bytes); the stored comment diverged from the report (issue #713)."
  exit 1
fi

echo "Verified owner-authored signed report comment ${comment_id} on #${target}: ${html_url}"
