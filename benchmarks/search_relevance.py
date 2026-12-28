#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compare search relevance and latency on a fixed set of contest queries."""

import argparse
import json
from pathlib import Path
import statistics
import subprocess
import sys
import time


def check(tool, queries):
    results = {}
    durations = []
    for group, prompts in queries.items():
        rows = {}
        for query, expected in prompts.items():
            start = time.perf_counter()
            completed = subprocess.run(
                [sys.executable, str(tool), "find", "--json", query],
                capture_output=True, check=True, timeout=10, text=True,
            )
            durations.append((time.perf_counter() - start) * 1000)
            matches = [item["header"] for item in json.loads(completed.stdout)]
            rank = next((index for index, name in enumerate(matches, 1) if name in expected), None)
            rows[query] = {"rank": rank, "results": len(matches), "first": matches[0] if matches else None}
        results[group] = rows
    return results, statistics.median(durations)


def report(label, queries, results, median, verbose):
    print(f"{label} (median CLI request {median:.1f} ms)")
    for group, prompts in queries.items():
        positives = [results[group][query]["rank"] for query, expected in prompts.items() if expected]
        negatives = [results[group][query]["results"] for query, expected in prompts.items() if not expected]
        if positives:
            top_three = sum(rank is not None and rank <= 3 for rank in positives)
            print(f"  {group}: top 1 {positives.count(1)}/{len(positives)}, "
                  f"top 3 {top_three}/{len(positives)}, misses {positives.count(None)}")
        if negatives:
            print(f"  {group}: correctly empty {negatives.count(0)}/{len(negatives)}")
        if verbose:
            for query, result in results[group].items():
                print(f"    {query!r}: {result['rank'] or 'miss'} ({result['first'] or 'no results'})")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", type=Path, help="earlier checkout with tools/contest.py")
    parser.add_argument("--queries", type=Path, help="use a different query set")
    parser.add_argument("--json", type=Path, help="save per-query benchmark results")
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()
    directory = Path(__file__).resolve().parent
    query_file = args.queries or directory / "search_queries.json"
    queries = json.loads(query_file.read_text(encoding="utf-8"))
    editions = [("Current", directory.parent)]
    if args.baseline:
        editions.insert(0, ("Baseline", args.baseline))

    data = {}
    for label, edition in editions:
        tool = edition / "tools/contest.py"
        if not tool.is_file():
            parser.error(f"missing {tool}")
        results, median = check(tool, queries)
        report(label, queries, results, median, args.verbose)
        data[label] = {"results": results, "median_ms": median}
    if args.json:
        args.json.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
