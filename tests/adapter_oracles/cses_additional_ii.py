# SPDX-License-Identifier: MIT
"""Small independent models and witness checks for CSES Additional Problems II."""

from collections import Counter, deque
from functools import lru_cache
from itertools import combinations, combinations_with_replacement, product
from math import gcd

from .common import MOD, lines


def matches(actual, expected):
    expected = list(expected)
    assert actual == expected, f"expected {expected}, received {actual}"


@lru_cache(None)
def ball_period(rows, cols):
    row = col = 1
    dr = dc = 1
    history = [(row, col, 0)]
    while True:
        row, col = row + dr, col + dc
        turn = row in (1, rows) or col in (1, cols)
        if row in (1, rows):
            dr *= -1
        if col in (1, cols):
            dc *= -1
        history.append((row, col, history[-1][2] + turn))
        if (row, col, dr, dc) == (1, 1, 1, 1):
            return history


@lru_cache(None)
def knight_distances(radius):
    distance = {(0, 0): 0}
    pending = deque(distance)
    offsets = [(dx, dy) for dx in (-2, -1, 1, 2) for dy in (-2, -1, 1, 2) if abs(dx) + abs(dy) == 3]
    while pending:
        x, y = pending.popleft()
        for dx, dy in offsets:
            cell = x + dx, y + dy
            if 0 <= cell[0] <= radius and 0 <= cell[1] <= radius and cell not in distance:
                distance[cell] = distance[x, y] + 1
                pending.append(cell)
    return distance


def subset_sums(values, sizes):
    return [sum(choice) for count in sizes for choice in combinations(values, count)]


def stack_works(values, labels):
    stacks = [[], []]
    target = 1
    for value, stack in zip(values, labels):
        stacks[stack - 1].append(value)
        while any(items and items[-1] == target for items in stacks):
            next(items for items in stacks if items and items[-1] == target).pop()
            target += 1
    return target == len(values) + 1


def check_permutation(name, values, tokens):
    n = len(values)
    target = list(range(1, n + 1))
    if name == "two_stacks_sorting":
        if tokens == ["IMPOSSIBLE"]:
            assert not any(stack_works(values, choice) for choice in product((1, 2), repeat=n))
        else:
            labels = list(map(int, tokens))
            assert len(labels) == n and set(labels) <= {1, 2}
            assert stack_works(values, labels)
        return
    count, *rest = map(int, tokens)
    if name == "swap_round_sorting":
        optimum = 0 if values == target else 1 if all(values[value - 1] == i for i, value in enumerate(values, 1)) else 2
        assert count == optimum
        cursor = 0
        for _ in range(count):
            pairs = rest[cursor]
            cursor += 1
            assert 1 <= pairs <= n // 2
            used = set()
            for _ in range(pairs):
                a, b = rest[cursor:cursor + 2]
                cursor += 2
                assert 1 <= a <= n and 1 <= b <= n and a != b and not {a, b} & used
                used.update((a, b))
                values[a - 1], values[b - 1] = values[b - 1], values[a - 1]
        assert cursor == len(rest)
    else:
        assert 0 <= count <= n and len(rest) == 2 * count
        for a, b in zip(rest[::2], rest[1::2]):
            assert 1 <= a <= b <= n
            values[a - 1:b] = values[a - 1:b][::-1]
    assert values == target


def recolorings(grid):
    height, width = len(grid), len(grid[0])
    chosen = []

    def search(index):
        if index == height * width:
            return True
        row, col = divmod(index, width)
        forbidden = {grid[row][col]}
        if col:
            forbidden.add(chosen[-1])
        if row:
            forbidden.add(chosen[index - width])
        for char in "ABC":
            if char not in forbidden:
                chosen.append(char)
                if search(index + 1):
                    return True
                chosen.pop()
        return False

    return search(0)


def grid_optimum(rows, cols, weights):
    choices = [list(combinations(range(len(cols)), count)) for count in rows]
    best = None
    for assignment in product(*choices):
        counts = Counter(col for row in assignment for col in row)
        if all(counts[j] == value for j, value in enumerate(cols)):
            weight = sum(weights[i][j] for i, row in enumerate(assignment) for j in row)
            if best is None or weight > best:
                best = weight
    return best


