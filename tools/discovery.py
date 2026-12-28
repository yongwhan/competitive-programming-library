# SPDX-License-Identifier: MIT
"""Shared catalog fields and ranking rules for CLI search and the offline codebook."""

from functools import lru_cache
from pathlib import Path
import re

from bundle import ROOT
from catalog import verification_label

FILLER = frozenset(
    "a an the of for to from in on with and or by at is how when do i "
    "after are as can could does each every many my number one several so than that "
    "their this until what which while yet you your".split()
)
WEIGHTS = (20, 16, 12, 9)
NUMBERS = {"three": "3", "four": "4"}

# Names describe operation or constraint concepts that can appear across topics.
CONCEPTS = {
    "shortest_path": ["shortest", "fewest steps", "least distance", "minimum distance", "quickest route"],
    "negative_weights": ["negative", "signed weights", "below zero cost"],
    "nonnegative_weights": ["nonnegative", "positive weights", "nonnegative cost"],
    "negative_cycle": ["negative cycle", "unbounded route", "cycle below zero"],
    "connectivity": ["connectivity", "components", "reachability", "same group"],
    "edge_removal": ["remove", "delete", "deleting", "disappear", "toggle", "disconnect", "edge deletions"],
    "undo": ["undo", "rollback", "roll back", "revert a change", "snapshot"],
    "pattern_matching": ["pattern", "substring matches", "match", "occur", "occurrences"],
    "multiple_patterns": ["dictionary", "many patterns", "list of patterns", "set of words", "multiple words"],
    "circle": ["circle", "circumcircle", "circumcenter", "disk"],
    "three_points": ["three points", "3 points", "triangle vertices", "triangle corners", "through vertices"],
    "union": ["union", "covered", "coverage", "combined", "overlapping"],
    "rectangles": ["rectangle", "grid boxes", "axis aligned box", "axis aligned boxes"],
    "area": ["area", "perimeter", "measure of region"],
    "aggregate": ["sum", "summing", "total", "minimum", "maximum", "aggregate", "fold", "gcd"],
    "moving_window": ["sliding window", "moving window", "last k", "last w", "last n", "last values",
                      "stream advances", "queue", "fifo"],
    "dynamic_forest": ["link", "cut", "dynamic forest", "change tree edges", "dynamic tree"],
    "tree_path": ["path", "forest path", "tree route", "between nodes"],
    "successor": ["successor", "next pointer", "teleport", "teleporter", "outgoing pointer", "functional graph"],
    "jump": ["jump", "k times", "steps", "doubling", "kth", "jump ahead", "move forward"],
    "ancestor": ["ancestor", "lca", "toward root", "rooted tree"],
    "common_ancestor": ["common ancestor", "shared ancestor", "lca", "first shared parent"],
    "prefix_sum": ["prefix sum", "cumulative sum", "running total", "prefix count"],
    "threshold_search": ["first index", "threshold", "reaches", "first above", "becomes at least"],
    "static_range": ["static", "immutable", "without updates", "fixed array"],
    "order_statistics": ["kth smallest", "rank", "quantile", "order statistic", "how many smaller"],
    "determinant": ["determinant", "matrix det", "det"],
    "composite_modulus": ["composite modulus", "nonprime modulus", "arbitrary modulus", "modulo composite"],
    "polynomial": ["polynomial", "power series", "fps", "generating function", "coefficients"],
    "substitution": ["compose", "composition", "substitute", "substitution", "plug in"],
    "inverse": ["inverse", "invert", "reversion", "reverse", "undo", "reciprocal"],
    "shift": ["taylor shift", "shift", "translate", "translation", "change origin"],
    "division": ["division", "divide", "quotient", "remainder", "divmod"],
    "square_root": ["sqrt", "square root", "square matches", "take a root"],
    "modular": ["modular", "modulo", "finite field"],
}


def words(text):
    return re.findall(r"[^\W_]+", text.lower())


def stem(term):
    """Normalize common English plurals without stripping arbitrary suffixes."""
    if term in NUMBERS:
        return NUMBERS[term]
    if len(term) >= 5 and term.endswith("ies"):
        return term[:-3] + "y"
    if len(term) >= 5 and term.endswith(("ches", "shes", "sses", "xes", "zzes")):
        return term[:-2]
    if len(term) >= 4 and term.endswith("s") and not term.endswith(("ss", "us", "is")):
        return term[:-1]
    return term


