#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check reference coverage and export the exact runnable examples from Markdown."""

import argparse
from pathlib import Path
import re

from bundle import INCLUDE, LOCAL_INCLUDE, ROOT, Bundler

REFERENCE = ROOT / "docs/reference"
INDEX = ROOT / "docs/headers.md"
SECTIONS = ("API", "Correctness sketch", "Runnable example", "Contest edge cases")
FENCE = re.compile(r"^```(cpp|text)\n(.*?)^```[ \t]*$", re.MULTILINE | re.DOTALL)


def reference_pages():
    headers = {path.relative_to(INCLUDE).as_posix() for path in INCLUDE.rglob("*.hpp")}
    pages = {path.relative_to(REFERENCE).with_suffix(".hpp").as_posix(): path
             for path in REFERENCE.rglob("*.md")}
    index = INDEX.read_text(encoding="utf-8")
    index_pages = {
        Path(name).with_suffix(".hpp").as_posix()
        for name in re.findall(r"\]\(reference/([^)]+\.md)\)", index)
    }
    if pages.keys() != headers:
        raise ValueError(f"reference coverage mismatch; missing {sorted(headers - pages.keys())}, "
                         f"stale {sorted(pages.keys() - headers)}")
    if index_pages != headers:
        raise ValueError(f"reference index mismatch; missing {sorted(headers - index_pages)}, "
                         f"stale {sorted(index_pages - headers)}")
    return pages


def example(header, page):
    content = page.read_text(encoding="utf-8")
    parts = re.split(r"^## (.+)\n", content, flags=re.MULTILINE)
    if tuple(parts[1::2]) != SECTIONS or any(not section.strip() for section in parts[2::2]):
        raise ValueError(f"{page.relative_to(ROOT)}: expected four nonempty reference sections")
    sections = dict(zip(parts[1::2], parts[2::2]))
    blocks = FENCE.findall(sections["Runnable example"])
    if [kind for kind, _ in blocks] != ["cpp", "text"] or not all(block.strip() for _, block in blocks):
        raise ValueError(f"{page.relative_to(ROOT)}: provide one C++ program and its expected text output")
    program, expected = (block for _, block in blocks)
    includes = {
        match.group(1)
        for line in program.splitlines()
        if (match := LOCAL_INCLUDE.fullmatch(line))
    }
    if header not in includes:
        raise ValueError(f"{page.relative_to(ROOT)}: the program must include {header}")
    return program, expected


def standalone_example(header, program, bundler):
    return bundler.bundle([], Path(header).with_suffix(".cpp"), source_text=program)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="destination for example sources and expected output")
    parser.add_argument("header", nargs="?", help="export a single header path relative to include/")
    parser.add_argument("--standalone", action="store_true", help="inline the library dependencies")
    args = parser.parse_args()
    try:
        pages = reference_pages()
        if args.header is not None and args.header not in pages:
            raise ValueError(f"unknown header: {args.header}")
        headers = [args.header] if args.header is not None else sorted(pages)
        bundler = Bundler() if args.standalone else None
        for header in headers:
            program, expected = example(header, pages[header])
            if bundler is not None:
                program = standalone_example(header, program, bundler)
            path = args.directory / header
            path.parent.mkdir(parents=True, exist_ok=True)
            path.with_suffix(".cpp").write_text(program, encoding="utf-8")
            path.with_suffix(".out").write_text(expected, encoding="utf-8")
    except (OSError, ValueError) as error:
        parser.exit(1, f"reference: {error}\n")
    print(f"Exported {len(headers)} reference examples.")


if __name__ == "__main__":
    main()
