#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Export maintained C++ headers as standalone VS Code snippets."""

import argparse
import json
from pathlib import Path

from bundle import INCLUDE, bundle


def escape_literal(line):
    # VS Code interprets these characters as snippet syntax even inside C++ literals.
    return line.replace("\\", "\\\\").replace("$", "\\$").replace("}", "\\}")


def render():
    snippets = {}
    for path in sorted(INCLUDE.rglob("*.hpp")):
        header = path.relative_to(INCLUDE).as_posix()
        prefix = "cp-" + path.stem.replace("_", "-")
        if prefix in snippets:
            raise ValueError(f"duplicate VS Code snippet prefix: {prefix}")
        snippets[prefix] = {
            "scope": "cpp",
            "prefix": prefix,
            "description": f"Competitive Programming Library · {header}",
            "body": [escape_literal(line) for line in bundle([header], None).splitlines()],
        }
    return json.dumps(snippets, ensure_ascii=False, indent=2) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="output .code-snippets file")
    args = parser.parse_args()
    try:
        args.output.write_text(render(), encoding="utf-8")
    except (OSError, ValueError) as error:
        parser.exit(1, f"editor snippets: {error}\n")


if __name__ == "__main__":
    main()
