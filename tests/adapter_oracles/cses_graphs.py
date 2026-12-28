# SPDX-License-Identifier: MIT
"""Independent small models and witness validators for CSES graph adapters."""

from collections import Counter, deque
from functools import lru_cache
from itertools import combinations, product

from .common import MOD, lines, one_based


def random_edges(rng, count, directed):
    pairs = (product(range(count), repeat=2) if directed else combinations(range(count), 2))
    rate = rng.random()
    return [(a, b) for a, b in pairs if a != b and rng.random() < rate]


def graph_input(count, edges):
    return lines((count, len(edges)), *one_based(edges))


def closure(count, edges, *, directed=True, reflexive=True):
    reach = [[reflexive and a == b for b in range(count)] for a in range(count)]
    for a, b in edges:
        reach[a][b] = True
        if not directed:
            reach[b][a] = True
    for k in range(count):
        for a in range(count):
            if reach[a][k]:
                reach[a] = [left or right for left, right in zip(reach[a], reach[k])]
    return reach


def undirected_groups(count, edges):
    reach = closure(count, edges, directed=False)
    return [sum(row) for i, row in enumerate(reach) if not any(row[:i])]


def grid_neighbors(cell):
    row, column = cell
    return ((row - 1, column), (row + 1, column), (row, column - 1), (row, column + 1))


def random_grid(rng, height, width):
    wall_rate = rng.random()
    return [["#" if rng.random() < wall_rate else "." for _ in range(width)] for _ in range(height)]


def counting_rooms(rng, _):
    height, width = rng.randint(1, 8), rng.randint(1, 8)
    grid = random_grid(rng, height, width)
    remaining = {(r, c) for r, c in product(range(height), range(width)) if grid[r][c] == "."}
    rooms = 0
    while remaining:
        rooms += 1
        pending = [remaining.pop()]
        for cell in pending:
            for neighbor in grid_neighbors(cell):
                if neighbor in remaining:
                    remaining.remove(neighbor)
                    pending.append(neighbor)
    return lines((height, width), *("".join(row) for row in grid)), [rooms]


def labyrinth(rng, _):
    height, width = rng.randint(2, 8), rng.randint(2, 8)
    grid = random_grid(rng, height, width)
    start, target = rng.sample(list(product(range(height), range(width))), 2)
    grid[start[0]][start[1]] = "A"
    grid[target[0]][target[1]] = "B"
    pending = {(r, c) for r, c in product(range(height), range(width)) if grid[r][c] != "#"}
    allowed = pending.copy()
    pending.remove(start)
    frontier = {start}
    depth = 0
    while frontier and target not in frontier:
        frontier = {other for cell in frontier for other in grid_neighbors(cell)} & pending
        pending.difference_update(frontier)
        depth += 1
    reachable = target in frontier

    def check(output):
        tokens = output.split()
        if not reachable:
            if tokens != ["NO"]:
                raise ValueError("claimed a path through disconnected cells")
            return
        if len(tokens) != 3 or tokens[0] != "YES" or int(tokens[1]) != depth or len(tokens[2]) != depth:
            raise ValueError("wrong shortest labyrinth path length")
        moves = dict(zip("UDLR", grid_neighbors((0, 0))))
        row, column = start
        for move in tokens[2]:
            if move not in moves:
                raise ValueError("invalid direction character")
            dr, dc = moves[move]
            row, column = row + dr, column + dc
            if (row, column) not in allowed:
                raise ValueError("path leaves the traversable grid")
        if (row, column) != target:
            raise ValueError("path does not reach B")

    return lines((height, width), *("".join(row) for row in grid)), check


def building_roads(rng, _):
    count = rng.randint(1, 9)
    edges = random_edges(rng, count, False)
    needs = len(undirected_groups(count, edges)) - 1

    def check(output):
        values = list(map(int, output.split()))
        if len(values) != 1 + 2 * needs or values[0] != needs:
            raise ValueError("wrong minimum number of roads")
        roads = [(a - 1, b - 1) for a, b in zip(values[1::2], values[2::2])]
        if any(a == b or not (0 <= a < count and 0 <= b < count) for a, b in roads):
            raise ValueError("invalid road endpoint")
        if len(undirected_groups(count, edges + roads)) != 1:
            raise ValueError("new roads do not connect all cities")

    return graph_input(count, edges), check


