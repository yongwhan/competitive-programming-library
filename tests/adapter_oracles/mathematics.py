# SPDX-License-Identifier: MIT
"""Direct models for the CSES Mathematics submission formats."""

from collections import Counter, deque
from fractions import Fraction
from functools import lru_cache
from itertools import combinations, permutations, product
from math import comb, gcd, isqrt, prod

from .common import MOD, lines


def josephus_queries(rng, case):
    queries = [(n, rng.randint(1, n)) for n in range(1, rng.randint(6, 40))]
    answers = []
    for n, k in queries:
        circle = deque(range(1, n + 1))
        for _ in range(k):
            circle.rotate(-1)
            value = circle.popleft()
        answers.append(value)
    return lines(len(queries), *queries), answers


def exponentiation(rng, case):
    rows = [(0, 0), (0, 1)] + [(rng.randrange(MOD - 7), rng.randrange(30)) for _ in range(8)]
    return lines(len(rows), *rows), [a ** b % MOD for a, b in rows]


def exponentiation_ii(rng, case):
    rows = list(product(range(2), repeat=3))
    rows += [(rng.randrange(MOD - 7), rng.randrange(10), rng.randrange(6)) for _ in range(5)]
    return lines(len(rows), *rows), [pow(a, b ** c, MOD) for a, b, c in rows]


def common_divisors(rng, case):
    values = [rng.randint(1, 150) for _ in range(rng.randint(2, 30))]
    return lines(len(values), values), [max(gcd(a, b) for a, b in combinations(values, 2))]


