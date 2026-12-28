# SPDX-License-Identifier: MIT
"""Direct models and witness validation for the CSES Introductory Problems."""

from collections import Counter, deque
from functools import lru_cache
from itertools import combinations, combinations_with_replacement, groupby, permutations as arrangements, product
from math import factorial

from .common import MOD, lines


def collatz_validator(n):
    def check(output):
        trajectory = list(map(int, output.split()))
        assert trajectory and trajectory[0] == n and trajectory[-1] == 1, "incorrect endpoints"
        for value, after in zip(trajectory, trajectory[1:]):
            assert value > 1, "trajectory continued beyond 1"
            if value & 1:
                assert after - value == 2 * value + 1, "incorrect odd step"
            else:
                assert 2 * after == value, "incorrect even step"
    return check


def weird_algorithm(rng, case):
    n = rng.choice([1, 27, rng.randint(1, 10 ** 6)])
    return lines(n), collatz_validator(n)


def missing_number(rng, case):
    n = rng.randint(2, 70)
    missing = rng.randint(1, n)
    present = list(range(1, missing)) + list(range(missing + 1, n + 1))
    rng.shuffle(present)
    return lines(n, present), list(set(range(1, n + 1)).difference(present))


def repetitions(rng, case):
    text = "".join(rng.choices("ACGT", k=rng.randint(1, 80)))
    return lines(text), [max(len(list(run)) for _, run in groupby(text))]


def increasing_array(rng, case):
    values = [rng.randint(1, 8) for _ in range(rng.randint(1, 8))]
    costs = (sum(a - b for a, b in zip(candidate, values))
             for candidate in combinations_with_replacement(range(1, 9), len(values))
             if all(a >= b for a, b in zip(candidate, values)))
    return lines(len(values), values), [min(costs)]


def permutation_validator(n, possible):
    def check(output):
        if not possible:
            assert output.split() == ["NO", "SOLUTION"], "expected infeasible permutation"
            return
        order = list(map(int, output.split()))
        assert sorted(order) == list(range(1, n + 1)), "not a permutation"
        assert all(abs(a - b) > 1 for a, b in zip(order, order[1:])), "consecutive adjacent integers"
    return check


def permutations(rng, case):
    n = rng.randint(1, 8)
    possible = any(all(abs(a - b) > 1 for a, b in zip(order, order[1:]))
                   for order in arrangements(range(1, n + 1)))
    return lines(n), permutation_validator(n, possible)


def number_spiral(rng, case):
    maximum = rng.randint(3, 25)
    coordinates = [(rng.randrange(maximum), rng.randrange(maximum)) for _ in range(12)]
    spiral = {(0, 0): 1}
    for layer in range(1, maximum):
        if layer % 2 == 1:
            walk = [(row, layer) for row in range(layer + 1)]
            walk += [(layer, col) for col in reversed(range(layer))]
        else:
            walk = [(layer, col) for col in range(layer + 1)]
            walk += [(row, layer) for row in reversed(range(layer))]
        for cell in walk:
            spiral[cell] = len(spiral) + 1
    return lines(len(coordinates), *((a + 1, b + 1) for a, b in coordinates)), [spiral[p] for p in coordinates]


def two_knights(rng, case):
    n = rng.randint(1, 9)
    answers = [sum((a - c) ** 2 + (b - d) ** 2 != 5 for (a, b), (c, d)
                   in combinations(product(range(side), repeat=2), 2))
               for side in range(1, n + 1)]
    return lines(n), answers


def two_sets_validator(n, possible):
    def check(output):
        fields = output.split()
        if not possible:
            assert fields == ["NO"], "expected impossible partition"
            return
        assert fields and fields[0] == "YES", "expected equal partition"
        entries = list(map(int, fields[1:]))
        size_a = entries[0]
        first = entries[1:size_a + 1]
        size_b = entries[size_a + 1]
        second = entries[size_a + 2:]
        assert len(first) == size_a and len(second) == size_b, "wrong set sizes"
        assert sorted(first + second) == list(range(1, n + 1)), "sets do not partition 1..n"
        assert sum(first) == sum(second), "unbalanced sets"
    return check


def two_sets(rng, case):
    n = rng.randint(1, 14)
    total = sum(range(1, n + 1))
    possible = any(sum(group) * 2 == total for size in range(1, n + 1)
                   for group in combinations(range(1, n + 1), size))
    return lines(n), two_sets_validator(n, possible)


def bit_strings(rng, case):
    n = rng.randint(1, 14)
    return lines(n), [sum(1 for _ in product((0, 1), repeat=n)) % MOD]


def trailing_zeros(rng, case):
    n = rng.randint(1, 140)
    text = str(factorial(n))
    return lines(n), [len(text) - len(text.rstrip("0"))]


