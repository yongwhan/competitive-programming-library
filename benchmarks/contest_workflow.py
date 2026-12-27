#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Time statement-style lookup and a checked single-file build."""

import argparse
from pathlib import Path
import subprocess
import sys
import tempfile
from time import perf_counter


TASKS = (
    ("first value at least", "data-structures/segment_tree.hpp", "atcoder_segment_tree"),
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
)


def timed(tool, *arguments):
    start = perf_counter()
    result = subprocess.run([sys.executable, str(tool), *arguments], capture_output=True, text=True,
                            timeout=60)
    return result, (perf_counter() - start) * 1000


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", type=Path, help="optional earlier library checkout")
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    tool = root / "tools/contest.py"
    baseline = args.baseline / "tools/contest.py" if args.baseline else None
    if baseline and not baseline.is_file():
        parser.error("--baseline must contain tools/contest.py")

    with tempfile.TemporaryDirectory(prefix="cp-workflow-") as temp:
        for query, header, submission in TASKS:
            if baseline:
                earlier, elapsed = timed(baseline, "find", query)
                status = "match" if earlier.returncode == 0 and header in earlier.stdout else "miss"
                print(f"baseline {status} {elapsed:.0f} ms", flush=True)
            lookup, lookup_ms = timed(tool, "find", query)
            if lookup.returncode != 0 or header not in lookup.stdout or submission not in lookup.stdout:
                raise RuntimeError(f"{query!r}: expected {header} and {submission}")
            output = Path(temp) / (submission + ".cpp")
            check, check_ms = timed(tool, "check", submission, "--output", str(output))
            if check.returncode != 0 or not output.is_file():
                raise RuntimeError(f"{submission}: {check.stderr or check.stdout}")
            print(f"{query!r} → {submission}: lookup {lookup_ms:.0f} ms, checked build {check_ms:.0f} ms",
                  flush=True)


if __name__ == "__main__":
    main()