def search_fields(header, title, row, submissions, context):
    """Return normalized phrases, followed by curated descriptions of use cases."""
    identity = [Path(header).stem, title]
    problems = [text for name, spec in submissions for text in (name, spec["title"])]
    metadata = [header, context, *(verification_label(spec) for _, spec in submissions)]
    phrases = (identity, row.get("keywords", []), problems, metadata, row.get("intents", []))
    return [[" ".join(words(phrase)) for phrase in field] for field in phrases] + [row.get("concepts", [])]


PATTERNS = {
    concept: [" ".join(stem(word) for word in words(alias)) for alias in aliases]
    for concept, aliases in CONCEPTS.items()
}


@lru_cache(maxsize=16)
def query_concepts(terms):
    query = " " + " ".join(stem(term) for term in terms) + " "
    matches = {}
    for concept, aliases in PATTERNS.items():
        support = {word for alias in aliases if f" {alias} " in query for word in alias.split()}
        if support:
            matches[concept] = support
    return matches


def typo_distance_one(a, b):
    """Accept one insertion, deletion, substitution, or adjacent transposition."""
    if abs(len(a) - len(b)) > 1:
        return False
    if len(a) > len(b):
        a, b = b, a
    offset = 0
    while offset < len(a) and a[offset] == b[offset]:
        offset += 1
    if len(a) < len(b):
        return a[offset:] == b[offset + 1:]
    return offset < len(a) and (
        a[offset + 1:] == b[offset + 1:]
        or (a[offset:offset + 2] == b[offset:offset + 2][::-1] and a[offset + 2:] == b[offset + 2:])
    )


def search_score(fields, terms):
    phrase = " ".join(terms)
    if phrase and phrase in fields[0]:
        return 6000
    if phrase and phrase in fields[2]:
        return 5000 + sum(
            max((weight for weight, field in zip(WEIGHTS, fields) if term in " ".join(field).split()),
                default=0) for term in terms
        )

    vocabulary = [set(" ".join(field).split()) for field in fields[:4]]
    inflected = [{stem(term) for term in field} for field in vocabulary]
    significant = [term for term in terms if term not in FILLER] or terms
    total = 0
    missing = []
    for term in significant:
        canonical = stem(term)
        hit = max(
            weight if term in field else
            weight - 3 if canonical in normalized else
            weight - 8 if len(term) >= 3 and any(word.startswith(term) for word in field) else 0
            for weight, field, normalized in zip(WEIGHTS, vocabulary, inflected)
        )
        if hit == 0:
            missing.append(term)
        total += hit
    if not missing:
        name_prefix = 50 if phrase and any(name.startswith(phrase) for name in fields[0]) else 0
        return 3000 + total + name_prefix

    query_set = {stem(term) for term in significant}
    best = 0
    for intent in fields[4]:
        intent_set = {stem(term) for term in intent.split() if term not in FILLER}
        common = len(query_set & intent_set)
        if common >= 2 and 3 * common >= 2 * max(len(query_set), len(intent_set)):
            best = max(best, (200 * common) // (len(query_set) + len(intent_set)))
    if best:
        return 2000 + best + total

    concepts = query_concepts(tuple(terms))
    common = [concepts[name] for name in fields[5] if name in concepts]
    if len(common) >= 2 and 3 * len(common) >= 2 * len(concepts) and len(set().union(*common)) >= 2:
        return 1500 + min(250, 50 * len(common) + total)

    if len(missing) == 1 and len(missing[0]) >= (5 if len(significant) == 1 else 4):
        best_typo = 0
        for weight, phrases in zip(WEIGHTS, fields[:3]):
            for candidate in phrases:
                candidate_words = candidate.split()
                if any(typo_distance_one(missing[0], word) for word in candidate_words):
                    extra_words = max(0, len(candidate_words) - len(significant))
                    best_typo = max(best_typo, weight + 8 - min(8, extra_words))
        if best_typo:
            return 1000 + total + best_typo
    return None


def reference_title_and_context(header):
    guide = Path("docs/reference") / Path(header).with_suffix(".md")
    lines = (ROOT / guide).read_text(encoding="utf-8").splitlines()
    start = lines.index("## API")
    end = lines.index("## Correctness sketch")
    return guide.as_posix(), lines[0][2:], " ".join(lines[start + 1:end])
