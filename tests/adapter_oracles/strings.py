# SPDX-License-Identifier: MIT
"""Explicit edits, substrings, and rotations for short strings."""

from collections import Counter
from functools import lru_cache
from itertools import combinations
from string import ascii_lowercase

from .common import MOD, lines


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


def word_combinations(rng, index):
    source = text(rng, index)[:18]
    words = {source[rng.randrange(len(source)):] for _ in range(5)}
    words.update(word(rng, rng.randint(1, 6), "abc") for _ in range(13))
    words.add(source + "z")
    dictionary = sorted(words)

    @lru_cache(None)
    def ways(start):
        if start == len(source):
            return 1
        return sum(ways(start + len(entry)) for entry in dictionary if source.startswith(entry, start))

    return lines(source, len(dictionary), *dictionary), [ways(0) % MOD]


def finding_borders(rng, index):
    source = text(rng, index)
    return lines(source), [k for k in range(1, len(source)) if source[:k] == source[-k:]]


def finding_periods(rng, index):
    source = text(rng, index)
    if index % 4 == 0:
        motif = word(rng, 3, "abc")
        source = (motif * 6)[:rng.randint(7, 17)]
    return lines(source), [k for k in range(1, len(source) + 1)
                           if all(ch == source[i % k] for i, ch in enumerate(source))]


def longest_palindrome(rng, index):
    source = text(rng, index)
    best = max(len(piece) for piece in substrings(source) if piece == piece[::-1])

    def check(output):
        tokens = output.split()
        if len(tokens) != 1 or len(tokens[0]) != best or tokens[0] not in source or tokens[0] != tokens[0][::-1]:
            raise ValueError("expected a longest palindromic substring")

    return lines(source), check


def all_palindromes(rng, index):
    source = text(rng, index)
    expected = []
    for end in range(1, len(source) + 1):
        expected.append(next(end - start for start in range(end)
                             if source[start:end] == source[start:end][::-1]))
    return lines(source), expected


def required_substring(rng, index):
    size = rng.randint(1, 10)
    pattern = word(rng, rng.randint(1, 6), ("A", "AB", "ABC")[index % 3])
    possible_placements = max(0, size - len(pattern) + 1)
    count = 0
    # Inclusion-exclusion over start positions, independent of the KMP states.
    for overlap in range(1, possible_placements + 1):
        for starts in combinations(range(possible_placements), overlap):
            forced = {}
            consistent = True
            for start in starts:
                for offset, symbol in enumerate(pattern):
                    if forced.setdefault(start + offset, symbol) != symbol:
                        consistent = False
                        break
                if not consistent:
                    break
            if consistent:
                count += (1 if overlap % 2 else -1) * pow(26, size - len(forced), MOD)
    return lines(size, pattern), [count % MOD]


def palindrome_queries(rng, index):
    source = text(rng, index)
    current = list(source)
    operations, expected = [], []
    for step in range(36):
        if step % 3 == 1:
            position = rng.randrange(len(current))
            current[position] = rng.choice("abc")
            operations.append((1, position + 1, current[position]))
        else:
            left = 0 if step % 5 == 0 else rng.randrange(len(current))
            right = len(current) if step % 5 == 0 else rng.randint(left + 1, len(current))
            operations.append((2, left + 1, right))
            piece = current[left:right]
            expected.append("YES" if piece == piece[::-1] else "NO")
    return lines((len(source), len(operations)), source, *operations), expected


def pattern_lookup(rng, index, *, first):
    source = text(rng, index)
    patterns = [source, source + "a", source[-1], "z", "ab", "ab"]
    for _ in range(14):
        if rng.randrange(2):
            left = rng.randrange(len(source))
            patterns.append(source[left:rng.randint(left + 1, len(source))])
        else:
            patterns.append(word(rng, rng.randint(1, 7), "abc"))
    found = [source.find(pattern) for pattern in patterns]
    expected = [(position + 1 if position != -1 else -1) if first
                else ("YES" if position != -1 else "NO") for position in found]
    return lines(source, len(patterns), *patterns), expected


def substrings(source):
    return [source[start:end] for start in range(len(source)) for end in range(start + 1, len(source) + 1)]


def distinct_substrings(rng, index):
    source = text(rng, index)
    return lines(source), [len(set(substrings(source)))]


