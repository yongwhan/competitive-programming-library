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
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from build_identity import source_commit
from bundle import ROOT, WIDE_INTEGER_HEADERS, Bundler
from catalog import load
from codebook import prose_block, render, search_script, source_path
from discovery import (
    PATTERNS, REFERENCE_INDEX, problem_url_key, query_terms, render_reference_index, search_score, words,
)
from reference_examples import example, reference_pages, standalone_example
from practice_codebook import load_exercises, script as practice_script


class Index(HTMLParser):
    def __init__(self):
        super().__init__()
        self.ids = set()
        self.cards = {}
        self.anchors = set()
        self.problems = {}
        self.practice_links = {}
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
                self.practice_links[element_id] = set()
        if tag == "li" and "data-problem-url" in attrs:
            self.problems[self.active_card].append(attrs)
        if tag == "a" and attrs.get("href", "").startswith("#"):
            self.anchors.add(attrs["href"][1:])
            if "data-reference-exercise" in attrs:
                self.practice_links[self.active_card].add(attrs["href"][1:])
        assert not (tag in {"script", "iframe", "img", "link"} and
                    ("src" in attrs or "href" in attrs)), attrs


class PracticeIndex(HTMLParser):
    def __init__(self, html):
        super().__init__()
        self.exercises = {}
        self.active = None
        self.feed(html)

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if tag == "section" and attrs.get("class") == "exercise":
            self.active = {"links": [], "choices": []}
            self.exercises[attrs["id"]] = self.active
        if self.active is None:
            return
        if tag == "form":
            self.active["form"] = attrs
        if tag == "input":
            self.active["choices"].append(attrs)
        if tag == "a":
            self.active["links"].append(attrs)
        if tag == "details":
            assert "open" not in attrs, "practice solutions must start collapsed"

    def handle_endtag(self, tag):
        if tag == "section":
            self.active = None


