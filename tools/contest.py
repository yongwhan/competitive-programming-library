#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Find maintained algorithms and verify standalone contest submissions."""

import argparse
import json
import os
from pathlib import Path
import sys

from bundle import ROOT, WIDE_INTEGER_HEADERS, bundle
from catalog import FIXTURES, judge_link, load, source, verification_label
from discovery import (
    guide_path, problem_url_key, public_problem_id, query_terms, reference_index, reference_metadata,
    search_fields, search_score,
)


def find(catalog, terms, upstream_only, portable, json_output):
    tokens = query_terms(" ".join(terms))
    if not tokens:
        raise ValueError("enter at least one search term")
    query_url = tokens[0][4:] if tokens[0].startswith("url:") else None
    references = reference_index()["headers"]
    ranked = []
    for header, row in catalog["headers"].items():
        requires_int128 = header in WIDE_INTEGER_HEADERS
        if portable and requires_int128:
            continue
        submissions = [(name, catalog["submissions"][name]) for name in row["submissions"]]
        if upstream_only:
            submissions = [(name, spec) for name, spec in submissions if "upstream" in spec]
        if not submissions:
            continue
        title, context, description, summary = references.get(header) or reference_metadata(header)
        fields = search_fields(header, title, row, submissions, context, description, upstream_only=upstream_only,
                               include_urls=query_url is not None)
        score = search_score(fields, tokens)
        if score is not None:
            match = {
                "header": header,
                "guide": guide_path(header),
                "title": title,
                "summary": summary,
                "requires_int128": requires_int128,
                "submissions": [
                    {
                        "id": name,
                        "title": spec["title"],
                        "url": judge_link(name, spec),
                        "verification": verification_label(spec),
                    }
                    for name, spec in submissions
                    if query_url is None or problem_url_key(judge_link(name, spec)) == query_url
                ],
            }
            if query_url is not None and not match["submissions"]:
                match["related_problems"] = [url for url in row.get("related_problems", [])
                                             if problem_url_key(url) == query_url]
            ranked.append((score, header, match))
    matches = [match for _, _, match in sorted(ranked, key=lambda entry: (-entry[0], entry[1]))]
    if json_output:
        print(json.dumps(matches, indent=2))
        return
    if not matches:
        raise ValueError(f"no matching header for {' '.join(terms)!r}")
    for match in matches:
        print(f"{match['title']} ({match['header']})")
        print(f"  {match['summary']}")
        print(f"  Guide: {match['guide']}")
        if match["requires_int128"]:
            print("  Requires compiler support for 128-bit integers.")
        for submission in match["submissions"]:
            print(f"  {submission['id']}: {submission['title']} ({submission['url']})")
            print(f"    {submission['verification']}")
        for url in match.get("related_problems", []):
            print(f"  Related problem: {url}")


def submission_id(catalog, identifier):
    submissions = catalog["submissions"]
    if identifier in submissions:
        return identifier
    key = problem_url_key(identifier)
    if key:
        matches = sorted(name for name, spec in submissions.items() if problem_url_key(judge_link(name, spec)) == key)
    else:
        alias = identifier.strip().casefold()
        matches = sorted(name for name, spec in submissions.items()
                         if alias and public_problem_id(judge_link(name, spec)).casefold() == alias)
    if not matches:
        raise ValueError(f"no submission for {identifier!r}" if key else f"unknown submission ID: {identifier}")
    if len(matches) > 1:
        raise ValueError(f"multiple submissions for {identifier!r}; choose an ID: {', '.join(matches)}")
    return matches[0]


def catalog_cases(name):
    inputs = [FIXTURES / (name + ".in"), *sorted(FIXTURES.glob(name + ".*.in"))]
    return [(path, path.with_suffix(".out")) for path in inputs]


STARTER = """#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}
"""


