#!/usr/bin/env bash
# Compiles and runs every test_*.cpp found recursively under this directory.
# Usage: ./run_tests.sh [subdir]     e.g. ./run_tests.sh ds
# Exits nonzero if any test fails to compile or fails at runtime.
set -u

LIB_DIR="$(cd "$(dirname "$0")" && pwd)"
SEARCH_DIR="$LIB_DIR/${1:-}"

CXX="${CXX:-clang++}"
CXXFLAGS="-std=c++17 -O2 -Wall -Wextra"

pass=0
fail=0
failed_tests=()

tests="$(find "$SEARCH_DIR" -type f -name 'test_*.cpp' | sort)"
if [ -z "$tests" ]; then
    echo "No tests found under $SEARCH_DIR"
    exit 1
fi

while IFS= read -r src; do
    name="$(basename "$src" .cpp)"
    bin="/tmp/$name"
    rel="${src#$LIB_DIR/}"
    if ! "$CXX" $CXXFLAGS -o "$bin" "$src" 2> "/tmp/$name.compile.log"; then
        echo "FAIL (compile) $rel"
        sed 's/^/    /' "/tmp/$name.compile.log"
        fail=$((fail + 1)); failed_tests+=("$rel")
        continue
    fi
    if [ -s "/tmp/$name.compile.log" ]; then
        echo "WARN (compiler warnings) $rel"
        sed 's/^/    /' "/tmp/$name.compile.log"
    fi
    if out="$("$bin")"; then
        echo "PASS $rel"
        pass=$((pass + 1))
    else
        echo "FAIL (runtime) $rel"
        [ -n "$out" ] && printf '%s\n' "$out" | sed 's/^/    /'
        fail=$((fail + 1)); failed_tests+=("$rel")
    fi
done <<< "$tests"

echo
echo "Summary: $pass passed, $fail failed"
if [ "$fail" -gt 0 ]; then
    for t in "${failed_tests[@]}"; do echo "  FAILED: $t"; done
    exit 1
fi
