#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compare lookup, page footprint and typed code on fixed contest tasks."""

import argparse
from pathlib import Path
import re
from statistics import median
import subprocess
from time import perf_counter


TASKS = (
    ("0–1 BFS", ("0–1 BFS",), "graphs/zero_one_bfs.hpp", ""),
    ("0/1 knapsack and minimum coins", ("0/1 knapsack and minimum coins",), "dynamic-programming/knapsack.hpp", ""),
    ("Sparse table", ("Sparse table",), "data-structures/sparse_table.hpp", "data-structures/RMQ.h"),
    ("Fenwick tree", ("Fenwick tree",), "data-structures/fenwick_tree.hpp", "data-structures/FenwickTree.h"),
    ("Lowest common ancestor", ("Lowest common ancestor", "Binary-lifting LCA"),
     "trees/lowest_common_ancestor.hpp", "graph/LCA.h"),
    ("Minimum enclosing circle", ("Minimum enclosing circle",), "geometry/minimum_enclosing_circle.hpp",
     "geometry/MinimumEnclosingCircle.h"),
    ("Delaunay triangulation", ("Delaunay triangulation",), "geometry/delaunay.hpp", "geometry/FastDelaunay.h"),
)
# v1.40.0 listings did not yet record their dependencies as source comments.
V140_DEPENDENCIES = {
    "trees/lowest_common_ancestor.hpp": ("graphs/unweighted_graph.hpp",),
    "geometry/minimum_enclosing_circle.hpp": ("geometry/convex_hull.hpp",),
    "geometry/delaunay.hpp": ("geometry/convex_hull.hpp",),
}
LISTING = re.compile(r"^// ([\w-]+/[\w-]+\.hpp)$", re.MULTILINE)
REQUIRES = re.compile(r"^// Requires: ([\w-]+/[\w-]+\.hpp)$", re.MULTILINE)
LOCAL_INCLUDE = re.compile(r'^\s*#include "([^"]+)"', re.MULTILINE)


def extract(pdf):
    raw = subprocess.check_output(["pdftotext", "-layout", str(pdf), "-"], text=True)
    return raw.rstrip("\f").split("\f")


def matched(text, labels):
    return any(re.search(r"(?<![\w/\"-])" + re.escape(label) + r"(?![\w\"])", text, re.IGNORECASE)
               for label in labels)


def chars(text):
    code = re.sub(r"/\*.*?\*/|//[^\n]*|^\s*#(?:include|pragma)[^\n]*", "", text,
                  flags=re.DOTALL | re.MULTILINE)
    return len(re.sub(r"\s+", "", code))


def exported_entries(text):
    entries = LISTING.split(text)[1:]
    return {name: re.sub(r"}\s*// namespace cp\s*\Z", "", code)
            for name, code in zip(entries[::2], entries[1::2])}


def dependencies(roots, read):
    parts = {}

    def add(name):
        if name in parts:
            return
        code, children = read(name)
        parts[name] = chars(code)
        for child in children:
            add(child)

    for name in roots:
        add(name)
    return parts


def probe(pdf, source, kactl, rate, legacy=False):
    labels = [(Path(task[3]).name,) if task[3] else () for task in TASKS] if kactl else [task[1] for task in TASKS]
    samples = []
    for _ in range(5):
        start = perf_counter()
        pages = extract(pdf)
        found = {}
        for (title, _, header, peer), names in zip(TASKS, labels):
            if kactl or matched(pages[0], names):
                for page, body in enumerate(pages[1:], 2):
                    if matched(body, names):
                        found[title] = (peer if kactl else header, page)
                        break
        samples.append((perf_counter() - start) * 1000)

    if kactl:
        content = (source / "content").resolve()
        setup = (content / "contest/template.cpp").read_text(encoding="utf-8").split("int main", 1)[0]

        def read(name):
            path = content / name
            code = path.read_text(encoding="utf-8")
            paths = ((path.parent / child).resolve() for child in LOCAL_INCLUDE.findall(code))
            return code, [child.relative_to(content).as_posix() for child in paths]
    else:
        text = source.read_text(encoding="utf-8")
        entries = exported_entries(text)
        setup = LISTING.split(text, maxsplit=1)[0] + "\n}"

        def read(name):
            code = entries[name]
            children = REQUIRES.findall(code)
            return code, children or (V140_DEPENDENCIES.get(name, ()) if legacy else ())

    print(f"{pdf.name}: {len(pages)} PDF pages, {len(found)}/{len(TASKS)} tasks found, "
          f"median automated lookup {median(samples):.1f} ms")
    for title, *_ in TASKS:
        if title in found:
            name, page = found[title]
            body = chars(read(name)[0])
            total = sum(dependencies([name], read).values())
            print(f"  {title}: page {page}, {body} code characters, "
                  f"{total} with dependencies ({total / rate:.1f} s)")
        else:
            print(f"  {title}: absent from selected booklet")
    return pdf.name, found, read, chars(setup)


def compare(editions, rate):
    common = set.intersection(*(set(found) for _, found, _, _ in editions))
    if not common:
        return
    print(f"Common workload: {', '.join(task[0] for task in TASKS if task[0] in common)}")
    for label, found, read, setup in editions:
        names = [found[title][0] for title in sorted(common)]
        starts = {found[title][1] for title in common}
        body = sum(chars(read(name)[0]) for name in names)
        total = sum(dependencies(names, read).values())
        print(f"  {label}: {body} body characters, {total} with shared dependencies counted once, "
              f"{len(starts)} distinct start pages, {total / rate:.1f} s estimated at {rate:g} chars/s")
        print(f"    shared setup: {setup} code characters, {body + setup} including the listing bodies")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--before", nargs=2, type=Path, required=True, metavar=("PDF", "SOURCE"))
    parser.add_argument("--after", nargs=2, type=Path, required=True, metavar=("PDF", "SOURCE"))
    parser.add_argument("--before-v140", action="store_true", help="use the published v1.40.0 dependency map")
    parser.add_argument("--kactl", type=Path, help="optional local KACTL checkout")
    parser.add_argument("--chars-per-second", type=float, default=5.0)
    args = parser.parse_args()
    if not 0 < args.chars_per_second < float("inf"):
        parser.error("--chars-per-second must be positive and finite")
    editions = [
        probe(*args.before, False, args.chars_per_second, legacy=args.before_v140),
        probe(*args.after, False, args.chars_per_second),
    ]
    if args.kactl:
        editions.append(probe(args.kactl / "kactl.pdf", args.kactl, True, args.chars_per_second))
    compare(editions, args.chars_per_second)


if __name__ == "__main__":
    main()
