#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Validate verification evidence and export standalone judge submissions."""

import argparse
import json
from pathlib import Path
import re
import sys

from bundle import INCLUDE, LOCAL_INCLUDE, ROOT, WIDE_INTEGER_HEADERS, Bundler, bundle

MANIFEST = ROOT / "tests/catalog.json"
MATRIX = ROOT / "docs/verification.md"
FIXTURES = ROOT / "tests/fixtures"
NAME = re.compile(r"[a-z][a-z0-9_]*")
CSES_TASK_URL = re.compile(r"https://cses\.fi/problemset/task/(\d+)/?")


def load():
    return json.loads(MANIFEST.read_text(encoding="utf-8"))


def cses_task_id(url):
    match = CSES_TASK_URL.fullmatch(url)
    return int(match[1]) if match else None


def source(name, submission):
    directory = "library-checker" if "upstream" in submission else "judges"
    stem = submission.get("adapter", name)
    require(isinstance(stem, str) and NAME.fullmatch(stem), f"{name}: invalid adapter ID")
    return ROOT / "examples" / directory / (stem + ".cpp")


def exported_sources(catalog):
    bundler = Bundler()
    return {
        name + ".cpp": bundler.bundle([], source(name, spec))
        for name, spec in sorted(catalog["submissions"].items())
    }


def booklet_source(name):
    return ROOT / "print" / "adapters" / (name + ".cpp")


def judge_link(name, submission):
    if "upstream" in submission:
        return f"https://judge.yosupo.jp/problem/{name}"
    return submission["url"]


def verification_label(submission):
    if "upstream" in submission:
        return "Upstream Library Checker and local fixtures"
    if submission.get("interactive"):
        return "Interactive judge, semantic oracle, and local fixtures"
    if submission.get("oracle") and submission.get("contest_data"):
        return "Semantic oracle, published judge data, and local fixtures"
    if submission.get("oracle"):
        return "Semantic oracle and local fixtures"
    if submission.get("contest_data"):
        return "Published judge data and local fixtures"
    return "Local fixtures"


def render(catalog):
    submissions = catalog["submissions"].values()
    upstream_count = sum("upstream" in spec for spec in submissions)
    oracle_count = sum(bool(spec.get("oracle")) for spec in submissions)
    published_count = sum(bool(spec.get("contest_data")) for spec in submissions)
    fixtures_only_count = sum(not any(spec.get(key) for key in ("upstream", "oracle", "contest_data"))
                              for spec in submissions)
    lines = [
        "# Verification and submission catalog",
        "",
        "Every row links a public header to named regression tests and a complete judge solution. "
        "CI compiles headers independently and exercises those tests with GCC, Clang, and sanitizers.",
        "",
        "All submissions are bundled, compiled without the library include path, and run against "
        "local fixtures. **Upstream** means CI also runs the pinned Library Checker generators and "
        "checkers. **Semantic oracle** marks adapters tested on seeded inputs against an independent answer or witness validator. "
        "**Contest data** means CI checks the standalone adapter or exact booklet code against published judge data. "
        "**Fixtures** means CI checks the input/output fixtures locally. **Interactive judge** means fixtures and "
        "seeded tests use a live local protocol judge to check messages, query limits, and the final result.",
        "",
        f"Coverage across {len(submissions)} submissions includes {upstream_count} pinned Library Checker adapters, "
        f"{oracle_count} adapters with an independent oracle, and {published_count} adapters with published judge data. "
        f"{fixtures_only_count} submissions have local fixtures as their only evidence. "
        "An adapter can have more than one type of evidence. "
        "See [replay instructions](practice.md#replay-independent-adapters-and-published-aoj-cases).",
        "",
        "The ZIP includes ready-to-submit C++17 files under `submissions/`. To export them from a "
        "checkout, run `python3 tools/catalog.py export /tmp/submissions`. Pass an ID after the "
        "directory to export one file.",
        "",
        "| Public header | Regression tests | Judge submissions |",
        "| --- | --- | --- |",
    ]
    for header, row in sorted(catalog["headers"].items()):
        evidence = []
        for filename, functions in row["tests"].items():
            named = ", ".join(f"`{name}`" for name in functions)
            evidence.append(f"[{filename}](../tests/{filename}) ({named})")
        submissions = [f"[`{name}`](#{name.replace('_', '-')})" for name in row["submissions"]]
        guide = Path(header).with_suffix(".md").as_posix()
        compiler = " · **128-bit integers**" if header in WIDE_INTEGER_HEADERS else ""
        lines.append(f"| [`{header}`](../include/{header}) · [Guide](reference/{guide}){compiler} "
                     f"| {'<br>'.join(evidence)} "
                     f"| {', '.join(submissions)} |")

    lines.extend(["", "## Submissions", ""])
    for name, submission in sorted(catalog["submissions"].items()):
        relative = source(name, submission).relative_to(ROOT).as_posix()
        judge = judge_link(name, submission)
        coverage = verification_label(submission)
        alternate = booklet_source(name)
        booklet_link = ""
        if alternate.is_file():
            booklet_link = f" · [Booklet adapter](../{alternate.relative_to(ROOT).as_posix()})"
        lines.extend([
            f"### {name.replace('_', '-')}",
            "",
            f"{coverage}. [{submission['title']}]({judge}) · [Adapter source](../{relative}){booklet_link}",
            "",
        ])
    lines.extend([
        "## Maintaining the matrix",
        "",
        "Update [the catalog](../tests/catalog.json) when adding a header, a regression, or a "
        "submission. Regenerate this page with `python3 tools/catalog.py render > docs/verification.md` "
        "and run `tests/run.sh`.",
        "",
    ])
    return "\n".join(lines)