def check_practice(catalog, html, hosted_html, node):
    from catalog import judge_link
    from codebook import submission_paths

    groups = load_exercises(catalog)
    exercises = {exercise["submission"]: exercise for group in groups.values() for exercise in group}
    offline = PracticeIndex(html).exercises
    hosted = PracticeIndex(hosted_html).exercises
    assert len(groups) >= 7 and len(exercises) >= 22
    assert offline.keys() == hosted.keys() == {"practice-" + name for name in exercises}
    expected_links = {}
    for name, exercise in exercises.items():
        card = exercise["header"].removesuffix(".hpp").replace("/", "-")
        expected_links.setdefault(card, set()).add("practice-" + name)
    for page in (html, hosted_html):
        index = Index()
        index.feed(page)
        assert {card: links for card, links in index.practice_links.items() if links} == expected_links
        assert page.count("<h4>Worked proof</h4>") >= 12
        assert page.count("<h4>Counterexample</h4>") >= 12
    for name, exercise in exercises.items():
        spec = catalog["submissions"][name]
        header = "#" + exercise["header"].removesuffix(".hpp").replace("/", "-")
        for layout, prefix in ((offline, ""), (hosted, "downloads/")):
            rendered = layout["practice-" + name]
            links = {link["href"]: link for link in rendered["links"]}
            assert "data-practice-reference" in links[header]
            assert judge_link(name, spec) in links
            for path in submission_paths(name):
                artifact = links[prefix + path]
                assert artifact["aria-label"].endswith(f' for {spec["title"]}')
                if prefix:
                    assert "download" in artifact
                else:
                    assert artifact["target"] == "_blank"
            assert rendered["form"]["data-answer"] == str(exercise["answer"])
            assert [radio["data-feedback"] for radio in rendered["choices"]] == [
                feedback for _, feedback in exercise["choices"]
            ]
    source = practice_script()
    assert source in html
    if node:
        driver = """
const assert = require("node:assert/strict");
const vm = require("node:vm");
const source = require("node:fs").readFileSync(0, "utf8");
const data = new Map();
const storage = { getItem: key => data.get(key), setItem: (key, value) => data.set(key, value) };
function load(localStorage) {
  const status = {textContent: ""};
  const answer = {open: false};
  const progress = {hidden: true};
  let choice;
  const form = {
    dataset: {practice: "example", answer: "1"},
    nextElementSibling: answer,
    querySelector: selector => selector === "input:checked" ? choice : status,
    addEventListener(type, listener) { this.submit = listener; },
  };
  const topic = {open: false};
  const exercise = {closest: () => topic};
  const link = {hash: "#practice-example", addEventListener(type, listener) { this.click = listener; }};
  const document = {
    querySelectorAll: selector => selector === "form[data-practice]" ? [form] : [link],
    getElementById: id => id === "practice-example" ? exercise : progress,
  };
  const window = {location: {hash: "#practice-example"}, addEventListener(type, listener) {
    this.hashchange = listener;
  }};
  vm.runInNewContext(source, {document, localStorage, window});
  assert.equal(topic.open, true);
  topic.open = false;
  link.click();
  assert.equal(topic.open, true);
  topic.open = false;
  window.hashchange();
  assert.equal(topic.open, true);
  return {progress, status, answer, choose(value) {
    choice = {value, dataset: {feedback: "Feedback for " + value}};
    form.submit({preventDefault() {}});
  }};
}
const first = load(storage);
assert.equal(first.progress.textContent, "0 of 1 solved");
first.choose("0");
assert.equal(first.status.textContent, "Feedback for 0");
assert.equal(first.answer.open, false);
assert.equal(data.size, 0);
first.choose("1");
assert.equal(first.answer.open, true);
assert.equal(first.progress.textContent, "1 of 1 solved");
first.choose("1");
assert.equal(first.progress.textContent, "1 of 1 solved");
assert.equal(load(storage).progress.textContent, "1 of 1 solved");
const blocked = load({
  getItem() { throw new Error("Blocked"); },
  setItem() { throw new Error("Blocked"); },
});
blocked.choose("1");
assert.equal(blocked.progress.textContent, "1 of 1 solved");
"""
        subprocess.run([node, "-e", driver], input=source, text=True, check=True, timeout=10)
    print(f"Algorithm practice covers {len(exercises)} checked exercises across {len(groups)} topics.")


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
        "which vertices are connected after removing all bridges": ["graphs/biconnectivity.hpp"],
        "cheapest circulation with supplies and lower bounds": ["graphs/min_cost_flow.hpp"],
        "build the smallest string from a known ordering of suffixes": ["strings/suffix_array.hpp"],
        "many queries for the longest common prefix of two suffixes": ["strings/suffix_array.hpp"],
        "branching time travel point updates and range sums": ["data-structures/persistent_lazy_segment_tree.hpp"],
        "maximum multiplicity in a static range": ["data-structures/mo_algorithm.hpp"],
        "need to walk all the roads without using a road twice and print their numbers":
            ["graphs/eulerian_trail.hpp"],
        "maximum number of disjoint friendships in an arbitrary network with odd cycles":
            ["graphs/blossom_matching.hpp"],
        "sum products by xor of the two indices": ["numerical-algorithms/bitwise_convolution.hpp"],
        "merge convex cost functions by splitting a budget to get the least total cost":
            ["dynamic-programming/min_plus_convolution.hpp"],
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
        "https://atcoder.jp/contests/dp/tasks/dp_q": ["data-structures/segment_tree.hpp"],
        "https://atcoder.jp/contests/abc277/tasks/abc277_e": ["graphs/zero_one_bfs.hpp"],
        "https://codeforces.com/problemset/problem/380/C": ["data-structures/segment_tree.hpp"],
        "https://codeforces.com/problemset/problem/432/D": ["strings/pattern_matching.hpp"],
        "https://www.codeforces.com/contest/432/problem/D?locale=en": ["strings/pattern_matching.hpp"],
        "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C":
            ["geometry/convex_polygon_clipping.hpp", "geometry/line_hull_intersection.hpp"],
        "https://onlinejudge.u-aizu.ac.jp/problems/GRL_1_B": ["graphs/bellman_ford.hpp"],
        "https://codeforces.com/gym/432/problem/D": [],
        "https://open.kattis.com/problems/turbo": ["data-structures/fenwick_tree.hpp"],
        "https://open.kattis.com/problems/shortestpath3": ["graphs/bellman_ford.hpp"],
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
const elements = Object.fromEntries(["search-area", "query", "portable", "upstream", "count", "ranked", "search-link"]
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
const location = {search: "?q=wavelet&portable=1&upstream=1"};
const context = vm.createContext({document, location, URLSearchParams});
vm.runInContext(script, context);
const assert = require("node:assert/strict");
assert.equal(elements.query.value, "wavelet");
assert.equal(elements.portable.checked, true);
assert.equal(elements.upstream.checked, true);
assert.equal(elements["search-link"].href, location.search);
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
    prose = prose_block("Use `[begin, end)` with a [lazy action](lazy_action.md).")
    assert prose == '<pre class="api">Use [begin, end) with a lazy action.</pre>\n'
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--require-node", action="store_true", help="require JavaScript parity tests")
    args = parser.parse_args()
    node = shutil.which("node")
    if args.require_node and node is None:
        parser.error("Node.js is required for offline search parity")
    catalog = load()
    assert REFERENCE_INDEX.read_text(encoding="utf-8") == render_reference_index(catalog), (
        "stale search references; run python3 tools/discovery.py > tools/search_reference.json"
    )
    html = render(catalog, commit=source_commit())
    if (ROOT / "submissions").is_dir():
        packaged = (ROOT / "codebook.html").read_text(encoding="utf-8")
        assert packaged == html
        html = packaged
    assert "<p>Use for single-source shortest paths with nonnegative edge weights.</p>" in html
    index = Index()
    index.feed(html)
    assert index.anchors and index.anchors <= index.ids
    assert index.cards.keys() == {name[:-4].replace("/", "-") for name in catalog["headers"]}
    bundler = Bundler()
    commit = source_commit()
    with tempfile.TemporaryDirectory(prefix="cp-codebook-") as directory:
        stage = Path(directory)
        hosted_html = render(catalog, downloads=True, commit=commit, reference_output=stage)
        for header, page in reference_pages().items():
            program, _ = example(header, page)
            for suffix, source in ((".cpp", standalone_example(header, program, bundler)),
                                   (".hpp", bundler.bundle([header], None))):
                path = source_path(header, commit, suffix)
                assert escape(source) in html and escape(source) not in hosted_html, header
                assert f'href="{path}" download' in hosted_html, path
                assert (stage / path).read_bytes() == source.encode("utf-8"), path
            card = index.cards[header[:-4].replace("/", "-")]
            assert card["data-portable"] == str(header not in WIDE_INTEGER_HEADERS).lower()
        assert len(hosted_html) * 10 < len(html) * 6, "hosted index embeds too much source"
    for query, card_id in (
        ("weights within a distance band", "trees-tree_distance_sums"),
        ("first value at least", "data-structures-segment_tree"),
        ("semantic oracle cyclic rotation", "strings-minimum_rotation"),
    ):
        search = json.loads(index.cards[card_id]["data-search"])
        assert search_score(search, words(query)) is not None, query
    assert json.loads(index.cards["strings-minimum_rotation"]["data-upstream"]) is None
    assert json.loads(index.cards["data-structures-static_range_minimum"]["data-upstream"])
    check_practice(catalog, html, hosted_html, node)
    check_search(index, catalog, html, node)
    if node:
        check_contest_search(index, catalog, html, node)
    print(f"Offline codebook matches {len(index.cards)} standalone headers.")


if __name__ == "__main__":
    main()
