#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Time statement-style lookup and a checked single-file build."""

import argparse
import json
import os
from pathlib import Path
from statistics import median
import subprocess
import sys
import tempfile
from time import perf_counter


TASKS = (
    ("first value at least", "data-structures/segment_tree.hpp", "atcoder_segment_tree"),
    ("connect all points at minimum cost using manhattan distance",
     "geometry/manhattan_spanning_tree.hpp", "manhattanmst"),
    ("fixed text overlapping occurrences", "strings/suffix_automaton.hpp", "cses_counting_patterns"),
    ("maximum flow minimum cut", "graphs/flow_network.hpp", "download_speed"),
    ("branching historical versions", "data-structures/persistent_lazy_segment_tree.hpp",
     "persistent_range_affine_range_sum"),
    ("weights within a distance band", "trees/tree_distance_sums.hpp",
     "vertex_add_range_contour_sum_on_tree"),
    ("range clamp floor sum", "data-structures/segment_tree_beats.hpp", "range_chmin_chmax_add_range_sum"),
    ("disjoint union partition bitmask", "numerical-algorithms/subset_convolution.hpp", "subset_convolution"),
    ("compress marked vertices", "trees/virtual_tree.hpp", "atcoder_minimum_steiner_tree"),
    ("offline static range count distinct", "data-structures/mo_algorithm.hpp",
     "static_range_count_distinct"),
    ("evaluate polynomial many points", "numerical-algorithms/multipoint_evaluation.hpp",
     "multipoint_evaluation"),
    ("answer shortest distance queries between arbitrary pairs of vertices",
     "graphs/floyd_warshall.hpp", "cses_shortest_routes_ii"),
    ("assign each vertex one of two colors so adjacent vertices differ",
     "graphs/bipartite_coloring.hpp", "cses_building_teams"),
)


# Exact names, problem IDs, partial terms, statement phrasing, and new coverage.
LOOKUPS = (
    ("suffix array", "strings/suffix_array.hpp"),
    ("segment tree", "data-structures/segment_tree.hpp"),
    ("sparse table", "data-structures/sparse_table.hpp"),
    ("shortest paths", "graphs/shortest_paths.hpp"),
    ("two sat", "graphs/two_sat.hpp"),
    ("minimum spanning forest", "graphs/minimum_spanning_forest.hpp"),
    ("disjoint sparse table", "data-structures/disjoint_sparse_table.hpp"),
    ("binary elimination", "mathematics/binary_elimination.hpp"),
    ("modular convolution", "numerical-algorithms/modular_convolution.hpp"),
    ("range affine range sum", "data-structures/lazy_segment_tree.hpp"),
    ("range minimum", "data-structures/static_range_minimum.hpp"),
    ("dijkstra", "graphs/shortest_paths.hpp"),
    ("manacher", "strings/palindrome_radii.hpp"),
    ("biconnectivity", "graphs/biconnectivity.hpp"),
    ("staticrmq", "data-structures/static_range_minimum.hpp"),
    ("min cost flow", "graphs/min_cost_flow.hpp"),
    ("kmp", "strings/pattern_matching.hpp"),
    ("closest pair", "geometry/closest_pair.hpp"),
    ("aho cor", "strings/aho_corasick.hpp"),
    ("palindromic tre", "strings/palindromic_tree.hpp"),
    ("minimum enclosing circ", "geometry/minimum_enclosing_circle.hpp"),
    ("fft poly", "numerical-algorithms/convolution.hpp"),
    ("how do i find the first value at least", "data-structures/segment_tree.hpp"),
    ("when edges come and go dynamic connectivity", "graphs/offline_dynamic_connectivity.hpp"),
    ("kth successor", "graphs/functional_graph.hpp"),
    ("fps exp", "numerical-algorithms/formal_power_series.hpp"),
    ("all pairs shortest paths", "graphs/floyd_warshall.hpp"),
    ("bipartite coloring", "graphs/bipartite_coloring.hpp"),
)


def timed(tool, *arguments):
    start = perf_counter()
    result = subprocess.run([sys.executable, str(tool), *arguments], capture_output=True, text=True,
                            timeout=60)
    return result, (perf_counter() - start) * 1000