def init_workspace(catalog, name, directory, with_solution):
    spec = catalog["submissions"].get(name)
    if spec is None:
        raise ValueError(f"unknown submission ID: {name}")

    program = bundle([], source(name, spec)) if with_solution else STARTER
    fixtures = [(file.name, file.read_bytes()) for pair in catalog_cases(name) for file in pair]
    instructions = [
        f"# {spec['title']}",
        "",
        f"[Problem statement]({judge_link(name, spec)}) · {verification_label(spec)}",
        "",
    ]
    if spec.get("interactive"):
        instructions.extend([
            "The fixture files contain hidden judge data. Use the live local judge to replay them.",
            "",
        ])
    instructions.extend([
        "From the library checkout or extracted ZIP, replace `PATH` with this directory.",
        "",
        "```sh",
        f'python3 tools/contest.py check {name} --source "PATH/main.cpp" --output "PATH/submit.cpp"',
        "```",
        "",
    ])
    if spec.get("oracle"):
        instructions.extend(["Add `--oracle` to run generated cases with an independent validator.", ""])
    if "upstream" in spec:
        instructions.extend([
            "For the official generated cases, point `--upstream` at a Library Checker problems checkout.",
            "",
            "```sh",
            f'python3 tools/contest.py judge {name} --upstream "UPSTREAM" --source "PATH/main.cpp"',
            "```",
            "",
        ])
    files = [("main.cpp", program.encode("utf-8")),
             ("README.md", "\n".join(instructions).encode("utf-8")), *fixtures]
    directory.mkdir()
    created = []
    try:
        for filename, content in files:
            path = directory / filename
            with path.open("xb") as file:
                created.append(path)
                file.write(content)
    except OSError:
        for path in created:
            path.unlink()
        directory.rmdir()
        raise
    print(f"Created {directory} with {len(fixtures) // 2} fixture pairs.")


def check(catalog, name, solution, output, timeout, cases, tokens, oracle=False, sanitize=False,
          oracle_seed=None, oracle_cases=None, oracle_case=None, failure_dir=None):
    from difflib import unified_diff
    from itertools import islice
    import subprocess
    import tempfile

    if failure_dir is not None:
        validate_failure_dir(failure_dir)
    catalog_fixtures = []
    interactive = False
    if oracle and name is None:
        raise ValueError("--oracle requires a submission ID")
    if name is not None:
        if name not in catalog["submissions"]:
            raise ValueError(f"unknown submission ID: {name}")
        spec = catalog["submissions"][name]
        interactive = spec.get("interactive", False)
        solution = solution or source(name, spec)
        if oracle and not spec.get("oracle"):
            raise ValueError(f"{name} has no semantic oracle")
        catalog_fixtures = catalog_cases(name)
    elif solution is None or not cases:
        raise ValueError("provide a submission ID or use --source with at least one --case")
    fixtures = cases if oracle else [*catalog_fixtures, *cases]

    if output is not None:
        protected = [solution, *(path for case in [*catalog_fixtures, *cases] for path in case)]
        destination = output.resolve()
        if any(path.resolve() == destination or (output.exists() and path.exists() and output.samefile(path))
               for path in protected):
            raise ValueError("--output must differ from the source and fixture paths")

    text = bundle([], solution)
    with tempfile.TemporaryDirectory(prefix="cp-contest-") as temp:
        binary = compile_submission(text, Path(temp), "submission", sanitize=sanitize)
        if interactive and fixtures:
            fixture_args = [arg for case, expected in fixtures for arg in ("--fixture", str(case), str(expected))]
            run_oracle(name, binary, timeout, fixture_args)
        for case, expected_file in ([] if interactive else fixtures):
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
            if actual != expected and (not tokens or actual.split() != expected.split()):
                expected_lines = expected.decode("utf-8", errors="replace").splitlines(keepends=True)
                actual_lines = actual.decode("utf-8", errors="replace").splitlines(keepends=True)
                diff = unified_diff(expected_lines, actual_lines, expected_file.name, "actual")
                raise ValueError(f"{case.name}: fixture mismatch\n{''.join(islice(diff, 60))}")
            print(f"PASS {case.name}")
        if oracle:
            oracle_args = []
            if oracle_seed is not None:
                oracle_args += ["--seed", str(oracle_seed)]
            if oracle_cases is not None:
                oracle_args += ["--cases", str(oracle_cases)]
            if oracle_case is not None:
                oracle_args += ["--case-index", str(oracle_case)]
            if failure_dir is not None:
                oracle_args += ["--failure-dir", str(failure_dir)]
            run_oracle(name, binary, timeout, oracle_args)
    if output is not None:
        output.write_text(text, encoding="utf-8")
        print(f"Wrote {output}")


def run_oracle(name, binary, timeout, args):
    import subprocess

    checker = ROOT / "tests/check_adapter_oracle.py"
    result = subprocess.run(
        [sys.executable, str(checker), name, str(binary), "--timeout", str(timeout), *args],
        capture_output=True, text=True,
    )
    if result.returncode:
        raise ValueError(result.stderr.strip() or f"{name}: semantic oracle failed")
    print(result.stdout, end="")


