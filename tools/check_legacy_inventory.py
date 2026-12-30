#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check archived files and synchronize the historical navigation with its audit."""

import argparse
from collections import Counter
import json
import sys
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "docs/index.md"
ROW = re.compile(r"^\| \[[^\]]+\]\(\.\./(legacy/[^)]+)\) \|", re.MULTILINE)
INDEX_HEAD = "| Algorithm or example | Former filename |"
INDEX_RULE = "| --- | --- |"


def cells(line):
    return line.removeprefix("| ").removesuffix(" |").split(" | ")


def paths(text):
    return Counter(ROW.findall(text))


def render(index, audit):
    evidence = {}
    for line in audit.splitlines():
        if (match := ROW.match(line)):
            _, _, source, syntax, maintained = cells(line)
            evidence[match[1]] = (source.split(" ·", 1)[0], syntax, maintained)

    rendered = []
    for line in index.splitlines():
        if line.startswith(INDEX_HEAD):
            line = INDEX_HEAD + " Source evidence | GNU syntax | Related maintained API |"
        elif line.startswith(INDEX_RULE):
            line = INDEX_RULE + " --- | --- | --- |"
        elif (match := ROW.match(line)):
            name, old_name, *_ = cells(line)
            line = "| " + " | ".join((name, old_name, *evidence[match[1]])) + " |"
        rendered.append(line)
    return "\n".join(rendered) + "\n"


def reuse_report(audit):
    commits = dict(re.findall(r"^\[([0-9a-f]+)\]: (https?://\S+)", audit, re.MULTILINE))
    rows = []
    for line in audit.splitlines():
        if (match := ROW.match(line)):
            _, first_seen, evidence, syntax, maintained = cells(line)
            revision = re.match(r"\[([0-9a-f]+)\]", first_seen)[1]
            rows.append({
                "file": match[1],
                "first_visible_commit": commits[revision],
                "source_evidence": evidence.split(" ·", 1)[0],
                "upstream_leads": sorted(set(re.findall(r"\]\((https?://[^)]+)\)", evidence))),
                "maintained_headers": re.findall(r"\]\(\.\./(include/[^)]+)\)", maintained),
                "release_scope": "historical archive",
                "gnu_syntax": syntax,
            })
    return sorted(rows, key=lambda row: row["file"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    output = parser.add_mutually_exclusive_group()
    output.add_argument("--render", action="store_true", help="print the refreshed historical index")
    output.add_argument("--reuse-report", action="store_true", help="print file-by-file source evidence as JSON")
    args = parser.parse_args()
    audit = (ROOT / "docs/legacy-audit.md").read_text(encoding="utf-8")
    index = INDEX.read_text(encoding="utf-8")
    expected = Counter({
        path.relative_to(ROOT).as_posix(): 1
        for path in (ROOT / "legacy").rglob("*")
        if path.is_file() and path.suffix in {".cpp", ".sh"}
    })
    root_sources = sorted(path.name for path in ROOT.iterdir()
                          if path.is_file() and path.suffix in {".cpp", ".sh"})
    if not expected or root_sources:
        parser.exit(1, f"Missing or uncategorized archive. Root sources: {root_sources}\n")
    for filename, text in ((INDEX.name, index), ("legacy-audit.md", audit)):
        actual = paths(text)
        if actual != expected:
            parser.exit(1, f"{filename}: missing {sorted(expected - actual)}, extra {sorted(actual - expected)}\n")
    refreshed = render(index, audit)
    if args.render:
        sys.stdout.write(refreshed)
    elif index != refreshed:
        parser.exit(1, "Historical index evidence is stale. Render it with --render.\n")
    elif args.reuse_report:
        json.dump(reuse_report(audit), sys.stdout, indent=2)
        print()
    else:
        print(f"Both legacy indexes cover {len(expected)} files with matching evidence.")


if __name__ == "__main__":
    main()
