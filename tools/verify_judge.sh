#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
if [[ $# -lt 1 || $# -gt 2 ]]; then
  echo "Usage: $0 LIBRARY_CHECKER_CHECKOUT [CATEGORY|CATEGORY/PROBLEM]" >&2
  exit 2
fi
upstream="$(cd "$1" && pwd)"
selection="${2:-}"
compiler="${CXX:-g++}"
build="$(mktemp -d)"
trap 'rm -rf "$build"' EXIT
total=0
python3 "$root/tools/catalog.py" upstream > "$build/problems"

while IFS= read -r problem; do
  if [[ -n "$selection" && "$problem" != "$selection" && "$problem" != "$selection/"* ]]; then
    continue
  fi
  name="${problem##*/}"
  python3 "$root/tools/catalog.py" export "$build" "$name"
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
    "$build/submission" < "$input" > "$build/actual.out"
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
