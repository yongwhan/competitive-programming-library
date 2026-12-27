#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check selected standalone submissions against small independent models."""

import argparse
from collections import deque
from functools import lru_cache
from itertools import combinations
import random
import subprocess


def make_graph(rng, directed):
    count = rng.randrange(2, 9)
    candidates = [(a, b) for a in range(1, count + 1) for b in range(1, count + 1)
                  if (a != b if directed else a < b)]
    density = rng.random()
    edges = [(a, b) for a, b in candidates if rng.random() < density]
    rng.shuffle(edges)
    return count, edges


def shortest_path(count, edges):
    missing = count + 1
    distance = [[missing] * count for _ in range(count)]
    for i in range(count):
        distance[i][i] = 0
    for a, b in edges:
        distance[a - 1][b - 1] = distance[b - 1][a - 1] = 1
    for k in range(count):
        for i in range(count):
            for j in range(count):
                distance[i][j] = min(distance[i][j], distance[i][k] + distance[k][j])
    return None if distance[0][-1] == missing else distance[0][-1]


def minimum_cut(count, edges, directed):
    def capacity(mask):
        def selected(vertex):
            return (mask >> (vertex - 1)) & 1
        if directed:
            return sum(selected(a) and not selected(b) for a, b in edges)
        return sum(selected(a) != selected(b) for a, b in edges)

    return min(capacity(mask) for mask in range(1, 1 << (count - 1), 2))


def check_path(path, count, available):
    assert path and path[0] == 1 and path[-1] == count, "wrong path endpoints"
    assert len(set(path)) == len(path), "path repeats a vertex"
    for edge in zip(path, path[1:]):
        assert edge in available, f"missing or reused arc {edge}"
        available.remove(edge)


def routes(count, edges, output):
    tokens = list(map(int, output.split()))
    assert tokens, "missing route count"
    assert tokens[0] == minimum_cut(count, edges, True), "wrong maximum route count"
    available = set(edges)
    cursor = 1
    for _ in range(tokens[0]):
        assert cursor < len(tokens), "missing path length"
        size = tokens[cursor]
        end = cursor + 1 + size
        assert 2 <= size <= count and end <= len(tokens), "invalid path length"
        check_path(tokens[cursor + 1:end], count, available)
        cursor = end
    assert cursor == len(tokens), "extra output"


def chase(count, edges, output):
    tokens = list(map(int, output.split()))
    assert tokens, "missing cut size"
    size = tokens[0]
    assert size == minimum_cut(count, edges, False), "wrong minimum cut size"
    assert len(tokens) == 1 + 2 * size, "wrong edge count"
    remaining = set(edges)
    for i in range(1, len(tokens), 2):
        edge = tuple(sorted(tokens[i:i + 2]))
        assert edge in remaining, f"missing or repeated edge {edge}"
        remaining.remove(edge)
    assert shortest_path(count, remaining) is None, "reported edges do not separate endpoints"


def message(count, edges, output):
    length = shortest_path(count, edges)
    tokens = output.split()
    if length is None:
        assert tokens == ["IMPOSSIBLE"], "reported a path in a disconnected graph"
        return
    assert tokens and int(tokens[0]) == len(tokens) - 1 == length + 1, "wrong shortest route length"
    check_path(list(map(int, tokens[1:])), count, set(edges) | {(b, a) for a, b in edges})


def interval_merge(values):
    @lru_cache(None)
    def cost(begin, end):
        if end - begin < 2:
            return 0
        return sum(values[begin:end]) + min(cost(begin, k) + cost(k, end)
                                           for k in range(begin + 1, end))

    return cost(0, len(values))


def partition(values, groups):
    return min(sum(sum(values[a:b]) ** 2
                   for a, b in zip((0, *cuts), (*cuts, len(values))))
               for cuts in combinations(range(1, len(values)), groups - 1))


def steiner_case(rng):
    count = rng.randrange(1, 32)
    tree = [[] for _ in range(count)]
    edges = [(rng.randrange(v), v) for v in range(1, count)]
    for a, b in edges:
        tree[a].append(b)
        tree[b].append(a)
    terminals = sorted(rng.sample(range(count), rng.randrange(1, count + 1)))
    selected = set(terminals)
    degrees = list(map(len, tree))
    leaves = deque(v for v in range(count) if degrees[v] == 1 and v not in selected)
    remaining = count
    while leaves:
        leaf = leaves.popleft()
        remaining -= 1
        degrees[leaf] = 0
        for other in tree[leaf]:
            if degrees[other] > 0:
                degrees[other] -= 1
                if degrees[other] == 1 and other not in selected:
                    leaves.append(other)

    rng.shuffle(edges)
    data = f"{count} {len(terminals)}\n"
    data += "".join(f"{a + 1} {b + 1}\n" for a, b in edges)
    data += " ".join(str(v + 1) for v in terminals) + "\n"
    return data, remaining


def run(name, binary, repeats):
    rng = random.Random(80881)
    graph_checks = {"distinct_routes": routes, "police_chase": chase, "message_route": message}
    for case in range(repeats):
        graph_check = graph_checks.get(name)
        if graph_check:
            count, edges = make_graph(rng, name == "distinct_routes")
            if case == 0:
                count, edges = 4, [(1, 2), (1, 3), (2, 4), (3, 4)]
            elif case == 1:
                count, edges = 2, []
            data = f"{count} {len(edges)}\n" + "".join(f"{a} {b}\n" for a, b in edges)
        elif name == "atcoder_minimum_steiner_tree":
            data, expected = steiner_case(rng)
        else:
            count = rng.randrange(1, 10)
            values = [rng.randrange(1, 16) for _ in range(count)]
            if name == "cses_knuth_division":
                expected = interval_merge(values)
                data = f"{count}\n"
            else:
                groups = rng.randrange(1, count + 1)
                expected = partition(values, groups)
                data = f"{count} {groups}\n"
            data += " ".join(map(str, values)) + "\n"
        output = subprocess.run([binary], text=True, input=data, stdout=subprocess.PIPE,
                                check=True, timeout=5).stdout
        try:
            if graph_check:
                graph_check(count, edges, output)
            else:
                assert output.split() == [str(expected)], f"expected optimal cost {expected}"
        except (AssertionError, ValueError) as error:
            raise ValueError(f"{name} oracle case {case}: {error}\nInput:\n{data}Output:\n{output}") from error
    print(f"{name}: {repeats} semantic oracle cases passed.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("name", choices=("distinct_routes", "police_chase", "message_route",
                                         "cses_knuth_division", "cses_subarray_squares",
                                         "atcoder_minimum_steiner_tree"))
    parser.add_argument("binary")
    args = parser.parse_args()
    run(args.name, args.binary, 48)


if __name__ == "__main__":
    main()
