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


def bundle(headers, source):
    available = {
        path.relative_to(INCLUDE).as_posix(): path
        for path in INCLUDE.rglob("*.hpp")
    }
    emitted = set()
    active = set()
    license_text = (ROOT / "LICENSES/MIT.txt").read_text().strip()
    output = ["/*\n" + license_text + "\n*/\n"]

    def append_header(name):
        if name in active:
            raise ValueError(f"cyclic header dependency at {name}")
        if name in emitted:
            return
        if name not in available:
            raise ValueError(f"unknown maintained header: {name}")
        active.add(name)
        output.append(f"\n// {name}\n")
        append_lines(available[name].read_text(), name)
        active.remove(name)
        emitted.add(name)

    def append_lines(content, origin):
        for line in content.splitlines():
            match = LOCAL_INCLUDE.fullmatch(line)
            if match:
                dependency = match.group(1)
                if dependency not in available:
                    raise ValueError(f"{origin}: unsupported local include {dependency!r}")
                append_header(dependency)
            else:
                output.append(line + "\n")

    for name in headers:
        append_header(name)
    if source is not None:
        output.append(f"\n// {source.name}\n")
        append_lines(source.read_text(), source.name)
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
