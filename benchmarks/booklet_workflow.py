#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compare printed lookup coverage and transcription size on fixed contest tasks."""

import argparse
from pathlib import Path
import re
from statistics import median
import subprocess
from time import perf_counter


TASKS = (
    ("0–1 BFS", "graphs/zero_one_bfs.hpp", None, None),
    ("0/1 knapsack and minimum coins", "dynamic-programming/knapsack.hpp", None, None),
    ("Sparse table", "data-structures/sparse_table.hpp", "RMQ.h", "data-structures/RMQ.h"),
    ("Fenwick tree", "data-structures/fenwick_tree.hpp", "FenwickTree.h", "data-structures/FenwickTree.h"),
    ("Binary-lifting LCA", "trees/lowest_common_ancestor.hpp", "LCA.h", "graph/LCA.h"),
    ("Minimum enclosing circle", "geometry/minimum_enclosing_circle.hpp", "MinimumEnclosingCircle.h",
     "geometry/MinimumEnclosingCircle.h"),
    ("Delaunay triangulation", "geometry/delaunay.hpp", "FastDelaunay.h", "geometry/FastDelaunay.h"),
)


def extract(pdf):
    raw = subprocess.check_output(["pdftotext", "-layout", str(pdf), "-"], text=True)
    return raw.rstrip("\f").split("\f")


def lookup(pages, label, index_only):
    if label is None:
        return False
    pattern = re.compile(r"(?<![\w/\"-])" + re.escape(label) + r"(?![\w\"])", re.IGNORECASE)
    search = pages[:1] if index_only else pages[1:]
    return any(pattern.search(page) for page in search)


def listing(source, header):
    match = re.search(r"^// " + re.escape(header) + r"\n(.*?)(?=^// [\w-]+/[\w-]+\.hpp$|"
                      r"^}  // namespace cp|\Z)", source, re.MULTILINE | re.DOTALL)
    return match[1] if match else ""


def chars(text):
    code = re.sub(r"/\*.*?\*/|//[^\n]*|^\s*#(?:include|pragma)[^\n]*", "", text,
                  flags=re.DOTALL | re.MULTILINE)
    return len(re.sub(r"\s+", "", code))


def probe(pdf, source, kactl, rate):
    samples = []
    for _ in range(5):
        start = perf_counter()
        pages = extract(pdf)
        hits = [lookup(pages, row[2] if kactl else row[0], not kactl) for row in TASKS]
        samples.append((perf_counter() - start) * 1000)
    print(f"{pdf.name}: {len(pages)} PDF pages, {sum(hits)}/{len(TASKS)} tasks found, "
          f"median automated lookup {median(samples):.1f} ms")
    contents = "" if kactl else source.read_text(encoding="utf-8")
    for (title, header, _, relative), hit in zip(TASKS, hits):
        if not hit:
            print(f"  {title}: absent from selected index or listing")
            continue
        if kactl:
            path = source / "content" / relative
            code = path.read_text(encoding="utf-8") if path.is_file() else ""
        else:
            code = listing(contents, header)
        typed = chars(code)
        estimate = f"{typed} code characters, {typed / rate:.1f} s at {rate:g} chars/s" if typed else "no size estimate"
        print(f"  {title}: {estimate}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--before", nargs=2, type=Path, required=True, metavar=("PDF", "SOURCE"))
    parser.add_argument("--after", nargs=2, type=Path, required=True, metavar=("PDF", "SOURCE"))
    parser.add_argument("--kactl", type=Path, help="optional local KACTL checkout")
    parser.add_argument("--chars-per-second", type=float, default=5.0)
    args = parser.parse_args()
    if not 0 < args.chars_per_second < float("inf"):
        parser.error("--chars-per-second must be positive and finite")
    probe(*args.before, False, args.chars_per_second)
    probe(*args.after, False, args.chars_per_second)
    if args.kactl:
        probe(args.kactl / "kactl.pdf", args.kactl, True, args.chars_per_second)


if __name__ == "__main__":
    main()