def road_construction(rng, _):
    count = rng.randint(2, 9)
    choices = list(combinations(range(count), 2))
    edges = rng.choices(choices, k=rng.randint(1, 18))
    expected = []
    for length in range(1, len(edges) + 1):
        groups = undirected_groups(count, edges[:length])
        expected.extend((len(groups), max(groups)))
    return graph_input(count, edges), expected


def round_trip(rng, _, directed):
    count = rng.randint(2, 9)
    edges = random_edges(rng, count, directed)
    if not edges:
        edges = [(0, 1)]
    if directed:
        reach = closure(count, edges, reflexive=False)
        possible = any(reach[v][v] for v in range(count))
    else:
        possible = len(edges) > count - len(undirected_groups(count, edges))
    available = set(edges)
    if not directed:
        available.update((b, a) for a, b in edges)

    def check(output):
        tokens = output.split()
        if tokens == ["IMPOSSIBLE"]:
            if possible:
                raise ValueError("reported IMPOSSIBLE for a graph with a cycle")
            return
        if not tokens:
            raise ValueError("missing cycle")
        length, *cycle = map(int, tokens)
        if length != len(cycle) or length < (3 if directed else 4):
            raise ValueError("wrong cycle length")
        if cycle[0] != cycle[-1] or len(set(cycle[:-1])) != length - 1:
            raise ValueError("cycle is not simple and closed")
        if any((a - 1, b - 1) not in available for a, b in zip(cycle, cycle[1:])):
            raise ValueError("cycle contains a missing edge")

    return graph_input(count, edges), check


def all_distances(count, edges):
    distance = [[float("inf")] * count for _ in range(count)]
    for v in range(count):
        distance[v][v] = 0
    for a, b, cost in edges:
        distance[a][b] = min(distance[a][b], cost)
    for k in range(count):
        for a in range(count):
            for b in range(count):
                distance[a][b] = min(distance[a][b], distance[a][k] + distance[k][b])
    return distance


def shortest_routes_i(rng, index):
    count = rng.randint(2, 8)
    edges = [(a, b, rng.randint(1, 10**9)) for a, b in random_edges(rng, count, True)]
    for v in range(1, count):
        edges.append((rng.randrange(v), v, rng.randint(1, 10**9)))
    if index % 3 == 0:
        edges = [(v, v + 1, 10**9) for v in range(count - 1)]
    rng.shuffle(edges)
    return graph_input(count, edges), all_distances(count, edges)[0]


