# SPDX-License-Identifier: MIT
"""Independent small models and witness checks for CSES Advanced Techniques."""

from itertools import combinations, permutations, product

from .common import MOD, lines


def meet_in_the_middle(rng, case):
    weights = [rng.randint(1, 20) for _ in range(rng.randint(1, 15))]
    target = rng.randint(1, sum(weights) + 10)
    count = sum(sum(group) == target for size in range(len(weights) + 1)
                for group in combinations(weights, size))
    return lines((len(weights), target), weights), [count]


def hamming_distance(rng, case):
    n, width = rng.randint(2, 30), rng.randint(1, 30)
    words = ["".join(rng.choices("01", k=width)) for _ in range(n)]
    minimum = min(sum(a != b for a, b in zip(first, second)) for first, second in combinations(words, 2))
    return lines((n, width), *words), [minimum]


def rectangle_corners(rows, cols):
    for (r, s), (c, d) in product(combinations(range(rows), 2), combinations(range(cols), 2)):
        yield (r, c), (r, d), (s, c), (s, d)


def corner_subgrid_check(rng, case):
    n, k = rng.randint(1, 9), rng.randint(1, 8)
    letters = "ABCDEFGH"[:k]
    grid = ["".join(rng.choices(letters, k=n)) for _ in range(n)]
    found = set()
    for corners in rectangle_corners(n, n):
        colors = {grid[r][c] for r, c in corners}
        if len(colors) == 1:
            found.update(colors)
    return lines((n, k), *grid), ["YES" if letter in found else "NO" for letter in letters]


def corner_subgrid_count(rng, case):
    n = rng.randint(1, 9)
    grid = ["".join(rng.choices("01", k=n)) for _ in range(n)]
    count = sum(all(grid[r][c] == "1" for r, c in corners) for corners in rectangle_corners(n, n))
    return lines(n, *grid), [count]


def reached(n, edges, start):
    neighbors = [[] for _ in range(n)]
    for a, b in edges:
        neighbors[a].append(b)
    visited = {start}
    queue = [start]
    for a in queue:
        for b in neighbors[a]:
            if b not in visited:
                visited.add(b)
                queue.append(b)
    return visited


def reachable_nodes(rng, case):
    n = rng.randint(2, 19)
    order = rng.sample(range(n), n)
    possible = list(combinations(order, 2))
    edges = rng.sample(possible, rng.randint(1, len(possible)))
    return lines((n, len(edges)), *((a + 1, b + 1) for a, b in edges)), [
        len(reached(n, edges, start)) for start in range(n)
    ]


def reachability_queries(rng, case):
    n = rng.randint(2, 16)
    possible = [(a, b) for a in range(n) for b in range(n) if a != b]
    edges = rng.sample(possible, rng.randint(1, min(len(possible), 3 * n)))
    queries = [(rng.randrange(n), rng.randrange(n)) for _ in range(23)]
    return lines((n, len(edges), len(queries)), *((a + 1, b + 1) for a, b in edges + queries)), [
        "YES" if b in reached(n, edges, a) else "NO" for a, b in queries
    ]


def random_interval(rng, n):
    a, b = sorted([rng.randrange(n), rng.randrange(n)])
    return a, b + 1


def substring_reversals(rng, case):
    n = rng.randint(1, 30)
    text = "".join(rng.choices("abcz", k=n))
    operations = [random_interval(rng, n) for _ in range(rng.randint(1, 24))]
    result = text
    for l, r in operations:
        result = result[:l] + result[l:r][::-1] + result[r:]
    return lines((n, len(operations)), text, *((l + 1, r) for l, r in operations)), [result]


def reversals_and_sums(rng, case):
    n = rng.randint(1, 30)
    values = [rng.choice([0, 10**9, rng.randint(0, 10)]) for _ in range(n)]
    result = values.copy()
    queries, answers = [], []
    for i in range(24):
        kind = 2 if i == 0 else rng.randint(1, 2)
        l, r = random_interval(rng, n)
        queries.append((kind, l + 1, r))
        if kind == 1:
            result[l:r] = reversed(result[l:r])
        else:
            answers.append(sum(result[l:r]))
    return lines((n, len(queries)), values, *queries), answers


