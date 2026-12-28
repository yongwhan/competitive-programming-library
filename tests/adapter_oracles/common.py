# SPDX-License-Identifier: MIT

MOD = 1_000_000_007


def lines(*rows):
    return "\n".join(str(row) if isinstance(row, (str, int)) else " ".join(map(str, row))
                     for row in rows) + "\n"


def adjacency(size, edges):
    graph = [set() for _ in range(size)]
    for a, b in edges:
        graph[a].add(b)
        graph[b].add(a)
    return graph


def parents_from(graph, start):
    parents = {start: None}
    queue = [start]
    for a in queue:
        for b in sorted(graph[a]):
            if b not in parents:
                parents[b] = a
                queue.append(b)
    return parents


def one_based(edges):
    return [(a + 1, b + 1, *weight) for a, b, *weight in edges]
