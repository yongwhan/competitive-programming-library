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


def request(tool, query, expected):
    start = time.perf_counter()
    completed = subprocess.run(
        [sys.executable, str(tool), "find", "--json", query],
        capture_output=True, check=True, timeout=10, text=True,
    )
    elapsed = (time.perf_counter() - start) * 1000
    matches = [item["header"] for item in json.loads(completed.stdout)]
    rank = next((index for index, name in enumerate(matches, 1) if name in expected), None)
    return {"rank": rank, "results": len(matches), "first": matches[0] if matches else None}, elapsed


def check(editions, queries, repetitions):
    data = {label: {"results": {group: {} for group in queries}, "durations": []}
            for label, _ in editions}
    prompts = [(group, query, expected) for group, items in queries.items() for query, expected in items.items()]
    for repetition in range(repetitions):
        for index, (group, query, expected) in enumerate(prompts):
            # Alternate order to share any warm file-cache effect between editions.
            order = editions if (repetition + index) % 2 == 0 else editions[::-1]
            for label, tool in order:
                result, elapsed = request(tool, query, expected)
                edition = data[label]
                saved = edition["results"][group].setdefault(query, result)
                if saved != result:
                    raise RuntimeError(f"{label}: inconsistent results for {query!r}")
                edition["durations"].append(elapsed)
    for edition in data.values():
        durations = edition.pop("durations")
        edition["samples"] = len(durations)
        edition["median_ms"] = statistics.median(durations)
        edition["p95_ms"] = statistics.quantiles(durations, n=100, method="inclusive")[94] if len(durations) > 1 else durations[0]
    return data


def report(label, queries, edition, verbose):
    results = edition["results"]
    print(f"{label} ({edition['samples']} CLI calls, median {edition['median_ms']:.1f} ms, "
          f"p95 {edition['p95_ms']:.1f} ms)")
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
    parser.add_argument("--repetitions", type=int, default=1, help="calls per query and edition")
    parser.add_argument("--json", type=Path, help="save per-query results and latency percentiles")
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()
    if args.repetitions < 1:
        parser.error("--repetitions must be positive")
    directory = Path(__file__).resolve().parent
    query_file = args.queries or directory / "search_queries.json"
    queries = json.loads(query_file.read_text(encoding="utf-8"))
    if not any(queries.values()):
        parser.error("the query set is empty")
    editions = [("Current", directory.parent / "tools/contest.py")]
    if args.baseline:
        editions.insert(0, ("Baseline", args.baseline / "tools/contest.py"))
    for _, tool in editions:
        if not tool.is_file():
            parser.error(f"missing {tool}")

    data = check(editions, queries, args.repetitions)
    for label, edition in data.items():
        report(label, queries, edition, args.verbose)
    if args.json:
        args.json.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