def sum_of_divisors(rng, case):
    n = rng.randint(1, 400)
    total = 0
    for i in range(1, n + 1):
        for d in range(1, isqrt(i) + 1):
            if i % d == 0:
                total += d + (i // d if d * d != i else 0)
    return lines(n), [total % MOD]


def divisor_analysis(rng, case):
    primes = rng.sample([2, 3, 5, 7, 11, 13, 17], rng.randint(1, 4))
    powers = [rng.randint(1, 6) for _ in primes]
    divisors = [prod(terms) for terms in product(*[[p ** i for i in range(e + 1)]
                                                  for p, e in zip(primes, powers)])]
    return lines(len(primes), *zip(primes, powers)), [len(divisors) % MOD, sum(divisors) % MOD,
                                                       prod(divisors) % MOD]


def prime_multiples(rng, case):
    primes = rng.sample([2, 3, 5, 7, 11, 13, 17, 19], rng.randint(1, 8))
    n = rng.randint(max(primes), 800)
    count = sum(any(i % p == 0 for p in primes) for i in range(1, n + 1))
    return lines((n, len(primes)), primes), [count]


def counting_coprime_pairs(rng, case):
    values = [rng.randint(1, 200) for _ in range(rng.randint(1, 30))]
    return lines(len(values), values), [sum(gcd(a, b) == 1 for a, b in combinations(values, 2))]


def next_prime(rng, case):
    values = [1, 2, 3, 4, 5] + [rng.randint(1, 18000) for _ in range(8)]
    answers = []
    for n in values:
        n += 1
        while any(n % d == 0 for d in range(2, isqrt(n) + 1)):
            n += 1
        answers.append(n)
    return lines(len(values), *values), answers


def binomial_coefficients(rng, case):
    values = [(0, 0), (1, 1)]
    for _ in range(18):
        n = rng.randint(0, 500)
        values.append((n, rng.randint(0, n)))
    return lines(len(values), *values), [comb(n, k) % MOD for n, k in values]


def creating_strings_ii(rng, case):
    text = "".join(rng.choices("abcz", k=rng.randint(1, 8)))
    return lines(text), [len(set(permutations(text)))]


def distributing_apples(rng, case):
    n, m = rng.randint(1, 8), rng.randint(1, 14)
    ways = [1] + [0] * m
    for _ in range(n):
        ways = [sum(ways[:i + 1]) for i in range(m + 1)]
    return lines((n, m)), [ways[m]]


def christmas_party(rng, case):
    n = rng.randint(1, 8)
    count = sum(all(i != x for i, x in enumerate(perm)) for perm in permutations(range(n)))
    return lines(n), [count]


@lru_cache(maxsize=None)
def lex_permutations(n):
    return list(permutations(range(1, n + 1)))


def permutation_order(rng, case):
    queries, answers = [], []
    for _ in range(6):
        n = rng.randint(1, 7)
        order = lex_permutations(n)
        rank = rng.randrange(len(order))
        perm = order[rank]
        queries.extend(((1, n, rank + 1), (2, n, *perm)))
        answers.extend((*perm, rank + 1))
    return lines(len(queries), *queries), answers


def permutation_rounds(rng, case):
    n = rng.randint(1, 23)
    permutation = rng.sample(range(n), n)
    array = list(range(n))
    rounds = 0
    while True:
        next_array = array.copy()
        for source, target in enumerate(permutation):
            next_array[target] = array[source]
        rounds += 1
        if next_array == list(range(n)):
            break
        array = next_array
    return lines(n, [x + 1 for x in permutation]), [rounds]


def bracket_valid(text):
    balance = 0
    for char in text:
        balance += 1 if char == "(" else -1
        if balance < 0:
            return False
    return balance == 0


def bracket_sequences_i(rng, case):
    n = rng.randint(1, 14)
    return lines(n), [sum(bracket_valid(text) for text in product("()", repeat=n))]


def bracket_sequences_ii(rng, case):
    n = rng.randint(1, 14)
    prefix = "".join(rng.choices("()", k=rng.randint(1, n)))
    return lines(n, prefix), [sum(bracket_valid((*prefix, *tail))
                                 for tail in product("()", repeat=n - len(prefix)))]


def counting_necklaces(rng, case):
    n, colors = rng.randint(1, 8), rng.randint(1, 3)
    representatives = {min(p[i:] + p[:i] for i in range(n))
                       for p in product(range(colors), repeat=n)}
    return lines((n, colors)), [len(representatives)]


def counting_grids(rng, case):
    n = rng.randint(1, 4)
    seen = set()
    count = 0
    for grid in range(1 << (n * n)):
        if grid in seen:
            continue
        count += 1
        for _ in range(4):
            seen.add(grid)
            grid = sum(((grid >> (i * n + j)) & 1) << (j * n + n - i - 1)
                       for i in range(n) for j in range(n))
    return lines(n), [count]


def fibonacci_numbers(rng, case):
    n = rng.randint(0, 700)
    a, b = 0, 1
    for _ in range(n):
        a, b = b, a + b
    return lines(n), [a % MOD]


def throwing_dice(rng, case):
    n = rng.randint(1, 400)
    ways = [1]
    for i in range(1, n + 1):
        ways.append(sum(ways[max(0, i - 6):i]))
    return lines(n), [ways[n] % MOD]


def graph_paths_ii(rng, case):
    n, k = rng.randint(2, 7), rng.randint(1, 13)
    possible = [(a, b) for a in range(n) for b in range(n) if a != b]
    edges = [(a, b, rng.randint(1, 10 ** 9)) for a, b in
             rng.sample(possible, rng.randint(1, len(possible)))]
    costs = {0: 0}
    for _ in range(k):
        next_cost = {}
        for a, b, w in edges:
            if a in costs:
                cost = costs[a] + w
                next_cost[b] = min(next_cost.get(b, cost), cost)
        costs = next_cost
    return lines((n, len(edges), k), *((a + 1, b + 1, w) for a, b, w in edges)), [costs.get(n - 1, -1)]


def equation_validator(rows, m, consistent):
    def check(output):
        solution = list(map(int, output.split()))
        if not consistent:
            assert solution == [-1], "expected an inconsistent system"
            return
        assert len(solution) == m and all(0 <= x < MOD for x in solution), "invalid residues"
        for row in rows:
            assert sum(a * x for a, x in zip(row, solution)) % MOD == row[-1], "equation unsatisfied"
    return check


def system_of_linear_equations(rng, case):
    n, m = rng.randint(1, 7), rng.randint(1, 7)
    witness = [rng.randrange(MOD) for _ in range(m)]
    coefficients = [rng.choices(range(10), k=m) for _ in range(n)]
    if case % 3 == 0:
        coefficients = [[0] * m] + coefficients[:-1]
    rows = [row + [sum(a * x for a, x in zip(row, witness)) % MOD] for row in coefficients]
    consistent = case % 3 != 0
    if not consistent:
        rows.append(rows[-1][:-1] + [(rows[-1][-1] + 1) % MOD])
    return lines((len(rows), m), *rows), equation_validator(rows, m, consistent)


def squares_validator(values):
    def check(output):
        integers = list(map(int, output.split()))
        assert len(integers) == 4 * len(values), "need four roots per input"
        for i, n in enumerate(values):
            roots = integers[4 * i:4 * i + 4]
            assert min(roots) >= 0 and sum(x * x for x in roots) == n, f"bad decomposition of {n}"
    return check


def sum_of_four_squares(rng, case):
    values = [0, 7, 16, 28, 10 ** 7]
    values += [rng.randint(0, 10 ** 7) for _ in range(16)]
    return lines(len(values), *values), squares_validator(values)


def triangle_number_sums(rng, case):
    values = [rng.randint(1, 1600) for _ in range(16)]
    bound = max(values)
    triangles = [i * (i + 1) // 2 for i in range(1, isqrt(2 * bound) + 1)]
    best = [0] + [bound] * bound
    for i in range(1, bound + 1):
        best[i] = 1 + min(best[i - x] for x in triangles if x <= i)
    return lines(len(values), *values), [best[x] for x in values]


def rounded_six(value):
    scaled = round(value * 1_000_000)
    return f"{scaled // 1_000_000}.{scaled % 1_000_000:06d}"


def dice_probability(rng, case):
    n = rng.randint(1, 5)
    a = rng.randint(1, 6 * n)
    b = rng.randint(a, 6 * n)
    favorable = sum(a <= sum(roll) <= b for roll in product(range(1, 7), repeat=n))
    return lines((n, a, b)), [rounded_six(Fraction(favorable, 6 ** n))]


@lru_cache(maxsize=None)
def exact_empty_squares(steps):
    # Scale every step by 12, the LCM of the possible vertex degrees.
    board = [(x, y) for x in range(8) for y in range(8)]
    adjacency = {}
    for x, y in board:
        adjacency[x, y] = [(a, b) for a, b in [(x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)]
                           if 0 <= a < 8 and 0 <= b < 8]
    weights = {cell: {cell: 1} for cell in board}
    for _ in range(steps):
        next_weights = {}
        for cell, neighbors in adjacency.items():
            moves = Counter()
            for neighbor in neighbors:
                for target, count in weights[neighbor].items():
                    moves[target] += count * (12 // len(neighbors))
            next_weights[cell] = moves
        weights = next_weights
    paths = 12 ** steps
    return Fraction(sum(prod(paths - weights[start].get(end, 0) for start in board) for end in board),
                    paths ** len(board))


def moving_robots(rng, case):
    k = rng.randint(1, 14)
    return lines(k), [rounded_six(exact_empty_squares(k))]


def candy_lottery(rng, case):
    n, k = rng.randint(1, 5), rng.randint(1, 7)
    total = sum(max(draw) for draw in product(range(1, k + 1), repeat=n))
    return lines((n, k)), [rounded_six(Fraction(total, k ** n))]


def inversion_probability(rng, case):
    limits = [rng.randint(1, 15) for _ in range(rng.randint(1, 12))]
    if case % 4 == 0:
        limits = [2, 64] if case % 8 == 0 else [3, 64, 48]
    value = Fraction()
    for a, b in combinations(limits, 2):
        inverse = sum(x > y for x, y in product(range(1, a + 1), range(1, b + 1)))
        value += Fraction(inverse, a * b)
    return lines(len(limits), limits), [rounded_six(value)]


def stick_game(rng, case):
    n = rng.randint(1, 45)
    moves = rng.sample(range(1, n + 1), rng.randint(1, n))

    @lru_cache(maxsize=None)
    def wins(sticks):
        return any(not wins(sticks - x) for x in moves if x <= sticks)

    return lines((n, len(moves)), moves), ["".join("W" if wins(i) else "L" for i in range(1, n + 1))]


@lru_cache(maxsize=None)
def nim_outcome(piles, bound):
    for i, pile in enumerate(piles):
        for take in range(1, min(pile, bound) + 1):
            after = tuple(sorted(piles[:i] + (pile - take,) + piles[i + 1:]))
            if not nim_outcome(after, bound):
                return True
    return False


@lru_cache(maxsize=None)
def stair_outcome(stairs):
    for i in range(1, len(stairs)):
        for take in range(1, stairs[i] + 1):
            after = (*stairs[:i - 1], stairs[i - 1] + take, stairs[i] - take, *stairs[i + 1:])
            if not stair_outcome(after):
                return True
    return False


@lru_cache(maxsize=None)
def subset_decrement_outcome(piles):
    nonempty = [i for i, pile in enumerate(piles) if pile]
    for size in range(1, len(nonempty) + 1):
        for selection in combinations(nonempty, size):
            after = tuple(sorted(pile - (i in selection) for i, pile in enumerate(piles)))
            if not subset_decrement_outcome(after):
                return True
    return False


def heap_games(rng, game):
    low = 0 if game is stair_outcome else 1
    cases = [tuple(rng.randint(low, 6) for _ in range(rng.randint(1, 4))) for _ in range(6)]
    return lines(len(cases), *(row for state in cases for row in (len(state), state))), [
        "first" if game(state) else "second" for state in cases
    ]


def nim_game_i(rng, case):
    return heap_games(rng, lambda state: nim_outcome(tuple(sorted(state)), 6))


def nim_game_ii(rng, case):
    return heap_games(rng, lambda state: nim_outcome(tuple(sorted(state)), 3))


def stair_game(rng, case):
    return heap_games(rng, stair_outcome)


def another_game(rng, case):
    return heap_games(rng, lambda state: subset_decrement_outcome(tuple(sorted(state))))


@lru_cache(maxsize=None)
def split_outcome(piles):
    for i, n in enumerate(piles):
        for a in range(1, (n + 1) // 2):
            after = tuple(sorted((*piles[:i], a, n - a, *piles[i + 1:])))
            if not split_outcome(after):
                return True
    return False


@lru_cache(maxsize=1)
def split_losing_middle():
    # Split positions reduce to the xor of their components. Compute all mex
    # values beyond the adapter cutoff to check its contest-bound transition.
    grundy = [0]
    for n in range(1, 3_201):
        options = {grundy[a] ^ grundy[n - a] for a in range(1, (n + 1) // 2)}
        grundy.append(next(g for g in range(len(options) + 1) if g not in options))
    return {n for n, g in enumerate(grundy) if g == 0}


def grundys_game(rng, case):
    small = [rng.randint(1, 22) for _ in range(8)]
    middle = [rng.randint(23, 3200) for _ in range(8)] + [1221, 1222, 1223]
    answers = [split_outcome((n,)) for n in small]
    answers += [n not in split_losing_middle() for n in middle]
    return lines(len(small) + len(middle), *small, *middle), ["first" if value else "second" for value in answers]
