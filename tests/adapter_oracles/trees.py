# SPDX-License-Identifier: MIT
"""Tree queries checked by paths, parent chains, and connected subsets."""

from collections import deque
from itertools import combinations

from .common import MOD, adjacency, lines, one_based, parents_from


def tree_edges(rng, count, index):
    labels = rng.sample(range(count), count)
    if index % 3 == 0:
        edges = [(labels[v - 1], labels[v]) for v in range(1, count)]
    elif index % 3 == 1:
        edges = [(labels[0], labels[v]) for v in range(1, count)]
    else:
        edges = [(labels[rng.randrange(v)], labels[v]) for v in range(1, count)]
    rng.shuffle(edges)
    return edges


def distances(graph, start):
    distance = {start: 0}
    queue = deque([start])
    while queue:
        a = queue.popleft()
        for b in graph[a]:
            if b not in distance:
                distance[b] = distance[a] + 1
                queue.append(b)
    return distance


def atcoder_dp_subtree(rng, index):
    count = rng.randint(1, 10)
    modulus = rng.choice((2, 6, 97, 1_000_000_000))
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    result = [0] * count
    for size in range(1, count + 1):
        for vertices in combinations(range(count), size):
            chosen = set(vertices)
            queue = [vertices[0]]
            remaining = chosen - {vertices[0]}
            for a in queue:
                following = graph[a] & remaining
                remaining.difference_update(following)
                queue.extend(following)
            if not remaining:
                for v in chosen:
                    result[v] = (result[v] + 1) % modulus
    return lines((count, modulus), *one_based(edges)), result


def cses_tree_distances_ii(rng, index):
    count = 1 if index == 0 else rng.randint(2, 48)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    return lines(count, *one_based(edges)), [sum(distances(graph, v).values()) for v in range(count)]


def fixed_length_paths(rng, index):
    count = rng.randint(2, 42)
    length = rng.choice((1, count, rng.randint(1, count)))
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    pair_count = sum(b > a and d == length for a in range(count)
                     for b, d in distances(graph, a).items())
    return lines((count, length), *one_based(edges)), [pair_count]


def ancestors(parent, vertex):
    chain = []
    while vertex is not None:
        chain.append(vertex)
        vertex = parent[vertex]
    return chain


def dynamic_lca(rng, _):
    count = rng.randint(2, 18)
    parent = [None] * count
    operations, result = [], []
    for step in range(64):
        walk = [ancestors(parent, v) for v in range(count)]
        roots = [v for v in range(count) if parent[v] is None]
        children = [v for v in range(count) if parent[v] is not None]
        if (step % 5 < 2 or not children) and len(roots) > 1:
            child = rng.choice(roots)
            target = rng.choice([v for v in range(count) if walk[v][-1] != child])
            parent[child] = target
            operations.append(("link", child + 1, target + 1))
        elif step % 5 == 2 and children:
            child = rng.choice(children)
            parent[child] = None
            operations.append(("cut", child + 1))
        else:
            a = rng.randrange(count)
            b = rng.choice([v for v in range(count) if walk[v][-1] == walk[a][-1]])
            operations.append(("lca", a + 1, b + 1))
            result.append(next(v + 1 for v in walk[a] if v in walk[b]))
    return lines((count, len(operations)), *operations), result


def path(graph, source, target):
    return ancestors(parents_from(graph, source), target)[::-1]


def heavy_snowfall(rng, index):
    rows, answers = [2], []
    for count in (1 if index % 5 == 0 else 10, rng.randint(2, 17)):
        edges = tree_edges(rng, count, index)
        graph = adjacency(count, edges)
        snow = {tuple(sorted(edge)): 0 for edge in edges}
        rows.extend(((count, 40), *one_based(edges)))
        answer = 0
        for i in range(1, 41):
            a, b, falling = rng.randrange(count), rng.randrange(count), rng.randrange(2)
            rows.append((a + 1, b + 1, falling))
            route = path(graph, a, b)
            removed = 0
            for u, v in zip(route, route[1:]):
                road = tuple(sorted((u, v)))
                removed += snow[road]
                snow[road] = 0
                if falling:
                    for edge in snow:
                        snow[edge] += 1
            answer = (answer + i * removed) % MOD
        answers.append(answer)
    return lines(*rows), answers


def tree_path_affine_sum(rng, index):
    count = 1 if index == 0 else rng.randint(2, 16)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    value = [1] * count
    operations, expected = [], []
    for step in range(60):
        a, b = rng.randrange(count), rng.randrange(count)
        if step % 5 == 0 and count > 1:
            u = rng.choice([v for v in range(count) if graph[v]])
            v = rng.choice(sorted(graph[u]))
            graph[u].remove(v)
            graph[v].remove(u)
            side = set(parents_from(graph, u))
            a = rng.choice(sorted(side))
            b = rng.choice(sorted(set(range(count)) - side))
            graph[a].add(b)
            graph[b].add(a)
            operations.append(("-", u + 1, v + 1, a + 1, b + 1))
            continue
        route = path(graph, a, b)
        amount = rng.choice((0, 1, 10_000, rng.randint(0, 10_000)))
        operation = ("/", "+", "*")[step % 3]
        if operation == "/":
            operations.append(("/", a + 1, b + 1))
            expected.append(sum(value[v] for v in route) % 51061)
        else:
            operations.append((operation, a + 1, b + 1, amount))
            for v in route:
                value[v] = (value[v] + amount if operation == "+" else value[v] * amount) % 51061
    return lines((count, len(operations)), *one_based(edges), *operations), expected


