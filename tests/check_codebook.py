# SPDX-License-Identifier: MIT
"""Check that the offline codebook matches the maintained catalog and bundles."""

from html import escape
import json
from html.parser import HTMLParser
from pathlib import Path
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from bundle import ROOT, WIDE_INTEGER_HEADERS, bundle
from catalog import load
from codebook import render, search_script
from discovery import PATTERNS, search_score, words
from reference_examples import example, reference_pages, standalone_example


class Index(HTMLParser):
    def __init__(self):
        super().__init__()
        self.ids = set()
        self.cards = {}
        self.anchors = set()

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if "id" in attrs:
            element_id = attrs["id"]
            assert element_id not in self.ids, element_id
            self.ids.add(element_id)
            if tag == "article":
                assert attrs["data-search"]
                self.cards[element_id] = attrs
        if tag == "a" and attrs["href"].startswith("#"):
            self.anchors.add(attrs["href"][1:])
        assert not (tag in {"script", "iframe", "img", "link"} and
                    ("src" in attrs or "href" in attrs)), attrs


def check_search(index, catalog, html):
    groups = json.loads((ROOT / "benchmarks/search_queries.json").read_text(encoding="utf-8"))
    queries = {query: expected for group in groups.values() for query, expected in group.items()}
    headers = sorted(catalog["headers"])
    cards = [index.cards[header[:-4].replace("/", "-")] for header in headers]
    fields = [json.loads(card["data-search"]) for card in cards]
    assert all(set(field[5]) <= PATTERNS.keys() for field in fields), "unknown concept tag"
    upstream = [json.loads(card["data-upstream"]) for card in cards]

    def scores(selected):
        return [
            [search_score(field, words(query)) if field is not None else None for field in selected]
            for query in queries
        ]

    expected_scores = scores(fields)
    for (query, expected), row in zip(queries.items(), expected_scores):
        matches = [header for header, value in sorted(zip(headers, row), key=lambda item: -(item[1] or 0))
                   if value is not None]
        if expected:
            assert set(matches[:3]) & set(expected), (query, matches[:3])
        else:
            assert not matches, (query, matches[:3])

    program = search_script()
    assert program in html
    node = shutil.which("node")
    if node:
        driver = """
const [collections, queries] = JSON.parse(require("node:fs").readFileSync(0, "utf8"));
const output = collections.map(fields => {
  const indexes = fields.map(searchIndex);
  return queries.map(query => indexes.map(index => index === null ? null : score(index, words(query))));
});
process.stdout.write(JSON.stringify(output));
"""
        result = subprocess.run(
            [node, "-e", program + driver], input=json.dumps([[fields, upstream], list(queries)]),
            text=True, capture_output=True, check=True, timeout=10,
        )
        assert json.loads(result.stdout) == [expected_scores, scores(upstream)], "CLI and browser search diverged"


def main():
    catalog = load()
    html = render(catalog)
    index = Index()
    index.feed(html)
    assert index.anchors and index.anchors <= index.ids
    assert index.cards.keys() == {name[:-4].replace("/", "-") for name in catalog["headers"]}
    for header, page in reference_pages().items():
        program, _ = example(header, page)
        assert escape(standalone_example(header, program)) in html, header
        assert escape(bundle([header], None)) in html, header
        card = index.cards[header[:-4].replace("/", "-")]
        assert card["data-portable"] == str(header not in WIDE_INTEGER_HEADERS).lower()
    for query, card_id in (
        ("weights within a distance band", "trees-tree_distance_sums"),
        ("first value at least", "data-structures-segment_tree"),
        ("semantic oracle cyclic rotation", "strings-minimum_rotation"),
    ):
        search = json.loads(index.cards[card_id]["data-search"])
        assert search_score(search, words(query)) is not None, query
    assert json.loads(index.cards["strings-minimum_rotation"]["data-upstream"]) is None
    assert json.loads(index.cards["data-structures-static_range_minimum"]["data-upstream"])
    check_search(index, catalog, html)
    if (ROOT / "submissions").is_dir():
        assert (ROOT / "codebook.html").read_bytes() == html.encode("utf-8")
    print(f"Offline codebook matches {len(index.cards)} standalone headers.")


if __name__ == "__main__":
    main()
