# SPDX-License-Identifier: MIT
"""Shared search fields for the contest CLI and offline codebook."""

from pathlib import Path
import re

from bundle import ROOT
from catalog import verification_label

FILLER = frozenset("a an the of for to from in on with and or by at is how when do i".split())


def words(text):
    return re.findall(r"[^\W_]+", text.lower())


def search_fields(header, title, row, submissions, context):
    """Return normalized phrases, in descending order of relevance."""
    identity = [Path(header).stem, title]
    problems = [text for name, spec in submissions for text in (name, spec["title"])]
    metadata = [header, context, *(verification_label(spec) for _, spec in submissions)]
    return [[" ".join(words(phrase)) for phrase in field]
            for field in (identity, row.get("keywords", []), problems, metadata)]


def search_score(fields, terms):
    phrase = " ".join(terms)
    exact = 100 if phrase in fields[0] else 60 if phrase in fields[2] else 0
    vocabularies = [set(" ".join(field).split()) for field in fields]
    score = exact
    significant = [term for term in terms if term not in FILLER] or terms
    for term in significant:
        hit = max(
            (weight if term in vocabulary else
             weight - 8 if len(term) >= 3 and any(word.startswith(term) for word in vocabulary) else 0)
            for weight, vocabulary in zip((20, 16, 12, 9), vocabularies)
        )
        if hit == 0:
            return None
        score += hit
    return score


def reference_title_and_context(header):
    guide = Path("docs/reference") / Path(header).with_suffix(".md")
    lines = (ROOT / guide).read_text(encoding="utf-8").splitlines()
    start = lines.index("## API")
    end = lines.index("## Correctness sketch")
    return guide.as_posix(), lines[0][2:], " ".join(lines[start + 1:end])
