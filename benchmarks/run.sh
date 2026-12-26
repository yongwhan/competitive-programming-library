#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
compiler="${CXX:-c++}"
repetitions="${BENCH_REPETITIONS:-1}"
if [[ ! "$repetitions" =~ ^[1-9][0-9]*$ ]]; then
  echo "BENCH_REPETITIONS must be a positive integer" >&2
  exit 2
fi
build="$(mktemp -d)"
trap 'rm -rf "$build"' EXIT
"$compiler" --version | sed -n '1p'

for file in "$root/benchmarks/"*.cpp; do
  name="${file##*/}"
  "$compiler" -std=c++17 -O3 -Wall -Wextra -Werror -pedantic -I"$root/include" "$file" -o "$build/benchmark"
  for (( i = 1; i <= repetitions; ++i )); do
    printf '%s %d/%d: ' "${name%.cpp}" "$i" "$repetitions"
    "$build/benchmark"
  done
done
