# SPDX-License-Identifier: MIT
"""Direct enumeration and small-instance models for CSES Counting Problems."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, permutations, product
from math import factorial

from .common import MOD, lines


def subgrids(grid, letters, rule, square):
    n = len(grid)
    counts = [0] * letters
    answer = 0
    for top in range(n):
        for left in range(n):
            for bottom in range(top, n):
                for right in range(left, n):
                    if square and bottom - top != right - left:
                        continue
                    cells = {grid[r][c] for r in range(top, bottom + 1) for c in range(left, right + 1)
                             if rule != "border" or r in (top, bottom) or c in (left, right)}
                    if rule == "all_letter":
                        answer += len(cells) == letters
                    elif len(cells) == 1:
                        counts[ord(cells.pop()) - ord("A")] += 1
    return [answer] if rule == "all_letter" else counts


@lru_cache(None)
def game_distribution(n):
    if n <= 4:
        orders = list(permutations(range(n)))
        return Counter((sum(a > b for a, b in zip(first, second)), sum(a < b for a, b in zip(first, second)))
                       for first in orders for second in orders)
    counts = Counter()
    for relative in permutations(range(n)):
        score = (sum(a > b for a, b in enumerate(relative)), sum(a < b for a, b in enumerate(relative)))
        counts[score] += 1
    return {score: count * factorial(n) for score, count in counts.items()}


@lru_cache(None)
def empty_string_count(text):
    if not text:
        return 1
    return sum(empty_string_count(text[:i] + text[i + 2:]) for i in range(len(text) - 1)
               if text[i] == text[i + 1])


@lru_cache(None)
def inversion_distribution(n):
    pairs = list(combinations(range(n), 2))
    return Counter(sum(order[a] > order[b] for a, b in pairs) for order in permutations(range(n)))


@lru_cache(None)
def bishop_distribution(n):
    ways = Counter()

    def search(square, occupied_down, occupied_up, bishops):
        ways[bishops] += 1
        for index in range(square, n * n):
            row, col = divmod(index, n)
            down, up = 1 << (row + col), 1 << (row - col + n - 1)
            if not (occupied_down & down or occupied_up & up):
                search(index + 1, occupied_down | down, occupied_up | up, bishops + 1)

    search(0, 0, 0, 0)
    return ways


def small_grid_paths(n, traps):
    ways = [[0] * (n + 1) for _ in range(n + 1)]
    ways[1][0] = 1
    for row in range(1, n + 1):
        for col in range(1, n + 1):
            if (row, col) not in traps:
                ways[row][col] = ways[row - 1][col] + ways[row][col - 1]
    return ways[n][n]


@lru_cache(None)
def beautiful_permutations(n):
    return sum(all(abs(a - b) != 1 for a, b in zip(order, order[1:])) for order in permutations(range(n)))


def grid_completions(grid):
    n = len(grid)
    first, second = [], []
    for order in permutations(range(n)):
        if all(ch != "A" or order[r] == c for r, row in enumerate(grid) for c, ch in enumerate(row)):
            first.append(order)
        if all(ch != "B" or order[r] == c for r, row in enumerate(grid) for c, ch in enumerate(row)):
            second.append(order)
    return sum(all(a != b for a, b in zip(x, y)) for x in first for y in second)


@lru_cache(None)
def reorder_count(remaining, previous):
    if not any(remaining):
        return 1
    return sum(reorder_count(remaining[:i] + (count - 1,) + remaining[i + 1:], i)
               for i, count in enumerate(remaining) if count > 0 and i != previous)


@lru_cache(None)
def tournament_distribution(n):
    pairs = list(combinations(range(n), 2))
    counts = [0] * (n + 1)
    for directions in product((False, True), repeat=len(pairs)):
        reach = [1 << i for i in range(n)]
        for forward, (a, b) in zip(directions, pairs):
            if not forward:
                a, b = b, a
            reach[a] |= 1 << b
        for k in range(n):
            for i in range(n):
                if reach[i] >> k & 1:
                    reach[i] |= reach[k]
        roots = {min(j for j in range(n) if reach[i] >> j & 1 and reach[j] >> i & 1) for i in range(n)}
        counts[len(roots)] += 1
    return counts[1:]


@lru_cache(None)
def collecting_distribution(n):
    counts = [0] * n
    for order in permutations(range(n)):
        rounds = 0
        wanted = 0
        while wanted != n:
            rounds += 1
            for number in order:
                if number == wanted:
                    wanted += 1
        counts[rounds - 1] += 1
    return counts


@lru_cache(None)
def functional_distribution(n):
    counts = [0] * (n + 1)
    for successors in product(range(n), repeat=n):
        neighbors = [set() for _ in range(n)]
        for a, b in enumerate(successors):
            neighbors[a].add(b)
            neighbors[b].add(a)
        pending = set(range(n))
        components = 0
        while pending:
            queue = [pending.pop()]
            components += 1
            for v in queue:
                for to in neighbors[v] & pending:
                    pending.remove(to)
                    queue.append(to)
        counts[components] += 1
    return counts[1:]


def answers(name, data):
    tokens = data.split()
    if "_subgrid_count_" in name:
        n, k = map(int, tokens[:2])
        return subgrids(tokens[2:2+n], k, name.split("_subgrid_count_")[0], name.endswith("_i"))
    if name == "raab_game_ii":
        cases = list(map(int, tokens[1:]))
        return [game_distribution(n).get((a, b), 0) % MOD
                for n, a, b in zip(cases[::3], cases[1::3], cases[2::3])]
    if name == "empty_string":
        return [empty_string_count(tokens[0]) % MOD]
    if name == "counting_reorders":
        return [reorder_count(tuple(sorted(Counter(tokens[0]).values())), -1) % MOD]

    if name == "grid_completion":
        return [grid_completions(tokens[1:]) % MOD]

    n, *rest = map(int, tokens)
    if name == "permutation_inversions":
        return [inversion_distribution(n)[rest[0]] % MOD]
    if name == "counting_bishops":
        return [bishop_distribution(n)[rest[0]] % MOD]
    if name == "counting_sequences":
        k = rest[0]
        return [sum(len(set(order)) == k for order in product(range(k), repeat=n)) % MOD]
    if name == "grid_paths_ii":
        traps = set(zip(rest[1::2], rest[2::2]))
        return [small_grid_paths(n, traps) % MOD]
    if name == "counting_permutations":
        return [beautiful_permutations(n) % MOD]
    if name == "tournament_graph_distribution":
        return tournament_distribution(n)
    if name == "collecting_numbers_distribution":
        return collecting_distribution(n)
    if name == "functional_graph_distribution":
        return functional_distribution(n)
    raise ValueError(f"unknown Counting Problems adapter {name}")


def generate(name, rng, case):
    if "_subgrid_count_" in name:
        n = rng.randint(1, 7)
        k = rng.randint(1, 5)
        alphabet = "ABCDE"[:k]
        cells = rng.choices(alphabet, k=n * n)
        if n > 2 and case % 4 == 0:
            for i in range(n * n):
                if i < n or i >= (n - 1) * n or i % n in (0, n - 1):
                    cells[i] = alphabet[0]
        return lines((n, k), *("".join(cells[i:i + n]) for i in range(0, n * n, n)))
    if name == "raab_game_ii":
        a = rng.randint(1, 9)
        b = rng.randint(1, 7)
        cases = [(a, rng.randint(0, a), rng.randint(0, a)),
                 (b, rng.randint(0, b), rng.randint(0, b)),
                 (rng.randint(1, 9), 0, 0)]
        return lines(len(cases), *cases)
    if name in {"empty_string", "counting_reorders"}:
        return lines("".join(rng.choices("ab" if case % 2 == 0 else "abcd", k=rng.randint(1, 15))))
    if name == "permutation_inversions":
        n = rng.randint(1, 8)
        return lines((n, rng.randint(0, n * (n - 1) // 2)))
    if name == "counting_bishops":
        n = rng.randint(1, 5)
        return lines((n, rng.randint(1, n * n)))
    if name == "counting_sequences":
        n = rng.randint(1, 8)
        return lines((n, rng.randint(1, min(n, 4))))
    if name == "grid_paths_ii":
        n = rng.randint(2, 10)
        cells = list(product(range(1, n + 1), repeat=2))[1:-1]
        traps = rng.sample(cells, rng.randint(1, min(len(cells), 14)))
        return lines((n, len(traps)), *traps)
    if name == "grid_completion":
        n = rng.randint(2, 5)
        first, second = rng.sample(range(n), n), rng.sample(range(n), n)
        grid = [["."] * n for _ in range(n)]
        for r, (a, b) in enumerate(zip(first, second)):
            if (a != b or case % 4 == 0) and rng.randrange(2):
                grid[r][a] = "A"
            if grid[r][b] == "." and rng.randrange(2):
                grid[r][b] = "B"
        return lines(n, *("".join(row) for row in grid))
    limits = {"tournament_graph_distribution": 5, "functional_graph_distribution": 5,
              "counting_permutations": 8, "collecting_numbers_distribution": 8}
    return lines(rng.randint(1, limits[name]))


def oracle(name, rng, case):
    data = generate(name, rng, case)
    return data, answers(name, data)
