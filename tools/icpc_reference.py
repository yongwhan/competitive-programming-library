#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Print and export a compact C++17 reference from maintained headers."""

import argparse
from dataclasses import dataclass
from itertools import combinations, groupby
import json
from pathlib import Path
import re

from bundle import INCLUDE, LOCAL_INCLUDE, ROOT
from codebook import TOPICS

MAX_PAGES = 25
MARGIN = 18
GUTTER = 4
LINE_HEIGHT = 8.7
BLANK_HEIGHT = 0.7
BLOCK_GAP = 2
CODE_SIZE = 7.6
CODE_GUTTER = 11
CONTINUATION_HEIGHT = 11
INDEX_LINE_HEIGHT = 9.6
PROFILE = ROOT / "docs/icpc-profile.json"
GEOMETRY_PROFILE = ROOT / "docs/icpc-geometry-profile.json"
SYSTEM_INCLUDE = re.compile(r"#include <([a-z_][a-z_0-9]*)>")
STD_IMPORT = re.compile(r"using std::([a-z][a-zA-Z0-9_]*);")
PRINT_NOTATION = "../notation.hpp"
SHARED_STD_IMPORTS = {
    "vector", "pair", "size_t", "int64_t", "uint64_t", "uint32_t", "string_view", "optional",
    "min", "max", "swap", "abs", "sort", "reverse", "exchange", "minmax", "set", "sqrtl", "lower_bound",
}
# These aliases have the same meaning in every listing that declares them.
SHARED_TYPE_ALIASES = {
    "using Indices = std::vector<std::size_t>;",
    "using Ints = std::vector<int>;",
    "using Flags = std::vector<bool>;",
    "using Coefficients = std::vector<std::uint32_t>;",
    "using AdjacencyList = std::vector<std::vector<std::size_t>>;",
    "using EulerAdjacency = vector<vector<pair<size_t,size_t>>>;",
}
GUARD = re.compile(r"#ifndef (CP_[A-Z0-9_]+)")


@dataclass
class Entry:
    topic: str
    path: str
    title: str
    complexity: str
    first_line: int
    lines: list
    dependencies: list
    system_headers: list
    judges: tuple = ()
    source: str = "maintained"
    test: str = ""
    typing_first: bool = False
    std_imports: tuple = ()
    type_aliases: tuple = ()
    notation: bool = False

    @property
    def stem(self):
        return Path(self.path).stem


@dataclass
class Article:
    entry: Entry
    title: list
    notes: list
    height: int


@dataclass
class Block:
    article: Article
    start: int
    lines: list