def connected_edges(rng, n):
    required = {tuple(sorted((i, rng.randrange(i)))) for i in range(1, n)}
    edges = list(required)
    edges += [edge for edge in combinations(range(n), 2) if edge not in required and rng.random() < 0.3]
    rng.shuffle(edges)
    return edges


def undirected_reached(n, edges, start):
    return reached(n, edges + [(b, a) for a, b in edges], start)


def bridges_validator(n, edges):
    bridges = {(a + 1, b + 1) for i, (a, b) in enumerate(edges)
               if len(undirected_reached(n, edges[:i] + edges[i + 1:], 0)) < n}

    def check(output):
        tokens = list(map(int, output.split()))
        assert tokens and tokens[0] == len(bridges), "wrong bridge count"
        assert len(tokens) == 1 + 2 * len(bridges), "wrong output length"
        actual = {tuple(sorted(pair)) for pair in zip(tokens[1::2], tokens[2::2])}
        assert actual == bridges, "invalid bridge set"

    return check


def articulation_validator(n, edges):
    necessary = set()
    for removed in range(n):
        remaining = [(a, b) for a, b in edges if a != removed and b != removed]
        start = 1 if removed == 0 else 0
        if len(undirected_reached(n, remaining, start)) < n - 1:
            necessary.add(removed + 1)

    def check(output):
        tokens = list(map(int, output.split()))
        assert tokens and tokens[0] == len(necessary), "wrong articulation count"
        assert len(tokens) == len(necessary) + 1 and set(tokens[1:]) == necessary, "invalid articulation set"

    return check


def necessary_roads(rng, case):
    n = rng.randint(2, 12)
    edges = connected_edges(rng, n)
    return lines((n, len(edges)), *((a + 1, b + 1) for a, b in edges)), bridges_validator(n, edges)


def necessary_cities(rng, case):
    n = rng.randint(2, 12)
    edges = connected_edges(rng, n)
    return lines((n, len(edges)), *((a + 1, b + 1) for a, b in edges)), articulation_validator(n, edges)


def eulerian_subgraphs(rng, case):
    n = rng.randint(1, 9)
    possible = list(combinations(range(n), 2))
    edges = rng.sample(possible, rng.randint(0, min(len(possible), 12)))
    count = 0
    for mask in range(1 << len(edges)):
        degree = [0] * n
        for i, (a, b) in enumerate(edges):
            if mask >> i & 1:
                degree[a] += 1
                degree[b] += 1
        count += not any(d % 2 for d in degree)
    return lines((n, len(edges)), *((a + 1, b + 1) for a, b in edges)), [count % MOD]


def monster_game_i(rng, case):
    n, initial = rng.randint(1, 11), rng.randint(1, 30)
    strengths = sorted(rng.randint(1, 50) for _ in range(n))
    skills = sorted((rng.randint(1, initial) for _ in range(n)), reverse=True)
    best = initial * strengths[-1]
    for strategy in range(1 << (n - 1)):
        factor, elapsed = initial, 0
        for i in range(n):
            if i == n - 1 or strategy >> i & 1:
                elapsed += factor * strengths[i]
                factor = skills[i]
        best = min(best, elapsed)
    return lines((n, initial), strengths, skills), [best]


def houses_and_schools(rng, case):
    n = rng.randint(1, 10)
    k = rng.randint(1, n)
    children = [rng.randint(1, 20) for _ in range(n)]
    count = min(sum(weight * min(abs(house - school) for school in schools)
                    for house, weight in enumerate(children))
                for schools in combinations(range(n), k))
    return lines((n, k), children), [count]


def apples_and_bananas(rng, case):
    k, n, m = rng.randint(1, 22), rng.randint(1, 24), rng.randint(1, 24)
    apples = [rng.randint(1, k) for _ in range(n)]
    bananas = [rng.randint(1, k) for _ in range(m)]
    counts = [0] * (2 * k + 1)
    for a, b in product(apples, bananas):
        counts[a + b] += 1
    return lines((k, n, m), apples, bananas), counts[2:]


def one_bit_positions(rng, case):
    n = rng.randint(2, 65)
    bits = "".join(rng.choices("01", k=n))
    counts = [0] * n
    for a, b in combinations([i for i, digit in enumerate(bits) if digit == "1"], 2):
        counts[b - a] += 1
    return lines(bits), counts[1:]


