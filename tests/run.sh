#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
compiler="${CXX:-c++}"
flags=(-std=c++17 -Wall -Wextra -Werror -pedantic)
if [[ "${SANITIZE:-0}" == 1 ]]; then
  flags+=(-g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
fi
include=(-I"$root/include")

# Compile each public header independently so transitive includes cannot hide a dependency.
while IFS= read -r -d '' header; do
  relative="${header#"$root/include/"}"
  printf '#include "%s"\n' "$relative" |
    "$compiler" "${flags[@]}" "${include[@]}" -x c++ -fsyntax-only -
done < <(find "$root/include" -name '*.hpp' -print0)

for file in "$root/tests/"*.cpp; do
  "$compiler" "${flags[@]}" "${include[@]}" "$file" -o "$build_dir/test"
  "$build_dir/test"
done

"$compiler" "${flags[@]}" "${include[@]}" "$root/examples/dynamic_connectivity.cpp" -o "$build_dir/connectivity"
printf 'true\nfalse\n' > "$build_dir/connectivity.expected"
"$build_dir/connectivity" > "$build_dir/connectivity.actual"
diff -u "$build_dir/connectivity.expected" "$build_dir/connectivity.actual"

"$compiler" "${flags[@]}" "${include[@]}" "$root/examples/bipartite_matching.cpp" -o "$build_dir/matching"
printf '2\n' > "$build_dir/matching.expected"
"$build_dir/matching" > "$build_dir/matching.actual"
diff -u "$build_dir/matching.expected" "$build_dir/matching.actual"

python3 "$root/tools/bundle.py" --all -o "$build_dir/cp.hpp"
printf '#include "cp.hpp"\nint main() { cp::DisjointSet sets(2); return !sets.unite(0, 1); }\n' \
  > "$build_dir/all.cpp"
"$compiler" "${flags[@]}" "$build_dir/all.cpp" -o "$build_dir/all"
"$build_dir/all"

while IFS= read -r problem; do
  printf '%s\n' "${problem##*/}"
done < "$root/tests/library-checker.txt" | LC_ALL=C sort > "$build_dir/judge.manifest"
for file in "$root/examples/library-checker/"*.cpp; do
  name="${file##*/}"
  name="${name%.cpp}"
  printf '%s\n' "$name" >> "$build_dir/judge.adapters"
  python3 "$root/tools/bundle.py" --source "$file" -o "$build_dir/submission.cpp"
  "$compiler" "${flags[@]}" "$build_dir/submission.cpp" -o "$build_dir/submission"
  "$build_dir/submission" < "$root/tests/fixtures/$name.in" > "$build_dir/actual"
  diff -u "$root/tests/fixtures/$name.out" "$build_dir/actual"
done

LC_ALL=C sort "$build_dir/judge.adapters" > "$build_dir/judge.sorted"
diff -u "$build_dir/judge.manifest" "$build_dir/judge.sorted"

printf 'Library tests and examples passed (%s).\n' "$compiler"