@lru_cache(None)
def digit_distances(limit):
    distances = [0]
    for value in range(1, limit + 1):
        distances.append(1 + min(distances[value - digit] for digit in map(int, str(value)) if digit))
    return distances


def coin_distance(top, bottom):
    coins = [(r, c) for r, row in enumerate((top, bottom)) for c, count in enumerate(row) for _ in range(count)]
    targets = list(product(range(2), range(len(top))))
    best = {0: 0}
    for r, c in coins:
        next_best = {}
        for used, value in best.items():
            for i, (row, col) in enumerate(targets):
                if used >> i & 1:
                    continue
                mask = used | (1 << i)
                cost = value + abs(r - row) + abs(c - col)
                next_best[mask] = min(next_best.get(mask, cost), cost)
        best = next_best
    return min(best.values())


@lru_cache(None)
def pairing_costs(values):
    if len(values) < 2:
        return (0,)
    best = list(pairing_costs(values[1:]))
    best += [float("inf")] * (1 + len(values) // 2 - len(best))
    for i, value in enumerate(values[1:], 1):
        reduced = values[1:i] + values[i + 1:]
        for k, cost in enumerate(pairing_costs(reduced), 1):
            best[k] = min(best[k], cost + abs(values[0] - value))
    return tuple(best)


@lru_cache(None)
def division_cost(pieces):
    if len(pieces) == 1:
        return 0
    return min(pieces[i] + pieces[j] + division_cost(tuple(sorted(
        [v for k, v in enumerate(pieces) if k not in (i, j)] + [pieces[i] + pieces[j]])))
               for i, j in combinations(range(len(pieces)), 2))


@lru_cache(None)
def cut_spread(pieces, cuts):
    if cuts == 0:
        return pieces[-1] - pieces[0]
    return min(cut_spread(tuple(sorted(pieces[:i] + pieces[i + 1:] + (a, value - a))), cuts - 1)
               for i, value in enumerate(pieces) for a in range(1, value // 2 + 1))


def team_partitions(values, budget, teams=()):
    if not values:
        return sum(max(team) - min(team) for team in teams) <= budget
    first = (values[0],)
    return team_partitions(values[1:], budget, teams + (first,)) + sum(
        team_partitions(values[1:], budget, teams[:i] + (team + first,) + teams[i + 1:])
        for i, team in enumerate(teams))


@lru_cache(None)
def binary_minimum_lengths():
    # Generate all words by length. Count distinct subsequences ending in
    # each symbol by replacing that bucket with all current subsequences plus one.
    best = {}
    for length in range(12):
        for word in product(range(2), repeat=length):
            counts = [0, 0]
            for bit in word:
                counts[bit] = 1 + sum(counts)
            best.setdefault(sum(counts), length)
    return best


def validate(name, data, output):
    fields, tokens = data.split(), output.split()
    if name in ("bouncing_ball_steps", "bouncing_ball_cycle", "knight_moves_queries"):
        nums = list(map(int, fields[1:]))
        expected = []
        if name == "knight_moves_queries":
            # The distant official sample is checked against its published value.
            distant = {(42, 1337): 669}
            for x, y in zip(nums[::2], nums[1::2]):
                expected.append(distant[(x, y)] if (x, y) in distant else knight_distances(20)[x - 1, y - 1])
        elif name == "bouncing_ball_cycle":
            for rows, cols in zip(nums[::2], nums[1::2]):
                history = ball_period(rows, cols)
                expected.extend((len(history) - 1, len({entry[:2] for entry in history})))
        else:
            for rows, cols, steps in zip(nums[::3], nums[1::3], nums[2::3]):
                history = ball_period(rows, cols)
                periods, remainder = divmod(steps, len(history) - 1)
                row, col, turns = history[remainder]
                expected.extend((row, col, turns + periods * history[-1][2]))
        matches(list(map(int, tokens)), expected)
        return
    if name == "binary_subsequences":
        assert len(tokens) == 1 and set(tokens[0]) <= {"0", "1"}
        subsequences = {""}
        for bit in tokens[0]:
            subsequences |= {s + bit for s in subsequences}
        n = int(fields[0])
        assert len(subsequences) - 1 == n and len(tokens[0]) == binary_minimum_lengths()[n]
        return
    if name == "bit_substrings":
        text = fields[0]
        counts = Counter(text[i:j].count("1") for i in range(len(text)) for j in range(i + 1, len(text) + 1))
        matches(list(map(int, tokens)), (counts[k] for k in range(len(text) + 1)))
        return
    if name in ("grid_coloring_ii", "coin_grid", "maximum_building_ii"):
        header = 1 if name == "coin_grid" else 2
        grid = fields[header:]
        rows, cols = len(grid), len(grid[0])
        if name == "grid_coloring_ii":
            if tokens == ["IMPOSSIBLE"]:
                assert not recolorings(grid)
                return
            assert len(tokens) == rows and all(len(row) == cols for row in tokens)
            for i, j in product(range(rows), range(cols)):
                char = tokens[i][j]
                assert char in "ABC" and char != grid[i][j]
                assert not i or char != tokens[i - 1][j]
                assert not j or char != tokens[i][j - 1]
        elif name == "coin_grid":
            count, *rest = map(int, tokens)
            assert count >= 0 and len(rest) == 2 * count
            chosen = set(zip(rest[::2], rest[1::2]))
            assert len(chosen) == count and all(k in (1, 2) and 1 <= index <= rows for k, index in chosen)
            marks = [(r + 1, c + 1) for r, c in product(range(rows), range(cols)) if grid[r][c] == "o"]
            assert all((1, r) in chosen or (2, c) in chosen for r, c in marks)
            candidates = [(k, i) for k in (1, 2) for i in range(1, rows + 1)]
            for trial in combinations(candidates, count - 1) if count else ():
                assert any((1, r) not in trial and (2, c) not in trial for r, c in marks)
        else:
            expected = []
            for h, w in product(range(1, rows + 1), range(1, cols + 1)):
                expected.append(sum(all("*" not in grid[r][j:j + w] for r in range(i, i + h))
                                    for i, j in product(range(rows - h + 1), range(cols - w + 1))))
            matches(list(map(int, tokens)), expected)
        return
    n, *values = map(int, fields)
    if name in ("swap_round_sorting", "reversal_sorting", "two_stacks_sorting"):
        check_permutation(name, values, tokens)
        return
    if name in ("grid_puzzle_i", "grid_puzzle_ii"):
        rows, cols = values[:n], values[n:2 * n]
        weighted = name == "grid_puzzle_ii"
        weights = [values[2 * n + i * n:2 * n + (i + 1) * n] if weighted else [0] * n for i in range(n)]
        best = grid_optimum(rows, cols, weights)
        if tokens == ["-1"]:
            assert best is None
            return
        chosen = tokens[1:] if weighted else tokens
        assert len(chosen) == n and all(len(row) == n and set(row) <= {".", "X"} for row in chosen)
        matches([row.count("X") for row in chosen], rows)
        matches([sum(row[i] == "X" for row in chosen) for i in range(n)], cols)
        score = sum(weights[i][j] for i, j in product(range(n), repeat=2) if chosen[i][j] == "X")
        assert score == best and (not weighted or int(tokens[0]) == score)
        return
    if name == "school_excursion":
        _, *edges = values
        adjacent = [set() for _ in range(n)]
        for a, b in zip(edges[::2], edges[1::2]):
            adjacent[a - 1].add(b - 1)
            adjacent[b - 1].add(a - 1)
        unseen = set(range(n))
        sizes = {0}
        while unseen:
            stack = [unseen.pop()]
            count = 0
            while stack:
                count += 1
                added = adjacent[stack.pop()] & unseen
                unseen -= added
                stack.extend(added)
            sizes |= {size + count for size in sizes}
        matches(tokens, ["".join("1" if i in sizes else "0" for i in range(1, n + 1))])
        return
    if name == "replace_with_difference":
        if tokens == ["-1"]:
            assert sum(values) % 2 or sum(values) // 2 not in subset_sums(values, range(n + 1))
        else:
            operands = list(map(int, tokens))
            assert len(operands) == 2 * (n - 1)
            available = Counter(values)
            for a, b in zip(operands[::2], operands[1::2]):
                for value in (a, b):
                    assert available[value] > 0
                    available[value] -= 1
                available[abs(a - b)] += 1
            assert +available == Counter({0: 1})
        return
    if name == "same_sum_subsets":
        size, *items = map(int, tokens)
        left = items[:size]
        other, *right = items[size:]
        assert 0 < size == len(left) and 0 < other == len(right)
        assert sum(left) == sum(right) and not (Counter(left + right) - Counter(values))
        return
    actual = list(map(int, tokens))
    if name == "k_subset_sums_i":
        k, *items = values
        expected = sorted(subset_sums(items, range(n + 1)))[:k]
    elif name == "k_subset_sums_ii":
        m, k, *items = values
        expected = sorted(subset_sums(items, [m]))[:k]
    elif name == "increasing_array_ii":
        expected = [min(sum(abs(a - b) for a, b in zip(values, sorted_values))
                        for sorted_values in combinations_with_replacement(sorted(set(values)), n))]
    elif name == "food_division":
        balances = []
        for a, b in zip(values[:n], values[n:]):
            balances.append((balances[-1] if balances else 0) + a - b)
        expected = [min(sum(abs(b - start) for b in balances) for start in range(min(balances), max(balances) + 1))]
    elif name == "programmers_and_artists":
        programmers, artists, size = n, values[0], values[1]
        candidates = list(zip(values[2::2], values[3::2]))
        people = set(range(size))
        expected = [max(sum(candidates[i][0] for i in chosen) + sum(candidates[i][1] for i in others)
                        for chosen in combinations(people, programmers)
                        for others in combinations(people - set(chosen), artists))]
    elif name == "removing_digits_ii":
        expected = [digit_distances(25000)[n]]
    elif name == "coin_arrangement":
        expected = [coin_distance(values[:n], values[n:])]
    elif name == "book_shop_ii":
        budget, *items = values
        expected = [max(sum(c * v for c, v in zip(copies, items[n:2 * n]))
                        for copies in product(*(range(count + 1) for count in items[2 * n:]))
                        if sum(c * p for c, p in zip(copies, items[:n])) <= budget)]
    elif name == "gcd_subsets":
        counts = Counter(gcd(*group) for size in range(1, n + 1) for group in combinations(values, size))
        expected = [counts[i] % MOD for i in range(1, n + 1)]
    elif name == "minimum_cost_pairs":
        expected = pairing_costs(tuple(sorted(values)))[1:]
    elif name == "mex_grid_queries":
        grid = [[0] * values[0] for _ in range(n)]
        for i, j in product(range(n), range(values[0])):
            used = set(grid[i][:j]) | {grid[r][j] for r in range(i)}
            grid[i][j] = next(x for x in range(len(used) + 1) if x not in used)
        expected = [grid[-1][-1]]
    elif name == "stick_divisions":
        expected = [division_cost(tuple(sorted(values[1:])))]
    elif name == "stick_difference":
        expected = [cut_spread(tuple(sorted(values[1:])), k) for k in range(1, values[0] + 1)]
    elif name == "coding_company":
        expected = [team_partitions(values[1:], values[0]) % MOD]
    else:
        raise ValueError(f"unknown Additional Problems II adapter {name}")
    matches(actual, expected)


def generate(name, rng, case):
    n = rng.randint(2, 8)
    if name in ("bouncing_ball_steps", "bouncing_ball_cycle", "knight_moves_queries"):
        bound = 12 if name != "knight_moves_queries" else 16
        low = 2 if name != "knight_moves_queries" else 1
        queries = [tuple(rng.randint(low, bound) for _ in range(2)) for _ in range(n)]
        if name == "bouncing_ball_steps":
            queries = [(*size, rng.choice([0, 1, rng.randint(0, 500), 10**18])) for size in queries]
        return lines(n, *queries)
    if name in ("k_subset_sums_i", "k_subset_sums_ii"):
        items = rng.choices(range(-5, 6), k=n)
        if name == "k_subset_sums_i":
            return lines((n, rng.randint(1, 2**n)), items)
        m = rng.randrange(1, n)
        return lines((n, m, rng.randint(1, len(list(combinations(items, m))))), items)
    if name == "increasing_array_ii":
        return lines(n, rng.choices(range(1, 8), k=n))
    if name == "food_division":
        a = rng.choices(range(6), k=n)
        b = [0] * n
        for _ in range(sum(a)):
            b[rng.randrange(n)] += 1
        return lines(n, a, b)
    if name in ("swap_round_sorting", "reversal_sorting", "two_stacks_sorting"):
        return lines(n, rng.sample(range(1, n + 1), n))
    if name == "binary_subsequences":
        return lines(rng.choice(tuple(v for v in binary_minimum_lengths() if v)))
    if name == "school_excursion":
        edges = [edge for edge in combinations(range(1, n + 1), 2) if rng.random() < (case % 5) / 8]
        return lines((n, len(edges)), *edges)
    if name == "coin_grid":
        return lines(n, *("".join(rng.choices("..o", k=n)) for _ in range(n)))
    if name in ("grid_coloring_ii", "maximum_building_ii"):
        width = rng.randint(1, 6)
        alphabet = "ABC" if name == "grid_coloring_ii" else "...*"
        return lines((n, width), *("".join(rng.choices(alphabet, k=width)) for _ in range(n)))
    if name == "programmers_and_artists":
        p = rng.randrange(n)
        a = rng.randint(1 if p == 0 else 0, n - p)
        return lines((p, a, n), *(rng.choices(range(1, 10), k=2) for _ in range(n)))
    if name == "removing_digits_ii":
        return lines(rng.randint(1, 25000))
    if name == "coin_arrangement":
        n = rng.randint(1, 5)
        cells = [0] * (2 * n)
        for _ in cells:
            cells[rng.randrange(2 * n)] += 1
        return lines(n, cells[:n], cells[n:])
    if name == "replace_with_difference":
        return lines(n, rng.choices(range(1, 300), k=n))
    if name in ("grid_puzzle_i", "grid_puzzle_ii"):
        n = rng.randint(1, 4)
        board = [rng.choices((0, 1), k=n) for _ in range(n)]
        rows = [sum(row) for row in board]
        cols = [sum(col) for col in zip(*board)]
        if case % 3 == 0:
            rows = rng.choices(range(n + 1), k=n)
            if name == "grid_puzzle_ii":
                cols = [0] * n
                for _ in range(sum(rows)):
                    j = rng.choice([j for j in range(n) if cols[j] < n])
                    cols[j] += 1
        extra = [rng.choices(range(15), k=n) for _ in range(n)] if name == "grid_puzzle_ii" else []
        return lines(n, rows, cols, *extra)
    if name == "bit_substrings":
        return lines("".join(rng.choices("01", k=rng.randint(1, 28))))
    if name == "book_shop_ii":
        n = rng.randint(1, 5)
        return lines((n, rng.randint(1, 24)), rng.choices(range(1, 13), k=n),
                     rng.choices(range(1, 30), k=n), rng.choices(range(1, 5), k=n))
    if name == "gcd_subsets":
        return lines(n, rng.choices(range(1, n + 1), k=n))
    if name == "minimum_cost_pairs":
        return lines(n, rng.choices(range(1, 24), k=n))
    if name == "same_sum_subsets":
        n = rng.randint(3, 10)
        values = rng.sample(range(1, (2**n - 2) // n + 2), n) if n >= 5 else list(range(1, n + 1))
        if sum(values) > 2**n - 2:
            values = list(range(1, n + 1))
        rng.shuffle(values)
        return lines(n, values)
    if name == "mex_grid_queries":
        return lines(rng.choices(range(1, 17), k=2))
    if name == "stick_divisions":
        items = rng.choices(range(1, 15), k=rng.randint(1, 7))
        return lines((sum(items), len(items)), items)
    if name == "stick_difference":
        items = rng.choices(range(1, 11), k=rng.randint(1, 5))
        if max(items) == 1:
            items[0] = 2
        return lines((len(items), rng.randint(1, min(6, sum(items) - len(items)))), items)
    if name == "coding_company":
        return lines((n, rng.randrange(25)), rng.choices(range(15), k=n))
    raise ValueError(f"unknown Additional Problems II adapter {name}")


def oracle(name, rng, case):
    data = generate(name, rng, case)
    return data, lambda output: validate(name, data, output)
