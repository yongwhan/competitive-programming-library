#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
if [[ $# -lt 1 || $# -gt 3 ]]; then
  echo "Usage: $0 LIBRARY_CHECKER_CHECKOUT [CATEGORY|CATEGORY/PROBLEM [SOLUTION.cpp]]" >&2
  exit 2
fi
upstream="$(cd "$1" && pwd)"
selection="${2:-}"
solution="${3:-}"
shard="${JUDGE_SHARD:-}"
if [[ -n "$shard" && "$shard" != 1 && "$shard" != 2 ]]; then
  echo "JUDGE_SHARD must be 1 or 2 when set." >&2
  exit 2
fi
if [[ -n "$solution" && ( "$selection" != */* || ! -f "$solution" ) ]]; then
  echo "A custom source file requires one exact CATEGORY/PROBLEM." >&2
  exit 2
fi
compiler="${CXX:-g++}"
build="$(mktemp -d)"
trap 'rm -rf "$build"' EXIT
total=0
matched=0
python3 "$root/tools/catalog.py" upstream > "$build/problems"

while IFS= read -r problem; do
  if [[ -n "$selection" && "$problem" != "$selection" && "$problem" != "$selection/"* ]]; then
    continue
  fi
  matched=$((matched + 1))
  if [[ -n "$shard" ]] && (( (matched - 1) % 2 + 1 != shard )); then
    continue
  fi
  name="${problem##*/}"
  if [[ -n "$solution" ]]; then
    python3 "$root/tools/bundle.py" --source "$solution" -o "$build/$name.cpp"
  else
    python3 "$root/tools/catalog.py" export "$build" "$name"
  fi
  "$compiler" -O2 -std=c++17 "$build/$name.cpp" -o "$build/submission"

  # The upstream runner generates hashed inputs, reference answers, and the checker.
  if ! (
    # Match the upstream Linux runner's stack allowance for recursive reference solutions.
    if [[ "$(uname -s)" == Linux ]]; then
      ulimit -s "$(ulimit -Hs)" || exit 1
    fi
    cd "$upstream" && CXX="$compiler" python3 generate.py "$problem/info.toml"
  ) > "$build/generate.log" 2>&1; then
    cat "$build/generate.log" >&2
    exit 1
  fi

  count=0
  for input in "$upstream/$problem/in/"*.in; do
    case_name="${input##*/}"
    if [[ -n "$solution" ]]; then
      # Limit custom programs even when a local machine lacks coreutils timeout.
      if ! python3 -c '
import subprocess
import sys

try:
    sys.exit(subprocess.run(sys.argv[1:], timeout=10).returncode)
except subprocess.TimeoutExpired:
    sys.exit("Custom submission exceeded the 10-second time limit.")
' \
          "$build/submission" < "$input" > "$build/actual.out"; then
        printf 'Custom submission failed on %s/%s\n' "$name" "$case_name" >&2
        exit 1
      fi
    else
      "$build/submission" < "$input" > "$build/actual.out"
    fi
    if ! "$upstream/$problem/checker" "$input" "$build/actual.out" \
      "$upstream/$problem/out/${case_name%.in}.out" > "$build/checker.log" 2>&1; then
      printf 'Checker rejected %s/%s\n' "$name" "$case_name" >&2
      cat "$build/checker.log" >&2
      exit 1
    fi
    count=$((count + 1))
  done
  total=$((total + count))
  printf '%s: %s upstream cases passed\n' "$name" "$count"
done < "$build/problems"

if [[ "$total" == 0 ]]; then
  echo "No matching Library Checker cases" >&2
  exit 1
fi
printf 'Library Checker total: %s cases passed\n' "$total"