def read_header(path, topic, title, complexity, judges=(), source="maintained", test="", typing_first=False):
    """Accept the maintained guard/include pattern and otherwise fail closed."""
    directory = ROOT / "print" if source == "print" else INCLUDE
    raw = (directory / path).read_text(encoding="utf-8").splitlines()
    meaningful = [(i, line.strip()) for i, line in enumerate(raw) if line.strip()]
    if meaningful and meaningful[0][1] == "// SPDX-License-Identifier: MIT":
        meaningful.pop(0)
    guard = GUARD.fullmatch(meaningful[0][1]) if len(meaningful) >= 3 else None
    if not guard or meaningful[1][1] != f"#define {guard[1]}" or meaningful[-1][1] != "#endif":
        raise ValueError(f"{path}: expected a conventional header guard")
    dependencies = []
    system = []
    notation = False
    start = meaningful[-1][0]
    for i, line in meaningful[2:-1]:
        standard = SYSTEM_INCLUDE.fullmatch(line)
        local = LOCAL_INCLUDE.fullmatch(line)
        if standard:
            system.append(standard[1])
        elif local:
            if source == "print" and local[1] == PRINT_NOTATION:
                notation = True
            else:
                dependencies.append(local[1])
        else:
            start = i
            break
    if raw[start].strip() != "namespace cp {" or not re.fullmatch(r"}\s*//\s*namespace cp", meaningful[-2][1]):
        raise ValueError(f"{path}: expected an outer namespace cp block")
    start += 1
    end = meaningful[-2][0]
    while start < end and not raw[start].strip():
        start += 1
    imports, aliases = [], []
    while start < end:
        declaration = raw[start].strip()
        standard = STD_IMPORT.fullmatch(declaration)
        if declaration in SHARED_TYPE_ALIASES:
            aliases.append(declaration)
        elif standard and (typing_first or standard[1] in SHARED_STD_IMPORTS):
            imports.append(standard[1])
        else:
            break
        start += 1
    while start < end and not raw[start].strip():
        start += 1
    while end > start and not raw[end - 1].strip():
        end -= 1
    body = raw[start:end]
    if not body or any(line.lstrip().startswith("#") for line in body):
        raise ValueError(f"{path}: cannot hoist conditional or nonstandard directives")
    # Keep indentation intact for any multiline literal or escaped physical line.
    if not any('R"' in line or line.endswith("\\") for line in body):
        body = [re.sub(r"^ +", lambda spaces: " " * (len(spaces[0]) // 2), line) for line in body]
    return Entry(topic, path, title, complexity, start + 1, body, dependencies, system,
                 judges, source, test, typing_first, tuple(imports), tuple(aliases), notation)


def read_profile(path):
    index = (ROOT / "docs/headers.md").read_text(encoding="utf-8")
    metadata = {path: (title, complexity) for title, path, complexity in re.findall(
        r"\[([^\]]+)\]\(reference/([^()]+)\.md\) \| ([^|]+) \|", index
    )}
    entries = []
    seen = set()
    profile = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(profile, dict):
        raise ValueError("profile must map topic paths to header stems")
    for topic, stems in profile.items():
        if topic not in TOPICS or not isinstance(stems, list) or not stems:
            raise ValueError(f"invalid profile topic: {topic}")
        for item in stems:
            if isinstance(item, str):
                stem, judges, note, source, test, typing_first, label = item, (), "", "maintained", "", False, ""
            elif isinstance(item, dict) and set(item) - {"source", "test", "typing_first", "title"} == {"header", "judges", "note"}:
                stem, judges, note = item["header"], item["judges"], item["note"]
                source = item.get("source", "print")
                test = item.get("test", "")
                typing_first = item.get("typing_first", False)
                label = item.get("title", "")
                if (source not in ("print", "maintained")
                        or not isinstance(stem, str) or not isinstance(note, str)
                        or not isinstance(judges, list)
                        or not isinstance(typing_first, bool) or not isinstance(label, str)
                        or not isinstance(test, str) or (test and not re.fullmatch(r"[a-z][a-z0-9_]*", test))
                        or any(not isinstance(name, str) or not name for name in judges)):
                    raise ValueError(f"{topic}: invalid compact implementation metadata")
                judges = tuple(judges)
            else:
                raise ValueError(f"{topic}: expected a header stem or compact implementation")
            key = f"{topic}/{stem}"
            if key not in metadata or key in seen:
                raise ValueError(f"unknown or duplicate reference: {key}")
            title, complexity = metadata[key]
            if label:
                title = label
            if note:
                complexity = note
            entries.append(read_header(key + ".hpp", TOPICS[topic], title, complexity, judges, source, test, typing_first))
            seen.add(key)
    if not entries:
        raise ValueError("profile is empty")
    selected = {entry.path for entry in entries}
    for entry in entries:
        missing = set(entry.dependencies) - selected
        if missing:
            raise ValueError(f"{entry.path}: add dependency to profile: {', '.join(sorted(missing))}")
    return entries


def preamble(entries):
    includes = sorted({f"#include <{header}>" for entry in entries for header in entry.system_headers})
    aliases = sorted({alias for entry in entries for alias in entry.type_aliases})
    declarations = ["using namespace std;"] if aliases or any(entry.std_imports for entry in entries) else []
    notation = []
    if any(entry.notation for entry in entries):
        source = (ROOT / "print/notation.hpp").read_text()
        declarations_text = source.split("#define CP_PRINT_NOTATION_HPP\n", 1)[1].rsplit("#endif", 1)[0]
        notation = declarations_text.strip().splitlines()
    return [*includes, *notation, "namespace cp {", *declarations, *(a.replace("std::", "") for a in aliases)]


def render_source(entries):
    license_text = (ROOT / "LICENSES/MIT.txt").read_text(encoding="utf-8").strip()
    by_path = {entry.path: entry for entry in entries}
    output = ["#pragma once", f"/*\n{license_text}\n*/", *preamble(entries)]
    emitted = set()
    active = set()

    def append(entry):
        if entry.path in active:
            raise ValueError(f"{entry.path}: cyclic dependency")
        if entry.path in emitted:
            return
        active.add(entry.path)
        for dependency in entry.dependencies:
            append(by_path[dependency])
        output.extend(["", f"// {entry.path}"])
        output.extend(f"// Requires: {name}" for name in entry.dependencies)
        output.extend(entry.lines)
        active.remove(entry.path)
        emitted.add(entry.path)

    for entry in entries:
        append(entry)
    output.append("}  // namespace cp")
    return "\n".join(output).rstrip() + "\n"


def code_rows(line, width, tight=False):
    """Soft-wrap a displayed row without splitting words unless necessary."""
    line = line.expandtabs(4)
    rows = []
    while len(line) > width:
        # The tight layout avoids adding a physical row just to improve a wrap.
        earliest = (len(line)-1) % width if tight else width // 3
        breaks = [i + 1 for i in range(earliest, width)
                  if line[i].isspace() or line[i] in ",;()[]{}"]
        split = breaks[-1] if breaks else width
        rows.append(line[:split])
        line = line[split:]
    rows.append(line)
    return rows


def row_height(rows):
    return len(rows) * LINE_HEIGHT if any(rows) else BLANK_HEIGHT


def packed_columns(articles, frames, capacity, cursor=(0, 0), limit=None):
    columns = [[]]
    remaining = capacity
    first, offset = cursor
    for a in range(first, len(articles)):
        article = articles[a]
        start = offset if a == first else 0
        heading = CONTINUATION_HEIGHT if start else article.height
        gap = BLOCK_GAP if columns[-1] else 0
        intro = sum(row_height(rows) for rows in frames[a][start:start+2])
        if columns[-1] and remaining < gap + heading + intro:
            if len(columns) == limit:
                return columns, (a, start)
            columns.append([])
            remaining = capacity
            gap = 0
        block = Block(article, start, [])
        columns[-1].append(block)
        remaining -= gap + heading
        for index in range(start, len(frames[a])):
            rows = frames[a][index]
            height = row_height(rows)
            if height > remaining:
                if len(columns) == limit:
                    return columns, (a, index)
                columns.append([])
                block = Block(article, index, [])
                columns[-1].append(block)
                remaining = capacity - CONTINUATION_HEIGHT
            block.lines.append(rows)
            remaining -= height
    return columns, (len(articles), 0)


def mixed_pages(layouts, capacity, protected):
    """Find a fitting sequence with the fewest four-column pages."""
    states = {(0, 0): (0, [])}
    best = None
    for _ in range(MAX_PAGES - 1):
        following = {}
        for cursor, (dense, pages) in states.items():
            for count, (width, articles, frames) in layouts.items():
                cost = dense + (count == 4)
                if best and cost >= best[0]:
                    continue
                page, end = packed_columns(articles, frames, capacity, cursor, count)
                if count == 4 and any(block.article.entry.path in protected
                                      for column in page for block in column):
                    continue
                if end == (len(articles), 0):
                    best = (cost, [*pages, (width, page)])
                elif end not in following or cost < following[end][0]:
                    following[end] = (cost, [*pages, (width, page)])
        states = following
        if not states:
            break
    return best[1] if best else None


def render(output, paper, entries):
    from reportlab.lib.colors import HexColor
    from reportlab.lib.pagesizes import A4, letter, landscape
    from reportlab.pdfbase.pdfmetrics import stringWidth
    from reportlab.pdfgen.canvas import Canvas

    width, height = landscape(A4 if paper == "a4" else letter)
    front_width = width - 2 * MARGIN - GUTTER
    content_top = height - 38
    capacity = int(content_top - MARGIN - 2)

    def wrap(text, available, font, size):
        lines = []
        current = ""
        for word in text.split():
            extended = f"{current} {word}".strip()
            if current and stringWidth(extended, font, size) > available:
                lines.append(current)
                current = word
            else:
                current = extended
        if current:
            lines.append(current)
        return lines

    def continuation_title(title, available):
        text = f"{title} (continued)"
        if stringWidth(text, "Helvetica-Bold", 9.5) <= available:
            return text
        text = f"{title} (cont.)"
        if stringWidth(text, "Helvetica-Bold", 9.5) <= available:
            return text
        words = title.split()[:-1]
        while words:
            text = " ".join(words) + "… (cont.)"
            if stringWidth(text, "Helvetica-Bold", 9.5) <= available:
                return text
            words.pop()
        return "(continued)"

    titles = {entry.path: entry.title for entry in entries}

    def listing_notes(entry, column_width, targets):
        note = entry.complexity
        if entry.dependencies:
            needs = ", ".join(f"{titles[path]} p.{targets.get(path, 0):02d}"
                              for path in entry.dependencies)
            note = f"{note.rstrip('.')}. Deps: {needs}."
        return wrap(note, column_width, "Helvetica", 7.5)

    def prepare(section, columns, tight=False):
        column_width = (width - 2 * MARGIN - (columns - 1) * GUTTER) / columns
        code_width = int((column_width - CODE_GUTTER) / stringWidth("M", "Courier", CODE_SIZE))
        articles = []
        frames = []
        for entry in section:
            title = wrap(entry.title, column_width, "Helvetica-Bold", 11)
            # Reserve the same width for every page number before pagination.
            notes = listing_notes(entry, column_width, {})
            article = Article(entry, title, notes, 11 * len(title) + 9 * len(notes) + 2)
            # Preserve readable token boundaries on the page meant for transcription.
            rows = [code_rows(line, code_width, tight and not entry.typing_first) for line in entry.lines]
            if any(row_height(parts) > capacity - max(article.height, CONTINUATION_HEIGHT) for parts in rows):
                raise ValueError(f"{entry.path}: a source line cannot fit in one column")
            articles.append(article)
            frames.append(rows)
        return column_width, articles, frames

    listing_order = sorted(entries, key=lambda entry: not entry.typing_first)

    def plan(wide):
        result = []
        for is_wide, section in groupby(listing_order, key=wide):
            count = 2 if is_wide else 3
            column_width, articles, frames = prepare(section, count)
            columns, _ = packed_columns(articles, frames, capacity)
            result.extend((column_width, columns[i:i+count]) for i in range(0, len(columns), count))
        return result

    # Prefer room for long graph and tree listings before packing those chapters tighter.
    matching = {"graphs/hungarian_assignment.hpp", "graphs/general_weighted_matching.hpp"}
    layouts = (
        lambda entry: True,
        lambda entry: entry.topic in {"Graphs", "Trees"},
        lambda entry: entry.topic == "Graphs",
        lambda entry: entry.path in matching,
        lambda entry: entry.path == "graphs/general_weighted_matching.hpp",
        lambda entry: False,
    )
    for wide in layouts:
        pages = plan(wide)
        if 1 + len(pages) <= MAX_PAGES:
            break
    if 1 + len(pages) > MAX_PAGES:
        compact_layouts = {count: prepare(listing_order, count, tight=True) for count in (3, 4)}
        protected = matching | {"geometry/convex_hull_3d.hpp"}
        typing = {entry.path for entry in entries if entry.typing_first}
        for preferred in (protected | {"geometry/delaunay.hpp"} | typing,
                          protected | typing, matching | typing, matching, typing, set()):
            compact = mixed_pages(compact_layouts, capacity, preferred)
            if compact:
                pages = compact
                break
    total = 1 + len(pages)
    if total > MAX_PAGES:
        raise ValueError(f"profile needs {total} pages including the index, budget is {MAX_PAGES}")

    ink = HexColor("#15242d")
    muted = HexColor("#425861")
    rule = HexColor("#a9b8bf")
    blue = HexColor("#0b4662")
    pdf = Canvas(str(output), pagesize=(width, height), pageCompression=1, invariant=1)
    pdf.setTitle("ICPC C++17 reference")
    pdf.setAuthor("Competitive Programming Library")

    def label(x, y, text, font="Helvetica", size=8, color=ink):
        pdf.setFillColor(color)
        pdf.setFont(font, size)
        pdf.drawString(x, y, text)

    def page_frame(number, description):
        label(MARGIN, height - 25, "ICPC C++17 reference", "Helvetica-Bold", 11, blue)
        pdf.setFont("Helvetica", 8)
        pdf.setFillColor(muted)
        pdf.drawRightString(width - MARGIN, height - 25, description)
        pdf.setStrokeColor(rule)
        pdf.line(MARGIN, height - 30, width - MARGIN, height - 30)
        pdf.line(MARGIN, MARGIN, width - MARGIN, MARGIN)
        label(MARGIN, 10, "Competitive Programming Library  /  MIT", color=muted)
        pdf.drawRightString(width - MARGIN, 10, f"{number} / {total}")

    targets = {}
    typing_pages = set()
    for number, (_, page) in enumerate(pages, start=2):
        for column in page:
            for block in column:
                entry = block.article.entry
                targets.setdefault(entry.path, number)
                if entry.typing_first:
                    typing_pages.add(number)
    if typing_pages and typing_pages != {2}:
        raise ValueError("typing starters must fit entirely on the first code page")

    pdf.bookmarkPage("index")
    pdf.addOutlineEntry("Index", "index")
    page_frame(1, f"{len(entries)} implementations  /  {total} pages  /  {paper.upper()} landscape")
    label(MARGIN, height - 50, "Algorithm index", "Helvetica-Bold", 20, blue)
    label(MARGIN, height - 65, "Start with the shared preamble. Add named dependencies first and close namespace cp before main.", size=9)
    notation = "Indices start at zero. Ranges are half-open. A > in the gutter marks a continued source line."
    if any(entry.judges for entry in entries):
        notation += "  * marks code checked directly by Library Checker."
    label(MARGIN, height - 77, notation, size=9)

    includes = preamble(entries)
    license_text = (ROOT / "LICENSES/MIT.txt").read_text(encoding="utf-8").strip()
    license_paragraphs = license_text.split("\n\n")[1:]
    preamble_pitch = 7.6
    preamble_layouts = []
    cuts_available = [i for i in range(1, len(includes)) if not includes[i - 1].endswith(chr(92))]
    widths = [stringWidth(line, "Courier", CODE_SIZE) for line in includes]
    for columns in (2, 3):
        for cuts in combinations(cuts_available, columns - 1):
            bounds = (0, *cuts, len(includes))
            ranges = list(zip(bounds, bounds[1:]))
            column_widths = [max(widths[a:b]) for a, b in ranges]
            space = sum(column_widths) + (columns - 1) * GUTTER
            if space > front_width * 0.68:
                continue
            license_rows = []
            for paragraph in license_paragraphs:
                license_rows.extend(wrap(paragraph, front_width - space, "Helvetica", 6.6) + [""])
            code_height = max(b - a for a, b in ranges) * preamble_pitch
            height_needed = max(code_height, len(license_rows) * 8)
            preamble_layouts.append((height_needed, space, ranges, column_widths, license_rows))
    if not preamble_layouts:
        raise ValueError("shared preamble exceeds the index width")
    bottom_height, preamble_width, preamble_ranges, preamble_columns, license_rows = min(
        preamble_layouts, key=lambda layout: layout[:2])
    bottom_top = MARGIN + 15 + bottom_height
    index_top = height - 93

    def index_height(group):
        return INDEX_LINE_HEIGHT * len(group) + 14 * len({entry.topic for entry in group})

    limit = index_top - bottom_top - 16
    index_groups = []
    for columns in (2, 3, 4):
        usable_width = (width - 2 * MARGIN - (columns - 1) * GUTTER) / columns - 24
        if any(stringWidth(e.title + (" *" if e.judges else ""), "Helvetica", 8.5) > usable_width
               for e in entries):
            continue
        layouts = []
        for cuts in combinations(range(1, len(entries)), columns - 1):
            bounds = (0, *cuts, len(entries))
            groups = [entries[a:b] for a, b in zip(bounds, bounds[1:])]
            heights = [index_height(group) for group in groups]
            if max(heights) <= limit:
                mid_topic = sum(entries[i - 1].topic == entries[i].topic
                                for i in cuts if i < len(entries))
                layouts.append((mid_topic, max(heights) - min(heights), cuts, groups))
        if layouts:
            index_groups = min(layouts, key=lambda layout: layout[:3])[3]
            break
    if not index_groups:
        raise ValueError("profile index exceeds one page")
    index_width = (width - 2 * MARGIN - (len(index_groups) - 1) * GUTTER) / len(index_groups)
    for column, group in enumerate(index_groups):
        x = MARGIN + column * (index_width + GUTTER)
        y = index_top
        last_topic = None
        for entry in group:
            if last_topic != entry.topic:
                label(x, y, entry.topic, "Helvetica-Bold", 9.5, blue)
                y -= 14
            title = entry.title + (" *" if entry.judges else "")
            if stringWidth(title, "Helvetica", 8.5) > index_width - 24:
                raise ValueError(f"{entry.path}: title is too wide for the index")
            label(x + 4, y, title, size=8.5)
            pdf.drawRightString(x + index_width - 4, y, str(targets[entry.path]))
            pdf.linkRect("", entry.path, (x, y - 2, x + index_width, y + 7), relative=0, thickness=0)
            y -= INDEX_LINE_HEIGHT
            last_topic = entry.topic

    label(MARGIN, bottom_top, "Shared preamble", "Helvetica-Bold", 10, blue)
    x = MARGIN
    for (a, b), column_width in zip(preamble_ranges, preamble_columns):
        for i, line in enumerate(includes[a:b], start=1):
            label(x, bottom_top - preamble_pitch * i, line, "Courier", CODE_SIZE)
        x += column_width + GUTTER
    license_x = MARGIN + preamble_width + GUTTER
    label(license_x, bottom_top, "MIT license", "Helvetica-Bold", 10, blue)
    for i, line in enumerate(license_rows, start=1):
        label(license_x, bottom_top - 8 * i, line, size=6.6, color=muted)
    pdf.showPage()

    for number, (column_width, page) in enumerate(pages, start=2):
        page_entries = [block.article.entry for column in page for block in column]
        topics = "  /  ".join(dict.fromkeys(entry.topic for entry in page_entries))
        if any(entry.typing_first for entry in page_entries):
            topics = f"Typing starters  /  {topics}"
        page_frame(number, topics)
        pdf.setStrokeColor(rule)
        for i in range(1, len(page)):
            rule_x = MARGIN + i * (column_width + GUTTER) - GUTTER / 2
            pdf.line(rule_x, MARGIN + 6, rule_x, content_top + 2)
        for column_index, column in enumerate(page):
            x = MARGIN + column_index * (column_width + GUTTER)
            y = content_top
            for block_index, block in enumerate(column):
                if block_index:
                    y -= BLOCK_GAP
                article = block.article
                entry = article.entry
                if block.start:
                    label(x, y, continuation_title(entry.title, column_width), "Helvetica-Bold", 9.5, blue)
                    y -= CONTINUATION_HEIGHT
                else:
                    pdf.bookmarkHorizontalAbsolute(entry.path, y + 7)
                    pdf.addOutlineEntry(entry.title, entry.path)
                    for i, line in enumerate(article.title):
                        label(x, y - i * 11, line, "Helvetica-Bold", 11, blue)
                    notes = listing_notes(entry, column_width, targets)
                    if len(notes) != len(article.notes):
                        raise ValueError(f"{entry.path}: dependency page numbers changed layout")
                    for i, note in enumerate(notes):
                        label(x, y - 11 * len(article.title) - i * 9, note, size=7.5, color=muted)
                    y -= article.height
                for i, rows in enumerate(block.lines, start=entry.first_line + block.start):
                    if not any(rows):
                        y -= BLANK_HEIGHT
                        continue
                    if i == entry.first_line + block.start or i % 10 == 0:
                        pdf.setFont("Courier", 6)
                        pdf.setFillColor(muted)
                        pdf.drawRightString(x + CODE_GUTTER - 0.5, y, str(i))
                    for part, line in enumerate(rows):
                        if part:
                            label(x + 5, y, ">", "Courier", 6, muted)
                        label(x + CODE_GUTTER, y, line, "Courier", CODE_SIZE)
                        y -= LINE_HEIGHT
        pdf.showPage()
    pdf.save()
    return len(entries), total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--paper", choices=("a4", "letter"), default="a4")
    parser.add_argument("--profile", type=Path, default=PROFILE)
    parser.add_argument("--source-output", type=Path, help="also write the printed implementations as one C++ header")
    args = parser.parse_args()
    try:
        if args.source_output and args.source_output.resolve() == args.output.resolve():
            raise ValueError("PDF and source outputs must use different paths")
        entries = read_profile(args.profile)
        header = render_source(entries) if args.source_output else None
        count, pages = render(args.output, args.paper, entries)
        if args.source_output:
            args.source_output.write_text(header, encoding="utf-8")
    except (ImportError, KeyError, OSError, TypeError, ValueError) as error:
        parser.exit(1, f"icpc reference: {error}\n")
    print(f"Printed {count} implementations in {pages}/{MAX_PAGES} pages ({args.paper}).")


if __name__ == "__main__":
    main()
