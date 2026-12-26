#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT

"${CXX:-g++}" -std=gnu++17 "$root/union_find.cpp" -o "$build_dir/union-find"
printf '4 5\n1 1 2\n0 1 2\n0 2 3\n1 1 3\n1 1 4\n' | "$build_dir/union-find" > "$build_dir/actual"
printf 'NO\nYES\nNO\n' | diff -u - "$build_dir/actual"

"${CXX:-g++}" -std=gnu++17 "$root/kmp.cpp" -o "$build_dir/kmp"
"$build_dir/kmp" > "$build_dir/actual"
printf 'Match: 0\nMatch: 3\nMatch: 6\nMatch: 9\n' | diff -u - "$build_dir/actual"

"${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror -I"$root/include" \
  "$root/tests/data_structures.cpp" -o "$build_dir/data-structures"
"$build_dir/data-structures"

echo 'Reusable data structures, disjoint-set demo, and KMP smoke tests passed.'
