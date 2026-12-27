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
