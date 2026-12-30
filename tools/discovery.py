# SPDX-License-Identifier: MIT
"""Shared catalog fields and ranking rules for CLI search and the offline codebook."""

from bisect import bisect_left
from collections import Counter
from functools import lru_cache
import json
from pathlib import Path
import re
from urllib.parse import parse_qs, urlsplit

from bundle import ROOT
from catalog import judge_link, verification_label

FILLER = frozenset(
    "a an the of for to from in on with and or by at is how when do i "
    "after are as can could does each every give many my number one several so than that "
    "their this until what which while yet you your".split()
)
WEIGHTS = (20, 16, 12, 9)
NUMBERS = {"three": "3", "four": "4"}
CONCEPT_GAPS = frozenset(("all", "distinct", "given", "specified"))
REFERENCE_INDEX = ROOT / "tools/search_reference.json"
WORD = re.compile(r"[^\W_]+")
JUDGE_ID = (r"^(?:(?:cgl|alds|dsl|grl|dpl|itp|ntl)\d* \d+ [a-z]|"
            r"(?:abc|arc|agc)\d+ [a-z][0-9]*|p\d+|[0-9]{3,6}|cf [0-9]+ [a-z][0-9]*)$")
EXACT_JUDGE_ID = re.compile(JUDGE_ID)

# Normalize phrasing common in problem statements only for the lexical fallback.
DESCRIPTION_FILLER = FILLER | frozenset(
    "all also among another any answer asked case contain contains could determine find "
    "first given input instance let must need output possible print process problem second "
    "some suppose task test want way whether will would".split()
)
DESCRIPTION_ALIASES = {
    alias: canonical
    for canonical, aliases in {
        "add": "adding adds increment incrementing increase increases",
        "array": "sequence sequences",
        "change": "changes changing modify modifies replace replacing update updates",
        "character": "letter letters symbol symbols",
        "count": "counts counting amount",
        "distance": "distances hop hops length lengths separation",
        "edge": "arc arcs bridge bridges link links road roads",
        "equal": "identical same",
        "maximum": "greatest largest longest maximal most",
        "minimum": "cheapest closest fewest least minimal shortest smallest",
        "path": "paths journey journeys route routes walk walks",
        "position": "index indexes indices positions",
        "range": "interval intervals subarray subarrays subsegment subsegments",
        "remove": "delete deleted deleting deletion deletions erase pop popping removing removed",
        "sort": "sorted sorting order ordering",
        "sum": "sums total totals",
        "vertex": "vertices node nodes city cities town towns junction junctions",
        "version": "snapshot snapshots history",
        "weight": "weights cost costs price prices",
    }.items()
    for alias in aliases.split()
}


