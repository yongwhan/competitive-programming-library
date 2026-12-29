#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compile the exact booklet code and exercise a fixture for each printed header."""

import argparse
import json
import os
import re
from pathlib import Path
import subprocess
import sys
import tempfile
from xml.etree import ElementTree

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from bundle import INCLUDE, LOCAL_INCLUDE, ROOT
from catalog import FIXTURES, booklet_source, load, local_includes, source
from icpc_reference import MARGIN, MAX_PAGES, PROFILE, read_profile, render_source


def check_pdf(path, entries):
    result = subprocess.run(["pdftotext", "-bbox", str(path), "-"], capture_output=True, check=True)
    pages = ElementTree.fromstring(result.stdout).findall(".//{*}page")
    if not 1 <= len(pages) <= MAX_PAGES:
        raise ValueError(f"{path}: invalid physical page count ({len(pages)})")
    for number, page in enumerate(pages, start=1):
        width, height = float(page.attrib["width"]), float(page.attrib["height"])
        words = page.findall(".//{*}word")
        if not words:
            raise ValueError(f"{path}: empty page {number}")
        for word in words:
            left, right, top, bottom = (float(word.attrib[key])
                                        for key in ("xMin", "xMax", "yMin", "yMax"))
            if not (MARGIN - 1 <= left <= right <= width - MARGIN + 1
                    and 12 <= top <= bottom <= height - 8):
                raise ValueError(f"{path}: page {number} text exceeds margins: {word.text!r}")
    index = " ".join(word.text for word in pages[0].findall(".//{*}word"))
    for text in (f"{len(entries)} implementations", "Algorithm index", "Shared preamble", "MIT license"):
        if text not in index:
            raise ValueError(f"{path}: index is missing {text!r}")
    raw = subprocess.check_output(["pdftotext", "-raw", str(path), "-"], text=True)
    index_text, listing_text = raw.split("\f", 1)
    listings = " ".join(listing_text.split())
    titles = {entry.path: entry.title for entry in entries}
    for dependency in {name for entry in entries for name in entry.dependencies}:
        title = titles[dependency]
        match = re.search(r"^" + re.escape(title) + r"(?: \*)? (\d+)$", index_text, re.MULTILINE)
        if match is None or f"{title} p.{int(match[1]):02d}" not in listings:
            raise ValueError(f"{path}: missing dependency page reference for {title}")
    print(f"{path.name}: {len(pages)} pages and text within print margins.")


def vertex_blocks(data):
    """Validate the output shape and compare vertex blocks in any order."""
    count, *rows = data.splitlines()
    blocks = []
    for row in rows:
        size, *vertices = map(int, row.split())
        if size != len(vertices):
            raise ValueError("invalid biconnected block size")
        blocks.append(sorted(vertices))
    if int(count) != len(blocks):
        raise ValueError("invalid biconnected block count")
    return sorted(blocks)


def adapter_lines(adapter):
    return "\n".join(line for line in adapter.read_text(encoding="utf-8").splitlines()
                     if not LOCAL_INCLUDE.fullmatch(line)) + "\n"


