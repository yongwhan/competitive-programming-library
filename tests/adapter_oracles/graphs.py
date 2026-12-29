# SPDX-License-Identifier: MIT
"""Explicit graph searches and exhaustive cuts, walks, and spanning trees."""

from collections import deque
from functools import lru_cache
from heapq import heappop, heappush
from itertools import combinations, permutations, product

from .common import MOD, adjacency, lines, one_based, parents_from


def shortest_routes_ii(rng, index):
    count = rng.randint(2, 9)
    connected_part = count - index % 2
    edges = [(rng.randrange(connected_part), rng.randrange(connected_part),
              rng.randint(1, 10**9)) for _ in range(rng.randint(1, count ** 2))]
    graph = [[] for _ in range(count)]
    for a, b, weight in edges:
        graph[a].append((b, weight))
        graph[b].append((a, weight))

    queries = list(product(range(count), repeat=2))
    expected = []
    for source in range(count):
        distance = [None] * count
        distance[source] = 0
        ready = [(0, source)]
        while ready:
            cost, vertex = heappop(ready)
            if cost != distance[vertex]:
                continue
            for to, weight in graph[vertex]:
                candidate = cost + weight
                if distance[to] is None or candidate < distance[to]:
                    distance[to] = candidate
                    heappush(ready, (candidate, to))
        expected.extend(-1 if value is None else value for value in distance)
    roads = [(a + 1, b + 1, weight) for a, b, weight in edges]
    return lines((count, len(edges), len(queries)), *roads, *one_based(queries)), expected


def building_teams(rng, index):
    count = rng.randint(3, 9)
    partition = [rng.randrange(2) for _ in range(count)]
    edges = {(a, b) for a, b in combinations(range(count), 2)
             if partition[a] != partition[b] and rng.randrange(2) == 0}
    if index % 2:
        edges.update(((0, 1), (0, 2), (1, 2)))
    feasible = any(all(colors[a] != colors[b] for a, b in edges)
                   for colors in product((1, 2), repeat=count))

    def check(output):
        tokens = output.split()
        if tokens == ["IMPOSSIBLE"]:
            if feasible:
                raise ValueError("reported IMPOSSIBLE for a bipartite graph")
            return
        teams = list(map(int, tokens))
        if len(teams) != count or any(team not in (1, 2) for team in teams):
            raise ValueError("expected exactly one valid team per pupil")
        if any(teams[a] == teams[b] for a, b in edges):
            raise ValueError("friends assigned to the same team")

    return lines((count, len(edges)), *one_based(sorted(edges))), check


def course_schedule(rng, index):
    count = rng.randint(2, 7)
    order = rng.sample(range(count), count)
    edges = [(a, b) for a, b in combinations(order, 2) if rng.randrange(3) == 0]
    if index % 3 == 0:
        edges.extend(((order[0], order[1]), (order[1], order[0])))
    edges = sorted(set(edges))
    rng.shuffle(edges)

    def respects(sequence):
        positions = {v: i for i, v in enumerate(sequence)}
        return all(positions[a] < positions[b] for a, b in edges)

    feasible = any(respects(ordering) for ordering in permutations(range(count)))

    def check(output):
        tokens = output.split()
        if tokens == ["IMPOSSIBLE"]:
            if feasible:
                raise ValueError("reported IMPOSSIBLE on a feasible course schedule")
            return
        actual = [int(token) - 1 for token in tokens]
        if sorted(actual) != list(range(count)):
            raise ValueError("course order is not a permutation")
        if not respects(actual):
            raise ValueError("course order violates a prerequisite")

    return lines((count, len(edges)), *one_based(edges)), check


