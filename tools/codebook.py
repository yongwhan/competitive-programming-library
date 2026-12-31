#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Build a standalone, searchable HTML contest reference from maintained sources."""

import argparse
from collections import defaultdict
from functools import partial
from html import escape
import json
from pathlib import Path
import re
import subprocess
from zipfile import BadZipFile, ZipFile

import practice_codebook
from build_identity import COMMIT_FILE, COMMIT_META, source_commit
from bundle import ROOT, WIDE_INTEGER_HEADERS, Bundler
from catalog import cses_task_id, judge_link, load, verification_label
from discovery import (
    CONCEPT_GAPS, DESCRIPTION_ALIASES, DESCRIPTION_FILLER, FILLER, JUDGE_ID, NUMBERS, PATTERNS, WEIGHTS,
    problem_url_key, public_problem_id, reference_index, search_fields,
)
from reference_examples import example, reference_pages, standalone_example

TOPICS = {
    "data-structures": "Data structures",
    "dynamic-programming": "Dynamic programming",
    "introductory": "Introductory problems",
    "interactive": "Interactive problems",
    "sorting-searching": "Sorting and searching",
    "geometry": "Geometry",
    "graphs": "Graphs",
    "mathematics": "Mathematics",
    "numerical-algorithms": "Numerical algorithms",
    "strings": "Strings",
    "trees": "Trees",
}

