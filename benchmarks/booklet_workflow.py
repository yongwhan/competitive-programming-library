#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compare lookup, page footprint and typed code on fixed contest tasks."""

import argparse
import json
from pathlib import Path
import re
from statistics import median
import subprocess
from time import perf_counter


ORIGINAL_TASKS = (
    ("0–1 BFS", ("0–1 BFS",), "graphs/zero_one_bfs.hpp", ""),
    ("0/1 knapsack and minimum coins", ("0/1 knapsack and minimum coins",), "dynamic-programming/knapsack.hpp", ""),
    ("Sparse table", ("Sparse table",), "data-structures/sparse_table.hpp", "data-structures/RMQ.h"),
    ("Fenwick tree", ("Fenwick tree",), "data-structures/fenwick_tree.hpp", "data-structures/FenwickTree.h"),
    ("Lowest common ancestor", ("Lowest common ancestor", "Binary-lifting LCA", "Heavy-path layout and LCA"),
     ("trees/lowest_common_ancestor.hpp", ("trees/heavy_path_layout.hpp", "Heavy-path layout and LCA")), "graph/LCA.h"),
    ("Minimum enclosing circle", ("Minimum enclosing circle",), "geometry/minimum_enclosing_circle.hpp",
     "geometry/MinimumEnclosingCircle.h"),
    ("Delaunay triangulation", ("Delaunay triangulation",), "geometry/delaunay.hpp", "geometry/FastDelaunay.h"),
)
EXPANDED_TASKS = ORIGINAL_TASKS + (
    ("Point update and range fold", ("Point update and range fold", "Segment tree"),
     ("data-structures/point_range_fold.hpp", "data-structures/segment_tree.hpp"), "data-structures/SegmentTree.h"),
    ("Rollback connectivity", ("Rollback union-find", "Rollback disjoint set"),
     ("data-structures/rollback_union_find.hpp", "data-structures/rollback_disjoint_set.hpp"),
     "data-structures/UnionFindRollback.h"),
    ("Offline 2D point updates and rectangle sum", ("2D Fenwick over indexed rows", "2D Fenwick tree"),
     ("data-structures/dense_fenwick_tree_2d.hpp", "data-structures/fenwick_tree_2d.hpp"),
     "data-structures/FenwickTree2d.h"),
    ("Maximum flow", ("Dinic maximum flow", "Dinic flow network", "Maximum flow and cut"),
     ("graphs/dinic_flow.hpp", "graphs/flow_network.hpp"), "graph/PushRelabel.h"),
    ("Strongly connected components", ("Strongly connected components", "BFS, topological sort, DAG longest path, SCC",
                                       "BFS, topological sort, SCC"),
     ("graphs/strongly_connected_components.hpp", "graphs/unweighted_graph.hpp"), "graph/SCC.h"),
    ("2-SAT", ("Batch 2-SAT", "2-SAT"), ("graphs/solve_two_sat.hpp", "graphs/two_sat.hpp"), "graph/2sat.h"),
    ("Bipartite matching", ("Bipartite matching and right mates", "Hopcroft–Karp"),
     ("graphs/bipartite_right_matching.hpp", "graphs/hopcroft_karp.hpp"), "graph/HopcroftKarp.h"),
    ("Vertex-biconnected blocks", ("Vertex-block decomposition", "Vertex blocks", "Biconnectivity"),
     ("graphs/vertex_blocks.hpp", "graphs/vertex_biconnected_blocks.hpp", "graphs/biconnectivity.hpp"),
     "graph/BiconnectedComponents.h"),
    ("Undirected Euler trail", ("Undirected Euler trail vertices", "Eulerian walk from a fixed start", "Eulerian traversal"),
     ("graphs/undirected_euler_vertices.hpp", "graphs/eulerian_walk.hpp", "graphs/eulerian_trail.hpp"), "graph/EulerWalk.h"),
    ("Minimum-cost maximum flow", ("Successive shortest paths", "Minimum-cost flow"),
     ("graphs/min_cost_max_flow.hpp", "graphs/min_cost_flow.hpp"), "graph/MinCostMaxFlow.h"),
    ("Directed minimum spanning tree", ("Directed arborescence",), "graphs/directed_arborescence.hpp",
     "graph/DirectedMST.h"),
    ("Bipartite minimum-cost assignment", ("Minimum-cost assignment", "Hungarian assignment"),
     ("graphs/assignment_matching.hpp", "graphs/hungarian_assignment.hpp"),
     "graph/WeightedMatching.h"),
    ("Tree path decomposition", ("Heavy-path layout and LCA", "Heavy-path layout", "Heavy-light decomposition"),
     ("trees/heavy_path_layout.hpp", "trees/heavy_light.hpp"), "graph/HLD.h"),
    ("Find occurrences of a pattern", ("Find occurrences of a pattern", "KMP and prefix function", "KMP, prefix function and Z-function"),
     ("strings/pattern_occurrences.hpp", "strings/pattern_matching.hpp"), "strings/KMP.h"),
    ("Palindrome radii", ("Palindrome lengths", "Palindrome radii"),
     ("strings/palindrome_lengths.hpp", "strings/palindrome_radii.hpp"), "strings/Manacher.h"),
    ("Suffix array and adjacent LCP", ("Suffix index with adjacent LCPs", "Suffix array and adjacent LCPs"),
     ("strings/suffix_index.hpp", "strings/suffix_array.hpp"),
     "strings/SuffixArray.h"),
    ("Many-pattern search", ("Aho–Corasick",), "strings/aho_corasick.hpp", "strings/AhoCorasick.h"),
    ("Convex hull", ("Convex hull",), "geometry/convex_hull.hpp", "geometry/ConvexHull.h"),
    ("Closed segment intersection", ("Closed segment intersection",), "geometry/segment_intersection.hpp",
     "geometry/SegmentIntersection.h"),
    ("Closest pair", ("Closest points by sweep", "Closest pair"),
     ("geometry/closest_points.hpp", "geometry/closest_pair.hpp"), "geometry/ClosestPair.h"),
    ("Furthest pair", ("Convex hull diameter", "Furthest pair"),
     ("geometry/hull_diameter.hpp", "geometry/furthest_pair.hpp"), "geometry/HullDiameter.h"),
    ("Linear programming", ("Linear program optimum", "Two-phase simplex"),
     ("mathematics/simplex_value.hpp", "mathematics/simplex.hpp"), "numerical/Simplex.h"),
    ("998244353 convolution", ("Exact 998244353 convolution", "Exact modular convolution"),
     ("numerical-algorithms/convolution_998244353.hpp", "numerical-algorithms/modular_convolution.hpp"),
     "numerical/NumberTheoreticTransform.h"),
    ("Longest increasing subsequence", ("Longest increasing subsequence",), "dynamic-programming/longest_increasing_subsequence.hpp",
     "various/LIS.h"),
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


def extract(pdf, kactl):
    # The generated index emits each title and page number together in PDF
    # drawing order. Layout mode can split some widely spaced pairs over rows.
    mode = "-layout" if kactl else "-raw"
    raw = subprocess.check_output(["pdftotext", mode, str(pdf), "-"], text=True)
    return raw.rstrip("\f").split("\f")


def index_page(text, labels):
    for label in labels:
        match = re.search(r"^" + re.escape(label) + r"(?: \*)?[ \t]+(\d+)[ \t]*$", text, re.MULTILINE)
        if match:
            return int(match[1])
    return None


def kactl_page(pages, filename):
    # Only a bare listing heading counts. A quoted #include can name a
    # dependency printed later or a file that is absent from the booklet.
    heading = re.compile(r"(?<!\S)" + re.escape(filename) + r"(?:\s{2,}|$)", flags=re.MULTILINE)
    return next((page for page, body in enumerate(pages[1:], 2) if heading.search(body)), None)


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


def probe(pdf, source, kactl, rate, tasks, legacy=False):
    if not kactl:
        text = source.read_text(encoding="utf-8")
        entries = exported_entries(text)
    samples = []
    for _ in range(5):
        start = perf_counter()
        pages = extract(pdf, kactl)
        found = {}
        for title, names, header, peer in tasks:
            page = (kactl_page(pages, Path(peer).name) if peer else None) if kactl else index_page(pages[0], names)
            if page is not None:
                if not 2 <= page <= len(pages):
                    raise ValueError(f"{pdf}: invalid index page {page} for {title}")
                if not kactl and isinstance(header, tuple):
                    for candidate in header:
                        if isinstance(candidate, tuple):
                            path, label = candidate
                            if index_page(pages[0], (label,)) is None:
                                continue
                        else:
                            path = candidate
                        if path in entries:
                            header = path
                            break
                    else:
                        header = None
                    if header is None:
                        raise ValueError(f"{source}: no source listing for {title}")
                found[title] = (peer if kactl else header, page)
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
        setup = LISTING.split(text, maxsplit=1)[0] + "\n}"

        def read(name):
            code = entries[name]
            children = REQUIRES.findall(code)
            return code, children or (V140_DEPENDENCIES.get(name, ()) if legacy else ())

    label = str(pdf)
    print(f"{label}: {len(pages)} PDF pages, {len(found)}/{len(tasks)} tasks found, "
          f"median automated lookup {median(samples):.1f} ms")
    stats = {}
    for title, *_ in tasks:
        if title in found:
            name, page = found[title]
            body = chars(read(name)[0])
            total = sum(dependencies([name], read).values())
            stats[title] = {"page": page, "body": body, "with_dependencies": total}
            print(f"  {title}: page {page}, {body} code characters, "
                  f"{total} with dependencies ({total / rate:.1f} s)")
        else:
            print(f"  {title}: absent from selected booklet")
            stats[title] = None
    return label, found, read, chars(setup), stats


def compare(editions, rate, tasks):
    before, after, *_ = editions
    lost = before[1].keys() - after[1].keys()
    if lost:
        raise ValueError(f"candidate booklet lost baseline tasks: {', '.join(sorted(lost))}")
    common = set.intersection(*(set(found) for _, found, _, _, _ in editions))
    if not common:
        return []
    print(f"Common workload: {', '.join(task[0] for task in tasks if task[0] in common)}")
    totals = []
    for label, found, read, setup, _ in editions:
        names = dict.fromkeys(found[title][0] for title in sorted(common))
        starts = {found[title][1] for title in common}
        body = sum(chars(read(name)[0]) for name in names)
        total = sum(dependencies(names, read).values())
        print(f"  {label}: {body} body characters, {total} with shared dependencies counted once, "
              f"{len(starts)} distinct start pages, {total / rate:.1f} s estimated at {rate:g} chars/s")
        print(f"    shared setup: {setup} code characters, {total + setup} with dependencies and setup")
        totals.append({"body": body, "with_dependencies": total, "start_pages": len(starts),
                       "setup": setup, "with_dependencies_and_setup": total + setup})
    return totals


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--before", nargs=2, type=Path, required=True, metavar=("PDF", "SOURCE"))
    parser.add_argument("--after", nargs=2, type=Path, required=True, metavar=("PDF", "SOURCE"))
    parser.add_argument("--before-v140", action="store_true", help="use the published v1.40.0 dependency map")
    parser.add_argument("--kactl", type=Path, help="optional local KACTL checkout")
    parser.add_argument("--require-shorter-than-kactl", action="store_true",
                        help="require fewer characters than KACTL and retain every baseline listing")
    parser.add_argument("--workload", choices=("original", "expanded"),
                        help="expanded by default; v1.40.0 supports the original workload only")
    parser.add_argument("--json", type=Path, help="save per-task measurements and common-workload totals")
    parser.add_argument("--chars-per-second", type=float, default=5.0)
    args = parser.parse_args()
    if not 0 < args.chars_per_second < float("inf"):
        parser.error("--chars-per-second must be positive and finite")
    if args.require_shorter_than_kactl and not args.kactl:
        parser.error("--require-shorter-than-kactl requires --kactl")
    workload = args.workload or ("original" if args.before_v140 else "expanded")
    if args.before_v140 and workload == "expanded":
        parser.error("v1.40.0 lacks complete dependency data for the expanded workload")
    tasks = ORIGINAL_TASKS if workload == "original" else EXPANDED_TASKS
    editions = [
        probe(*args.before, False, args.chars_per_second, tasks, legacy=args.before_v140),
        probe(*args.after, False, args.chars_per_second, tasks),
    ]
    if args.kactl:
        editions.append(probe(args.kactl / "kactl.pdf", args.kactl, True, args.chars_per_second, tasks))
    totals = compare(editions, args.chars_per_second, tasks)
    if args.require_shorter_than_kactl:
        before_entries = exported_entries(args.before[1].read_text(encoding="utf-8"))
        after_entries = exported_entries(args.after[1].read_text(encoding="utf-8"))
        lost = before_entries.keys() - after_entries.keys()
        if lost:
            parser.exit(1, f"candidate lost listings: {', '.join(sorted(lost))}\n")
        if not totals or totals[1]["with_dependencies_and_setup"] >= totals[2]["with_dependencies_and_setup"]:
            parser.exit(1, "candidate must use fewer characters than KACTL on the common workload\n")
    if args.json:
        data = {"workload": workload, "editions": [
            {"pdf": label, "tasks": stats, "common_totals": totals[i] if totals else None}
            for i, (label, _, _, _, stats) in enumerate(editions)
        ]}
        args.json.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