def signal_processing(rng, case):
    n, m = rng.randint(1, 40), rng.randint(1, 40)
    signal = [rng.randint(1, 100) for _ in range(n)]
    mask = [rng.randint(1, 100) for _ in range(m)]
    counts = [0] * (n + m - 1)
    for offset in range(1 - m, n):
        counts[offset + m - 1] = sum(signal[j + offset] * value for j, value in enumerate(mask)
                                      if 0 <= j + offset < n)
    return lines((n, m), signal, mask), counts


def new_roads_queries(rng, case):
    n = rng.randint(2, 12)
    edges = [(rng.randrange(n), rng.randrange(n)) for _ in range(rng.randint(1, 26))]
    queries = [(rng.randrange(n), rng.randrange(n)) for _ in range(18)]
    result = []
    for a, b in queries:
        result.append(next((i for i in range(len(edges) + 1) if b in undirected_reached(n, edges[:i], a)), -1))
    return lines((n, len(edges), len(queries)), *((a + 1, b + 1) for a, b in edges + queries)), result


def assignment_validator(costs, best=None):
    n = len(costs)
    if best is None:
        best = min(sum(costs[i][j] for i, j in enumerate(order)) for order in permutations(range(n)))

    def check(output):
        tokens = list(map(int, output.split()))
        assert tokens and tokens[0] == best, "wrong minimum assignment cost"
        assert len(tokens) == 1 + 2 * n, "wrong assignment count"
        rows, columns = tokens[1::2], tokens[2::2]
        labels = list(range(1, n + 1))
        assert sorted(rows) == sorted(columns) == labels, "incomplete assignment"
        assert sum(costs[r - 1][c - 1] for r, c in zip(rows, columns)) == best, "assignment has wrong cost"

    return check


def task_assignment(rng, case):
    n = rng.randint(1, 7)
    costs = [[rng.randint(1, 20) for _ in range(n)] for _ in range(n)]
    return lines(n, *costs), assignment_validator(costs)


def optimal_routes(n, edges, k):
    outgoing = [[] for _ in range(n)]
    for index, (a, b) in enumerate(edges):
        outgoing[a].append((b, 1 << index))
    paths = []

    def enumerate_paths(vertex, visited, used, length):
        if vertex == n - 1:
            paths.append((used, length))
            return
        for dest, bit in outgoing[vertex]:
            if not visited & (1 << dest):
                enumerate_paths(dest, visited | (1 << dest), used | bit, length + 1)

    enumerate_paths(0, 1, 0, 0)
    best = None
    for taken in combinations(paths, k):
        used = 0
        cost = 0
        for mask, length in taken:
            if used & mask:
                break
            used |= mask
            cost += length
        else:
            best = cost if best is None else min(cost, best)
    return best


def routes_validator(n, edges, k, known=None):
    optimum = optimal_routes(n, edges, k) if known is None else known
    arcs = set(edges)

    def check(output):
        tokens = list(map(int, output.split()))
        if optimum is None:
            assert tokens == [-1], "expected infeasible route request"
            return
        assert tokens and tokens[0] == optimum, "wrong minimum cost"
        offset, paid = 1, 0
        used = set()
        for _ in range(k):
            assert offset < len(tokens), "missing route"
            count = tokens[offset]
            assert count >= 2, "invalid route length"
            route = [v - 1 for v in tokens[offset + 1:offset + 1 + count]]
            assert len(route) == count and route[0] == 0 and route[-1] == n - 1, "wrong route endpoints"
            for a, b in zip(route, route[1:]):
                assert (a, b) in arcs and (a, b) not in used, "missing or reused teleporter"
                used.add((a, b))
                paid += 1
            offset += count + 1
        assert offset == len(tokens) and paid == optimum, "route cost or output length mismatch"

    return check


def distinct_routes_ii(rng, case):
    n = rng.randint(2, 7)
    potential = [(a, b) for a in range(n) for b in range(n) if a != b]
    edges = rng.sample(potential, rng.randint(1, min(len(potential), 15)))
    k = rng.randint(1, min(n - 1, 3))
    return lines((n, len(edges), k), *((a + 1, b + 1) for a, b in edges)), routes_validator(n, edges, k)