def company_hierarchy(rng, count, index):
    if index % 3 == 0:
        return [None, *range(count - 1)]
    if index % 3 == 1:
        return [None] + [0] * (count - 1)
    return [None] + [rng.randrange(vertex) for vertex in range(1, count)]


def cses_subordinates(rng, index):
    count = 1 if index == 0 else rng.randint(2, 35)
    parent = company_hierarchy(rng, count, index)
    chains = [ancestors(parent, vertex)[1:] for vertex in range(count)]
    expected = [sum(vertex in chain for chain in chains) for vertex in range(count)]
    return lines(count, [v + 1 for v in parent[1:]]), expected


def cses_company_queries(rng, index, *, kth):
    count = 1 if index == 0 else rng.randint(2, 35)
    parent = company_hierarchy(rng, count, index)
    chains = [ancestors(parent, vertex) for vertex in range(count)]
    queries, expected = [], []
    for query in range(20):
        a = 0 if query == 0 else rng.randrange(count)
        if kth:
            levels = rng.choice((1, count, max(1, len(chains[a]) - 1), rng.randint(1, count)))
            queries.append((a + 1, levels))
            expected.append(chains[a][levels] + 1 if levels < len(chains[a]) else -1)
        else:
            b = a if query % 5 == 0 else rng.randrange(count)
            queries.append((a + 1, b + 1))
            expected.append(next(v + 1 for v in chains[a] if v in chains[b]))
    return lines((count, len(queries)), [v + 1 for v in parent[1:]], *queries), expected


def cses_tree_matching(rng, index):
    count = 1 if index == 0 else rng.randint(2, 12)
    edges = tree_edges(rng, count, index)
    best = 0
    for size in range(1, count // 2 + 1):
        if any(len({v for edge in chosen for v in edge}) == 2 * size
               for chosen in combinations(edges, size)):
            best = size
    return lines(count, *one_based(edges)), [best]


def cses_tree_eccentricities(rng, index, *, diameter):
    count = 1 if index == 0 else rng.randint(2, 35)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    expected = [max(distances(graph, vertex).values()) for vertex in range(count)]
    return lines(count, *one_based(edges)), [max(expected)] if diameter else expected


def cses_path_endpoints(rng, index, *, count_paths):
    count = 1 if index == 0 else rng.randint(2, 35)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    queries = [(0, 0), (count - 1, 0), (count - 1, 0)]
    queries.extend((rng.randrange(count), rng.randrange(count)) for _ in range(24))
    if count_paths:
        expected = [0] * count
        for a, b in queries:
            for vertex in path(graph, a, b):
                expected[vertex] += 1
    else:
        expected = [len(path(graph, a, b)) - 1 for a, b in queries]
    return lines((count, len(queries)), *one_based(edges), *one_based(queries)), expected


def cses_dynamic_tree_queries(rng, index, *, query):
    count = 1 if index == 0 else rng.randint(2, 29)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    root_paths = [path(graph, 0, vertex) for vertex in range(count)]
    initial = [rng.choice((1, 10**9, rng.randint(1, 100))) for _ in range(count)]
    current = initial.copy()
    operations, expected = [], []
    for step in range(48):
        vertex = 0 if step < 3 else rng.randrange(count)
        if step % 3 == 1:
            value = rng.choice((1, 10**9, rng.randint(1, 100)))
            operations.append((1, vertex + 1, value))
            current[vertex] = value
        elif query == "path_max":
            other = vertex if step % 7 == 0 else rng.randrange(count)
            operations.append((2, vertex + 1, other + 1))
            expected.append(max(current[v] for v in path(graph, vertex, other)))
        else:
            operations.append((2, vertex + 1))
            if query == "subtree_sum":
                expected.append(sum(value for v, value in enumerate(current) if vertex in root_paths[v]))
            else:
                expected.append(sum(current[v] for v in root_paths[vertex]))
    return lines((count, len(operations)), initial, *one_based(edges), *operations), expected


def cses_distinct_colors(rng, index):
    count = 1 if index == 0 else rng.randint(2, 35)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    colors = [rng.choice((1, 10**9, rng.randint(1, 2 * count))) for _ in range(count)]
    paths = [path(graph, 0, vertex) for vertex in range(count)]
    expected = [len({colors[v] for v in range(count) if root in paths[v]}) for root in range(count)]
    return lines(count, colors, *one_based(edges)), expected


def cses_finding_a_centroid(rng, index):
    count = 1 if index == 0 else rng.randint(2, 35)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)

    def check(output):
        tokens = list(map(int, output.split()))
        if len(tokens) != 1 or not 1 <= tokens[0] <= count:
            raise ValueError("expected one valid centroid vertex")
        removed = tokens[0] - 1
        remaining = set(range(count)) - {removed}
        while remaining:
            pending = [remaining.pop()]
            for vertex in pending:
                neighbors = graph[vertex] & remaining
                pending.extend(neighbors)
                remaining.difference_update(neighbors)
            if 2 * len(pending) > count:
                raise ValueError("deleting the proposed centroid leaves an oversized component")

    return lines(count, *one_based(edges)), check


def cses_fixed_length_paths_ii(rng, index):
    count = 1 if index == 0 else rng.randint(2, 38)
    edges = tree_edges(rng, count, index)
    graph = adjacency(count, edges)
    if index % 4 == 0:
        lower, upper = 1, count
    elif index % 4 == 1:
        lower = upper = rng.randint(1, count)
    elif index % 4 == 2:
        lower, upper = count - 1, count
    else:
        lower, upper = sorted((rng.randint(1, count), rng.randint(1, count)))
    expected = sum(lower <= d <= upper and a < b for a in range(count)
                   for b, d in distances(graph, a).items())
    return lines((count, lower, upper), *one_based(edges)), [expected]
