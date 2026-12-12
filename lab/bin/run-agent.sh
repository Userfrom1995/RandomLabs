#!/usr/bin/env bash
# run-agent.sh - run one opencode session and classify how it ended.
#
#   run-agent.sh PROMPT_FILE EXPECTED_OUTPUT LOG_FILE
#
# Tries each model in lab/models.txt in order. A session counts as done when
# EXPECTED_OUTPUT exists afterwards (even if the CLI exited nonzero or hit the
# time limit after writing it).
#
# Exit codes:
#   0   session done, EXPECTED_OUTPUT written
#   75  every model was unavailable for provider reasons (quota, rate limit,
#       blocked network, retired model): the lab skips this cycle quietly
#   1   the session ran but failed (crash, time limit, no output)
#
# Environment:
#   SESSION_MINUTES   wall-clock limit per attempt (default 60)
#   OPENCODE_BIN      opencode executable (default: opencode)
#   LAB_ROOT          repository checkout the session works in
#   LAB_MODELS_FILE   model ladder (default: ../models.txt next to this script)
set -uo pipefail

prompt_file=${1:?prompt file}
expected=${2:?expected output file}
log=${3:?log file}
minutes=${SESSION_MINUTES:-60}
opencode_bin=${OPENCODE_BIN:-opencode}
# The session works in LAB_ROOT (the checkout). This script itself may run
# from a trusted copy elsewhere, so the model list is read next to it.
root=${LAB_ROOT:-$(cd "$(dirname "$0")/../.." && pwd)}
models_file=${LAB_MODELS_FILE:-$(cd "$(dirname "$0")/.." && pwd)/models.txt}

[ -f "$prompt_file" ] || { echo "run-agent: missing prompt $prompt_file" >&2; exit 1; }
mapfile -t models < <(sed -e 's/#.*//' -e 's/[[:space:]]//g' "$models_file" | grep .)
[ "${#models[@]}" -gt 0 ] || { echo "run-agent: no models in $models_file" >&2; exit 1; }

: > "$log"
# Provider-side failures: nothing about our work is wrong, so they are never
# reported as lab failures. Matched against the attempt log only.
provider_re='Model not found|Free usage limit reached|FreeUsageLimitError|FreeTierError|free tier can only be used|free models aren.t available from your current network|Detect Abuse Traffic|Rate limit exceeded|Insufficient account funds|Upstream request failed|Internal Server Error|Bad Gateway|Service Unavailable|Gateway Timeout|is overloaded'

message="Read the file $(realpath --relative-to="$root" "$prompt_file") in this repository and follow it exactly. It is your complete brief for this session."

provider_failures=0
for model in "${models[@]}"; do
  rm -f "$expected"
  attempt_log=$(mktemp)
  echo "::group::opencode session with $model"
  echo "run-agent: model=$model limit=${minutes}m" | tee -a "$log"
  (cd "$root" && timeout --kill-after=60 "${minutes}m" \
      "$opencode_bin" run --model "$model" "$message") >"$attempt_log" 2>&1
  status=$?
  # Keep the CI log readable: the full transcript goes to the log file.
  tail -n 60 "$attempt_log"
  echo "::endgroup::"
  cat "$attempt_log" >> "$log"

  if [ -s "$expected" ]; then
    echo "run-agent: done with $model (cli exit $status)" | tee -a "$log"
    rm -f "$attempt_log"
    echo "$model" > "$expected.model"
    exit 0
  fi

  if [ "$status" -eq 124 ] || [ "$status" -eq 137 ]; then
    echo "run-agent: $model hit the ${minutes}-minute limit without finishing" | tee -a "$log"
    rm -f "$attempt_log"
    exit 1
  fi

  if tail -n 400 "$attempt_log" | grep -Eq "$provider_re"; then
    reason=$(tail -n 400 "$attempt_log" | grep -Eo "$provider_re" | tail -n 1)
    echo "run-agent: provider unavailable for $model ($reason); trying the next model" | tee -a "$log"
    provider_failures=$((provider_failures + 1))
    rm -f "$attempt_log"
    continue
  fi

  echo "run-agent: $model session ended (exit $status) without writing $expected" | tee -a "$log"
  rm -f "$attempt_log"
  exit 1
done

echo "run-agent: all ${#models[@]} models unavailable ($provider_failures provider failures); skipping" | tee -a "$log"
exit 75
