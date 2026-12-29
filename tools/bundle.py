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
ANGLE_INCLUDE = re.compile(r'^\s*#\s*include\s*<([^<>]+)>\s*(?://.*)?$')

WIDE_INTEGER_HEADERS = frozenset({
    "geometry/convex_hull_3d.hpp", "geometry/convex_polygon_distance.hpp", "geometry/delaunay.hpp",
    "geometry/minimum_enclosing_circle.hpp", "geometry/polyhedron_volume.hpp",
    "geometry/minkowski_sum.hpp",
})
SOURCE_CONDITIONAL = re.compile(r"^\s*#\s*(if|ifdef|ifndef|endif)\b")
# Preserve the line count while hiding tokens that can contain fake directives.
CPP_TEXT = re.compile(
    r'//(?:\\\n|[^\n])*|/\*[\s\S]*?\*/'
    r'|R"(?P<delimiter>[^ ()\\\s]{0,16})\([\s\S]*?\)(?P=delimiter)"'
    r'|"(?:\\[\s\S]|[^"\\\n])*"'
    r"|(?<![\w'])'(?:\\[\s\S]|[^'\\\n])*'"
)


def directive_lines(content):
    masked = CPP_TEXT.sub(lambda match: re.sub(r"[^\n]", " ", match[0]), content)
    return (line.lstrip().startswith("#") for line in masked.split("\n"))


def all_headers(portable=False):
    return sorted(path.relative_to(INCLUDE).as_posix() for path in INCLUDE.rglob("*.hpp")
                  if not portable or path.relative_to(INCLUDE).as_posix() not in WIDE_INTEGER_HEADERS)


class Bundler:
    """Reuse the include inventory when exporting multiple independent bundles."""

    def __init__(self):
        self.available = {path.relative_to(INCLUDE).as_posix(): path for path in INCLUDE.rglob("*.hpp")}
        license_text = (ROOT / "LICENSES/MIT.txt").read_text(encoding="utf-8").strip()
        self.license_comment = "/*\n" + license_text + "\n*/\n"

    def bundle(self, headers, source, *, portable=False, source_text=None):
        emitted = set()
        active = set()
        output = [self.license_comment]

        def append_header(name, seen):
            if portable and name in WIDE_INTEGER_HEADERS:
                raise ValueError(f"{name} requires a compiler with 128-bit integers")
            if name in active:
                raise ValueError(f"cyclic header dependency at {name}")
            if name in emitted or name in seen:
                return
            if name not in self.available:
                raise ValueError(f"unknown maintained header: {name}")
            active.add(name)
            output.append(f"\n// {name}\n")
            append_lines(self.available[name].read_text(encoding="utf-8"), name, seen)
            active.remove(name)
            seen.add(name)

        def append_lines(content, origin, seen, source_file=False):
            depth = 0
            lines = content.split("\n")
            if lines[-1] == "":
                lines.pop()
            directives = directive_lines(content) if source_file else iter((True,) * len(lines))
            for line, is_directive in zip(lines, directives):
                if not is_directive:
                    output.append(line + "\n")
                    continue
                if source_file and (directive := SOURCE_CONDITIONAL.match(line)):
                    depth += -1 if directive[1] == "endif" else 1
                match = LOCAL_INCLUDE.fullmatch(line)
                if match is None:
                    angled = ANGLE_INCLUDE.fullmatch(line)
                    if angled and angled.group(1) in self.available:
                        match = angled
                if match:
                    dependency = match.group(1)
                    if dependency not in self.available:
                        raise ValueError(f"{origin}: unsupported local include {dependency!r}")
                    # A source include in an inactive branch must not suppress a later include.
                    append_header(dependency, set() if depth else seen)
                else:
                    output.append(line + "\n")

        for name in headers:
            append_header(name, emitted)
        if source is not None:
            output.append(f"\n// {source.name}\n")
            content = source.read_text(encoding="utf-8") if source_text is None else source_text
            append_lines(content, source.name, emitted, source_file=True)
        return "".join(output)


def bundle(headers, source, *, portable=False, source_text=None):
    return Bundler().bundle(headers, source, portable=portable, source_text=source_text)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("headers", nargs="*", help="paths relative to include/")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--all", action="store_true", help="include every maintained header")
    mode.add_argument("--portable", action="store_true", help="include headers without wide-integer extensions")
    parser.add_argument("--source", type=Path, help="inline the local includes of a C++ source")
    parser.add_argument("-o", "--output", type=Path, help="write to this file instead of stdout")
    args = parser.parse_args()
    if (args.all or args.portable) and args.headers:
        parser.error("--all and --portable cannot be combined with explicit headers")
    if not (args.all or args.portable or args.headers or args.source):
        parser.error("specify --all, --portable, a header, or --source")
    headers = args.headers
    if args.all or args.portable:
        headers = all_headers(portable=args.portable)
    try:
        result = bundle(headers, args.source, portable=args.portable)
        if args.output is None:
            sys.stdout.write(result)
        else:
            args.output.write_text(result, encoding="utf-8")
    except (OSError, ValueError) as error:
        parser.exit(1, f"bundle: {error}\n")


if __name__ == "__main__":
    main()
