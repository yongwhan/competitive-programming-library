#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
compiler="${CXX:-c++}"
header=""
jobs=1
while [[ $# -ne 0 ]]; do
  case "$1" in
    --header)
      [[ $# -ge 2 && -z "$header" && -n "$2" && "$2" != --* ]] || break
      header="$2"
      ;;
    --jobs)
      [[ $# -ge 2 && "$2" =~ ^[1-9][0-9]{0,3}$ ]] || break
      jobs="$2"
      ;;
    *) break ;;
  esac
  shift 2
done
if [[ $# -ne 0 ]]; then
  printf 'Usage: %s [--header TOPIC/NAME.hpp] [--jobs N]\n' "$0" >&2
  exit 2
fi

flags=(-std=c++17 -Wall -Wextra -Werror -pedantic)
if [[ "${SANITIZE:-0}" == 1 ]]; then
  flags+=(-g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
fi
include=(-I"$root/include")

scheduled=0
completed=0
failed=0
pids=()

collect() {
  local slot=$((completed % jobs))
  if ! wait "${pids[slot]}"; then
    failed=1
    cat "$build_dir/job-$slot/command" >&2
    cat "$build_dir/job-$slot/log" >&2
  else
    cat "$build_dir/job-$slot/log"
  fi
  completed=$((completed + 1))
}

drain() {
  while (( completed < scheduled )); do
    collect
  done
  if (( failed )); then
    exit 1
  fi
}

queue() {
  if (( scheduled - completed == jobs )); then
    collect
    if (( failed )); then
      drain
    fi
  fi
  local slot=$((scheduled % jobs))
  local job_dir="$build_dir/job-$slot"
  mkdir -p "$job_dir"
  printf 'Failed check: %s\n' "$*" > "$job_dir/command"
  ( "$@" ) > "$job_dir/log" 2>&1 &
  pids[slot]=$!
  scheduled=$((scheduled + 1))
}

check_header() {
  printf '#include "%s"\n' "$1" |
    "$compiler" "${flags[@]}" "${include[@]}" -x c++ -fsyntax-only -
}

check_regression() {
  "$compiler" "${flags[@]}" "${include[@]}" "$1" -o "$job_dir/test"
  "$job_dir/test"
}

check_example() {
  local program="$1" expected="$2"
  shift 2
  "$compiler" "${flags[@]}" "$@" "$program" -o "$job_dir/example"
  "$job_dir/example" > "$job_dir/actual"
  diff -u "$expected" "$job_dir/actual"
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
  queue check_header "$header"
  while IFS= read -r name; do
    printf 'Checking regression %s\n' "$name"
    queue check_regression "$root/tests/$name"
  done < "$build_dir/tests"
  python3 "$root/tools/reference_examples.py" "$build_dir/reference" "$header" --standalone
  queue check_example "$build_dir/reference/${header%.hpp}.cpp" "$build_dir/reference/${header%.hpp}.out"
  ids=()
  while IFS= read -r name; do
    ids+=("$name")
  done < "$build_dir/ids"
  python3 "$root/tools/catalog.py" export "$build_dir/submissions" "${ids[@]}"
  if [[ -d "$root/submissions" ]]; then
    for name in "${ids[@]}"; do
      diff -u "$root/submissions/$name.cpp" "$build_dir/submissions/$name.cpp"
    done
  fi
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
    queue check_header "${path#"$root/include/"}"
  done < <(find "$root/include" -name '*.hpp' -print0)

  for file in "$root/tests/"*.cpp; do
    queue check_regression "$file"
  done

  for file in "$root/examples/"*.cpp; do
    name="${file##*/}"
    queue check_example "$file" "$root/tests/fixtures/${name%.cpp}.out" "${include[@]}"
  done

  python3 "$root/tools/reference_examples.py" "$build_dir/reference" --standalone
  while IFS= read -r -d '' file; do
    queue check_example "$file" "${file%.cpp}.out"
  done < <(find "$build_dir/reference" -name '*.cpp' -print0)

  drain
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
check_submission() {
  local file="$1"
  local name="${file##*/}"
  name="${name%.cpp}"
  "$compiler" "${submission_flags[@]}" "$file" -o "$job_dir/submission"
  if grep -Fxq "$name" "$build_dir/interactive"; then
    fixtures=(--fixture "$root/tests/fixtures/$name.in" "$root/tests/fixtures/$name.out")
    for input in "$root/tests/fixtures/$name".*.in; do
      if [[ -f "$input" ]]; then
        fixtures+=(--fixture "$input" "${input%.in}.out")
      fi
    done
    python3 "$root/tests/check_adapter_oracle.py" "$name" "$job_dir/submission" "${fixtures[@]}"
  else
    for input in "$root/tests/fixtures/$name.in" "$root/tests/fixtures/$name".*.in; do
      if [[ -f "$input" ]]; then
        "$job_dir/submission" < "$input" > "$job_dir/actual"
        diff -u "${input%.in}.out" "$job_dir/actual"
      fi
    done
  fi
  if grep -Fxq "$name" "$build_dir/oracles"; then
    python3 "$root/tests/check_adapter_oracle.py" "$name" "$job_dir/submission"
  fi
}
for file in "$build_dir/submissions/"*.cpp; do
  queue check_submission "$file"
done
drain

if [[ -n "$header" ]]; then
  printf 'Focused checks passed for %s (%s).\n' "$header" "$compiler"
else
  printf 'Library tests and examples passed (%s).\n' "$compiler"
fi
