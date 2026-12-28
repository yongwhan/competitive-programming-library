#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build="$(mktemp -d)"
trap 'rm -rf "$build"' EXIT

cmake -S "$root/tests/cmake" -B "$build/source" -DCP_SOURCE_DIR="$root"
cmake --build "$build/source"
(cd "$build/source" && ctest --output-on-failure)

cmake --install "$build/source" --prefix "$build/install"
mv "$build/install" "$build/relocated"

version_file="$root/VERSION"
if [[ ! -f "$version_file" ]]; then
  version_file="$root/VERSION.txt"
fi
version="$(cat "$version_file")"
cmake -S "$root/tests/cmake" -B "$build/consumer" \
  -DCMAKE_PREFIX_PATH="$build/relocated" -DCP_EXPECTED_VERSION="$version"
cmake --build "$build/consumer"
(cd "$build/consumer" && ctest --output-on-failure)