def local_includes(path):
    return {
        match.group(1)
        for line in path.read_text(encoding="utf-8").splitlines()
        if (match := LOCAL_INCLUDE.fullmatch(line))
    }


def require(condition, message):
    if not condition:
        raise ValueError(message)


def check_practice_tracks(submissions):
    index = ROOT / "docs/practice-tracks.md"
    pages = sorted(index.with_suffix("").glob("*.md"))
    index_links = re.findall(r"\]\(practice-tracks/([a-z-]+\.md)\)", index.read_text(encoding="utf-8"))
    require(pages and sorted(index_links) == [page.name for page in pages],
            "practice index must link to each track exactly once")

    submission_link = re.compile(
        r"^\*\*Submission\*\* \[`([a-z][a-z0-9_]*)`\]"
        r"\(\.\./verification\.md#([a-z0-9-]+)\)$",
        re.MULTILINE,
    )
    adapter_by_anchor = {name.replace("_", "-"): spec for name, spec in submissions.items()}
    core_tracks = {"range-queries", "connectivity", "routes", "strings", "dp-state", "geometry"}
    external = re.compile(r"^### (?:Transfer to another judge|Advanced transfer)\n(.*?)(?=^### |\Z)",
                          re.MULTILINE | re.DOTALL)
    steps = transfers = 0
    for page in pages:
        body = page.read_text(encoding="utf-8")
        sections = re.split(r"^## ([^\n]+)\n", body, flags=re.MULTILINE)
        require(re.search(r"^\*\*Prerequisite check\.\*\* \S", sections[0], re.MULTILINE),
                f"{page.name}: add a prerequisite check")
        require(re.search(r"^### Transfer exercise\s+\*\*Attempt\.\*\* \S", body, re.MULTILINE)
                and re.search(r"<details>\s*<summary>[^<]+</summary>\s+\S", body),
                f"{page.name}: add a transfer exercise and collapsed solution")
        headings = [heading.split(" — ")[0] for heading in sections[1::2]]
        require(headings == ["1. Apply", "2. Choose", "3. Combine"],
                f"{page.name}: expected Apply, Choose, and Combine steps in order")
        for heading, step in zip(sections[1::2], sections[2::2]):
            matches = submission_link.findall(step)
            require(len(matches) == 1, f"{page.name}: {heading} needs one catalog submission link")
            name, anchor = matches[0]
            require(name in submissions and anchor == name.replace("_", "-"),
                    f"{page.name}: invalid catalog link for {name}")
            require(re.search(r"<details>\s*<summary>Worked solution</summary>\s+\S", step),
                    f"{page.name}: {heading} needs a collapsed worked solution")
            steps += 1
        for link in re.findall(r"\]\((\.\./reference/[^)]+\.md)\)", body):
            require((page.parent / link).is_file(), f"{page.name}: missing reference guide {link}")
        exercises = external.findall(body)
        if page.stem in core_tracks:
            require(exercises, f"{page.name}: add a checked problem from another judge")
        for exercise in exercises:
            links = re.findall(r"\[Checked adapter\]\(\.\./verification\.md#([a-z0-9-]+)\)", exercise)
            spec = adapter_by_anchor.get(links[0]) if len(links) == 1 else None
            require(spec and "upstream" not in spec and not cses_task_id(spec["url"]),
                    f"{page.name}: external exercise needs a catalog adapter outside CSES and Library Checker")
            require(f"]({spec['url']})" in exercise.split("<details>", 1)[0]
                    and re.search(r"<details>\s*<summary>Model solution and verification</summary>", exercise),
                    f"{page.name}: link the judge statement before the collapsed solution")
            transfers += 1
    print(f"Practice tracks cover {steps} tested steps across {len(pages)} topics and {transfers} external exercises.")


