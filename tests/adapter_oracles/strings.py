# SPDX-License-Identifier: MIT
"""Explicit edits, substrings, and rotations for short strings."""

from .common import lines


def edit_distance(rng, index):
    a = "".join(rng.choices("ab", k=rng.randint(1, 4)))
    b = a if index % 5 == 0 else "".join(rng.choices("ab", k=rng.randint(1, 4)))
    # Search the edit graph. A shortest edit sequence never needs to exceed
    # the longer endpoint's length or introduce a character outside its alphabet.
    queue = [a]
    distance = {a: 0}
    limit = max(len(a), len(b))
    for word in queue:
        if word == b:
            return lines(a, b), [distance[word]]
        deleted = [word[:i] + word[i + 1:] for i in range(len(word))]
        changed = [word[:i] + ch + word[i + 1:] for i in range(len(word)) for ch in "ab"]
        inserted = [word[:i] + ch + word[i:] for i in range(len(word) + 1) for ch in "ab"]
        for next_word in deleted + changed + inserted:
            if len(next_word) <= limit and next_word not in distance:
                distance[next_word] = distance[word] + 1
                queue.append(next_word)
    raise AssertionError("edit search did not reach its target")


def word(rng, length, alphabet):
    return "".join(rng.choices(alphabet, k=length))


def text(rng, index):
    return word(rng, rng.randint(1, 35), ("a", "ab", "abcde")[index % 3])


def occurrences(source, pattern):
    return sum(source.startswith(pattern, i) for i in range(len(source)))


def string_matching(rng, index):
    source = text(rng, index)
    pattern = (source, source + "a", word(rng, rng.randint(1, 6), "ab"))[index % 3]
    return lines(source, pattern), [occurrences(source, pattern)]


def cses_counting_patterns(rng, index):
    source = text(rng, index)
    patterns = [source, source + "a", "z", "a", "aa", "aa"]
    patterns.extend(word(rng, rng.randint(1, 8), "ab") for _ in range(12))
    return lines(source, len(patterns), *patterns), [occurrences(source, pat) for pat in patterns]


def timus_palindromes(rng, index):
    source = text(rng, index)
    seen, counts = set(), []
    for end in range(1, len(source) + 1):
        for start in range(end):
            fragment = source[start:end]
            if fragment == fragment[::-1]:
                seen.add(fragment)
        counts.append(len(seen))
    return lines(source), counts


def cses_minimal_rotation(rng, index):
    source = text(rng, index)
    if index % 4 == 0:
        source = word(rng, rng.randint(1, 7), "ab") * rng.randint(2, 7)
    return lines(source), [min(source[i:] + source[:i] for i in range(len(source)))]
