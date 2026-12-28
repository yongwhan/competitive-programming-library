# SPDX-License-Identifier: MIT
"""Independent feasibility and witness checks for CSES Construction Problems."""

from collections import Counter
from functools import lru_cache, partial
from itertools import combinations, permutations
from math import isqrt

from .common import lines


MOVES = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}


def permutation(n, tokens):
    values = list(map(int, tokens))
    assert sorted(values) == list(range(1, n + 1)), "invalid permutation"
    return values


def validate_inversions(n, target, output):
    values = permutation(n, output.split())
    assert sum(a > b for a, b in combinations(values, 2)) == target, "incorrect inversion count"


def inverse_inversions(rng, case):
    n = rng.randint(1, 45)
    limit = n * (n - 1) // 2
    target = (0, limit, rng.randint(0, limit))[case % 3]
    return lines((n, target)), partial(validate_inversions, n, target)


def monotone_length(values):
    up = [1] * len(values)
    down = [1] * len(values)
    for i, value in enumerate(values):
        for j, earlier in enumerate(values[:i]):
            if earlier < value:
                up[i] = max(up[i], up[j] + 1)
            else:
                down[i] = max(down[i], down[j] + 1)
    return max(max(up), max(down))


@lru_cache(None)
def small_monotone_lengths(n):
    return {monotone_length(values) for values in permutations(range(1, n + 1))}


def validate_monotone(cases, output):
    rows = output.strip().splitlines()
    assert len(rows) == len(cases), "wrong number of answers"
    for (n, target), row in zip(cases, rows):
        possible = target in small_monotone_lengths(n) if n <= 6 else target * target >= n
        if not possible:
            assert row.split() == ["IMPOSSIBLE"], "expected IMPOSSIBLE"
        else:
            assert monotone_length(permutation(n, row.split())) == target, "incorrect LIS or LDS"


def monotone_subsequences(rng, case):
    cases = [(n, rng.randint(1, n)) for n in (1, 3, 5, 6, rng.randint(7, 55))]
    return lines(len(cases), *cases), partial(validate_monotone, cases)


def third_exists(first, second):
    n = len(first)
    matching = {}

    def augment(position, seen):
        for value in range(1, n + 1):
            if value == first[position] or value == second[position] or value in seen:
                continue
            seen.add(value)
            if value not in matching or augment(matching[value], seen):
                matching[value] = position
                return True
        return False

    return all(augment(position, set()) for position in range(n))


def validate_third(first, second, output):
    tokens = output.split()
    if tokens == ["IMPOSSIBLE"]:
        assert not third_exists(first, second), "a third permutation exists"
        return
    values = permutation(len(first), tokens)
    assert all(c != a and c != b for a, b, c in zip(first, second, values)), "forbidden value in output"


def third_permutation(rng, case):
    n = (2, 3, 4, 5, rng.randint(6, 50))[case % 5]
    first = rng.sample(range(1, n + 1), n)
    second = first.copy()
    while any(a == b for a, b in zip(first, second)):
        rng.shuffle(second)
    return lines(n, first, second), partial(validate_third, first, second)


@lru_cache(None)
def trial_prime(n):
    return n >= 2 and all(n % d != 0 for d in range(2, isqrt(n) + 1))


def validate_prime_sums(n, output):
    tokens = output.split()
    first = permutation(n, tokens[:n])
    second = permutation(n, tokens[n:])
    assert all(trial_prime(a + b) for a, b in zip(first, second)), "a corresponding sum is composite"


def permutation_prime_sums(rng, case):
    n = rng.randint(1, 200)
    return lines(n), partial(validate_prime_sums, n)


def graphical(degrees):
    ordered = sorted(degrees, reverse=True)
    if sum(ordered) % 2:
        return False
    # Erdős–Gallai tests the requested degrees without constructing a graph.
    return all(sum(ordered[:k]) <= k * (k - 1) + sum(min(k, d) for d in ordered[k:])
               for k in range(1, len(ordered) + 1))


def validate_chess(degrees, output):
    tokens = output.split()
    if tokens == ["IMPOSSIBLE"]:
        assert not graphical(degrees), "a tournament exists"
        return
    assert tokens, "missing game count"
    count, *ends = map(int, tokens)
    assert count == len(ends) // 2 and len(ends) % 2 == 0, "wrong game count"
    actual = [0] * len(degrees)
    games = set()
    for a, b in zip(ends[::2], ends[1::2]):
        assert 1 <= a <= len(degrees) and 1 <= b <= len(degrees) and a != b, "invalid player or loop"
        game = tuple(sorted((a, b)))
        assert game not in games, "repeated game"
        games.add(game)
        actual[a - 1] += 1
        actual[b - 1] += 1
    assert actual == list(degrees), "wrong degree sequence"


def chess_tournament(rng, case):
    n = rng.randint(1, 16)
    degrees = [0] * n
    if case % 2 == 0:
        density = rng.random()
        for i, j in combinations(range(n), 2):
            if rng.random() < density:
                degrees[i] += 1
                degrees[j] += 1
    else:
        degrees = [rng.randint(0, n + 2) for _ in range(n)]
    return lines(n, degrees), partial(validate_chess, degrees)


@lru_cache(None)
def exhaustive_small_sum_grid(n):
    counts = [n] * n
    cells = []

    def visit():
        if len(cells) == n * n:
            rows = [cells[i:i + n] for i in range(0, len(cells), n)]
            return len({*map(sum, rows), *map(sum, zip(*rows))}) == 2 * n
        for value in range(1, n + 1):
            if counts[value - 1]:
                counts[value - 1] -= 1
                cells.append(value)
                found = visit()
                cells.pop()
                counts[value - 1] += 1
                if found:
                    return True
        return False

    return visit()


