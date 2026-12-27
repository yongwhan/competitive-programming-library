#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Generate a two-column contest PDF directly from the maintained C++17 headers."""

import argparse
from dataclasses import dataclass
import json
from pathlib import Path
import re

from bundle import INCLUDE, ROOT
from catalog import local_includes
from codebook import TOPICS

MAX_PAGES = 25
MARGIN = 32
GUTTER = 26
LINE_HEIGHT = 8.7
BLANK_HEIGHT = 3
HEADING_HEIGHT = 54
CONTINUATION_HEIGHT = 31
BLOCK_GAP = 6
CODE_SIZE = 7.6
PROFILE = ROOT / "docs/icpc-profile.json"


@dataclass
class Entry:
    topic: str
    path: str
    title: str
    complexity: str
    lines: list


@dataclass
class Block:
    entry: Entry
    start: int
    lines: list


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
        for stem in stems:
            key = f"{topic}/{stem}"
            if key not in metadata or key in seen:
                raise ValueError(f"unknown or duplicate reference: {key}")
            source = (INCLUDE / key).with_suffix(".hpp")
            title, complexity = metadata[key]
            entries.append(Entry(TOPICS[topic], key + ".hpp", title, complexity,
                                 source.read_text(encoding="utf-8").splitlines()))
            seen.add(key)
    if not entries:
        raise ValueError("profile is empty")
    selected = {entry.path for entry in entries}
    for entry in entries:
        missing = local_includes(INCLUDE / entry.path) - selected
        if missing:
            raise ValueError(f"{entry.path}: add dependency to profile: {', '.join(sorted(missing))}")
    return entries