PAGE_START = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>C++17 contest reference</title>
<style>
  :root { color-scheme: light; font: 100%/1.55 system-ui, sans-serif; color: #172529; background: #f3f7f5; }
  body { max-width: 68rem; margin: auto; padding: 2rem max(1rem, min(4vw, 3rem)); }
  header { border-top: .35rem solid #17745e; padding-top: 1rem; }
  header code { overflow-wrap: anywhere; }
  h1 { font-size: clamp(2rem, 5vw, 3.5rem); line-height: 1.1; letter-spacing: -.045em; margin: 0; }
  h2 { font-size: 1.3rem; margin: 2rem 0 .5rem; }
  h3 { font-size: 1rem; margin: 0; }
  a { color: #095a48; }
  input[type=search] { box-sizing: border-box; display: block; width: 100%; padding: .55rem; margin: .3rem 0;
          font: inherit; border: 1px solid #627871; border-radius: .3rem; background: #fff; }
  :focus-visible { outline: 3px solid #156a55; outline-offset: 3px; }
  #count { margin-top: .35rem; color: #3c554e; }
  #ranked { padding-left: 1.5rem; }
  #ranked li { margin: .2rem 0; }
  .search-options label { display: inline-block; margin: .2rem 1rem .2rem 0; }
  nav ul { display: flex; flex-wrap: wrap; gap: .4rem 1.2rem; padding: 0; list-style: none; }
  article { background: #fff; padding: .8rem 1rem; margin-bottom: .6rem;
            border: 1px solid #cddbd5; border-radius: .4rem; }
  article:target { outline: 2px solid #17745e; }
  article > p { margin: .25rem 0 .6rem; overflow-wrap: anywhere; }
  details { margin: .35rem 0; }
  summary { cursor: pointer; font-weight: 600; width: fit-content; }
  pre { padding: .7rem .9rem; background: #f3f7f5; overflow: auto; tab-size: 4; }
  .api { white-space: pre-wrap; font: inherit; }
  .problems { padding-left: 1.3rem; }
  .problems li { margin: .45rem 0; overflow-wrap: anywhere; }
  .evidence { display: block; font-size: .9rem; }
  #practice { margin-block: 2rem; }
  .practice-topic { background: #fff; padding: .65rem 1rem; border: 1px solid #cddbd5; border-radius: .4rem; }
  .exercise { margin-top: 1rem; border-top: 1px solid #cddbd5; padding-top: .85rem; }
  .exercise fieldset { margin: 0; border: 1px solid #cddbd5; }
  .exercise label { display: block; margin: .3rem 0; padding: .15rem; }
  .exercise [role=status] { display: block; margin-block: .45rem; }
  .practice-answer { margin-block: .8rem; }
  button { font: inherit; margin: .5rem 0 0; padding: .15rem .6rem; }
  @media print {
    :root, article, pre { background: white; color: black; }
    body { max-width: none; padding: 0; }
    header { border: 0; }
    h1 { font-size: 22pt; }
    h2, h3, summary { break-after: avoid; }
    #search-area, #practice, button { display: none; }
    article { border: 0; border-bottom: 1px solid #bbb; padding: .25rem 0; }
    pre { white-space: pre-wrap; overflow-wrap: anywhere; }
  }
</style>
</head>
<body>
<header>
<h1>C++17 contest reference</h1>
<p>Search by operation or paste a judge URL to find an implementation and its checked submission.</p>
BUILD_SUMMARY
<div id="search-area" hidden>
<label for="query">Search algorithms, problems, judge URLs, or operations</label>
<input type="search" id="query" placeholder="e.g. rotating calipers" autocomplete="off">
<div class="search-options">
<label><input type="checkbox" id="portable"> Portable C++17 headers</label>
<label><input type="checkbox" id="upstream"> Upstream Library Checker</label>
</div>
<p id="count" role="status"></p>
<a id="search-link" hidden>Link to this search</a>
<ol id="ranked" aria-label="Best matches" hidden></ol>
</div>
</header>
"""

PAGE_END = """<script>
const searchArea = document.getElementById("search-area");
const query = document.getElementById("query");
const portable = document.getElementById("portable");
const upstream = document.getElementById("upstream");
const count = document.getElementById("count");
const searchLink = document.getElementById("search-link");
const searchParams = new URLSearchParams(location.search);
const ranked = document.getElementById("ranked");
const cards = Array.from(document.querySelectorAll("article"));
const sections = Array.from(document.querySelectorAll("main > section"), section => ({
  section,
  nav: document.getElementById("nav-" + section.id),
}));
SEARCH_IMPLEMENTATION
const indexes = cards.map(card => searchIndex(JSON.parse(card.dataset.search)));
const cardSections = cards.map(card => card.parentElement);
const problemLists = cards.map(card => Array.from(card.querySelectorAll("[data-problem-url]")));
let upstreamIndexes;

function filter() {
  const terms = queryTerms(query.value);
  const problem = terms[0]?.startsWith("url:") ? terms[0].slice(4) : "";
  const matches = [];
  const visibleSections = new Set();
  if (upstream.checked && !upstreamIndexes) {
    upstreamIndexes = cards.map(card => searchIndex(JSON.parse(card.dataset.upstream)));
  }
  const selected = upstream.checked ? upstreamIndexes : indexes;
  cards.forEach((card, index) => {
    const fields = selected[index];
    const rank = fields && (!portable.checked || card.dataset.portable === "true")
      ? (terms.length ? score(fields, terms) : 0) : null;
    const hidden = rank === null;
    if (card.hidden !== hidden) card.hidden = hidden;
    if (!hidden) {
      matches.push({card, rank});
      visibleSections.add(cardSections[index]);
      for (const row of problemLists[index]) {
        row.hidden = (upstream.checked && row.dataset.upstream !== "true") ||
          (problem !== "" && row.dataset.problemUrl !== problem);
      }
    }
  });
  sections.forEach(({section, nav}) => {
    const hidden = !visibleSections.has(section);
    if (section.hidden !== hidden) section.hidden = hidden;
    if (nav.hidden !== hidden) nav.hidden = hidden;
  });
  count.textContent = matches.length === 0 ? "No matching headers" : `${matches.length} of ${cards.length} headers`;
  const params = new URLSearchParams();
  if (query.value.trim()) params.set("q", query.value.trim());
  if (portable.checked) params.set("portable", "1");
  if (upstream.checked) params.set("upstream", "1");
  searchLink.hidden = !params.toString();
  searchLink.href = "?" + params.toString();
  ranked.replaceChildren();
  ranked.hidden = !terms.length || !matches.length;
  if (!ranked.hidden) {
    // Cards start in header-path order. Stable sorting keeps ties in that order.
    matches.sort((a, b) => b.rank - a.rank);
    for (const {card} of matches.slice(0, 8)) {
      const item = document.createElement("li");
      const link = document.createElement("a");
      link.href = "#" + card.id;
      link.textContent = card.querySelector("h3").textContent;
      item.append(link);
      ranked.append(item);
    }
  }
}

query.value = searchParams.get("q") || "";
portable.checked = searchParams.get("portable") === "1";
upstream.checked = searchParams.get("upstream") === "1";
searchArea.hidden = false;
query.addEventListener("input", filter);
portable.addEventListener("change", filter);
upstream.addEventListener("change", filter);
filter();

for (const link of document.querySelectorAll("[data-practice-reference]")) {
  link.addEventListener("click", () => {
    const card = document.getElementById(link.hash.slice(1));
    if (card?.hidden) {
      query.value = "";
      portable.checked = upstream.checked = false;
      filter();
    }
  });
}

for (const panel of document.querySelectorAll("details[data-source]")) {
  const status = panel.querySelector("[role=status]");
  const code = panel.querySelector("pre");
  const button = panel.querySelector("button");
  panel.addEventListener("toggle", async () => {
    if (!panel.open || panel.dataset.state) return;
    panel.dataset.state = "loading";
    status.textContent = "Loading C++…";
    try {
      const response = await fetch(panel.dataset.source);
      if (!response.ok) throw new Error("Source unavailable");
      code.textContent = await response.text();
      code.hidden = button.hidden = false;
      panel.dataset.state = "loaded";
      status.textContent = "";
    } catch {
      delete panel.dataset.state;
      status.textContent = "Preview unavailable. Use the download link or reopen to retry.";
    }
  });
}

for (const button of document.querySelectorAll("button[data-copy]")) {
  if (!button.closest("[data-source]")) button.hidden = false;
  button.addEventListener("click", async () => {
    const code = button.nextElementSibling;
    const status = button.parentElement.querySelector("[role=status]");
    try {
      await navigator.clipboard.writeText(code.textContent);
      status.textContent = "Copied.";
    } catch {
      const range = document.createRange();
      range.selectNodeContents(code);
      const selection = window.getSelection();
      selection.removeAllRanges();
      selection.addRange(range);
      status.textContent = "Code selected. Use your copy shortcut.";
    }
  });
}
</script>
</body>
</html>
"""


def search_script():
    return (
        (ROOT / "tools/discovery.js").read_text(encoding="utf-8")
        .replace("SEARCH_FILLER", json.dumps(sorted(FILLER)))
        .replace("SEARCH_WEIGHTS", json.dumps(WEIGHTS))
        .replace("SEARCH_NUMBERS", json.dumps(NUMBERS))
        .replace("SEARCH_CONCEPTS", json.dumps(PATTERNS))
        .replace("SEARCH_CONCEPT_GAPS", json.dumps(sorted(CONCEPT_GAPS)))
        .replace("SEARCH_JUDGE_ID", json.dumps(JUDGE_ID))
        .replace("DESCRIPTION_FILLER", json.dumps(sorted(DESCRIPTION_FILLER)))
        .replace("DESCRIPTION_ALIASES", json.dumps(DESCRIPTION_ALIASES))
        .replace("DESCRIPTION_WEIGHTS", json.dumps(reference_index()["description_weights"]))
    )


def code_block(title, code, copy=False):
    button = '<button type="button" data-copy hidden>Copy C++</button>' if copy else ""
    status = '<span role="status"></span>' if copy else ""
    return f"<details><summary>{title}</summary>{button}<pre>{escape(code)}</pre>{status}</details>\n"


def source_path(header, commit, suffix):
    return f"reference/{commit or 'current'}/{Path(header).with_suffix(suffix).as_posix()}"


def source_block(title, path):
    url = escape(path)
    return (
        f'<details data-source="{url}"><summary>{title}</summary>'
        f'<p><a class="reference-download" href="{url}" download>Download C++</a></p>'
        '<button type="button" data-copy hidden>Copy C++</button><pre hidden></pre>'
        '<span role="status"></span></details>\n'
    )


def prose_block(text):
    text = re.sub(r"\[([^\[\]\n]+)\]\([^)\n]+\)", r"\1", text.strip())
    text = text.replace("`", "").replace("**", "")
    return f'<pre class="api">{escape(text)}</pre>\n'


def correctness_block(text):
    intro, *sections = re.split(r"^### (.+)\n", text, flags=re.MULTILINE)
    return (prose_block(intro) if intro.strip() else "") + "".join(
        f"<h4>{escape(heading)}</h4>\n{prose_block(body)}"
        for heading, body in zip(sections[::2], sections[1::2])
    )


def submission_paths(name):
    fixture = f"tests/fixtures/{name}"
    return f"submissions/{name}.cpp", f"{fixture}.in", f"{fixture}.out"


def stage_downloads(catalog, archive_path, destination, commit):
    """Copy only catalog-listed files from the checked artifact of this revision."""
    if not commit:
        raise ValueError("staging verified downloads requires source commit metadata")
    paths = [path for name in sorted(catalog["submissions"]) for path in submission_paths(name)]
    with ZipFile(archive_path) as archive:
        if archive.read(COMMIT_FILE).decode("ascii").strip() != commit:
            raise ValueError("the verification ZIP and codebook must come from the same commit")
        entries = [archive.getinfo(path) for path in paths]
        for entry in entries:
            output = destination / entry.filename
            output.parent.mkdir(parents=True, exist_ok=True)
            output.write_bytes(archive.read(entry))


def artifact_links(name, spec, *, downloads):
    prefix = "downloads/" if downloads else ""
    attributes = 'class="artifact" download' if downloads else 'class="artifact" target="_blank" rel="noopener"'
    input_label, output_label = ("Judge data", "Expected outcome") if spec.get("interactive") else (
        "Fixture input", "Fixture output")
    return tuple(
        f'<a {attributes} href="{prefix}{path}" '
        f'aria-label="{escape(label)} for {escape(spec["title"])}">{label}</a>'
        for path, label in zip(submission_paths(name), ("Standalone C++", input_label, output_label))
    )


def problem_row(url, title, name=None, spec=None, *, downloads=False):
    row = (f'<li data-problem-url="{escape(problem_url_key(url))}"'
           f' data-upstream="{str(spec is not None and "upstream" in spec).lower()}">\n'
           f'<a href="{escape(url)}">{escape(title)}</a>')
    if spec is None:
        return row + ' (Related problem)</li>\n'
    artifacts = " · ".join(artifact_links(name, spec, downloads=downloads))
    return (
        row + f' <code>{escape(name)}</code>\n'
        f'<span class="evidence">{escape(verification_label(spec))}</span>\n'
        f'{artifacts}</li>\n'
    )


def render(catalog, *, downloads=False, commit=None, reference_output=None):
    pages = reference_pages()
    practice = practice_codebook.load_exercises(catalog)
    practice_by_header = defaultdict(list)
    for exercises in practice.values():
        for exercise in exercises:
            practice_by_header[exercise["header"]].append(exercise)
    bundler = Bundler()
    bounds = dict(re.findall(r"\]\(reference/([^\n)]+)\.md\) \| (.+?) \|",
                             (ROOT / "docs/headers.md").read_text(encoding="utf-8")))
    page_start = PAGE_START
    if commit:
        page_start = page_start.replace("</head>", f'<meta name="{COMMIT_META}" content="{escape(commit)}">\n</head>')
    tasks = {cses_task_id(row.get("url", "")) for row in catalog["submissions"].values()} - {None}
    coverage = f'<p>{len(catalog["headers"])} headers · {len(catalog["submissions"])} submissions · {len(tasks)} CSES tasks'
    if commit:
        coverage += f" · Source commit <code>{escape(commit)}</code>"
    page_start = page_start.replace("BUILD_SUMMARY", coverage + "</p>")
    chunks = [page_start]
    if downloads:
        chunks.append('''<nav aria-label="Verified downloads">
  <ul>
    <li><a href="downloads/cp-library.zip">Library ZIP</a></li>
    <li>General booklet <a href="downloads/icpc-reference-a4.pdf" aria-label="A4 general booklet">A4</a> ·
      <a href="downloads/icpc-reference-letter.pdf" aria-label="US Letter general booklet">US Letter</a> ·
      <a href="downloads/icpc-source.hpp" aria-label="C++ source for the general booklet">C++ source</a></li>
    <li>Geometry booklet <a href="downloads/icpc-geometry-a4.pdf" aria-label="A4 geometry booklet">A4</a> ·
      <a href="downloads/icpc-geometry-letter.pdf" aria-label="US Letter geometry booklet">US Letter</a> ·
      <a href="downloads/icpc-geometry-source.hpp" aria-label="C++ source for the geometry booklet">C++ source</a></li>
    <li><a href="downloads/build.txt">Verified commit and CI run</a> ·
      <a href="downloads/SHA256SUMS">Checksums</a></li>
  </ul>
</nav>
''')
    guide_root = (f"https://github.com/yongwhan/competitive-programming-library/blob/{commit or 'master'}/"
                  if downloads else "")
    chunks.append(f'<nav aria-label="Practice"><ul>'
                  '<li><a href="#practice">Algorithm practice</a></li>'
                  f'<li><a href="{escape(guide_root)}docs/compare.md">Compare algorithms</a></li>'
                  f'<li><a href="{escape(guide_root)}docs/practice-tracks.md">Practice tracks</a></li>'
                  f'<li><a href="{escape(guide_root)}docs/learning-path.md">Learning paths</a></li>'
                  f'<li><a href="{escape(guide_root)}docs/paper-practice.md">Paper drills</a></li>'
                  '</ul></nav>\n')
    chunks.append(practice_codebook.render(practice, catalog, partial(artifact_links, downloads=downloads)))
    chunks.append('<nav aria-label="Topics"><ul>\n')
    topics = sorted({header.split("/", 1)[0] for header in pages})
    for topic in topics:
        chunks.append(f'<li id="nav-{topic}"><a href="#{topic}">{escape(TOPICS[topic])}</a></li>\n')
    chunks.append("</ul></nav>\n<main>\n")
    references = reference_index()["headers"]
    for topic in topics:
        chunks.append(f'<section id="{topic}"><h2>{escape(TOPICS[topic])}</h2>\n')
        for header in sorted(path for path in pages if path.startswith(topic + "/")):
            page = pages[header]
            content = page.read_text(encoding="utf-8")
            program, expected = example(header, page)
            _, api, correctness, _, edge_cases = re.split(r"^## .+\n", content, flags=re.MULTILINE)
            title, context, description, summary = references[header]
            row = catalog["headers"][header]
            complexity = bounds[header.removesuffix(".hpp")].replace("`", "")
            portable = header not in WIDE_INTEGER_HEADERS
            requirement = "Portable C++17" if portable else "Requires 128-bit integers"
            submissions = [(name, catalog["submissions"][name]) for name in row["submissions"]]
            search = search_fields(header, title, row, submissions, context, description)
            judge_submissions = [(name, spec) for name, spec in submissions if "upstream" in spec]
            upstream = (search_fields(header, title, row, judge_submissions, context, description, upstream_only=True)
                        if judge_submissions else None)
            links = [problem_row(judge_link(name, spec), spec["title"], name, spec, downloads=downloads)
                     for name, spec in submissions]
            links.extend(problem_row(url, public_problem_id(url)) for url in row.get("related_problems", []))
            card_id = header[:-4].replace("/", "-")
            chunks.append(
                f'<article id="{card_id}" data-portable="{str(portable).lower()}" data-search="{escape(json.dumps(search))}" data-upstream="{escape(json.dumps(upstream))}">\n'
                f"<h3>{escape(title)}</h3><p><code>{escape(header)}</code></p>\n"
                f"<p>{escape(summary)}</p>\n"
                f"<p>{escape(complexity)} · {escape(requirement)}</p>\n"
                f"{prose_block(api)}"
                f'<ul class="problems">{"".join(links)}</ul>\n'
            )
            chunks.append("<details><summary>Correctness and edge cases</summary>\n")
            chunks.extend([correctness_block(correctness), prose_block(edge_cases), "</details>\n"])
            if exercises := practice_by_header.get(header):
                chunks.append('<details><summary>Checked exercises</summary><ul>\n')
                for exercise in exercises:
                    name, label = escape(exercise["submission"]), escape(exercise["title"])
                    chunks.append(f'<li><a href="#practice-{name}" data-reference-exercise>{label}</a></li>\n')
                chunks.append("</ul></details>\n")
            chunks.append(code_block("Example walkthrough", program))
            for label, suffix, make_source in (
                ("Standalone runnable example", ".cpp", partial(standalone_example, header, program, bundler)),
                ("Standalone header", ".hpp", partial(bundler.bundle, [header], None)),
            ):
                if downloads:
                    path = source_path(header, commit, suffix)
                    chunks.append(source_block(label, path))
                    if reference_output is not None:
                        destination = reference_output / path
                        destination.parent.mkdir(parents=True, exist_ok=True)
                        destination.write_bytes(make_source().encode("utf-8"))
                else:
                    chunks.append(code_block(label, make_source(), copy=True))
                if suffix == ".cpp":
                    chunks.append(code_block("Expected output", expected))
            chunks.append("</article>\n")
        chunks.append("</section>\n")
    page_end = PAGE_END.replace("SEARCH_IMPLEMENTATION", search_script())
    page_end = page_end.replace("</body>", f"<script>\n{practice_codebook.script()}</script>\n</body>")
    chunks.extend(["</main>\n", page_end])
    return "".join(chunks)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--downloads", action="store_true", help="link the hosted verified downloads")
    parser.add_argument("output", type=Path)
    parser.add_argument("--verified-zip", type=Path, help="stage source and fixture downloads from this checked ZIP")
    args = parser.parse_args()
    if args.verified_zip and not args.downloads:
        parser.error("--verified-zip requires --downloads")
    try:
        catalog = load()
        commit = source_commit()
        if args.verified_zip:
            stage_downloads(catalog, args.verified_zip, args.output.parent / "downloads", commit)
        html = render(catalog, downloads=args.downloads, commit=commit,
                      reference_output=args.output.parent if args.downloads else None)
        args.output.write_text(html, encoding="utf-8")
    except (BadZipFile, KeyError, OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"codebook: {error}\n")


if __name__ == "__main__":
    main()