def flight_discount(rng, _):
    count = rng.randint(2, 8)
    edges = [(a, b, rng.randint(1, 31)) for a, b in random_edges(rng, count, True)]
    edges.append((0, count - 1, rng.randint(1, 31)))
    # The second layer records that the coupon has already been used.
    layers = [(a, b, w) for a, b, w in edges]
    layers.extend((a + count, b + count, w) for a, b, w in edges)
    layers.extend((a, b + count, w // 2) for a, b, w in edges)
    return graph_input(count, edges), [all_distances(2 * count, layers)[0][-1]]


def high_score(rng, index):
    count = rng.randint(4, 8)
    goal = count - 1
    if index % 4 == 0:
        edges = [(0, 1, 1), (1, 2, 2), (2, 1, -1), (2, goal, 3)]
    elif index % 4 == 1:
        edges = [(0, 1, 1), (1, 2, 2), (2, 1, -1), (0, goal, -7)]
    elif index % 4 == 2:
        edges = [(0, goal, 5), (1, 2, 2), (2, 1, -1), (2, goal, 3)]
    else:
        edges = [(a, b, rng.randint(-8, 8)) for a, b in random_edges(rng, count, True)]
        edges.append((0, goal, rng.randint(-8, 8)))
    rng.shuffle(edges)
    costs = all_distances(count, [(a, b, -score) for a, b, score in edges])
    unbounded = any(costs[v][v] < 0 and costs[0][v] != float("inf") and costs[v][goal] != float("inf")
                    for v in range(count))
    return graph_input(count, edges), [-1 if unbounded else -costs[0][goal]]


def cycle_finding(rng, index):
    count = rng.randint(2, 8)
    weights = [(a, b, rng.randint(-7 if index % 2 else 0, 8))
               for a, b in random_edges(rng, count, True)]
    if index % 3 == 0:
        vertex = rng.randrange(count)
        weights.append((vertex, vertex, -2))
    if not weights:
        weights.append((0, 1, 2))
    costs = all_distances(count, weights)
    possible = any(costs[v][v] < 0 for v in range(count))
    direct = {}
    for a, b, cost in weights:
        direct[a + 1, b + 1] = min(direct.get((a + 1, b + 1), cost), cost)

    def check(output):
        tokens = output.split()
        if tokens == ["NO"]:
            if possible:
                raise ValueError("missed a negative cycle")
            return
        if not tokens or tokens[0] != "YES":
            raise ValueError("expected YES or NO")
        cycle = list(map(int, tokens[1:]))
        if len(cycle) < 2 or cycle[0] != cycle[-1] or len(set(cycle[:-1])) != len(cycle) - 1:
            raise ValueError("expected a simple closed cycle")
        hops = list(zip(cycle, cycle[1:]))
        if any(edge not in direct for edge in hops) or sum(direct[edge] for edge in hops) >= 0:
            raise ValueError("cycle contains a missing edge or is not negative")

    return graph_input(count, weights), check


def flight_routes(rng, _):
    count, k = rng.randint(2, 7), rng.randint(1, 10)
    edges = [(a, b, rng.randint(1, 6)) for a, b in random_edges(rng, count, True)]
    edges.extend(((0, count - 1, 5), (0, 1, 1), (1, 0, 1)))
    rng.shuffle(edges)
    # Count walks in increasing total-cost order. The two-edge cycle at
    # source and the direct flight guarantee k routes within this bound.
    bound = 5 + 2 * (k - 1)
    ways = [[0] * count for _ in range(bound + 1)]
    ways[0][0] = 1
    expected = []
    for cost in range(bound + 1):
        expected.extend([cost] * min(k - len(expected), ways[cost][-1]))
        if len(expected) == k:
            break
        for a, b, price in edges:
            if cost + price <= bound:
                ways[cost + price][b] += ways[cost][a]
    return lines((count, len(edges), k), *one_based(edges)), expected


def game_routes(rng, index):
    count = rng.randint(2, 11)
    order = rng.sample(range(count), count)
    if index % 2 == 0:
        order = [0, *(v for v in order if v not in (0, count - 1)), count - 1]
    edges = [(a, b) for a, b in combinations(order, 2) if rng.randrange(3) == 0]
    if not edges:
        edges.append((order[0], order[-1]))
    rng.shuffle(edges)
    ways = [1] + [0] * (count - 1)
    total = 0
    for _ in range(count - 1):
        next_ways = [0] * count
        for a, b in edges:
            next_ways[b] += ways[a]
        ways = next_ways
        total += ways[-1]
    return graph_input(count, edges), [total % MOD]


def flight_routes_check(rng, index):
    count = rng.randint(2, 9)
    edges = random_edges(rng, count, True)
    if index % 3 == 0:
        edges = sorted(set(edges) | {(v, (v + 1) % count) for v in range(count)})
    if not edges:
        edges = [(0, 1)]
    reach = closure(count, edges)

    def check(output):
        tokens = output.split()
        if tokens == ["YES"]:
            if not all(map(all, reach)):
                raise ValueError("graph is not strongly connected")
            return
        if len(tokens) != 3 or tokens[0] != "NO":
            raise ValueError("expected YES or a NO witness")
        a, b = (int(token) - 1 for token in tokens[1:])
        if not (0 <= a < count and 0 <= b < count) or reach[a][b]:
            raise ValueError("claimed pair is reachable or invalid")

    return graph_input(count, edges), check


def planets_and_kingdoms(rng, _):
    count = rng.randint(2, 9)
    edges = random_edges(rng, count, True) or [(0, 1)]
    reach = closure(count, edges)

    def check(output):
        values = list(map(int, output.split()))
        if len(values) != count + 1:
            raise ValueError("expected one kingdom label per planet")
        size, *labels = values
        if set(labels) != set(range(1, size + 1)):
            raise ValueError("kingdom count or label range is wrong")
        for a, b in product(range(count), repeat=2):
            if (labels[a] == labels[b]) != (reach[a][b] and reach[b][a]):
                raise ValueError("kingdom labels disagree with mutual reachability")

    return graph_input(count, edges), check


def giant_pizza(rng, index):
    toppings = rng.randint(1, 7)
    literals = list(product(range(toppings), (False, True)))
    wishes = [rng.sample(literals, 2) for _ in range(rng.randint(1, 12))]
    if index % 3 == 0:
        wishes.extend([[(0, True)] * 2, [(0, False)] * 2])

    def satisfies(choices):
        return all(any(choices[v] == sign for v, sign in pair) for pair in wishes)

    possible = any(satisfies(choices) for choices in product((False, True), repeat=toppings))

    def check(output):
        tokens = output.split()
        if tokens == ["IMPOSSIBLE"]:
            if possible:
                raise ValueError("reported IMPOSSIBLE for a feasible pizza")
            return
        if len(tokens) != toppings or any(token not in {"+", "-"} for token in tokens):
            raise ValueError("expected one sign per topping")
        if not satisfies([token == "+" for token in tokens]):
            raise ValueError("a customer has no wish satisfied")

    rows = [tuple(part for v, sign in pair for part in ("+" if sign else "-", v + 1)) for pair in wishes]
    return lines((len(wishes), toppings), *rows), check


def coin_collector(rng, _):
    count = rng.randint(2, 7)
    edges = random_edges(rng, count, True) or [(0, 1)]
    coins = [rng.randint(1, 10**9) for _ in range(count)]
    graph = [[] for _ in range(count)]
    for a, b in edges:
        graph[a].append(b)
    # Search all reachable (room, collected mask) states on the original graph.
    pending = deque((v, 1 << v) for v in range(count))
    seen = set(pending)
    best = 0
    while pending:
        vertex, mask = pending.popleft()
        best = max(best, sum(value for v, value in enumerate(coins) if (mask >> v) & 1))
        for to in graph[vertex]:
            state = (to, mask | (1 << to))
            if state not in seen:
                seen.add(state)
                pending.append(state)
    return lines((count, len(edges)), coins, *one_based(edges)), [best]


def de_bruijn_sequence(_, index):
    width = index % 15 + 1

    def check(output):
        tokens = output.split()
        count = 1 << width
        if len(tokens) != 1 or len(tokens[0]) != count + width - 1:
            raise ValueError("wrong minimum De Bruijn sequence length")
        word = tokens[0]
        if set(word) - {"0", "1"} or len({word[i:i + width] for i in range(count)}) != count:
            raise ValueError("missing binary substrings")

    return lines(width), check


def teleporters_path(rng, index):
    count = rng.randint(2, 7)
    pairs = list(product(range(count), repeat=2))
    if index % 3 == 0:
        walk = [0, *(rng.randrange(count) for _ in range(rng.randrange(7))), count - 1]
        edges = list(dict.fromkeys(zip(walk, walk[1:])))
    else:
        edges = rng.sample(pairs, rng.randint(1, min(8, len(pairs))))
    rng.shuffle(edges)
    full = (1 << len(edges)) - 1

    @lru_cache(None)
    def search(vertex, used):
        if used == full:
            return vertex == count - 1
        return any(a == vertex and not ((used >> i) & 1) and search(b, used | (1 << i))
                   for i, (a, b) in enumerate(edges))

    def check(output):
        tokens = output.split()
        if tokens == ["IMPOSSIBLE"]:
            if search(0, 0):
                raise ValueError("an Euler route from 1 to n exists")
            return
        route = [int(token) - 1 for token in tokens]
        if len(route) != len(edges) + 1 or route[0] != 0 or route[-1] != count - 1:
            raise ValueError("wrong endpoints or route length")
        if Counter(zip(route, route[1:])) != Counter(edges):
            raise ValueError("route does not use every teleporter exactly once")

    return graph_input(count, edges), check


def knights_tour(_, index):
    square = (index * 17 + 9) % 64
    row, column = divmod(square, 8)

    def check(output):
        grid = [list(map(int, line.split())) for line in output.strip().splitlines()]
        if len(grid) != 8 or any(len(line) != 8 for line in grid):
            raise ValueError("expected an eight-by-eight grid")
        positions = {grid[r][c]: (r, c) for r, c in product(range(8), repeat=2)}
        if set(positions) != set(range(1, 65)) or positions[1] != (row, column):
            raise ValueError("incorrect starting square or repeated move number")
        for step in range(1, 64):
            a, b = positions[step]
            c, d = positions[step + 1]
            if sorted((abs(a - c), abs(b - d))) != [1, 2]:
                raise ValueError("illegal knight move")

    return lines((column + 1, row + 1)), check
