# SPDX-License-Identifier: MIT
"""Small exhaustive and direct models for array and arithmetic submissions."""

from itertools import combinations
from math import comb, isqrt

from .common import lines


def combinations_case(rng, _):
    cases = [(5, 5), (100, 100), (33, 16), (100, 6)]
    for _ in range(8):
        n = rng.randint(5, 33)
        cases.append((n, rng.randint(5, n)))
    expected = [f"{n} things taken {k} at a time is {comb(n, k)} exactly." for n, k in cases]
    return lines(*cases, (0, 0)), expected


def cses_book_shop(rng, index):
    count = rng.randint(1, 10)
    prices = [rng.randint(1, 20) for _ in range(count)]
    pages = [rng.randint(1, 50) for _ in range(count)]
    budget = (sum(prices), 1, rng.randint(1, 55))[index % 3]
    best = max(sum(pages[i] for i in group) for k in range(count + 1)
               for group in combinations(range(count), k)
               if sum(prices[i] for i in group) <= budget)
    return lines((count, budget), prices, pages), [best]


def cses_counting_divisors(rng, _):
    numbers = [1, rng.randint(1, 1000) ** 2, 999983, 1_000_000]
    numbers.extend(rng.randint(1, 1_000_000) for _ in range(12))
    result = [sum(1 if d * d == x else 2 for d in range(1, isqrt(x) + 1) if x % d == 0)
              for x in numbers]
    return lines(len(numbers), *numbers), result


def cses_minimizing_coins(rng, index):
    coins = rng.sample(range(1, 18), rng.randint(1, 7))
    target = rng.randint(1, 40)
    if index % 4 == 0:
        coins = [2 * c for c in coins]
        target = target | 1
    # Breadth-first search over amounts, stopping at the first target.
    queue = [0]
    distance = {0: 0}
    for amount in queue:
        if amount == target:
            break
        for coin in coins:
            next_amount = amount + coin
            if next_amount <= target and next_amount not in distance:
                distance[next_amount] = distance[amount] + 1
                queue.append(next_amount)
    return lines((len(coins), target), coins), [distance.get(target, -1)]


def cses_monster_game_ii(rng, index):
    n = 1 if index == 0 else rng.randint(2, 22)
    initial = rng.randint(1, 1_000_000)
    strengths = [rng.randint(1, 1_000_000) for _ in range(n)]
    skills = [rng.randint(1, 1_000_000) for _ in range(n)]
    if index % 4 == 1:
        skills = [initial] * n
    best = []
    for i, strength in enumerate(strengths):
        best.append(min([initial * strength]
                        + [best[j] + skills[j] * strength for j in range(i)]))
    return lines((n, initial), strengths, skills), [best[-1]]


def fft_polynomial_product(rng, index):
    size = (1, 31, 32, 33, 65)[index % 5]
    a = [rng.randrange(101) for _ in range(size)]
    b = [rng.randrange(101) if index % 3 else 0 for _ in range(size)]
    result = [0] * (2 * size + 1)
    for i, x in enumerate(a, 1):
        for j, y in enumerate(b, 1):
            result[i + j] += x * y
    return lines(size, *zip(a, b)), result[1:]


def cut_and_paste(rng, index):
    size = 1 if index == 0 else rng.randint(2, 48)
    text = "".join(rng.choices("abcde", k=size))
    operations = [(1, size)]
    result = text
    for _ in range(22):
        left = rng.randint(1, size)
        right = rng.randint(left, size)
        operations.append((left, right))
        result = result[:left - 1] + result[right:] + result[left - 1:right]
    return lines((size, len(operations)), text, *operations), [result]


def polynomial_queries(rng, index):
    size = 1 if index == 0 else rng.randint(2, 32)
    values = [rng.randint(1, 1_000_000) for _ in range(size)]
    original = values[:]
    operations, expected = [], []
    for step in range(35):
        left = rng.randint(1, size)
        right = rng.randint(left, size)
        if step % 5 == 0:
            left, right = 1, size
        if step % 3 == 0:
            operations.append((2, left, right))
            expected.append(sum(values[left - 1:right]))
        else:
            operations.append((1, left, right))
            for i in range(left - 1, right):
                values[i] += i - left + 2
    return lines((size, len(operations)), original, *operations), expected