def compact_problems(entries, manifest, eligible):
    problems = {}
    for entry in entries:
        row = manifest["headers"][entry.path]
        for name in entry.judges:
            adapter = eligible.get(name)
            override = (adapter is not None and adapter.parent == ROOT / "print/adapters"
                        and entry.path in local_includes(adapter))
            if (adapter is None or (name not in row["submissions"] and not override)
                    or "upstream" not in manifest["submissions"][name]):
                raise ValueError(f"{entry.path}: {name} is not an eligible upstream adapter")
            problems[name] = manifest["submissions"][name]["upstream"]
    return problems


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("printed_header", type=Path, nargs="?")
    parser.add_argument("--profile", type=Path, default=PROFILE)
    parser.add_argument("--pdf", action="append", type=Path, default=[])
    parser.add_argument("--judge-categories", action="store_true")
    parser.add_argument("--export-judges", type=Path)
    parser.add_argument("--category")
    args = parser.parse_args()

    entries = read_profile(args.profile)
    manifest = load()
    headers = {entry.path for entry in entries}
    submissions = manifest["submissions"]
    defaults = {name: source(name, spec) for name, spec in submissions.items()}
    available = {name: adapter for name, adapter in defaults.items() if local_includes(adapter) <= headers}
    eligible = available.copy()
    for name in submissions:
        override = booklet_source(name)
        if override.is_file() and local_includes(override) <= headers:
            eligible[name] = override

    problems = compact_problems(entries, manifest, eligible)
    if args.judge_categories:
        print(json.dumps(sorted({path.split("/", 1)[0] for path in problems.values()})))
        return
    if args.export_judges:
        args.export_judges.mkdir(parents=True, exist_ok=True)
        # The standalone translation units do not need the exported header guard.
        body = render_source(entries).split("\n", 1)[1]
        for name, problem in sorted(problems.items()):
            if args.category and problem.split("/", 1)[0] != args.category:
                continue
            (args.export_judges / (name + ".cpp")).write_text(
                body + "\n" + adapter_lines(eligible[name]), encoding="utf-8")
            print(problem)
        return
    if args.printed_header is None:
        parser.error("specify the generated header or an upstream export command")

    selected = set()
    model_tests = []
    for entry in entries:
        if entry.test:
            model = ROOT / "tests/print" / (entry.test + ".cpp")
            if model.is_file():
                model_tests.append((model, False))
                if not entry.judges:
                    continue
            else:
                model = ROOT / "tests" / (entry.test + ".cpp")
                if not local_includes(model) <= headers:
                    parser.exit(1, f"{model}: model requires headers outside the print profile\n")
                model_tests.append((model, True))
        names = [name for name in manifest["headers"][entry.path]["submissions"] if name in eligible]
        if not names:
            parser.exit(1, f"{entry.path}: no submission can be checked with the printed preamble and code\n")
        checks = entry.judges or (min(
            names, key=lambda item: ("upstream" not in submissions[item], item)),)
        for name in checks:
            adapter = eligible[name]
            fallback = available.get(name)
            if not entry.judges and fallback is not None and entry.path in local_includes(fallback):
                if entry.path not in local_includes(adapter):
                    adapter = fallback
            selected.add((name, adapter))
    upstream_count = len({name for name, _ in selected if "upstream" in submissions[name]})

    header = args.printed_header.resolve()
    if header.read_bytes() != render_source(entries).encode("utf-8"):
        parser.exit(1, "printed header differs from the booklet source\n")
    for pdf in args.pdf:
        check_pdf(pdf, entries)

    with tempfile.TemporaryDirectory(prefix="cp-print-check-") as temp:
        driver = Path(temp) / "adapter.cpp"
        binary = Path(temp) / "submission"
        compiler = os.environ.get("CXX", "c++")
        for name, adapter in sorted(selected):
            driver.write_text(adapter_lines(adapter), encoding="utf-8")
            print(f"Checking printed code with {name} ({adapter.parent.name})", flush=True)
            subprocess.run([compiler, "-std=c++17", "-O2", "-DNDEBUG", "-include", str(header),
                            str(driver), "-o", str(binary)], check=True)
            fixtures = [FIXTURES / (name + ".in"), *sorted(FIXTURES.glob(name + ".*.in"))]
            for fixture in fixtures:
                with fixture.open("rb") as data:
                    output = subprocess.run([str(binary)], stdin=data, stdout=subprocess.PIPE,
                                            check=True, timeout=10).stdout
                expected = fixture.with_suffix(".out").read_bytes()
                matches = output == expected
                if name == "biconnected_components":
                    matches = vertex_blocks(output) == vertex_blocks(expected)
                if not matches:
                    parser.exit(1, f"{name}: printed source failed {fixture.name}\n")
        for test, uses_exported_headers in model_tests:
            print(f"Checking printed code with {test.name} model", flush=True)
            model_driver = test
            if uses_exported_headers:
                driver.write_text(adapter_lines(test), encoding="utf-8")
                model_driver = driver
            subprocess.run([compiler, "-std=c++17", "-O2", "-include", str(header),
                            "-I", str(INCLUDE), str(model_driver), "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True, timeout=20)
    print(f"Printed code passed {len(selected)} adapters and {len(model_tests)} model tests "
          f"for {len(headers)} headers ({upstream_count} selected upstream problems).")


if __name__ == "__main__":
    main()