# Names describe operation or constraint concepts that can appear across topics.
CONCEPTS = {
    "acyclic_graph": ["dag", "directed acyclic graph", "topological order", "topological relaxation"],
    "cover": ["cover", "remove marked cells", "clear marked cells", "touch every edge", "hit every edge",
              "clear coins", "remove coins"],
    "grid_lines": ["row and column", "row column", "grid line", "horizontal or vertical line"],
    "assignment": ["assignment", "assign jobs", "distinct job", "different job", "one to one", "worker"],
    "minimize_cost": ["minimum cost", "minimize cost", "cheapest", "least cost", "lowest cost"],
    "every_source": ["each vertex", "every vertex", "each node", "every node", "every source", "every start"],
    "reachable": ["reachable", "reachability", "can reach", "can visit"],
    "overlap": ["overlap", "overlapping", "overlaps"],
    "lexicographic": ["lexicographic", "lexicographically", "dictionary order"],
    "rotation": ["rotation", "cyclic shift", "rotate", "cyclic permutation"],
    "interval_dp": ["interval", "split point", "partition recurrence", "cut point"],
    "monotone_split": ["monotone split", "monotone optimum", "optimal split moves",
                       "split point is monotonic", "optimal split index is nondecreasing"],
    "tiling": ["tile", "tiling", "fill a board", "fill a rectangle"],
    "domino": ["domino", "dominoes", "dominos", "two cell pieces"],
    "increasing_subsequence": ["increasing subsequence", "subsequence with increasing values"],
    "reconstruct_witness": ["recover", "reconstruct", "output indices", "return indices", "give positions"],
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
    "enclosure": ["enclosing", "enclose", "containing all points", "contains all points", "covers all points"],
    "three_points": ["three points", "3 points", "triangle vertices", "triangle corners", "through vertices"],
    "union": ["union", "covered", "coverage", "combined", "overlapping"],
    "rectangles": ["rectangle", "grid boxes", "axis aligned box", "axis aligned boxes"],
    "area": ["area", "perimeter", "measure of region"],
    "aggregate": ["sum", "summing", "total", "minimum", "maximum", "aggregate", "fold", "gcd"],
    "moving_window": ["sliding window", "moving window", "last k", "last w", "last n", "last values",
                      "stream advances", "queue", "fifo", "sliding", "recent entries", "recent values", "rolling window"],
    "dynamic_forest": ["link", "link cut", "dynamic forest", "change tree edges", "dynamic tree"],
    "cut_objective": ["minimum edges", "fewest roads", "fewest edges", "minimum edge cut", "minimum cut",
                      "min cut", "cut capacity"],
    "terminal_separation": ["separate endpoints", "separates the endpoints", "disconnect source sink",
                            "disconnect the source from the sink", "separate source and sink",
                            "disconnect two terminals", "separate two terminals", "between two terminals",
                            "source to sink"],
    "tree_path": ["path", "forest path", "tree route", "between nodes"],
    "walk_count": ["count walks", "count routes", "number of walks", "number of routes"],
    "fixed_walk_length": ["fixed length", "exact length", "exactly k edges", "exactly k steps",
                          "prescribed length"],
    "successor": ["successor", "next pointer", "teleport", "teleporter", "outgoing pointer", "functional graph"],
    "jump": ["jump", "k times", "steps", "doubling", "kth", "jump ahead", "move forward",
             "first visit", "reach target", "reaches target", "distance to target"],
    "ancestor": ["ancestor", "lca", "toward root", "rooted tree", "parent above", "rooted vertices", "rooted nodes",
                 "deepest common parent", "deepest shared parent"],
    "common_ancestor": ["common ancestor", "shared ancestor", "lca", "shared parent", "common parent"],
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
    return WORD.findall(text.lower())


@lru_cache(maxsize=2048)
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


@lru_cache(maxsize=1024)
def normalized_text(text):
    return " ".join(words(text))


@lru_cache(maxsize=256)
# Keep URL lookup exact even when two judges use the same numeric task ID.
# Canonicalize only known equivalent statement routes.
def problem_url_key(text):
    match = re.fullmatch(r"https?://([^/?#]+)(/[^?#]*)?(?:\?([^#]*))?(?:#.*)?",
                         text.strip(), re.IGNORECASE)
    if not match:
        return ""
    host, path, query = match.groups()
    host = host.lower()
    path = (path or "").rstrip("/")
    if host == "judge.u-aizu.ac.jp" and path == "/onlinejudge/description.jsp":
        identifier = re.search(r"(?:^|&)id=([A-Za-z0-9_]+)(?:&|$)", query or "")
        if identifier:
            return "onlinejudge.u-aizu.ac.jp/problems/" + identifier[1].upper()
    if host == "onlinejudge.u-aizu.ac.jp":
        identifier = re.fullmatch(r"/problems/([A-Za-z0-9_]+)", path)
        if identifier:
            return host + "/problems/" + identifier[1].upper()
    if host in {"codeforces.com", "www.codeforces.com"}:
        identifier = re.fullmatch(r"/(?:problemset/problem/([0-9]+)|contest/([0-9]+)/problem)/([A-Za-z][0-9]*)", path)
        if identifier:
            return f"codeforces.com/problemset/problem/{identifier[1] or identifier[2]}/{identifier[3].upper()}"
    return host + path


def query_terms(text):
    url = problem_url_key(text)
    return ["url:" + url] if url else words(text)


def public_problem_id(url):
    """Extract only judge identifiers from supported URL layouts."""
    parsed = urlsplit(url)
    host = parsed.hostname
    path = parsed.path.rstrip("/")
    slug = path.rsplit("/", 1)[-1]
    if host in {"onlinejudge.u-aizu.ac.jp", "www.spoj.com", "open.kattis.com"} and path.startswith("/problems/"):
        return slug
    if host in {"www.luogu.com.cn", "qoj.ac"} and path.startswith("/problem/"):
        return slug
    if host == "atcoder.jp" and "/tasks/" in path:
        return slug
    if host == "cses.fi" and path.startswith("/problemset/task/"):
        return slug
    if host == "codeforces.com" and path.startswith("/problemset/problem/"):
        return "cf " + " ".join(path.split("/")[-2:])
    if host == "judge.u-aizu.ac.jp" and path == "/onlinejudge/description.jsp":
        return parse_qs(parsed.query).get("id", [""])[0]
    return ""


@lru_cache(maxsize=2048)
def description_tokens(text):
    return tuple(
        DESCRIPTION_ALIASES.get(term, DESCRIPTION_ALIASES.get(stem(term), stem(term)))
        for term in words(text)
        if len(term) >= 3 and term.isalpha() and term not in DESCRIPTION_FILLER
    )


def description_fields(fields):
    # Use the strongest occurrence of each token. Repetition in a long guide
    # should not drown out the algorithm name or the operation it supports.
    return (
        (5, (*fields[0], *fields[1], *fields[4])),
        (4, fields[2]),
        (3, fields[7][:1]),
        (2, (fields[3][1], *fields[7][1:])),
    )


@lru_cache(maxsize=1)
def reference_index():
    return json.loads(REFERENCE_INDEX.read_text(encoding="utf-8"))


@lru_cache(maxsize=32)
def description_query(terms):
    words_ = description_tokens(" ".join(terms))
    rarity = reference_index()["description_weights"]
    return {word: rarity.get(word, 10) for word in words_}, set(zip(words_, words_[1:]))


def description_score(fields, terms):
    query, pairs = description_query(terms)
    if len(query) < 3:
        return None

    matches = {}
    pair_bonus = set()
    for weight, phrases in description_fields(fields):
        for phrase in phrases:
            tokens = description_tokens(phrase)
            for term in query.keys() & set(tokens):
                matches.setdefault(term, weight)
            pair_bonus.update(pairs.intersection(zip(tokens, tokens[1:])))

    # Require several supporting words and a strong field or an ordered phrase.
    # Limit fallback matches for questions with only incidental vocabulary overlap.
    support = sum(query[word] for word in matches)
    if (len(matches) < 3 or 4 * support < sum(query.values())
            or (sum(weight >= 3 for weight in matches.values()) < 2 and not pair_bonus)):
        return None

    strength = sum(query[word] * weight for word, weight in matches.items())
    adjacency = sum(min(query[first], query[second]) for first, second in pair_bonus)
    evidence = (strength + 3 * adjacency) * 10 // max(10, min(20, len(query)))
    return 100 + min(899, evidence) if evidence >= 60 else None


def search_fields(header, title, row, submissions, context, description, *, upstream_only=False, include_urls=True):
    """Return normalized phrases, followed by curated descriptions of use cases."""
    identity = [header.rsplit("/", 1)[-1].removesuffix(".hpp"), title]
    problems = [text for name, spec in submissions
                for text in (name, spec["title"], public_problem_id(spec.get("url", ""))) if text]
    if not upstream_only:
        problems.extend(filter(None, map(public_problem_id, row.get("related_problems", []))))
    metadata = [normalized_text(header), context,
                *(normalized_text(verification_label(spec)) for _, spec in submissions)]
    urls = []
    if include_urls:
        urls = [judge_link(name, spec) for name, spec in submissions]
        if not upstream_only:
            urls.extend(row.get("related_problems", []))
    return [
        list(map(normalized_text, identity)),
        list(map(normalized_text, row.get("keywords", []))),
        list(map(normalized_text, problems)),
        metadata,
        list(map(normalized_text, row.get("intents", []))),
        row.get("concepts", []),
        sorted(set(map(problem_url_key, urls)) - {""}),
        description,
    ]



PATTERNS = {
    concept: [" ".join(stem(word) for word in words(alias) if word not in CONCEPT_GAPS) for alias in aliases]
    for concept, aliases in CONCEPTS.items()
}


@lru_cache(maxsize=16)
def query_concepts(terms):
    query = " " + " ".join(stem(term) for term in terms if term not in CONCEPT_GAPS) + " "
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


@lru_cache(maxsize=32)
def prepare_query(terms):
    active = tuple(term for term in terms if term not in FILLER) or terms
    normalized = tuple(stem(term) for term in active)
    phrase = " ".join(terms)
    return phrase, active, normalized, frozenset(normalized), bool(EXACT_JUDGE_ID.fullmatch(phrase))


def has_prefix(ordered, term):
    index = bisect_left(ordered, term)
    return index < len(ordered) and ordered[index].startswith(term)


def search_score(fields, terms):
    if len(terms) == 1 and terms[0].startswith("url:"):
        return 7000 if terms[0][4:] in fields[6] else None
    terms = tuple(terms)
    phrase, significant, normalized, query_set, judge_id = prepare_query(terms)
    if phrase and phrase in fields[0]:
        return 6000

    exact_problem = phrase and phrase in fields[2]
    if judge_id and not exact_problem:
        return None

    vocabulary = [set(" ".join(field).split()) for field in fields[:4]]
    if exact_problem:
        return 5000 + sum(
            max(weight if term in field else 0 for weight, field in zip(WEIGHTS, vocabulary))
            for term in terms
        )

    inflected = [{stem(term) for term in field} for field in vocabulary]
    ordered = [sorted(field) for field in vocabulary]
    total = 0
    missing = []
    for term, canonical in zip(significant, normalized):
        hit = 0
        for weight, field, stems, prefixes in zip(WEIGHTS, vocabulary, inflected, ordered):
            if weight <= hit:
                break
            if term in field:
                hit = weight
                break
            if canonical in stems:
                hit = max(hit, weight - 3)
            elif len(term) >= 3 and has_prefix(prefixes, term):
                hit = max(hit, weight - 8)
        if hit == 0:
            missing.append(term)
        total += hit
    name_prefix = phrase and any(name.startswith(phrase) for name in fields[0])
    # Let a two-letter final token complete a recognized multiword algorithm name.
    partial_name = (len(significant) >= 2 and len(significant[-1]) == 2
                    and missing == [significant[-1]] and name_prefix)
    if not missing or partial_name:
        return 3000 + total + (50 if name_prefix else 0)

    best = 0
    for intent in fields[4]:
        intent_set = {stem(term) for term in intent.split() if term not in FILLER}
        common = len(query_set & intent_set)
        if common >= 2 and 3 * common >= 2 * max(len(query_set), len(intent_set)):
            best = max(best, (200 * common) // (len(query_set) + len(intent_set)))
    if best:
        return 2000 + best + total

    concepts = query_concepts(terms)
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
    return description_score(fields, terms)


def guide_path(header):
    return "docs/reference/" + header.removesuffix(".hpp") + ".md"


def reference_metadata(header):
    lines = (ROOT / guide_path(header)).read_text(encoding="utf-8").splitlines()
    start = lines.index("## API")
    end = lines.index("## Correctness sketch")
    example = lines.index("## Runnable example")
    intro = " ".join(line for line in lines[1:start] if line and not line.startswith("["))
    summary = re.sub(r"\[([^\]]+)\]\([^)]+\)", r"\1", intro).replace("`", "").replace("**", "")
    sketch = re.sub(r"\]\([^)]+\)", "]", " ".join(lines[end + 1:example]))
    return (lines[0][2:], normalized_text(" ".join(lines[start + 1:end])),
            [normalized_text(intro), normalized_text(sketch)], summary)


def render_reference_index(catalog):
    headers = {}
    frequency = Counter()
    for header, row in sorted(catalog["headers"].items()):
        title, context, description, _ = headers[header] = reference_metadata(header)
        submissions = [(name, catalog["submissions"][name]) for name in row["submissions"]]
        fields = search_fields(header, title, row, submissions, context, description, include_urls=False)
        frequency.update({
            token for _, phrases in description_fields(fields)
            for phrase in phrases for token in description_tokens(phrase)
        })
    # Small integer rarity buckets let both clients produce identical scores.
    weights = {token: max(1, 10 - count.bit_length()) for token, count in sorted(frequency.items())}
    entries = (f"    {json.dumps(header)}: {json.dumps(value, ensure_ascii=False)}"
               for header, value in headers.items())
    return ('{\n  "headers": {\n' + ",\n".join(entries)
            + '\n  },\n  "description_weights": ' + json.dumps(weights, ensure_ascii=False) + "\n}\n")


if __name__ == "__main__":
    from catalog import load
    print(render_reference_index(load()), end="")