def validate_sum_grid(n, output):
    tokens = output.split()
    if tokens == ["IMPOSSIBLE"]:
        assert n <= 3 and not exhaustive_small_sum_grid(n), "a distinct-sums grid exists"
        return
    values = list(map(int, tokens))
    assert Counter(values) == {x: n for x in range(1, n + 1)}, "wrong grid multiplicities"
    rows = [values[i:i + n] for i in range(0, len(values), n)]
    assert len({*map(sum, rows), *map(sum, zip(*rows))}) == 2 * n, "some line sums are equal"


def distinct_sums_grid(rng, case):
    n = rng.randint(1, 60)
    return lines(n), partial(validate_sum_grid, n)


def neighbors(cell, rows, cols):
    r, c = cell
    for dr, dc in MOVES.values():
        nr, nc = r + dr, c + dc
        if 0 <= nr < rows and 0 <= nc < cols:
            yield nr, nc


@lru_cache(None)
def tromino_cover(rows, cols):
    if rows * cols % 3:
        return False
    placements = [[] for _ in range(rows * cols)]
    for r in range(rows - 1):
        for c in range(cols - 1):
            square = [r * cols + c, r * cols + c + 1, (r + 1) * cols + c, (r + 1) * cols + c + 1]
            for tile in combinations(square, 3):
                mask = sum(1 << k for k in tile)
                for k in tile:
                    placements[k].append(mask)

    @lru_cache(None)
    def cover(unfilled):
        if not unfilled:
            return True
        k = (unfilled & -unfilled).bit_length() - 1
        return any(cover(unfilled ^ tile) for tile in placements[k] if unfilled & tile == tile)

    return cover((1 << (rows * cols)) - 1)


def validate_tromino_grid(rows, cols, grid):
    assert len(grid) == rows and all(len(row) == cols for row in grid), "wrong tiling dimensions"
    assert all("A" <= ch <= "Z" for row in grid for ch in row), "invalid tile letter"
    seen = set()
    for r in range(rows):
        for c in range(cols):
            if (r, c) in seen:
                continue
            seen.add((r, c))
            tile = [(r, c)]
            for cell in tile:
                for nr, nc in neighbors(cell, rows, cols):
                    if (nr, nc) not in seen and grid[nr][nc] == grid[r][c]:
                        seen.add((nr, nc))
                        tile.append((nr, nc))
            assert len(tile) == 3, "letter component must contain exactly three cells"
            assert len({r for r, _ in tile}) == len({c for _, c in tile}) == 2, "tile is not an L"


def validate_trominos(cases, output, feasibility=None):
    tokens = iter(output.split())
    for i, (rows, cols) in enumerate(cases):
        possible = tromino_cover(rows, cols) if feasibility is None else feasibility[i]
        status = next(tokens, "")
        assert status == ("YES" if possible else "NO"), f"wrong tiling verdict for {rows}x{cols}"
        if possible:
            validate_tromino_grid(rows, cols, [next(tokens, "") for _ in range(rows)])
    assert next(tokens, None) is None, "extra tiling output"


def filling_trominos(rng, case):
    cases = [(rng.randint(1, 8), rng.randint(1, 8)) for _ in range(4)]
    cases.append((5, 9) if case % 2 == 0 else (9, 5))
    return lines(len(cases), *cases), partial(validate_trominos, cases)


@lru_cache(None)
def brute_grid_path(rows, cols, start, goal):
    adjacent = [[r * cols + c for r, c in neighbors(divmod(i, cols), rows, cols)]
                for i in range(rows * cols)]
    full = (1 << (rows * cols)) - 1

    @lru_cache(None)
    def search(cell, used):
        if cell == goal:
            return used == full
        return any(search(other, used | (1 << other)) for other in adjacent[cell] if not used >> other & 1)

    return search(start, 1 << start)


def validate_grid_paths(cases, output, feasibility=None):
    tokens = iter(output.split())
    for i, (rows, cols, y1, x1, y2, x2) in enumerate(cases):
        start, goal = (y1 - 1, x1 - 1), (y2 - 1, x2 - 1)
        possible = (brute_grid_path(rows, cols, start[0] * cols + start[1], goal[0] * cols + goal[1])
                    if feasibility is None else feasibility[i])
        assert next(tokens, "") == ("YES" if possible else "NO"), f"wrong verdict for case {i + 1}"
        if not possible:
            continue
        route = next(tokens, "")
        assert len(route) == rows * cols - 1, "wrong path length"
        r, c = start
        seen = {start}
        for step in route:
            assert step in MOVES, "invalid path move"
            dr, dc = MOVES[step]
            r, c = r + dr, c + dc
            assert 0 <= r < rows and 0 <= c < cols and (r, c) not in seen, "repeated or invalid cell"
            seen.add((r, c))
        assert (r, c) == goal, "wrong finishing cell"
    assert next(tokens, None) is None, "extra path output"


def grid_path_construction(rng, case):
    cases = []
    for rows, cols in ((1, 8), (2, 6), (3, 4), (3, 5), (4, 4), (4, 5), (5, 3)):
        start, goal = rng.sample(range(rows * cols), 2)
        y1, x1 = divmod(start, cols)
        y2, x2 = divmod(goal, cols)
        cases.append((rows, cols, y1 + 1, x1 + 1, y2 + 1, x2 + 1))
    return lines(len(cases), *cases), partial(validate_grid_paths, cases)