def cses_static_range_minimum(rng, index):
    size = 1 if index == 0 else rng.randint(2, 48)
    values = [rng.randint(1, 6) for _ in range(size)]
    queries = [(1, size), (size, size)]
    for _ in range(25):
        left = rng.randint(1, size)
        queries.append((left, rng.randint(left, size)))
    return lines((size, len(queries)), values, *queries), [
        min(values[left - 1:right]) for left, right in queries
    ]


def robotic_sort(rng, index):
    cases, expected = [], []
    for count in (1, rng.randint(2, 35)):
        values = [rng.randint(1, 8) for _ in range(count)]
        if index % 4 == 0:
            values = [2] * count
        cases.extend((count, values))
        order = list(range(count))
        for i, target in enumerate(sorted(order, key=values.__getitem__)):
            position = order.index(target)
            expected.append(position + 1)
            order[i:position + 1] = reversed(order[i:position + 1])
    return lines(*cases, 0), expected


def atcoder_segment_tree(rng, index):
    size = 1 if index == 0 else rng.randint(2, 40)
    values = [rng.randint(0, 100) for _ in range(size)]
    original = values[:]
    operations, expected = [], []
    for step in range(45):
        i = rng.randint(1, size)
        x = rng.choice((0, values[i - 1], 101, rng.randint(0, 100)))
        if step % 3 == 0:
            operations.append((1, i, x))
            values[i - 1] = x
        elif step % 3 == 1:
            j = rng.randint(i, size)
            operations.append((2, i, j))
            expected.append(max(values[i - 1:j]))
        else:
            operations.append((3, i, x))
            expected.append(next((j for j in range(i, size + 1) if values[j - 1] >= x),
                                 size + 1))
    return lines((size, len(operations)), original, *operations), expected


def cses_list_removals(rng, index):
    size = 1 if index == 0 else rng.randint(2, 60)
    values = [rng.randint(1, 30) for _ in range(size)]
    original = values[:]
    ranks, expected = [], []
    while values:
        rank = rng.choice((1, len(values), rng.randint(1, len(values))))
        ranks.append(rank)
        expected.append(values.pop(rank - 1))
    return lines(size, original, ranks), expected


def range_add_range_sum(rng, index):
    if index == 0:
        # At the judge's limits, repeated full-range updates give every
        # position the same known value. Totals exceed 32-bit arithmetic.
        size = 100_000
        operations, expected = [], []
        for updates in range(1, 50_001):
            left = updates
            right = size - updates + 1
            operations.extend(((0, 1, size, 1000), (1, left, right)))
            expected.append((right - left + 1) * updates * 1000)
        return lines((size, len(operations)), *operations), expected

    size = rng.randint(1, 48)
    values = [0] * size
    operations, expected = [], []
    for step in range(46):
        left = rng.randint(1, size)
        right = rng.randint(left, size)
        if step % 3 == 0:
            operations.append((1, left, right))
            expected.append(sum(values[left - 1:right]))
        else:
            delta = rng.randint(0, 1000)
            operations.append((0, left, right, delta))
            for i in range(left - 1, right):
                values[i] += delta
    return lines((size, len(operations)), *operations), expected


def atcoder_dp_flowers(rng, index):
    count = rng.randint(1, 9)
    heights = rng.sample(range(1, count + 1), count)
    beauty = [rng.randint(1, 10**9) for _ in heights]
    if index % 4 == 0:
        heights.sort(reverse=True)
    best = max(sum(beauty[i] for i in group)
               for length in range(1, count + 1)
               for group in combinations(range(count), length)
               if all(heights[a] < heights[b] for a, b in zip(group, group[1:])))
    return lines(count, heights, beauty), [best]


def kattis_turbo(rng, index):
    count = rng.randint(1, 20)
    permutation = rng.sample(range(1, count + 1), count)
    if index % 4 == 0:
        permutation.sort(reverse=True)
    active = permutation.copy()
    swaps = []
    for phase in range(count):
        value = min(active) if phase % 2 == 0 else max(active)
        position = active.index(value)
        swaps.append(position if phase % 2 == 0 else len(active) - 1 - position)
        active.pop(position)
    return lines(count, *permutation), swaps
