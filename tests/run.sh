#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
compiler="${CXX:-c++}"
header=""
if [[ $# -eq 2 && "$1" == --header && -n "$2" ]]; then
  header="$2"
elif [[ $# -ne 0 ]]; then
  printf 'Usage: %s [--header TOPIC/NAME.hpp]\n' "$0" >&2
  exit 2
fi
flags=(-std=c++17 -Wall -Wextra -Werror -pedantic)
if [[ "${SANITIZE:-0}" == 1 ]]; then
  flags+=(-g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
fi
include=(-I"$root/include")

check_header() {
  printf '#include "%s"\n' "$1" |
    "$compiler" "${flags[@]}" "${include[@]}" -x c++ -fsyntax-only -
}

check_regression() {
  "$compiler" "${flags[@]}" "${include[@]}" "$1" -o "$build_dir/test"
  "$build_dir/test"
}

check_example() {
  local program="$1" expected="$2"
  shift 2
  "$compiler" "${flags[@]}" "$@" "$program" -o "$build_dir/example"
  "$build_dir/example" > "$build_dir/actual"
  diff -u "$expected" "$build_dir/actual"
}

python3 "$root/tools/catalog.py" check
python3 "$root/tools/catalog.py" oracle-ids | LC_ALL=C sort > "$build_dir/oracles"
python3 "$root/tests/check_adapter_oracle.py" --list > "$build_dir/implemented-oracles"
diff -u "$build_dir/oracles" "$build_dir/implemented-oracles"
python3 "$root/tools/catalog.py" interactive-ids | LC_ALL=C sort > "$build_dir/interactive"
python3 "$root/tests/check_adapter_oracle.py" --list-interactive > "$build_dir/implemented-interactive"
diff -u "$build_dir/interactive" "$build_dir/implemented-interactive"
if [[ -n "$header" ]]; then
  python3 "$root/tools/catalog.py" focus "$header" tests > "$build_dir/tests"
  python3 "$root/tools/catalog.py" focus "$header" submissions > "$build_dir/ids"
  check_header "$header"
  while IFS= read -r name; do
    printf 'Checking regression %s\n' "$name"
    check_regression "$root/tests/$name"
  done < "$build_dir/tests"
  python3 "$root/tools/reference_examples.py" "$build_dir/reference" "$header" --standalone
  check_example "$build_dir/reference/${header%.hpp}.cpp" "$build_dir/reference/${header%.hpp}.out"
  while IFS= read -r name; do
    python3 "$root/tools/catalog.py" export "$build_dir/submissions" "$name"
    if [[ -d "$root/submissions" ]]; then
      diff -u "$root/submissions/$name.cpp" "$build_dir/submissions/$name.cpp"
    fi
  done < "$build_dir/ids"
else
  python3 "$root/tests/check_cses_catalog.py"
  python3 "$root/tests/check_codebook.py"
  python3 "$root/tests/check_editor_snippets.py" "$root/editor/cp.code-snippets"
  if [[ "${SANITIZE:-0}" == 1 ]]; then
    python3 "$root/tests/check_contest_cli.py" --sanitize
  else
    python3 "$root/tests/check_contest_cli.py"
  fi
  python3 "$root/tests/check_interactive_judge.py"
  python3 "$root/tests/check_judge_downloads.py"
  python3 "$root/tests/test_live_release.py"
  if [[ -d "$root/submissions" ]]; then
    python3 "$root/tests/check_release_docs.py" "$root"
  fi

  while IFS= read -r -d '' path; do
    check_header "${path#"$root/include/"}"
  done < <(find "$root/include" -name '*.hpp' -print0)

  for file in "$root/tests/"*.cpp; do
    check_regression "$file"
  done

  for file in "$root/examples/"*.cpp; do
    name="${file##*/}"
    check_example "$file" "$root/tests/fixtures/${name%.cpp}.out" "${include[@]}"
  done

  python3 "$root/tools/reference_examples.py" "$build_dir/reference" --standalone
  while IFS= read -r -d '' file; do
    check_example "$file" "${file%.cpp}.out"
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
fi

submission_flags=("${flags[@]}")
if [[ "${SANITIZE:-0}" != 1 ]]; then
  submission_flags+=(-O2 -DNDEBUG)
fi
for file in "$build_dir/submissions/"*.cpp; do
  name="${file##*/}"
  name="${name%.cpp}"
  "$compiler" "${submission_flags[@]}" "$file" -o "$build_dir/submission"
  if grep -Fxq "$name" "$build_dir/interactive"; then
    fixtures=(--fixture "$root/tests/fixtures/$name.in" "$root/tests/fixtures/$name.out")
    for input in "$root/tests/fixtures/$name".*.in; do
      if [[ -f "$input" ]]; then
        fixtures+=(--fixture "$input" "${input%.in}.out")
      fi
    done
    python3 "$root/tests/check_adapter_oracle.py" "$name" "$build_dir/submission" "${fixtures[@]}"
  else
    for input in "$root/tests/fixtures/$name.in" "$root/tests/fixtures/$name".*.in; do
      if [[ -f "$input" ]]; then
        "$build_dir/submission" < "$input" > "$build_dir/actual"
        diff -u "${input%.in}.out" "$build_dir/actual"
      fi
    done
  fi
  if grep -Fxq "$name" "$build_dir/oracles"; then
    python3 "$root/tests/check_adapter_oracle.py" "$name" "$build_dir/submission"
  fi
done

if [[ -n "$header" ]]; then
  printf 'Focused checks passed for %s (%s).\n' "$header" "$compiler"
else
  printf 'Library tests and examples passed (%s).\n' "$compiler"
fi
