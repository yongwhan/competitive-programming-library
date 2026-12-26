#!/usr/bin/env bash
set -euo pipefail

template_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
for letter in {A..L}; do
  cp "$template_dir/contest_template.cpp" "$letter.cpp"
done
