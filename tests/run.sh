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

python3 "$root/tools/catalog.py" check
python3 "$root/tests/check_codebook.py"
python3 "$root/tests/check_editor_snippets.py" "$root/editor/cp.code-snippets"
python3 "$root/tests/check_contest_cli.py"
if [[ -d "$root/submissions" ]]; then
  python3 "$root/tests/check_release_docs.py" "$root"
fi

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

for file in "$root/examples/"*.cpp; do
  name="${file##*/}"
  name="${name%.cpp}"
  "$compiler" "${flags[@]}" "${include[@]}" "$file" -o "$build_dir/example"
  "$build_dir/example" > "$build_dir/actual"
  diff -u "$root/tests/fixtures/$name.out" "$build_dir/actual"
done

python3 "$root/tools/reference_examples.py" "$build_dir/reference"
while IFS= read -r -d '' file; do
  "$compiler" "${flags[@]}" "${include[@]}" "$file" -o "$build_dir/example"
  "$build_dir/example" > "$build_dir/actual"
  diff -u "${file%.cpp}.out" "$build_dir/actual"
done < <(find "$build_dir/reference" -name '*.cpp' -print0)

python3 "$root/tools/bundle.py" --all -o "$build_dir/cp.hpp"
cat > "$build_dir/all.cpp" <<'EOF'
#include "cp.hpp"

bool other_translation_unit();

int main() {
    cp::DisjointSet sets(2);
    return !(sets.unite(0, 1) && other_translation_unit());
}
EOF
cat > "$build_dir/other.cpp" <<'EOF'
#include "cp.hpp"

bool other_translation_unit() {
    return cp::edit_distance("cp", "cpp") == 1;
}
EOF
"$compiler" "${flags[@]}" "$build_dir/all.cpp" "$build_dir/other.cpp" -o "$build_dir/all"
"$build_dir/all"

python3 "$root/tools/catalog.py" export "$build_dir/submissions"
if [[ -d "$root/submissions" ]]; then
  diff -qr "$root/submissions" "$build_dir/submissions"
fi
submission_flags=("${flags[@]}")
if [[ "${SANITIZE:-0}" != 1 ]]; then
  submission_flags+=(-O2 -DNDEBUG)
fi
for file in "$build_dir/submissions/"*.cpp; do
  name="${file##*/}"
  name="${name%.cpp}"
  "$compiler" "${submission_flags[@]}" "$file" -o "$build_dir/submission"
  for input in "$root/tests/fixtures/$name.in" "$root/tests/fixtures/$name".*.in; do
    if [[ -f "$input" ]]; then
      "$build_dir/submission" < "$input" > "$build_dir/actual"
      diff -u "${input%.in}.out" "$build_dir/actual"
    fi
  done
done

printf 'Library tests and examples passed (%s).\n' "$compiler"
