# SPDX-License-Identifier: MIT
"""Independent small models for CSES Dynamic Programming adapters."""

from collections import deque
from functools import lru_cache
from itertools import combinations, product
from math import comb, factorial

from .common import MOD, lines


def subsets(values):
    for mask in range(1 << len(values)):
        yield tuple(value for i, value in enumerate(values) if mask & (1 << i))


def dice_combinations(rng, case):
    n = rng.randint(1, 28)
    # Count rolls of each fixed length by inclusion-exclusion on faces > 6.
    count = 0
    for rolls in range(1, n + 1):
        excess = n - rolls
        for invalid in range(min(rolls, excess // 6) + 1):
            count += (-1) ** invalid * comb(rolls, invalid) * comb(excess - 6 * invalid + rolls - 1, rolls - 1)
    return lines(n), [count % MOD]


def coin_combinations_i(rng, case):
    coins = rng.sample(range(1, 10), rng.randint(1, 4))
    target = rng.randint(1, 16)
    answer = 0
    for counts in product(*(range(target // coin + 1) for coin in coins)):
        if sum(c * k for c, k in zip(coins, counts)) == target:
            denominator = 1
            for k in counts:
                denominator *= factorial(k)
            answer += factorial(sum(counts)) // denominator
    return lines((len(coins), target), coins), [answer % MOD]


def coin_combinations_ii(rng, case):
    coins = rng.sample(range(1, 10), rng.randint(1, 4))
    target = rng.randint(1, 18)
    answer = sum(sum(c * k for c, k in zip(coins, counts)) == target
                 for counts in product(*(range(target // coin + 1) for coin in coins)))
    return lines((len(coins), target), coins), [answer]


def removing_digits(rng, case):
    n = rng.randint(1, 400)
    pending = deque([(n, 0)])
    seen = {n}
    while pending:
        value, steps = pending.popleft()
        if value == 0:
            return lines(n), [steps]
        for digit in set(map(int, str(value))):
            result = value - digit
            if result not in seen:
                seen.add(result)
                pending.append((result, steps + 1))


def grid_path_strings(grid, blocked=None):
    def walk(r, c, prefix):
        if grid[r][c] == blocked:
            return
        prefix += grid[r][c]
        if r == c == len(grid) - 1:
            yield prefix
        if r + 1 < len(grid):
            yield from walk(r + 1, c, prefix)
        if c + 1 < len(grid):
            yield from walk(r, c + 1, prefix)
    return walk(0, 0, "")


def grid_paths_i(rng, case):
    n = rng.randint(1, 7)
    grid = ["".join(rng.choices("..*", k=n)) for _ in range(n)]
    return lines(n, *grid), [sum(1 for _ in grid_path_strings(grid, "*"))]


def array_description(rng, case):
    n, alphabet = rng.randint(1, 6), rng.randint(1, 5)
    values = [rng.choice([0, 0, rng.randint(1, alphabet)]) for _ in range(n)]
    total = sum(all(abs(a - b) <= 1 for a, b in zip(array, array[1:]))
                for array in product(*(range(1, alphabet + 1) if value == 0 else [value] for value in values)))
    return lines((n, alphabet), values), [total]


@lru_cache(maxsize=None)
def exact_cover_grid(rows, cols, dominoes_only):
    full = (1 << (rows * cols)) - 1
    covering = [[] for _ in range(rows * cols)]
    for top in range(rows):
        for bottom in range(top + 1, rows + 1):
            for left in range(cols):
                for right in range(left + 1, cols + 1):
                    if dominoes_only and (bottom - top) * (right - left) != 2:
                        continue
                    indices = [r * cols + c for r in range(top, bottom) for c in range(left, right)]
                    mask = sum(1 << i for i in indices)
                    for i in indices:
                        covering[i].append(mask)

    @lru_cache(maxsize=None)
    def solve(used):
        free = full ^ used
        if free == 0:
            return 1
        index = (free & -free).bit_length() - 1
        return sum(solve(used | mask) for mask in covering[index] if mask & used == 0)

    return solve(0)


def counting_towers(rng, case):
    values = [rng.randint(1, 8) for _ in range(5)] + [1]
    return lines(len(values), *values), [exact_cover_grid(n, 2, False) for n in values]


def subsequence_of(candidate, values):
    stream = iter(values)
    return all(any(x == value for x in stream) for value in candidate)


def lcs_validator(first, second, length):
    def validate(output):
        printed = list(map(int, output.split()))
        assert printed and printed[0] == len(printed) - 1 == length, "wrong length or witness size"
        witness = printed[1:]
        assert subsequence_of(witness, first) and subsequence_of(witness, second), "invalid witness"
    return validate


def longest_common_subsequence(rng, case):
    a = rng.choices([1, 2, 3, 4, 10 ** 9], k=rng.randint(1, 9))
    b = rng.choices([1, 2, 3, 4, 10 ** 9], k=rng.randint(1, 9))
    length = max(len(seq) for seq in subsets(a) if subsequence_of(seq, b))
    return lines((len(a), len(b)), a, b), lcs_validator(a, b, length)


@lru_cache(maxsize=None)
def rectangle_search(a, b):
    def rectangle(x, y):
        return min(x, y), max(x, y)

    start = (rectangle(a, b),) if a != b else ()
    pending = deque([(start, 0)])
    seen = {start}
    while pending:
        state, cuts = pending.popleft()
        if not state:
            return cuts
        for i, (x, y) in enumerate(state):
            remaining = state[:i] + state[i + 1:]
            alternatives = [(rectangle(h, y), rectangle(x - h, y)) for h in range(1, x)]
            alternatives += [(rectangle(x, v), rectangle(x, y - v)) for v in range(1, y)]
            for pair in alternatives:
                next_state = tuple(sorted((*remaining, *(r for r in pair if r[0] != r[1]))))
                if next_state not in seen:
                    seen.add(next_state)
                    pending.append((next_state, cuts + 1))


def rectangle_cutting(rng, case):
    a, b = rng.randint(1, 5), rng.randint(1, 5)
    return lines((a, b)), [rectangle_search(a, b)]


def minimal_grid_path(rng, case):
    n = rng.randint(1, 7)
    grid = ["".join(rng.choices("ABCZ", k=n)) for _ in range(n)]
    return lines(n, *grid), [min(grid_path_strings(grid))]


def money_sums(rng, case):
    coins = [rng.randint(1, 20) for _ in range(rng.randint(1, 12))]
    amounts = sorted({sum(group) for group in subsets(coins) if group})
    return lines(len(coins), coins), [len(amounts), *amounts]


def removal_game(rng, case):
    values = [rng.randint(-15, 15) for _ in range(rng.randint(1, 11))]
    if case % 5 == 0:
        values = [rng.choice((-10 ** 9, 10 ** 9)) for _ in range(11)]

    @lru_cache(maxsize=None)
    def first_score(left, right, first_turn):
        if left == right:
            return 0
        if first_turn:
            return max(values[left] + first_score(left + 1, right, False),
                       values[right - 1] + first_score(left, right - 1, False))
        return min(first_score(left + 1, right, True), first_score(left, right - 1, True))

    return lines(len(values), values), [first_score(0, len(values), True)]


def two_sets_ii(rng, case):
    n = rng.randint(1, 15)
    total = n * (n + 1) // 2
    sides = sum(2 * sum(group) == total for group in subsets(tuple(range(1, n + 1))))
    return lines(n), [sides // 2]


def mountain_range(rng, case):
    heights = [rng.randint(1, 12) for _ in range(rng.randint(1, 25))]

    graph = [[] for _ in heights]
    for i, height in enumerate(heights):
        for j, destination in enumerate(heights):
            lo, hi = sorted((i, j))
            if height > destination and all(peak < height for peak in heights[lo + 1:hi]):
                graph[i].append(j)

    @lru_cache(maxsize=None)
    def longest(start):
        return 1 + max((longest(j) for j in graph[start]), default=0)

    return lines(len(heights), heights), [max(longest(i) for i in range(len(heights)))]


def increasing_subsequences(rng, count):
    values = rng.choices(range(1, 10), k=rng.randint(1, 12))
    good = [sequence for sequence in subsets(values) if sequence and
            all(x < y for x, y in zip(sequence, sequence[1:]))]
    return lines(len(values), values), [len(good) if count else max(map(len, good))]


def increasing_subsequence(rng, case):
    return increasing_subsequences(rng, False)


def projects(rng, case):
    intervals = []
    for _ in range(rng.randint(1, 9)):
        lo = rng.randint(1, 12)
        intervals.append((lo, lo + rng.randint(0, 4), rng.randint(1, 10 ** 9)))
    answer = 0
    for subset in subsets(intervals):
        if all(b < c or d < a for (a, b, _), (c, d, _) in combinations(subset, 2)):
            answer = max(answer, sum(interval[-1] for interval in subset))
    return lines(len(intervals), *intervals), [answer]


def elevator_rides(rng, case):
    capacity = rng.randint(1, 14)
    weights = [rng.randint(1, capacity) for _ in range(rng.randint(1, 9))]

    @lru_cache(maxsize=None)
    def pack(i, loads):
        if i == len(weights):
            return len(loads)
        weight = weights[i]
        options = [pack(i + 1, tuple(sorted((*loads, weight))))]
        for j, load in enumerate(loads):
            if load + weight <= capacity:
                options.append(pack(i + 1, tuple(sorted((*loads[:j], load + weight, *loads[j + 1:])))))
        return min(options)

    return lines((len(weights), capacity), weights), [pack(0, ())]


def counting_tilings(rng, case):
    n, m = rng.randint(1, 5), rng.randint(1, 6)
    return lines((n, m)), [exact_cover_grid(n, m, True)]


def counting_numbers(rng, case):
    a = rng.choice([0, rng.randint(0, 10000), 10 ** 18 - rng.randint(1000, 3000)])
    b = a + rng.randint(0, 900)

    def valid(value):
        text = str(value)
        return all(x != y for x, y in zip(text, text[1:]))

    return lines((a, b)), [sum(valid(value) for value in range(a, b + 1))]


def increasing_subsequence_ii(rng, case):
    return increasing_subsequences(rng, True)
