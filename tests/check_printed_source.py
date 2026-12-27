#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compile the exact booklet code and exercise a fixture for each printed header."""

import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from xml.etree import ElementTree

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from bundle import LOCAL_INCLUDE
from catalog import FIXTURES, load, local_includes, source
from icpc_reference import MARGIN, MAX_PAGES, PROFILE, read_profile, render_source


def check_pdf(path, article_count):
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
    for text in (f"{article_count} implementations", "Algorithm index", "Shared preamble", "MIT license"):
        if text not in index:
            raise ValueError(f"{path}: index is missing {text!r}")
    print(f"{path.name}: {len(pages)} pages and text within print margins.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("printed_header", type=Path)
    parser.add_argument("--pdf", action="append", type=Path, default=[])
    args = parser.parse_args()

    entries = read_profile(PROFILE)
    manifest = load()
    headers = {entry.path for entry in entries}
    submissions = manifest["submissions"]
    eligible = {}
    for name, spec in submissions.items():
        adapter = source(name, spec)
        if local_includes(adapter) <= headers:
            eligible[name] = adapter

    selected = {}
    upstream_count = 0
    for entry in entries:
        names = [name for name in manifest["headers"][entry.path]["submissions"] if name in eligible]
        if not names:
            parser.exit(1, f"{entry.path}: no submission can be checked with the printed preamble and code\n")
        name = min(names, key=lambda item: ("upstream" not in submissions[item], item))
        selected[name] = eligible[name]
        upstream_count += "upstream" in submissions[name]

    header = args.printed_header.resolve()
    if header.read_bytes() != render_source(entries).encode("utf-8"):
        parser.exit(1, "printed header differs from the booklet source\n")
    for pdf in args.pdf:
        check_pdf(pdf, len(entries))

    with tempfile.TemporaryDirectory(prefix="cp-print-check-") as temp:
        driver = Path(temp) / "adapter.cpp"
        binary = Path(temp) / "submission"
        compiler = os.environ.get("CXX", "c++")
        for name, adapter in sorted(selected.items()):
            lines = adapter.read_text(encoding="utf-8").splitlines()
            driver.write_text("\n".join(line for line in lines if not LOCAL_INCLUDE.fullmatch(line)) + "\n",
                              encoding="utf-8")
            print(f"Checking printed code with {name}", flush=True)
            subprocess.run([compiler, "-std=c++17", "-O2", "-DNDEBUG", "-include", str(header),
                            str(driver), "-o", str(binary)], check=True)
            fixtures = [FIXTURES / (name + ".in"), *sorted(FIXTURES.glob(name + ".*.in"))]
            for fixture in fixtures:
                with fixture.open("rb") as data:
                    output = subprocess.run([str(binary)], stdin=data, stdout=subprocess.PIPE,
                                            check=True, timeout=10).stdout
                if output != fixture.with_suffix(".out").read_bytes():
                    parser.exit(1, f"{name}: printed source failed {fixture.name}\n")
    print(f"Printed code passed {len(selected)} adapters for {len(headers)} headers "
          f"({upstream_count} headers have a selected upstream problem).")


if __name__ == "__main__":
    main()