def compile_submission(text, directory, name, *, sanitize=False):
    import subprocess

    source_file = directory / (name + ".cpp")
    binary = directory / name
    source_file.write_text(text, encoding="utf-8")
    flags = ["-std=c++17"]
    if sanitize:
        flags.extend(["-O1", "-g", "-fsanitize=address,undefined",
                      "-fno-sanitize-recover=all", "-fno-omit-frame-pointer"])
    else:
        flags.extend(["-O2", "-DNDEBUG"])
    subprocess.run(
        [os.environ.get("CXX", "c++"), *flags, str(source_file), "-o", str(binary)],
        check=True,
    )
    return binary


def stress_process(command, data, timeout):
    import subprocess

    try:
        result = subprocess.run(command, input=data, capture_output=True, timeout=timeout)
    except subprocess.TimeoutExpired as error:
        return error.stdout or b"", error.stderr or b"", f"timed out after {timeout:g}s"
    failure = f"exited with status {result.returncode}" if result.returncode else None
    return result.stdout, result.stderr, failure


def stress_check(checker, directory, files, timeout):
    paths = [directory / name for name in ("input.in", "actual.out", "expected.out")]
    for path in paths:
        path.write_bytes(files[path.name])
    stdout, stderr, error = stress_process(
        [sys.executable, str(checker), *(str(path) for path in paths)], b"", timeout,
    )
    files.update({"checker.out": stdout, "checker.err": stderr})
    return f"checker {error}" if error else None


def validate_failure_dir(directory):
    if directory.exists() or directory.is_symlink():
        raise ValueError(f"--failure-dir already exists: {directory}")
    if not directory.parent.is_dir():
        raise ValueError(f"--failure-dir parent does not exist: {directory.parent}")


def stress(args):
    import tempfile

    validate_failure_dir(args.failure_dir)
    if not args.generator.is_file():
        raise ValueError(f"generator file does not exist: {args.generator}")
    checker = args.checker.resolve() if args.checker is not None else None
    if checker is not None and not checker.is_file():
        raise ValueError(f"checker file does not exist: {checker}")
    compare = bytes.split if args.tokens else bytes
    with tempfile.TemporaryDirectory(prefix="cp-stress-") as temp:
        path = Path(temp)
        candidate = compile_submission(bundle([], args.source), path, "candidate", sanitize=args.sanitize)
        reference = compile_submission(bundle([], args.reference), path, "reference", sanitize=args.sanitize)
        for seed in range(args.seed, args.seed + args.cases):
            data, generator_err, error = stress_process(
                [sys.executable, str(args.generator.resolve()), str(seed)], b"", args.timeout,
            )
            files = {"input.in": data, "generator.err": generator_err}
            failure = f"generator {error}" if error else None
            if failure is None:
                expected, reference_err, error = stress_process([str(reference)], data, args.timeout)
                files.update({"expected.out": expected, "reference.err": reference_err})
                failure = f"reference {error}" if error else None
            if failure is None:
                actual, candidate_err, error = stress_process([str(candidate)], data, args.timeout)
                files.update({"actual.out": actual, "candidate.err": candidate_err})
                if error:
                    failure = f"candidate {error}"
                elif checker is not None:
                    failure = stress_check(checker, path, files, args.timeout)
                elif compare(actual) != compare(expected):
                    failure = "output mismatch"
            if failure is not None:
                args.failure_dir.mkdir()
                for name, content in files.items():
                    (args.failure_dir / name).write_bytes(content)
                (args.failure_dir / "failure.txt").write_text(
                    f"seed {seed}\n{failure}\n", encoding="utf-8",
                )
                raise ValueError(f"seed {seed}: {failure}. Saved evidence to {args.failure_dir}")
    print(f"PASS {args.cases} seeds ({args.seed} to {args.seed + args.cases - 1})")