@lru_cache(maxsize=None)
def can_empty(a, b):
    if a < 0 or b < 0:
        return False
    if a == b == 0:
        return True
    return can_empty(a - 1, b - 2) or can_empty(a - 2, b - 1)


def coin_piles(rng, case):
    queries = [(rng.randint(0, 60), rng.randint(0, 60)) for _ in range(15)] + [(0, 0)]
    return lines(len(queries), *queries), ["YES" if can_empty(a, b) else "NO" for a, b in queries]


def palindrome_validator(text, possible):
    def check(output):
        if not possible:
            assert output.split() == ["NO", "SOLUTION"], "expected impossible palindrome"
            return
        candidate = output.strip()
        assert candidate == candidate[::-1], "output is not a palindrome"
        assert Counter(candidate) == Counter(text), "letter multiplicities changed"
    return check


def palindrome_reorder(rng, case):
    text = "".join(rng.choices("ABCD", k=rng.randint(1, 8)))
    possible = any(order == order[::-1] for order in arrangements(text))
    return lines(text), palindrome_validator(text, possible)


def gray_code_validator(n):
    def check(output):
        words = output.split()
        assert len(words) == len(set(words)) == 1 << n, "missing or repeated code words"
        assert all(len(word) == n and set(word) <= {"0", "1"} for word in words), "incorrect width or alphabet"
        assert all(sum(a != b for a, b in zip(x, y)) == 1 for x, y in zip(words, words[1:])), "incorrect distance"
    return check


def gray_code(rng, case):
    n = rng.randint(1, 8)
    return lines(n), gray_code_validator(n)


@lru_cache(maxsize=None)
def hanoi_minimum_by_bfs(n):
    start = (0,) * n
    goal = (2,) * n
    queue = deque([(start, 0)])
    seen = {start}
    while queue:
        positions, moves = queue.popleft()
        if positions == goal:
            return moves
        top = [n] * 3
        for disk, peg in enumerate(positions):
            top[peg] = min(top[peg], disk)
        for source, disk in enumerate(top):
            if disk == n:
                continue
            for target, other in enumerate(top):
                if disk >= other:
                    continue
                next_state = (*positions[:disk], target, *positions[disk + 1:])
                if next_state not in seen:
                    seen.add(next_state)
                    queue.append((next_state, moves + 1))


def hanoi_validator(n, optimum):
    def check(output):
        tokens = list(map(int, output.split()))
        assert tokens and tokens[0] == optimum, "wrong optimal move count"
        assert len(tokens) == 1 + 2 * optimum, "incorrect number of moves printed"
        pegs = [list(range(n, 0, -1)), [], []]
        for source, target in zip(tokens[1::2], tokens[2::2]):
            assert 1 <= source <= 3 and 1 <= target <= 3 and source != target, "invalid peg labels"
            before, after = pegs[source - 1], pegs[target - 1]
            assert before and (not after or before[-1] < after[-1]), "illegal disk move"
            after.append(before.pop())
        assert len(pegs[2]) == n, "disks did not reach peg 3"
    return check


def tower_of_hanoi(rng, case):
    n = rng.randint(1, 7)
    return lines(n), hanoi_validator(n, hanoi_minimum_by_bfs(n))


def creating_strings(rng, case):
    text = "".join(rng.choices("abcde", k=rng.randint(1, 7)))
    words = sorted({"".join(order) for order in arrangements(text)})
    return lines(text), [len(words), *words]


def apple_division(rng, case):
    values = [rng.randint(1, 10 ** 9) for _ in range(rng.randint(1, 11))]
    total = sum(values)
    best = min(abs(total - 2 * sum(chosen)) for size in range(len(values) + 1)
               for chosen in combinations(values, size))
    return lines(len(values), values), [best]


@lru_cache(maxsize=1)
def unobstructed_queens():
    return [cols for cols in arrangements(range(8))
            if len({r - col for r, col in enumerate(cols)}) == 8
            and len({r + col for r, col in enumerate(cols)}) == 8]


def queens_answers(board):
    return sum(all(board[r][col] != "*" for r, col in enumerate(cols)) for cols in unobstructed_queens())


def chessboard_and_queens(rng, case):
    board = ["".join(rng.choices("....*", k=8)) for _ in range(8)]
    return lines(*board), [queens_answers(board)]


@lru_cache(maxsize=None)
def possible_raab_scores(n):
    scores = set()
    for second in arrangements(range(1, n + 1)):
        scores.add((sum(a > b for a, b in enumerate(second, 1)), sum(a < b for a, b in enumerate(second, 1))))
    return scores


