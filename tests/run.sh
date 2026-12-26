#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
compiler="${CXX:-c++}"
flags=(-std=c++17 -Wall -Wextra -Werror -pedantic -I"$root/include")

# Compile each public header independently so transitive includes cannot hide a dependency.
while IFS= read -r -d '' header; do
  relative="${header#"$root/include/"}"
  printf '#include "%s"\n' "$relative" |
    "$compiler" "${flags[@]}" -x c++ -fsyntax-only -
done < <(find "$root/include" -name '*.hpp' -print0)

for file in "$root/tests/"*.cpp; do
  "$compiler" "${flags[@]}" "$file" -o "$build_dir/test"
  "$build_dir/test"
done

"$compiler" "${flags[@]}" "$root/examples/dynamic_connectivity.cpp" -o "$build_dir/connectivity"
printf 'true\nfalse\n' > "$build_dir/connectivity.expected"
"$build_dir/connectivity" > "$build_dir/connectivity.actual"
diff -u "$build_dir/connectivity.expected" "$build_dir/connectivity.actual"

"$compiler" "${flags[@]}" "$root/examples/bipartite_matching.cpp" -o "$build_dir/matching"
printf '2\n' > "$build_dir/matching.expected"
"$build_dir/matching" > "$build_dir/matching.actual"
diff -u "$build_dir/matching.expected" "$build_dir/matching.actual"

printf 'Library tests and examples passed (%s).\n' "$compiler"
