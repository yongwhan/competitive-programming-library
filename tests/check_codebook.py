# SPDX-License-Identifier: MIT
"""Check that the offline codebook matches the maintained catalog and bundles."""

import argparse
from html import escape
import json
from html.parser import HTMLParser
from pathlib import Path
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from build_identity import source_commit
from bundle import ROOT, WIDE_INTEGER_HEADERS, Bundler
from catalog import load
from codebook import render, search_script
from discovery import (
    PATTERNS, REFERENCE_INDEX, problem_url_key, query_terms, render_reference_index, search_score, words,
)
from reference_examples import example, reference_pages, standalone_example


class Index(HTMLParser):
    def __init__(self):
        super().__init__()
        self.ids = set()
        self.cards = {}
        self.anchors = set()
        self.problems = {}
        self.active_card = None

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if "id" in attrs:
            element_id = attrs["id"]
            assert element_id not in self.ids, element_id
            self.ids.add(element_id)
            if tag == "article":
                assert attrs["data-search"]
                self.cards[element_id] = attrs
                self.active_card = element_id
                self.problems[element_id] = []
        if tag == "li" and "data-problem-url" in attrs:
            self.problems[self.active_card].append(attrs)
        if tag == "a" and attrs["href"].startswith("#"):
            self.anchors.add(attrs["href"][1:])
        assert not (tag in {"script", "iframe", "img", "link"} and
                    ("src" in attrs or "href" in attrs)), attrs