def raab_validator(cases, feasibility):
    def check(output):
        tokens = iter(output.split())
        for (n, wanted_a, wanted_b), possible in zip(cases, feasibility):
            flag = next(tokens, None)
            if not possible:
                assert flag == "NO", "expected infeasible card game"
                continue
            assert flag == "YES", "expected feasible card game"
            first = [int(next(tokens, "")) for _ in range(n)]
            second = [int(next(tokens, "")) for _ in range(n)]
            labels = list(range(1, n + 1))
            assert sorted(first) == sorted(second) == labels, "invalid permutation of cards"
            assert sum(a > b for a, b in zip(first, second)) == wanted_a, "wrong first score"
            assert sum(a < b for a, b in zip(first, second)) == wanted_b, "wrong second score"
        assert next(tokens, None) is None, "extra output"
    return check


def raab_game_i(rng, case):
    queries = []
    for _ in range(10):
        n = rng.randint(1, 7)
        queries.append((n, rng.randint(0, n), rng.randint(0, n)))
    feasible = [(a, b) in possible_raab_scores(n) for n, a, b in queries]
    return lines(len(queries), *queries), raab_validator(queries, feasible)


def mex_grid_construction(rng, case):
    n = rng.randint(1, 22)
    grid = [[0] * n for _ in range(n)]
    for r in range(n):
        for c in range(n):
            used = set(grid[r][:c]) | {grid[i][c] for i in range(r)}
            grid[r][c] = next(i for i in range(2 * n) if i not in used)
    return lines(n), [cell for row in grid for cell in row]


@lru_cache(maxsize=None)
def knight_grid_model(n):
    frontier = {(0, 0)}
    cells = list(product(range(n), repeat=2))
    levels = {(0, 0): 0}
    depth = 0
    while frontier:
        depth += 1
        frontier = {(r, c) for r, c in cells if (r, c) not in levels
                    and any((r - x) ** 2 + (c - y) ** 2 == 5 for x, y in frontier)}
        levels.update(dict.fromkeys(frontier, depth))
    return [levels[cell] for cell in cells]


def knight_moves_grid(rng, case):
    n = rng.randint(4, 10)
    return lines(n), knight_grid_model(n)


def coloring_validator(grid):
    def check(output):
        result = output.split()
        assert len(result) == len(grid), "missing rows"
        for r, row in enumerate(result):
            assert len(row) == len(grid[r]), "incorrect width"
            for c, value in enumerate(row):
                assert value in "ABCD" and value != grid[r][c], "invalid replacement"
                assert c == 0 or value != row[c - 1], "equal horizontal neighbors"
                assert r == 0 or value != result[r - 1][c], "equal vertical neighbors"
    return check


def grid_coloring_i(rng, case):
    n, m = rng.randint(1, 14), rng.randint(1, 14)
    grid = ["".join(rng.choices("ABCD", k=m)) for _ in range(n)]
    return lines((n, m), *grid), coloring_validator(grid)


DIGIT_PREFIX = "".join(str(i) for i in range(1, 1800))


def digit_queries(rng, case):
    queries = [1, 9, 10, 11, 189, 190, 191, 2889, 2890]
    queries += [rng.randint(1, len(DIGIT_PREFIX)) for _ in range(14)]
    return lines(len(queries), *queries), [DIGIT_PREFIX[k - 1] for k in queries]


def string_reorder(rng, case):
    text = "".join(rng.choices("ABCD", k=rng.randint(1, 8)))
    best = min(("".join(order) for order in arrangements(text)
                if all(a != b for a, b in zip(order, order[1:]))), default="-1")
    return lines(text), [best]


SNAKE_PATH = "D" * 5 + "R" + ("U" * 5 + "R" + "D" * 5 + "R") * 2 + "U" * 5 + "R" + "D" * 6 + "L" * 6


def grid_path_model(pattern):
    moves = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}
    allowed = [list(moves.values()) if symbol == "?" else [moves[symbol]] for symbol in pattern]

    def visit(r, c, position, visited):
        if (r, c) == (6, 0):
            return int(position == len(pattern))
        if position == len(pattern):
            return 0
        total = 0
        for dr, dc in allowed[position]:
            nr, nc = r + dr, c + dc
            if 0 <= nr < 7 and 0 <= nc < 7:
                bit = 1 << (nr * 7 + nc)
                if not visited & bit:
                    total += visit(nr, nc, position + 1, visited | bit)
        return total

    return visit(0, 0, 0, 1)


def grid_path_description(rng, case):
    pattern = list(SNAKE_PATH)
    for i in rng.sample(range(len(pattern)), rng.randint(1, 17)):
        pattern[i] = "?"
    if case % 4 == 0:
        i = rng.randrange(len(pattern))
        pattern[i] = rng.choice("UDLR")
    text = "".join(pattern)
    return lines(text), [grid_path_model(text)]