def longest_flight_route(rng, index):
    count = rng.randint(2, 9)
    order = rng.sample(range(count), count)
    if index % 2 == 0:
        order = [0, *(v for v in order if v not in (0, count - 1)), count - 1]
    choices = list(combinations(order, 2))
    edges = set(rng.sample(choices, rng.randint(1, len(choices))))
    if index % 4 == 0:
        edges.update(zip(order, order[1:]))
    graph = [[] for _ in range(count)]
    for from_vertex, to in edges:
        graph[from_vertex].append(to)

    def lengths(vertex, length):
        if vertex == count - 1:
            yield length
        else:
            for to in graph[vertex]:
                yield from lengths(to, length + 1)

    longest = max(lengths(0, 1), default=0)

    def check(output):
        tokens = output.split()
        if longest == 0:
            if tokens != ["IMPOSSIBLE"]:
                raise ValueError("reported a path to an unreachable destination")
            return
        if not tokens or tokens[0] != str(longest) or len(tokens) != longest + 1:
            raise ValueError("wrong longest route length")
        route = [int(token) - 1 for token in tokens[1:]]
        if route[0] != 0 or route[-1] != count - 1:
            raise ValueError("wrong route endpoints")
        if any(edge not in edges for edge in zip(route, route[1:])):
            raise ValueError("route uses a missing flight")

    shuffled = sorted(edges)
    rng.shuffle(shuffled)
    return lines((count, len(edges)), *one_based(shuffled)), check


def peddler(rng, _):
    count = rng.randint(2, 9)
    possible = list(combinations(range(count), 2))
    edges = rng.sample(possible, rng.randint(1, len(possible)))
    prices = [rng.randint(1, 100) for _ in range(count)]
    profit = []
    for start in range(count):
        reached = {start}
        for a, b in sorted(edges):
            if a in reached:
                reached.add(b)
        profit.extend(prices[end] - prices[start] for end in reached - {start})
    return lines((count, len(edges)), prices, *one_based(edges)), [max(profit)]


def difference_constraints(rng, index):
    count = rng.randint(2, 8)
    witness = [rng.randint(-20, 20) for _ in range(count)]
    edges = [(a, b, witness[b] - witness[a] + rng.randint(0, 4))
             for a, b in product(range(count), repeat=2) if a != b and rng.randrange(4) == 0]
    if index % 2 == 0:
        edges.extend([(0, 1, -3), (1, 0, 2)])
    if not edges:
        edges.append((0, 1, witness[1] - witness[0]))
    rng.shuffle(edges)

    def check(output):
        tokens = output.split()
        if index % 2 == 0:
            if tokens != ["NO"]:
                raise ValueError("reported values for contradictory constraints")
            return
        values = list(map(int, tokens))
        if len(values) != count or any(values[b] - values[a] > bound for a, b, bound in edges):
            raise ValueError("reported values violate a difference constraint")

    return lines((count, len(edges)), *((b + 1, a + 1, bound) for a, b, bound in edges)), check


def monsters(rng, _):
    rows, columns = rng.randint(1, 6), rng.randint(1, 6)
    grid = [[rng.choice("....##M") for _ in range(columns)] for _ in range(rows)]
    start = (rng.randrange(rows), rng.randrange(columns))
    grid[start[0]][start[1]] = "A"
    steps = {"D": (1, 0), "U": (-1, 0), "R": (0, 1), "L": (0, -1)}
    floor = {(r, c) for r in range(rows) for c in range(columns) if grid[r][c] != "#"}
    boundary = {(r, c) for r, c in floor if r in (0, rows - 1) or c in (0, columns - 1)}
    threat = [{(r, c) for r, c in floor if grid[r][c] == "M"}]

    def advance(cells):
        return {(r + dr, c + dc) for r, c in cells for dr, dc in steps.values()} & floor

    positions = {start}
    escapes = bool(positions & boundary)
    for _ in range(rows * columns):
        threat.append(threat[-1] | advance(threat[-1]))
        positions = advance(positions) - threat[-1]
        escapes |= bool(positions & boundary)

    def check(output):
        tokens = output.split()
        if not escapes:
            if tokens != ["NO"]:
                raise ValueError("reported escape from a trapped position")
            return
        if len(tokens) not in (2, 3) or tokens[0] != "YES":
            raise ValueError("missing valid escape")
        path = tokens[2] if len(tokens) == 3 else ""
        if int(tokens[1]) != len(path) or len(path) > rows * columns:
            raise ValueError("invalid path length")
        r, c = start
        for minute, step in enumerate(path, 1):
            if step not in steps:
                raise ValueError("unknown direction")
            dr, dc = steps[step]
            r, c = r + dr, c + dc
            if (r, c) not in floor or (r, c) in threat[minute]:
                raise ValueError("path hits a wall or a monster")
        if (r, c) not in boundary:
            raise ValueError("path did not reach an exit")

    return f"{rows} {columns}\n" + "".join("".join(row) + "\n" for row in grid), check