def check(catalog):
    headers, submissions = catalog["headers"], catalog["submissions"]
    available = {path.relative_to(INCLUDE).as_posix() for path in INCLUDE.rglob("*.hpp")}
    require(headers.keys() == available,
            f"header coverage mismatch; missing {sorted(available - headers.keys())}, "
            f"stale {sorted(headers.keys() - available)}")

    listed_sources = set()
    for name, submission in submissions.items():
        require(NAME.fullmatch(name), f"invalid submission ID: {name}")
        if "oracle" in submission:
            require(submission["oracle"] is True and "upstream" not in submission,
                    f"{name}: invalid oracle evidence")
        if "interactive" in submission:
            require(submission["interactive"] is True and submission.get("oracle")
                    and "contest_data" not in submission,
                    f"{name}: interactive submissions need a live semantic oracle")
        upstream = submission.get("upstream")
        url = submission.get("url", "")
        require(bool(upstream) != bool(url), f"{name}: specify one judge location")
        if upstream:
            require(re.fullmatch(rf"[a-z0-9_]+/{re.escape(name)}", upstream),
                    f"{name}: invalid upstream category or problem")
        else:
            require(url.startswith("https://"), f"{name}: provide an HTTPS judge URL")
        filename = source(name, submission)
        if "adapter" in submission:
            shared = submissions.get(submission["adapter"], {})
            shared_upstream = shared.get("upstream")
            require(upstream and shared_upstream and "adapter" not in shared
                    and shared_upstream.split("/")[0] == upstream.split("/")[0],
                    f"{name}: shared adapter must be a direct submission in the same judge category")
        require(filename.is_file(), f"missing submission source: {filename.relative_to(ROOT)}")
        listed_sources.add(filename)
        inputs = set(FIXTURES.glob(f"{name}.*.in"))
        outputs = set(FIXTURES.glob(f"{name}.*.out"))
        require((FIXTURES / f"{name}.in").is_file() and (FIXTURES / f"{name}.out").is_file(),
                f"{name}: missing primary input or output fixture")
        require({path.with_suffix(".out") for path in inputs} == outputs,
                f"{name}: unpaired additional fixtures")

    available_sources = set((ROOT / "examples/library-checker").glob("*.cpp"))
    available_sources.update((ROOT / "examples/judges").glob("*.cpp"))
    require(listed_sources == available_sources,
            f"unlisted submission sources: {sorted(str(path.relative_to(ROOT)) for path in available_sources - listed_sources)}")

    used = set()
    for header, row in headers.items():
        for field in ("keywords", "intents", "concepts", "related_problems"):
            phrases = row.get(field, [])
            require(isinstance(phrases, list)
                    and all(isinstance(value, str) and value.strip() for value in phrases),
                    f"{header}: {field} must be a list of nonempty strings")
        require(all(url.startswith("https://") for url in row.get("related_problems", [])),
                f"{header}: related problems must use HTTPS URLs")
        require(row["tests"], f"{header}: missing regression evidence")
        for filename, functions in row["tests"].items():
            path = ROOT / "tests" / filename
            require(path.parent == ROOT / "tests" and path.suffix == ".cpp" and path.is_file(),
                    f"{header}: invalid regression file {filename}")
            require(header in local_includes(path), f"{filename}: does not directly include {header}")
            require(functions, f"{filename}: list the regression functions for {header}")
            text = path.read_text(encoding="utf-8")
            definitions, main = text.split("int main()", 1)
            for function in functions:
                require(NAME.fullmatch(function) and re.search(rf"\bvoid\s+{function}\s*\(", definitions)
                        and re.search(rf"\b{function}\s*\(", main),
                        f"{filename}: {function} must be defined and called from main")
        require(row["submissions"], f"{header}: missing submission coverage")
        for name in row["submissions"]:
            require(name in submissions, f"{header}: unknown submission {name}")
            maintained = source(name, submissions[name])
            printed = booklet_source(name)
            require(header in local_includes(maintained)
                    or (printed.is_file() and header in local_includes(printed)),
                    f"{name}: no adapter directly includes {header}")
            used.add(name)

    require(used == submissions.keys(), f"submissions missing from matrix: {sorted(submissions.keys() - used)}")
    require(MATRIX.read_text(encoding="utf-8") == render(catalog),
            "verification page is stale; run: python3 tools/catalog.py render > docs/verification.md")
    check_practice_tracks(submissions)
    print(f"Catalog covers {len(headers)} public headers and {len(submissions)} fixture-tested submissions.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("check", help="validate the catalog and generated matrix")
    commands.add_parser("render", help="print the verification matrix")
    commands.add_parser("upstream", help="print pinned Library Checker problem paths")
    commands.add_parser("categories", help="print a JSON array of upstream categories")
    commands.add_parser("oracle-ids", help="print IDs with a semantic oracle")
    commands.add_parser("interactive-ids", help="print IDs with a live interactive judge")
    focus = commands.add_parser("focus", help="list one header's regression files or submission IDs")
    focus.add_argument("header")
    focus.add_argument("kind", choices=("tests", "submissions"))
    export = commands.add_parser("export", help="write ready-to-submit standalone C++ files")
    export.add_argument("directory", type=Path)
    export.add_argument("name", nargs="?", help="export a single submission ID")
    args = parser.parse_args()

    try:
        catalog = load()
        if args.command == "check":
            check(catalog)
        elif args.command == "render":
            sys.stdout.write(render(catalog))
        elif args.command == "focus":
            require(args.header in catalog["headers"], f"unknown header: {args.header}")
            print("\n".join(catalog["headers"][args.header][args.kind]))
        elif args.command in {"oracle-ids", "interactive-ids"}:
            field = "oracle" if args.command == "oracle-ids" else "interactive"
            for name, spec in sorted(catalog["submissions"].items()):
                if spec.get(field):
                    print(name)
        elif args.command in {"upstream", "categories"}:
            problems = sorted(spec["upstream"] for spec in catalog["submissions"].values() if "upstream" in spec)
            if args.command == "upstream":
                print("\n".join(problems))
            else:
                print(json.dumps(sorted({problem.split("/", 1)[0] for problem in problems})))
        else:
            if args.name is None:
                contents = exported_sources(catalog)
            else:
                require(args.name in catalog["submissions"], f"unknown submission: {args.name}")
                selected = source(args.name, catalog["submissions"][args.name])
                contents = {args.name + ".cpp": bundle([], selected)}
            args.directory.mkdir(parents=True, exist_ok=True)
            for name, content in contents.items():
                (args.directory / name).write_text(content, encoding="utf-8")
    except (KeyError, OSError, ValueError) as error:
        parser.exit(1, f"catalog: {error}\n")


if __name__ == "__main__":
    main()