def distinct_subsequences(rng, index):
    source = text(rng, index)[:12]
    subsequences = {""}
    for ch in source:
        subsequences |= {prefix + ch for prefix in subsequences}
    return lines(source), [(len(subsequences) - 1) % MOD]


def repeating_substring(rng, index):
    source = text(rng, index)
    if index % 5 == 0:
        source = "".join(rng.sample("abcdef", rng.randint(1, 6)))
    frequency = Counter(substrings(source))
    best = max((len(piece) for piece, count in frequency.items() if count > 1), default=0)

    def check(output):
        tokens = output.split()
        if best == 0:
            if tokens != ["-1"]:
                raise ValueError("a string with no repeat must print -1")
        elif len(tokens) != 1 or len(tokens[0]) != best or frequency[tokens[0]] < 2:
            raise ValueError("expected a longest repeating substring")

    return lines(source), check


def string_functions(rng, index):
    source = text(rng, index)
    z = [0]
    for start in range(1, len(source)):
        matched = 0
        while start + matched < len(source) and source[matched] == source[start + matched]:
            matched += 1
        z.append(matched)
    prefixes = []
    for end in range(1, len(source) + 1):
        prefixes.append(max((k for k in range(1, end) if source[:k] == source[end-k:end]), default=0))
    return lines(source), [*z, *prefixes]


def inverse_suffix_array(rng, index):
    if index % 4 == 0:
        size = 60
        order = rng.sample(range(size), size)
    else:
        source = text(rng, index)
        size = len(source)
        order = sorted(range(size), key=lambda i: source[i:])

    # A failure witness is a suffix order requiring more than 26 increases
    # in its first letters. Inspect tail order directly using a small list.
    tails = [order.index(i + 1) if i + 1 < size else -1 for i in order]
    possible = sum(a > b for a, b in zip(tails, tails[1:])) < 26

    def check(output):
        tokens = output.split()
        if tokens == ["-1"]:
            if possible:
                raise ValueError("suffix order fits the lowercase alphabet")
            return
        if len(tokens) != 1 or len(tokens[0]) != size or any(ch not in ascii_lowercase for ch in tokens[0]):
            raise ValueError("expected one lowercase string of the specified length")
        result = tokens[0]
        if sorted(range(size), key=lambda i: result[i:]) != order:
            raise ValueError("reconstructed string has a different suffix order")

    return lines(size, [position + 1 for position in order]), check


def string_transform(rng, index):
    source = text(rng, index)
    marked = source + "#"
    rotations = sorted(marked[i:] + marked[:i] for i in range(len(marked)))
    return lines("".join(rotation[-1] for rotation in rotations)), [source]


def substring_order(rng, index, *, repeats):
    source = text(rng, index)
    pieces = substrings(source)
    ordered = sorted(pieces if repeats else set(pieces))
    rank = rng.choice((1, len(ordered), rng.randint(1, len(ordered))))
    return lines(source, rank), [ordered[rank - 1]]


def substring_distribution(rng, index):
    source = text(rng, index)
    lengths = Counter(map(len, set(substrings(source))))
    return lines(source), [lengths[i] for i in range(1, len(source) + 1)]


def codeforces_sereja_and_brackets(rng, index):
    brackets = word(rng, 1 if index % 9 == 0 else rng.randint(2, 10), "()")
    queries = [(left, right) for left in range(len(brackets))
               for right in range(left + 1, len(brackets) + 1)]
    rng.shuffle(queries)

    def balanced(subsequence):
        balance = 0
        for bracket in subsequence:
            balance += 1 if bracket == "(" else -1
            if balance < 0:
                return False
        return balance == 0

    answers = [max(size for size in range(right - left + 1)
                   if any(balanced(candidate)
                          for candidate in combinations(brackets[left:right], size)))
               for left, right in queries]
    return lines(brackets, len(queries), *((left + 1, right) for left, right in queries)), answers


def codeforces_prefixes_and_suffixes(rng, index):
    source = word(rng, rng.randint(1, 35), ("A", "AB", "ABCD")[index % 3])
    borders = [source[:length] for length in range(1, len(source) + 1)
               if source.endswith(source[:length])]
    answers = [len(borders)]
    for border in borders:
        answers.extend((len(border), occurrences(source, border)))
    return lines(source), answers
