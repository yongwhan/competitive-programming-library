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
# Comments are whitespace in directives, but literals can contain directive-like text.
CPP_TEXT = re.compile(
    r'//[^\n]*|/\*[\s\S]*?\*/'
    r'|R"(?P<delimiter>[^ ()\\\s]{0,16})\([\s\S]*?\)(?P=delimiter)"'
    r'|"(?:\\[^\n]|[^"\\\n])*"'
    r"|(?<![\w'])'(?:\\[^\n]|[^'\\\n])*'"
)
SPLICED_NEWLINE = re.compile(r"\\\n")
INCLUDE_DIRECTIVE = re.compile(r'^\s*(#\s*include\s*(?:"([^"]+)"|<([^<>]+)>))\s*$')


def source_lines(content):
    """Yield original lines, plus a view with comments blanked on directive lines."""
    logical = SPLICED_NEWLINE.sub("", content)

    def blank(match):
        if match[0].startswith("/"):
            # Even a multiline block comment is whitespace within a directive.
            return " " * len(match[0])
        # A literal is a token. Its contents cannot start a directive.
        return re.sub(r"[^\n]", "~", match[0])

    masked = CPP_TEXT.sub(blank, logical)
    splices = iter(SPLICED_NEWLINE.finditer(content))
    splice = next(splices, None)
    original_start = skipped = 0
    for span in re.finditer(r"[^\n]*\n|[^\n]+$", masked):
        while splice and splice.start() < span.end() + skipped:
            skipped += len(splice[0])
            splice = next(splices, None)
        original_end = span.end() + skipped
        original = content[original_start:original_end]
        original_start = original_end
        line = logical[span.start():span.end()].removesuffix("\n")
        tokens = span[0].removesuffix("\n")
        if tokens.lstrip().startswith("#"):
            yield original, line, "".join(
                character if token != " " else " "
                for character, token in zip(line, tokens)
            )
        else:
            yield original, line, None
    if original_start < len(content):
        yield content[original_start:], "", None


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
            lines = source_lines(content) if source_file else (
                (line + "\n", line, line) for line in content.splitlines()
            )
            for original, line, directive_line in lines:
                if directive_line is None:
                    output.append(original if original.endswith("\n") else original + "\n")
                    continue
                if source_file and (directive := SOURCE_CONDITIONAL.match(directive_line)):
                    depth += -1 if directive[1] == "endif" else 1
                if source_file:
                    match = INCLUDE_DIRECTIVE.fullmatch(directive_line)
                    quoted, angled = match.groups()[1:] if match else (None, None)
                else:
                    local_match = LOCAL_INCLUDE.fullmatch(line)
                    angle_match = ANGLE_INCLUDE.fullmatch(line)
                    quoted = local_match[1] if local_match else None
                    angled = angle_match[1] if angle_match else None
                dependency = quoted or (angled if angled in self.available else None)
                if dependency is None:
                    output.append(original if original.endswith("\n") else original + "\n")
                    continue
                if dependency not in self.available:
                    raise ValueError(f"{origin}: unsupported local include {dependency!r}")
                if source_file:
                    prefix = line[:match.start(1)]
                    if prefix.strip():
                        output.append(prefix + "\n")
                # A source include in an inactive branch must not suppress a later include.
                append_header(dependency, set() if depth else seen)
                if source_file:
                    suffix = line[match.end(1):].lstrip()
                    if suffix and not suffix.startswith("//"):
                        output.append(suffix + "\n")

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