def lookup_rank(tool, query, expected):
    result, _ = timed(tool, "find", "--json", query)
    if result.returncode:
        raise RuntimeError(result.stderr)
    for rank, entry in enumerate(json.loads(result.stdout), start=1):
        if entry["header"] == expected:
            return rank
    return None


def benchmark_search(tool, baseline):
    for label, target in (("Baseline", baseline), ("Current", tool)):
        if target is None:
            continue
        ranks = [lookup_rank(target, query, expected) for query, expected in LOOKUPS]
        first = ranks.count(1)
        top_three = sum(rank is not None and rank <= 3 for rank in ranks)
        print(f"{label}: {first}/{len(ranks)} first, {top_three}/{len(ranks)} top three, "
              f"{ranks.count(None)} misses", flush=True)
        if target == tool and first != len(ranks):
            failures = [query for (query, _), rank in zip(LOOKUPS, ranks) if rank != 1]
            raise RuntimeError(f"expected first-ranked results for {failures}")


def measure_task(tool, case, destination):
    query, header, submission = case
    lookup, lookup_ms = timed(tool, "find", "--json", query)
    matches = json.loads(lookup.stdout) if lookup.returncode == 0 else []
    position = next((index for index, match in enumerate(matches, 1)
                     if match["header"] == header and
                     any(row["id"] == submission for row in match["submissions"])), None)
    result = {"rank": position, "lookup_ms": lookup_ms, "check_ms": None}
    if position is not None:
        output = destination / f"{submission}.cpp"
        output.unlink(missing_ok=True)
        check, check_ms = timed(tool, "check", submission, "--output", str(output))
        if check.returncode != 0 or not output.is_file():
            raise RuntimeError(f"{submission}: {check.stderr or check.stdout}")
        result["check_ms"] = check_ms
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", type=Path, help="optional earlier library checkout")
    parser.add_argument("--search-only", action="store_true", help="only benchmark ranked lookup")
    parser.add_argument("--repetitions", type=int, default=1)
    parser.add_argument("--json", type=Path, help="write the machine probe and stage timings")
    args = parser.parse_args()
    if args.repetitions < 1:
        parser.error("--repetitions must be positive")
    if args.search_only and args.json:
        parser.error("--json requires the full workflow")
    root = Path(__file__).resolve().parents[1]
    tool = root / "tools/contest.py"
    baseline = args.baseline / "tools/contest.py" if args.baseline else None
    if baseline and not baseline.is_file():
        parser.error("--baseline must contain tools/contest.py")

    benchmark_search(tool, baseline)
    if args.search_only:
        return

    targets = {"current": tool}
    if baseline:
        targets["baseline"] = baseline
    cases = []
    with tempfile.TemporaryDirectory(prefix="cp-workflow-") as temp:
        for query, header, submission in TASKS:
            trials = {label: [] for label in targets}
            for repetition in range(args.repetitions):
                ordered = tuple(targets.items())
                for label, target in (ordered if repetition % 2 == 0 else reversed(ordered)):
                    result = measure_task(target, (query, header, submission), Path(temp))
                    if label == "current" and result["rank"] is None:
                        raise RuntimeError(f"{query!r}: expected {header} and {submission}")
                    trials[label].append(result)
            totals = {}
            for label, samples in trials.items():
                lookup = median(item["lookup_ms"] for item in samples)
                checks = [item["check_ms"] for item in samples if item["check_ms"] is not None]
                totals[label] = {"lookup_ms": lookup, "check_ms": median(checks) if checks else None}
            current = totals["current"]
            print(f"{query!r} → {submission}: lookup {current['lookup_ms']:.0f} ms, "
                  f"checked build {current['check_ms']:.0f} ms", flush=True)
            cases.append({"query": query, "header": header, "submission": submission,
                          "samples": trials, "medians": totals})
    if args.json:
        compiler = os.environ.get("CXX", "c++")
        compiler_version = subprocess.check_output([compiler, "--version"], text=True).splitlines()[0]
        sys.path.insert(0, str(root / "tools"))
        from build_identity import source_commit
        report = {"kind": "automated reference workflow", "compiler": compiler_version,
                  "commit": source_commit(), "cases": cases}
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
