# SPDX-License-Identifier: MIT
"""Verify the public and offline codebooks against the same checked CSES catalog."""

import argparse
from html.parser import HTMLParser
import json
from pathlib import Path
import sys
from zipfile import BadZipFile, ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from build_identity import COMMIT_FILE, COMMIT_META, source_commit
from catalog import cses_task_id, load
from check_cses_catalog import CSES_TASKS


class CodebookCoverage(HTMLParser):
    def __init__(self, html):
        super().__init__()
        self.commits = []
        self.links = set()
        self.searchable = set()
        self.problem_phrases = ()
        self.feed(html)
        self.close()

    def handle_starttag(self, tag, attrs):
        fields = dict(attrs)
        if tag == "meta" and fields.get("name") == COMMIT_META:
            self.commits.append(fields.get("content"))
        if tag == "article":
            self.problem_phrases = json.loads(fields["data-search"])[2]
        if tag == "a":
            task = cses_task_id(fields.get("href", ""))
            if task is not None:
                self.links.add(task)
                if str(task) in self.problem_phrases:
                    self.searchable.add(task)

    def handle_endtag(self, tag):
        if tag == "article":
            self.problem_phrases = ()


def check_ids(actual, expected, label):
    if actual != expected:
        raise ValueError(f"{label}: missing IDs {sorted(expected - actual)}, unexpected IDs {sorted(actual - expected)}")


def adapters(catalog):
    names = {}
    for name, submission in catalog["submissions"].items():
        task = cses_task_id(submission.get("url", ""))
        if task is not None:
            if task in names or not submission.get("oracle"):
                raise ValueError(f"CSES {task}: expected one independently checked adapter")
            names[task] = name
    return names


def check_artifacts(codebook, library, expected_commit):
    if expected_commit != source_commit():
        raise ValueError("the requested commit does not match the source checkout")

    def check_codebook(html, label):
        coverage = CodebookCoverage(html)
        if coverage.commits != [expected_commit]:
            raise ValueError(f"{label}: expected source commit {expected_commit}, got {coverage.commits}")
        check_ids(coverage.links, CSES_TASKS, f"{label} links")
        check_ids(coverage.searchable, CSES_TASKS, f"{label} search index")

    expected = adapters(load())
    check_ids(expected.keys(), CSES_TASKS, "source catalog")
    check_codebook(codebook.read_text(encoding="utf-8"), "public codebook")
    with ZipFile(library) as archive:
        if archive.read(COMMIT_FILE).decode("ascii").strip() != expected_commit:
            raise ValueError(f"library ZIP: expected source commit {expected_commit}")
        check_codebook(archive.read("codebook.html").decode("utf-8"), "offline codebook")
        packaged = adapters(json.loads(archive.read("tests/catalog.json")))
        check_ids(packaged.keys(), CSES_TASKS, "ZIP catalog")
        if packaged != expected:
            raise ValueError("library ZIP: task-to-adapter mapping differs from the source catalog")
        for name in packaged.values():
            source = archive.getinfo(f"submissions/{name}.cpp")
            if source.file_size == 0:
                raise ValueError(f"library ZIP: empty standalone adapter {name}")
            for extension in ("in", "out"):
                archive.getinfo(f"tests/fixtures/{name}.{extension}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("codebook", type=Path)
    parser.add_argument("library", type=Path)
    parser.add_argument("--commit", required=True)
    args = parser.parse_args()
    try:
        check_artifacts(args.codebook, args.library, args.commit)
    except (BadZipFile, KeyError, OSError, ValueError) as error:
        parser.exit(1, f"CSES release: {error}\n")
    print(f"Both codebooks and the ZIP expose all {len(CSES_TASKS)} CSES task IDs from {args.commit}.")


if __name__ == "__main__":
    main()