def check_search(index, catalog, html, node):
    queries = {}
    for filename in ("search_queries.json", "search_fresh_evaluation.json", "search_fresh_holdout.json"):
        groups = json.loads((ROOT / "benchmarks" / filename).read_text(encoding="utf-8"))
        queries.update((query, expected) for group in groups.values() for query, expected in group.items())
    queries.update({
        "circumcenter coordinates of three given points": ["geometry/circumcircle.hpp"],
        "sliding gcd of the most recent entries": ["data-structures/aggregate_queue.hpp"],
        "first shared parent above two rooted vertices": ["trees/lowest_common_ancestor.hpp"],
        "count the minimum edges whose removal separates the endpoints": ["graphs/flow_network.hpp"],
    })
    phrases = [query_terms(query) for query in queries]
    headers = sorted(catalog["headers"])
    cards = [index.cards[header[:-4].replace("/", "-")] for header in headers]
    fields = [json.loads(card["data-search"]) for card in cards]
    assert all(set(field[5]) <= PATTERNS.keys() for field in fields), "unknown concept tag"
    upstream = [json.loads(card["data-upstream"]) for card in cards]

    def scores(selected):
        return [
            [search_score(field, phrase) if field is not None else None for field in selected]
            for phrase in phrases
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
    if node:
        driver = """
const [collections, queries] = JSON.parse(require("node:fs").readFileSync(0, "utf8"));
const output = collections.map(fields => {
  const indexes = fields.map(searchIndex);
  return queries.map(query => {
    const terms = queryTerms(query);
    return indexes.map(index => index === null ? null : score(index, terms));
  });
});
process.stdout.write(JSON.stringify(output));
"""
        result = subprocess.run(
            [node, "-e", program + driver], input=json.dumps([[fields, upstream], list(queries)]),
            text=True, capture_output=True, check=True, timeout=10,
        )
        assert json.loads(result.stdout) == [expected_scores, scores(upstream)], "CLI and browser search diverged"


def check_contest_search(index, catalog, html, node):
    prompts = {}
    for filename in ("search_release_holdout.json", "search_contest_regressions.json", "search_post_publication.json"):
        groups = json.loads((ROOT / "benchmarks" / filename).read_text(encoding="utf-8"))
        prompts.update((query, expected) for group in groups.values() for query, expected in group.items())
    prompts.update({
        "https://cses.fi/problemset/task/1696/?source=practice#statement":
            ["graphs/bipartite_right_matching.hpp"],
        "https://judge.yosupo.jp/problem/bipartitematching": ["graphs/hopcroft_karp.hpp"],
        "http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?lang=en&id=GRL_1_B":
            ["graphs/bellman_ford.hpp"],
        "https://unknown.example/problem/1696": [],
        "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_0_Z": [],
    })
    modes = [[], ["--portable"], ["--upstream"], ["--portable", "--upstream"]]
    headers = sorted(catalog["headers"])
    cards = [index.cards[header[:-4].replace("/", "-")] for header in headers]
    header_for_card = {card["id"]: header for header, card in zip(headers, cards)}
    # Run the inline application script with just the DOM operations it uses.
    driver = """
const fs = require("node:fs");
const vm = require("node:vm");
const {script, cards, problems, prompts, modes} = JSON.parse(fs.readFileSync(0, "utf8"));
function element() {
  return { value: "", checked: false, children: [], addEventListener() {},
           replaceChildren() { this.children = []; },
           append(child) { this.children.push(child); } };
}
const elements = Object.fromEntries(["search-area", "query", "portable", "upstream", "count", "ranked"]
  .map(id => [id, element()]));
const articles = cards.map(card => ({
  id: card.id,
  dataset: {search: card["data-search"], portable: card["data-portable"], upstream: card["data-upstream"]},
  querySelector() { return {textContent: card.id}; },
  querySelectorAll() {
    return problems[card.id].map(row => ({
      dataset: {problemUrl: row["data-problem-url"], upstream: row["data-upstream"]},
    }));
  },
}));
const document = {
  getElementById(id) { return elements[id]; },
  querySelectorAll(selector) { return selector === "article" ? articles : []; },
  createElement: element,
};
const context = vm.createContext({document});
vm.runInContext(script, context);
const result = modes.map(flags => prompts.map(prompt => {
  elements.query.value = prompt;
  elements.portable.checked = flags.includes("--portable");
  elements.upstream.checked = flags.includes("--upstream");
  vm.runInContext("filter()", context);
  return {
    ranked: elements.ranked.children.map(item => item.children[0].href.slice(1)),
    visible: articles.filter(card => !card.hidden).map(card => card.id),
    problems: Object.fromEntries(articles.filter(card => !card.hidden).map(card => [
      card.id, vm.runInContext("problemLists", context)[articles.indexOf(card)]
        .filter(row => !row.hidden).map(row => [row.dataset.problemUrl, row.dataset.upstream]),
    ])),
  };
}));
process.stdout.write(JSON.stringify(result));
"""
    script = html.split("<script>", 1)[1].split("</script>", 1)[0]
    result = subprocess.run([node, "-e", driver],
                            input=json.dumps(dict(script=script, cards=cards, problems=index.problems, prompts=list(prompts), modes=modes)),
                            text=True, capture_output=True, timeout=20)
    assert result.returncode == 0, result.stderr
    relevance = 0
    for flags, responses in zip(modes, json.loads(result.stdout)):
        for (query, expected), browser in zip(prompts.items(), responses):
            cli = subprocess.check_output(
                [sys.executable, str(ROOT / "tools/contest.py"), "find", "--json", *flags, query],
                text=True, timeout=10,
            )
            matches = json.loads(cli)
            ranked = [entry["header"] for entry in matches]
            visible = [header_for_card[card] for card in browser["visible"]]
            browser_ranked = [header_for_card[card] for card in browser["ranked"]]
            assert (browser_ranked, visible) == (ranked[:8], sorted(ranked)), (flags, query, ranked, browser_ranked)
            if problem_url_key(query):
                for match in matches:
                    card_id = match["header"][:-4].replace("/", "-")
                    urls = [problem_url_key(row["url"]) for row in match["submissions"]]
                    # Related links can coexist with real adapters for the same URL.
                    assert set(url for url, _ in browser["problems"][card_id]) == {problem_url_key(query)}
                    assert all(url == problem_url_key(query) for url in urls)
            if "--upstream" in flags:
                assert all(upstream == "true" for rows in browser["problems"].values() for _, upstream in rows)
            if not expected:
                assert not ranked, (flags, query, ranked)
            elif not flags:
                assert set(expected) & set(ranked[:3]), (query, ranked[:3])
                relevance += 1
    positive = sum(bool(expected) for expected in prompts.values())
    print(f"CLI and offline codebook agree on {len(prompts)} regression prompts in {len(modes)} filter modes. "
          f"Top-three relevance is {relevance}/{positive}.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--require-node", action="store_true", help="require JavaScript parity tests")
    args = parser.parse_args()
    node = shutil.which("node")
    if args.require_node and node is None:
        parser.error("Node.js is required for offline search parity")
    catalog = load()
    assert REFERENCE_INDEX.read_text(encoding="utf-8") == render_reference_index(catalog["headers"]), (
        "stale search references; run python3 tools/discovery.py > tools/search_reference.json"
    )
    html = render(catalog, commit=source_commit())
    if (ROOT / "submissions").is_dir():
        packaged = (ROOT / "codebook.html").read_text(encoding="utf-8")
        assert packaged == html
        html = packaged
    index = Index()
    index.feed(html)
    assert index.anchors and index.anchors <= index.ids
    assert index.cards.keys() == {name[:-4].replace("/", "-") for name in catalog["headers"]}
    bundler = Bundler()
    for header, page in reference_pages().items():
        program, _ = example(header, page)
        assert escape(standalone_example(header, program, bundler)) in html, header
        assert escape(bundler.bundle([header], None)) in html, header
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
    check_search(index, catalog, html, node)
    if node:
        check_contest_search(index, catalog, html, node)
    print(f"Offline codebook matches {len(index.cards)} standalone headers.")


if __name__ == "__main__":
    main()