def judge(catalog, name, upstream, solution):
    import subprocess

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
    lookup = commands.add_parser("find", help="search algorithms and submissions by name, operation, or judge URL")
    lookup.add_argument("terms", nargs="+")
    lookup.add_argument("--upstream", action="store_true", help="show only pinned Library Checker adapters")
    lookup.add_argument("--portable", action="store_true", help="show headers in the portable bundle")
    lookup.add_argument("--json", action="store_true", help="return search results as JSON")
    workspace = commands.add_parser("init", help="create a practice workspace for a catalog submission")
    workspace.add_argument("name", help="submission ID, judge problem ID, or judge statement URL")
    workspace.add_argument("directory", type=Path, help="new directory with an existing parent")
    workspace.add_argument("--with-solution", action="store_true", help="start with the bundled reference solution")
    test = commands.add_parser("check", help="bundle, compile, and check a submission offline")
    test.add_argument("name", nargs="?", help="submission ID, judge problem ID, or judge statement URL")
    test.add_argument("--source", type=Path, help="check your C++ source instead of the included adapter")
    test.add_argument("--case", action="append", nargs=2, type=Path, default=[], metavar=("INPUT", "EXPECTED"),
                      help="check a custom input and expected output pair (repeatable)")
    test.add_argument("--output", type=Path, help="save the standalone C++ source after all checks pass")
    test.add_argument("--timeout", type=float, default=10.0, help="seconds per case (default: 10)")
    test.add_argument("--tokens", action="store_true", help="compare whitespace-delimited fixture tokens")
    test.add_argument("--oracle", action="store_true",
                      help="run the catalog's generated semantic cases in place of its fixed fixtures")
    test.add_argument("--oracle-seed", type=int, help="seed for generated semantic cases")
    test.add_argument("--oracle-cases", type=int, help="number of generated semantic cases (default: 48)")
    test.add_argument("--oracle-case", type=int, help="replay one zero-based generated case")
    test.add_argument("--failure-dir", type=Path, help="save the first generated failure in a new directory")
    upstream = commands.add_parser("judge", help="verify with the Library Checker generators and checker")
    upstream.add_argument("name", help="submission ID, judge problem ID, or judge statement URL with upstream verification")
    upstream.add_argument("--upstream", type=Path, required=True, help="Library Checker problems checkout")
    upstream.add_argument("--source", type=Path, help="judge your C++ source instead of the included adapter")
    fuzz = commands.add_parser("stress", help="compare a solution against a reference on seeded inputs")
    fuzz.add_argument("--source", type=Path, required=True, help="candidate C++ source")
    fuzz.add_argument("--reference", type=Path, required=True, help="reference C++ source")
    fuzz.add_argument("--generator", type=Path, required=True, help="Python file taking one decimal seed")
    fuzz.add_argument("--seed", type=int, default=0, help="first seed (default: 0)")
    fuzz.add_argument("--cases", type=int, default=100, help="number of consecutive seeds (default: 100)")
    fuzz.add_argument("--timeout", type=float, default=10.0, help="seconds per process (default: 10)")
    comparison = fuzz.add_mutually_exclusive_group()
    comparison.add_argument("--tokens", action="store_true", help="compare whitespace-delimited tokens")
    comparison.add_argument("--checker", type=Path, metavar="CHECKER.py",
                            help="validate candidates with a Python checker given input, actual and expected paths")
    fuzz.add_argument("--failure-dir", type=Path, default=Path("stress-failure"),
                     help="new directory for the first failure (default: stress-failure)")
    for mode in (test, fuzz):
        mode.add_argument("--sanitize", action="store_true",
                          help="build with assertions, AddressSanitizer and UndefinedBehaviorSanitizer")
    args = parser.parse_args()
    errors = (OSError, ValueError)
    if args.command != "find":
        from subprocess import CalledProcessError
        errors += (CalledProcessError,)

    try:
        if args.command in {"check", "stress"} and not 0 < args.timeout < float("inf"):
            raise ValueError("--timeout must be positive and finite")
        if args.command == "check":
            if any(value is not None for value in (args.oracle_seed, args.oracle_cases, args.oracle_case)) and not args.oracle:
                raise ValueError("--oracle-seed, --oracle-cases and --oracle-case require --oracle")
            if args.failure_dir is not None and not args.oracle:
                raise ValueError("--failure-dir requires --oracle")
            if args.oracle_cases is not None and args.oracle_cases < 1:
                raise ValueError("--oracle-cases must be positive")
            if args.oracle_case is not None:
                if args.oracle_case < 0:
                    raise ValueError("--oracle-case must be nonnegative")
                if args.oracle_cases is not None:
                    raise ValueError("--oracle-case and --oracle-cases are mutually exclusive")
        if args.command == "stress":
            if args.cases < 1:
                raise ValueError("--cases must be positive")
            stress(args)
        elif args.command == "find":
            find(load(), args.terms, args.upstream, args.portable, args.json)
        else:
            catalog = load()
            name = submission_id(catalog, args.name) if args.name is not None else None
            if args.command == "init":
                init_workspace(catalog, name, args.directory, args.with_solution)
            elif args.command == "judge":
                judge(catalog, name, args.upstream, args.source)
            else:
                check(catalog, name, args.source, args.output, args.timeout, args.case, args.tokens,
                      oracle=args.oracle, sanitize=args.sanitize,
                      oracle_seed=args.oracle_seed, oracle_cases=args.oracle_cases, oracle_case=args.oracle_case,
                      failure_dir=args.failure_dir)
    except errors as error:
        parser.exit(1, f"contest: {error}\n")


if __name__ == "__main__":
    main()