def code_rows(line, width):
    """Soft-wrap display rows without changing source characters."""
    line = line.expandtabs(4)
    rows = []
    while len(line) > width:
        end = line.rfind(" ", width // 2, width)
        split = end + 1 if end >= 0 else width
        rows.append(line[:split])
        line = line[split:]
    rows.append(line)
    return rows


def row_height(rows):
    return len(rows) * LINE_HEIGHT if any(rows) else BLANK_HEIGHT


def paginate(entries, width, capacity):
    columns = [[]]
    remaining = capacity
    for entry in entries:
        frames = [code_rows(line, width) for line in entry.lines]
        if any(row_height(rows) > capacity - HEADING_HEIGHT for rows in frames):
            raise ValueError(f"{entry.path}: a source line cannot fit in one column")
        gap = BLOCK_GAP if columns[-1] else 0
        if remaining < gap + HEADING_HEIGHT + sum(row_height(rows) for rows in frames[:4]):
            columns.append([])
            remaining = capacity
            gap = 0
        block = Block(entry, 0, [])
        columns[-1].append(block)
        remaining -= gap + HEADING_HEIGHT
        for index, rows in enumerate(frames):
            height = row_height(rows)
            if height > remaining:
                columns.append([])
                block = Block(entry, index, [])
                columns[-1].append(block)
                remaining = capacity - CONTINUATION_HEIGHT
            block.lines.append(rows)
            remaining -= height
    pages = [columns[i:i + 2] for i in range(0, len(columns), 2)]
    if 1 + len(pages) > MAX_PAGES:
        raise ValueError(f"profile needs {1 + len(pages)} pages including the index, budget is {MAX_PAGES}")
    return pages


def render(output, paper, profile):
    from reportlab.lib.colors import HexColor
    from reportlab.lib.pagesizes import A4, letter, landscape
    from reportlab.pdfbase.pdfmetrics import stringWidth
    from reportlab.pdfgen.canvas import Canvas

    entries = read_profile(profile)
    width, height = landscape(A4 if paper == "a4" else letter)
    column_width = (width - 2 * MARGIN - GUTTER) / 2
    count = int((column_width - 18) / stringWidth("M", "Courier", CODE_SIZE))
    content_top = height - 54
    capacity = int(content_top - MARGIN - 10)
    pages = paginate(entries, count, capacity)
    total = len(pages) + 1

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
        label(MARGIN, height - 27, "ICPC C++17 reference", "Helvetica-Bold", 11, blue)
        pdf.setFont("Helvetica", 8)
        pdf.setFillColor(muted)
        pdf.drawRightString(width - MARGIN, height - 27, description)
        pdf.setStrokeColor(rule)
        pdf.line(MARGIN, height - 36, width - MARGIN, height - 36)
        pdf.line(MARGIN, MARGIN, width - MARGIN, MARGIN)
        label(MARGIN, MARGIN - 14, "Competitive Programming Library  /  MIT", color=muted)
        pdf.drawRightString(width - MARGIN, MARGIN - 14, f"{number} / {total}")

    targets = {}
    for number, page in enumerate(pages, start=2):
        for column in page:
            for block in column:
                targets.setdefault(block.entry.path, number)

    def wrap_note(text, available, font, size):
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

    pdf.bookmarkPage("index")
    pdf.addOutlineEntry("Index", "index")
    page_frame(1, f"{len(entries)} headers  /  {total} pages  /  {paper.upper()} landscape")
    label(MARGIN, height - 60, "Algorithm index", "Helvetica-Bold", 20, blue)
    label(MARGIN, height - 78,
          "Headers use namespace cp, zero-based indices, and half-open ranges. "
          "Quoted includes point to other entries in this booklet.", size=9)
    label(MARGIN, height - 91,
          "A > mark in the gutter means the current row continues the previous source line. "
          "Use the digital guides for complete contracts.", size=9)

    def index_height(group):
        return 13 * len(group) + 15 * len({entry.topic for entry in group})

    limit = height - 117 - MARGIN - 10
    cuts = [i for i in range(1, len(entries) + 1)
            if index_height(entries[:i]) <= limit and index_height(entries[i:]) <= limit]
    if not cuts:
        raise ValueError("profile index exceeds one page")
    breaks = [i for i in cuts if i < len(entries) and entries[i - 1].topic != entries[i].topic]
    middle = min(breaks or cuts, key=lambda i: abs(index_height(entries[:i]) - index_height(entries[i:])))
    for column, group in enumerate((entries[:middle], entries[middle:])):
        x = MARGIN + column * (column_width + GUTTER)
        y = height - 117
        last_topic = None
        for entry in group:
            if last_topic != entry.topic:
                label(x, y, entry.topic, "Helvetica-Bold", 10, blue)
                y -= 15
            label(x + 4, y, entry.title, size=9)
            pdf.drawRightString(x + column_width - 4, y, str(targets[entry.path]))
            pdf.linkRect("", entry.path, (x, y - 3, x + column_width, y + 9), relative=0, thickness=0)
            y -= 13
            last_topic = entry.topic
    pdf.showPage()

    for number, page in enumerate(pages, start=2):
        page_frame(number, "  /  ".join(dict.fromkeys(block.entry.topic for column in page for block in column)))
        pdf.setStrokeColor(rule)
        pdf.line(width / 2, MARGIN + 6, width / 2, content_top + 2)
        for column_index, column in enumerate(page):
            x = MARGIN + column_index * (column_width + GUTTER)
            y = content_top
            for block_index, block in enumerate(column):
                if block_index:
                    y -= BLOCK_GAP
                entry = block.entry
                suffix = " (continued)" if block.start else ""
                if not block.start:
                    pdf.bookmarkHorizontalAbsolute(entry.path, y + 7)
                    pdf.addOutlineEntry(entry.title, entry.path)
                title = entry.title + suffix
                title_lines = wrap_note(title, column_width, "Helvetica-Bold", 11)
                for i, line in enumerate(title_lines):
                    label(x, y - i * 11, line, "Helvetica-Bold", 11, blue)
                metadata_y = y - len(title_lines) * 11 - 2
                label(x, metadata_y, entry.path, "Courier", 7.3, muted)
                notes = wrap_note(entry.complexity, column_width, "Helvetica", 7.5) if not block.start else []
                if len(title_lines) > 2 or len(notes) > 3:
                    raise ValueError(f"{entry.path}: title or complexity does not fit")
                for i, line in enumerate(notes):
                    label(x, metadata_y - 10 - i * 9, line, size=7.5, color=muted)
                y -= CONTINUATION_HEIGHT if block.start else HEADING_HEIGHT
                for i, rows in enumerate(block.lines, start=block.start + 1):
                    if not any(rows):
                        y -= BLANK_HEIGHT
                        continue
                    if i == block.start + 1 or i % 10 == 0:
                        pdf.setFont("Courier", 6)
                        pdf.setFillColor(muted)
                        pdf.drawRightString(x + 13, y, str(i))
                    for part, line in enumerate(rows):
                        if part:
                            label(x + 6, y, ">", "Courier", 6, muted)
                        label(x + 18, y, line, "Courier", CODE_SIZE)
                        y -= LINE_HEIGHT
        pdf.showPage()
    pdf.save()
    return len(entries), total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--paper", choices=("a4", "letter"), default="a4")
    parser.add_argument("--profile", type=Path, default=PROFILE)
    args = parser.parse_args()
    try:
        entries, pages = render(args.output, args.paper, args.profile)
    except (ImportError, KeyError, OSError, TypeError, ValueError) as error:
        parser.exit(1, f"icpc reference: {error}\n")
    print(f"Printed {entries} headers in {pages}/{MAX_PAGES} pages ({args.paper}).")


if __name__ == "__main__":
    main()
