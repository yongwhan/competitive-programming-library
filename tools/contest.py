#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Find maintained algorithms and verify standalone contest submissions."""

import argparse
from difflib import unified_diff
from itertools import islice
import os
from pathlib import Path
import re
import subprocess
import tempfile

from bundle import ROOT, bundle
from catalog import FIXTURES, judge_link, load, source


def words(text):
    return re.findall(r"[^\W_]+", text.casefold())


def find(catalog, terms):
    tokens = words(" ".join(terms))
    if not tokens:
        raise ValueError("enter at least one search term")
    matches = []
    for header, row in sorted(catalog["headers"].items()):
        submissions = row["submissions"]
        guide = Path(header).with_suffix(".md")
        with (ROOT / "docs/reference" / guide).open(encoding="utf-8") as file:
            title = file.readline().lstrip("# ").strip()
        descriptions = [header, title, *row.get("keywords", []), *submissions]
        descriptions.extend(catalog["submissions"][name]["title"] for name in submissions)
        haystack = set(words(" ".join(descriptions)))
        if all(token in haystack for token in tokens):
            matches.append((header, guide.as_posix(), title, submissions))
    if not matches:
        raise ValueError(f"no matching header for {' '.join(terms)!r}")
    for header, guide, title, submissions in matches:
        print(f"{title} ({header})")
        print(f"  Guide: docs/reference/{guide}")
        for name in submissions:
            spec = catalog["submissions"][name]
            print(f"  {name}: {spec['title']} ({judge_link(name, spec)})")


def check(catalog, name, solution, output, timeout, cases):
    fixtures = []
    if name is not None:
        if name not in catalog["submissions"]:
            raise ValueError(f"unknown submission ID: {name}")
        solution = solution or source(name, catalog["submissions"][name])
        inputs = [FIXTURES / (name + ".in"), *sorted(FIXTURES.glob(name + ".*.in"))]
        fixtures.extend((path, path.with_suffix(".out")) for path in inputs)
    elif solution is None or not cases:
        raise ValueError("provide a submission ID or use --source with at least one --case")
    fixtures.extend(cases)

    if output is not None:
        protected = [solution, *(path for case in fixtures for path in case)]
        destination = output.resolve()
        if any(path.resolve() == destination or (output.exists() and path.exists() and output.samefile(path))
               for path in protected):
            raise ValueError("--output must differ from the source and fixture paths")

    text = bundle([], solution)
    compiler = os.environ.get("CXX", "c++")
    with tempfile.TemporaryDirectory(prefix="cp-contest-") as temp:
        compiled_source = Path(temp) / "submission.cpp"
        binary = Path(temp) / "submission"
        compiled_source.write_text(text, encoding="utf-8")
        subprocess.run(
            [compiler, "-std=c++17", "-O2", "-DNDEBUG", str(compiled_source), "-o", str(binary)],
            check=True,
        )
        for case, expected_file in fixtures:
            expected = expected_file.read_bytes()
            with case.open("rb") as data:
                try:
                    actual = subprocess.run(
                        [str(binary)], stdin=data, stdout=subprocess.PIPE, check=True, timeout=timeout,
                    ).stdout
                except subprocess.TimeoutExpired as error:
                    raise ValueError(f"{case.name}: timed out after {timeout:g}s") from error
                except subprocess.CalledProcessError as error:
                    raise ValueError(f"{case.name}: program exited with status {error.returncode}") from error
            if actual != expected:
                expected_lines = expected.decode("utf-8", errors="replace").splitlines(keepends=True)
                actual_lines = actual.decode("utf-8", errors="replace").splitlines(keepends=True)
                diff = unified_diff(expected_lines, actual_lines, expected_file.name, "actual")
                raise ValueError(f"{case.name}: fixture mismatch\n{''.join(islice(diff, 60))}")
            print(f"PASS {case.name}")
    if output is not None:
        output.write_text(text, encoding="utf-8")
        print(f"Wrote {output}")


def judge(catalog, name, upstream, solution):
    if name not in catalog["submissions"]:
        raise ValueError(f"unknown submission ID: {name}")
    problem = catalog["submissions"][name].get("upstream")
    if problem is None:
        raise ValueError(f"{name}: no upstream Library Checker problem is registered")
    if not (upstream / "generate.py").is_file() or not (upstream / problem / "info.toml").is_file():
        raise ValueError(f"{upstream}: missing Library Checker generators for {problem}")
    command = ["bash", str(ROOT / "tools/verify_judge.sh"), str(upstream.resolve()), problem]
    if solution is not None:
        if not solution.is_file():
            raise ValueError(f"source file does not exist: {solution}")
        command.append(str(solution.resolve()))
    subprocess.run(command, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    lookup = commands.add_parser("find", help="search header and submission names")
    lookup.add_argument("terms", nargs="+")
    test = commands.add_parser("check", help="bundle, compile, and run a submission's local fixtures")
    test.add_argument("name", nargs="?", help="submission ID shown by find or the verification catalog")
    test.add_argument("--source", type=Path, help="check your C++ source instead of the included adapter")
    test.add_argument("--case", action="append", nargs=2, type=Path, default=[], metavar=("INPUT", "EXPECTED"),
                      help="check a custom input and expected output pair (repeatable)")
    test.add_argument("--output", type=Path, help="save the standalone C++ source after every fixture passes")
    test.add_argument("--timeout", type=float, default=10.0, help="seconds per fixture (default: 10)")
    upstream = commands.add_parser("judge", help="verify with the Library Checker generators and checker")
    upstream.add_argument("name", help="submission ID with upstream verification")
    upstream.add_argument("--upstream", type=Path, required=True, help="Library Checker problems checkout")
    upstream.add_argument("--source", type=Path, help="judge your C++ source instead of the included adapter")
    args = parser.parse_args()

    try:
        catalog = load()
        if args.command == "find":
            find(catalog, args.terms)
        elif args.command == "judge":
            judge(catalog, args.name, args.upstream, args.source)
        else:
            if not 0 < args.timeout < float("inf"):
                raise ValueError("--timeout must be positive and finite")
            check(catalog, args.name, args.source, args.output, args.timeout, args.case)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"contest: {error}\n")


if __name__ == "__main__":
    main()
