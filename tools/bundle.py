#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Inline maintained C++ headers into a header or a submission source."""

import argparse
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
INCLUDE = ROOT / "include"
LOCAL_INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"\s*(?://.*)?$')

SOURCE_CONDITIONAL = re.compile(r"^\s*#\s*(if|ifdef|ifndef|endif)\b")


def bundle(headers, source):
    available = {
        path.relative_to(INCLUDE).as_posix(): path
        for path in INCLUDE.rglob("*.hpp")
    }
    emitted = set()
    active = set()
    license_text = (ROOT / "LICENSES/MIT.txt").read_text().strip()
    output = ["/*\n" + license_text + "\n*/\n"]

    def append_header(name, seen):
        if name in active:
            raise ValueError(f"cyclic header dependency at {name}")
        if name in emitted or name in seen:
            return
        if name not in available:
            raise ValueError(f"unknown maintained header: {name}")
        active.add(name)
        output.append(f"\n// {name}\n")
        append_lines(available[name].read_text(), name, seen)
        active.remove(name)
        seen.add(name)

    def append_lines(content, origin, seen, source_file=False):
        depth = 0
        for line in content.splitlines():
            if source_file and (directive := SOURCE_CONDITIONAL.match(line)):
                depth += -1 if directive[1] == "endif" else 1
            match = LOCAL_INCLUDE.fullmatch(line)
            if match:
                dependency = match.group(1)
                if dependency not in available:
                    raise ValueError(f"{origin}: unsupported local include {dependency!r}")
                # A source include in an inactive branch must not suppress a later include.
                append_header(dependency, set() if depth else seen)
            else:
                output.append(line + "\n")

    for name in headers:
        append_header(name, emitted)
    if source is not None:
        output.append(f"\n// {source.name}\n")
        append_lines(source.read_text(), source.name, emitted, source_file=True)
    return "".join(output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("headers", nargs="*", help="paths relative to include/")
    parser.add_argument("--all", action="store_true", help="include every maintained header")
    parser.add_argument("--source", type=Path, help="inline the local includes of a C++ source")
    parser.add_argument("-o", "--output", type=Path, help="write to this file instead of stdout")
    args = parser.parse_args()
    if args.all and args.headers:
        parser.error("--all and explicit headers are mutually exclusive")
    if not (args.all or args.headers or args.source):
        parser.error("specify --all, a header, or --source")
    headers = args.headers
    if args.all:
        headers = sorted(path.relative_to(INCLUDE).as_posix() for path in INCLUDE.rglob("*.hpp"))
    try:
        result = bundle(headers, args.source)
        if args.output is None:
            sys.stdout.write(result)
        else:
            args.output.write_text(result, encoding="utf-8")
    except (OSError, ValueError) as error:
        parser.exit(1, f"bundle: {error}\n")


if __name__ == "__main__":
    main()