def components(count, edges):
    graph = adjacency(count, edges)
    unseen = set(range(count))
    total = 0
    while unseen:
        unseen.difference_update(parents_from(graph, min(unseen)))
        total += 1
    return total


def atcoder_decayed_bridges(rng, _):
    n = rng.randint(2, 9)
    tree = {(rng.randrange(v), v) for v in range(1, n)}
    extra = [edge for edge in combinations(range(n), 2) if edge not in tree]
    edges = sorted(tree) + rng.sample(extra, rng.randrange(len(extra) + 1))
    rng.shuffle(edges)
    result = []
    for deleted in range(1, len(edges) + 1):
        graph = adjacency(n, edges[deleted:])
        result.append(sum(n - len(parents_from(graph, u)) for u in range(n)) // 2)
    return lines((n, len(edges)), *one_based(edges)), result


def cses_dynamic_connectivity(rng, _):
    count = rng.randint(2, 12)
    possible = list(combinations(range(count), 2))
    initial = rng.sample(possible, rng.randrange(len(possible) + 1))
    active = set(initial)
    operations, result = [], [components(count, active)]
    for _ in range(32):
        a, b = rng.choice(possible)
        if (a, b) in active:
            active.remove((a, b))
            operation = 2
        else:
            active.add((a, b))
            operation = 1
        u, v = (a, b) if rng.randrange(2) else (b, a)
        operations.append((operation, u + 1, v + 1))
        result.append(components(count, active))
    return lines((count, len(initial), len(operations)), *one_based(initial), *operations), result


def cses_graph_paths_i(rng, index):
    count = rng.randint(2, 7)
    length = rng.randint(1, 29)
    pairs = [(a, b) for a, b in product(range(count), repeat=2) if a != b]
    edges = rng.sample(pairs, rng.randint(1, len(pairs)))
    if index == 0:
        # The two-cycle reaches vertex two after any odd number of steps.
        return lines((2, 2, 999_999_999), (1, 2), (2, 1)), [1]
    ways = [1] + [0] * (count - 1)
    for _ in range(length):
        following = [0] * count
        for a, b in edges:
            following[b] = (following[b] + ways[a]) % MOD
        ways = following
    return lines((count, len(edges), length), *one_based(edges)), [ways[-1]]


def cses_hamiltonian_flights(rng, index):
    count = rng.randint(2, 8)
    possible = [(a, b) for a, b in product(range(count), repeat=2) if a != b]
    edges = set(rng.sample(possible, rng.randint(1, len(possible))))
    if index % 3 == 0:
        edges.update((a, a + 1) for a in range(count - 1))
    paths = 0
    for middle in permutations(range(1, count - 1)):
        order = (0, *middle, count - 1)
        paths += all((a, b) in edges for a, b in zip(order, order[1:]))
    return lines((count, len(edges)), *one_based(sorted(edges))), [paths]


def cut_capacity(count, edges, source, target, directed):
    best = sum(weight for _, _, weight in edges)
    for side in range(1 << count):
        if not (side >> source & 1) or side >> target & 1:
            continue
        cost = 0
        for a, b, weight in edges:
            first, second = (side >> a) & 1, (side >> b) & 1
            if (first > second if directed else first != second):
                cost += weight
        best = min(cost, best)
    return best


def download_speed(rng, index):
    count = rng.randint(2, 8)
    pairs = [(a, b) for a, b in product(range(count), repeat=2) if a != b]
    chosen = rng.sample(pairs, rng.randint(1, len(pairs)))
    if index % 3 == 0:
        chosen.extend(((0, count - 1), (count - 1, 0)))
    edges = [(a, b, rng.choice((1, 10**9, rng.randint(1, 1000)))) for a, b in chosen]
    return lines((count, len(edges)), *one_based(edges)), [cut_capacity(count, edges, 0, count - 1, True)]


def gomory_hu_min_cut(rng, index):
    count = rng.randint(2, 8)
    pairs = list(combinations(range(count), 2))
    chosen = {(rng.randrange(v), v) for v in range(1, count)}
    chosen.update(rng.sample(pairs, rng.randint(0, len(pairs))))
    edges = [(a, b, rng.randint(0 if index % 2 else 1, 30)) for a, b in sorted(chosen)]
    queries = pairs + [(b, a) for a, b in pairs]
    result = [cut_capacity(count, edges, a, b, False) for a, b in queries]
    return lines((count - 1, len(edges)), *edges, len(queries), *queries), result


def investigation(rng, index):
    count = rng.randint(2, 7)
    pairs = [(a, b) for a, b in product(range(count), repeat=2) if a != b]
    chosen = set(rng.sample(pairs, rng.randint(1, len(pairs))))
    chosen.update((a, a + 1) for a in range(count - 1))
    if index % 4 == 0:
        chosen.add((0, count - 1))
    edges = [(a, b, b - a if index % 4 == 0 and b > a else rng.randint(1, 9))
             for a, b in sorted(chosen)]
    arcs = [dict() for _ in range(count)]
    for a, b, w in edges:
        arcs[a][b] = w

    def enumerate_paths(a, used, cost):
        if a == count - 1:
            yield cost, len(used) - 1
            return
        for b, weight in arcs[a].items():
            if b not in used:
                yield from enumerate_paths(b, used | {b}, cost + weight)

    paths = list(enumerate_paths(0, {0}, 0))
    best = min(cost for cost, _ in paths)
    lengths = [length for cost, length in paths if cost == best]
    result = [best, len(lengths) % MOD, min(lengths), max(lengths)]
    return lines((count, len(edges)), *one_based(edges)), result


def road_reparation(rng, index):
    count = rng.randint(2, 7)
    pairs = list(combinations(range(count), 2))
    extra = rng.sample(pairs, rng.randint(1, min(len(pairs), 7)))
    chosen = set(extra)
    if index % 3:
        chosen.update((rng.randrange(v), v) for v in range(1, count))
    edges = [(a, b, rng.choice((1, 10**9, rng.randint(1, 32)))) for a, b in sorted(chosen)]
    rng.shuffle(edges)
    costs = [sum(w for _, _, w in group) for group in combinations(edges, count - 1)
             if components(count, [(a, b) for a, b, _ in group]) == 1]
    return lines((count, len(edges)), *one_based(edges)), [min(costs) if costs else "IMPOSSIBLE"]


def atcoder_wizard_in_maze(rng, index):
    height, width = rng.randint(2, 8), rng.randint(2, 8)
    density = (0.08, 0.4, 0.8)[index % 3]
    cells = list(product(range(height), range(width)))
    start, goal = rng.sample(cells, 2)
    open_cells = {p for p in cells if rng.random() > density} | {start, goal}
    grid = ["".join("." if (r, c) in open_cells else "#" for c in range(width))
            for r in range(height)]

    # Collapse every zero-cost connected component before treating jumps as BFS edges.
    region = {}
    for cell in sorted(open_cells):
        if cell in region:
            continue
        region[cell] = cell
        queue = [cell]
        for r, c in queue:
            for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                p = r + dr, c + dc
                if p in open_cells and p not in region:
                    region[p] = cell
                    queue.append(p)
    jumps = {label: set() for label in region.values()}
    for (r, c), origin in region.items():
        for dr, dc in product(range(-2, 3), repeat=2):
            target = r + dr, c + dc
            if target in region:
                jumps[origin].add(region[target])
    queue = deque([region[start]])
    distance = {region[start]: 0}
    while queue:
        origin = queue.popleft()
        for target in jumps[origin]:
            if target not in distance:
                distance[target] = distance[origin] + 1
                queue.append(target)
    data = lines((height, width), tuple(i + 1 for i in start), tuple(i + 1 for i in goal), *grid)
    return data, [distance.get(region[goal], -1)]


def parcel_delivery(rng, index):
    n = rng.randint(2, 6)
    k = rng.randint(1, 4)
    edges = [(rng.randrange(n), rng.randrange(n), rng.randint(1, 3), rng.randint(1, 9))
             for _ in range(rng.randint(1, 7))]
    if index % 4 == 0:
        edges.append((0, n - 1, k, rng.randint(1, 9)))
    best = None
    for amounts in product(*(range(capacity + 1) for _, _, capacity, _ in edges)):
        supply = [0] * n
        cost = 0
        for flow, (u, v, _, price) in zip(amounts, edges):
            supply[u] += flow
            supply[v] -= flow
            cost += price * flow
        if supply[0] == k and supply[-1] == -k and not any(supply[1:-1]):
            best = cost if best is None else min(best, cost)
    return lines((n, len(edges), k),
                 *((u + 1, v + 1, cap, cost) for u, v, cap, cost in edges)), [-1 if best is None else best]


def planets_case(rng, variant):
    count = rng.randrange(1, 15)
    successor = [rng.randrange(count) for _ in range(count)]

    def walk(start, steps):
        for _ in range(steps):
            start = successor[start]
        return start + 1

    def visits(start):
        seen = []
        while start not in seen:
            seen.append(start)
            start = successor[start]
        return seen

    if variant == 'cycles':
        return lines((count,), [v + 1 for v in successor]), [len(visits(v)) for v in range(count)]
    if variant == 'jump':
        queries = [(start, rng.randrange(0, 4 * count)) for start in range(count)]
        expected = [walk(start, steps) for start, steps in queries]
        rows = [(start + 1, steps) for start, steps in queries]
    else:
        queries = list(product(range(count), repeat=2))
        expected = []
        for start, target in queries:
            route = visits(start)
            expected.append(route.index(target) if target in route else -1)
        rows = one_based(queries)
    return lines((count, len(queries)), [v + 1 for v in successor], *rows), expected


def school_dance(rng, case):
    left, right = rng.randrange(1, 9), rng.randrange(1, 9)
    edges = [(a, b) for a in range(left) for b in range(right) if rng.randrange(3) != 0]
    if case % 4 == 0:
        edges = [(0, 0)]
    elif not edges:
        edges.append((0, 0))
    rng.shuffle(edges)
    choices = [{b for a, b in edges if a == v} for v in range(left)]

    @lru_cache(None)
    def maximum(a, used):
        if a == left:
            return 0
        return max(maximum(a + 1, used),
                   max((1 + maximum(a + 1, used | (1 << b))
                        for b in choices[a] if not (used & (1 << b))), default=0))

    def check(output):
        tokens = list(map(int, output.split()))
        size = maximum(0, 0)
        if not tokens or tokens[0] != size or len(tokens) != 1 + 2 * size:
            raise ValueError("wrong maximum matching size or output length")
        pairs = [(a - 1, b - 1) for a, b in zip(tokens[1::2], tokens[2::2])]
        if not set(pairs) <= set(edges):
            raise ValueError("matching uses a forbidden pair")
        if len({a for a, _ in pairs}) != size or len({b for _, b in pairs}) != size:
            raise ValueError("a participant appears more than once")

    return lines((left, right, len(edges)), *one_based(edges)), check


def mail_delivery(rng, case):
    count = rng.randrange(5, 12)
    cycle = [0, *rng.sample(range(1, count), rng.randrange(2, count))]
    if case % 4 == 0:
        edges = list(zip(cycle, cycle[1:] + cycle[:1]))
    elif case % 4 == 1:
        edges = [(1, 2), (2, 3), (3, 1)]
    elif case % 4 == 2:
        edges = [(0, 1), (1, 2), (2, 0), (0, 3), (3, 4), (4, 0)]
    else:
        possible = list(combinations(range(count), 2))
        edges = rng.sample(possible, rng.randrange(1, len(possible) + 1))
    graph = adjacency(count, edges)
    reached = parents_from(graph, 0)
    feasible = all(not neighbors or (v in reached and len(neighbors) % 2 == 0)
                   for v, neighbors in enumerate(graph))
    ordered = {tuple(sorted(edge)) for edge in edges}
    rng.shuffle(edges)

    def check(output):
        tokens = output.split()
        if not feasible:
            if tokens != ["IMPOSSIBLE"]:
                raise ValueError("reported a circuit where none exists")
            return
        route = [int(token) - 1 for token in tokens]
        if len(route) != len(edges) + 1 or route[0] != 0 or route[-1] != 0:
            raise ValueError("invalid circuit length or start")
        used = {tuple(sorted(edge)) for edge in zip(route, route[1:])}
        if used != ordered:
            raise ValueError("circuit must traverse each street exactly once")

    return lines((count, len(edges)), *one_based(edges)), check


def atcoder_crystal_switches(rng, index):
    count = rng.randint(2, 9)
    roads = [(a, b, mode) for a, b in combinations(range(count), 2)
             for mode in (0, 1) if rng.random() < 0.15]
    if not roads:
        roads = [(0, 1, rng.randrange(2))]
    switches = [vertex for vertex in range(count) if rng.random() < 0.35 and index % 4 != 0]
    adjacent = [[] for _ in range(count)]
    for a, b, mode in roads:
        adjacent[a].append((b, mode))
        adjacent[b].append((a, mode))

    # A free toggle can be applied right before taking a road.
    queue = deque([(0, 1, 0)])
    seen = {(0, 1)}
    answer = -1
    while queue:
        vertex, mode, steps = queue.popleft()
        if vertex == count - 1:
            answer = steps
            break
        for neighbor, road_mode in adjacent[vertex]:
            state = (neighbor, road_mode)
            if state not in seen and (mode == road_mode or vertex in switches):
                seen.add(state)
                queue.append((*state, steps + 1))
    return lines((count, len(roads), len(switches)), *one_based(roads),
                 [vertex + 1 for vertex in switches]), [answer]


def kattis_shortestpath3(rng, index):
    rows, answers = [], []
    for case in range(3):
        count = rng.randint(1, 8)
        source = rng.randrange(count)
        weights = (-8, 9) if (index + case) % 2 == 0 else (0, 9)
        edges = [(rng.randrange(count), rng.randrange(count), rng.randint(*weights))
                 for _ in range(rng.randint(0, count * 2))]
        queries = list(range(count))
        rng.shuffle(queries)
        rows.extend([(count, len(edges), count, source), *edges, *queries])

        infinity = float("inf")
        distance = [[infinity] * count for _ in range(count)]
        for vertex in range(count):
            distance[vertex][vertex] = 0
        for a, b, weight in edges:
            distance[a][b] = min(distance[a][b], weight)
        for via, a, b in product(range(count), repeat=3):
            distance[a][b] = min(distance[a][b], distance[a][via] + distance[via][b])

        for target in queries:
            if any(distance[source][via] < infinity and distance[via][via] < 0
                   and distance[via][target] < infinity for via in range(count)):
                answers.append("-Infinity")
            elif distance[source][target] == infinity:
                answers.append("Impossible")
            else:
                answers.append(distance[source][target])
    return lines(*rows, (0, 0, 0, 0)), answers
