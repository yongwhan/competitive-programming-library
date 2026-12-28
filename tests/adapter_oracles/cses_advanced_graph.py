# SPDX-License-Identifier: MIT
"""Independent small-instance answers and witness validation for CSES Advanced Graph Problems."""

from collections import Counter, deque
from functools import lru_cache
from itertools import combinations, permutations, product

from .common import lines


def yes(value):
    return "YES" if value else "NO"


class Input:
    def __init__(self, data):
        self.tokens = iter(map(int, data.split()))

    def integer(self):
        return next(self.tokens)

    def row(self, size):
        return tuple(self.integer() for _ in range(size))

    def edges(self, count, width=2):
        return [self.row(width) for _ in range(count)]


def adjacency(n, edges, directed=False):
    graph = [set() for _ in range(n + 1)]
    for a, b in edges:
        graph[a].add(b)
        if not directed:
            graph[b].add(a)
    return graph


def distances(graph, root, forbidden=None):
    if root == forbidden:
        return {}
    distance = {root: 0}
    pending = [root]
    for v in pending:
        for other in graph[v]:
            if other not in distance and other != forbidden:
                distance[other] = distance[v] + 1
                pending.append(other)
    return distance


def component_count(graph):
    pending = set(range(1, len(graph)))
    count = 0
    while pending:
        pending.difference_update(distances(graph, next(iter(pending))))
        count += 1
    return count


def all_distances(n, arcs, forbidden=None):
    infinite = 10**30
    table = [[infinite] * (n + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        if i != forbidden:
            table[i][i] = 0
    for a, b, cost in arcs:
        if forbidden not in (a, b):
            table[a][b] = min(table[a][b], cost)
    for k, row in enumerate(table[1:], 1):
        for a in range(1, n + 1):
            for b in range(1, n + 1):
                table[a][b] = min(table[a][b], table[a][k] + row[b])
    return table


def token_answer(output, expected):
    assert output.split() == list(map(str, expected)), f"expected {expected}"


def edge_tokens(n, output, count=None):
    values = list(map(int, output.split()))
    if count is None:
        assert values, "missing edge count"
        count = values.pop(0)
    assert count * 2 == len(values), "wrong edge count"
    edges = list(zip(values[::2], values[1::2]))
    assert all(1 <= a <= n and 1 <= b <= n and a != b for a, b in edges), "invalid edge"
    return edges


def check_nearest_shops(data, output):
    n, m, k = data.row(3)
    shops = data.row(k)
    graph = adjacency(n, data.edges(m))
    reach = {shop: distances(graph, shop) for shop in shops}
    token_answer(output, [min((reach[s][v] for s in shops if s != v and v in reach[s]), default=-1)
                          for v in range(1, n + 1)])


def check_prufer_code(data, output):
    n = data.integer()
    code = data.row(n - 2)
    edges = edge_tokens(n, output, n - 1)
    graph = adjacency(n, edges)
    assert len(distances(graph, 1)) == n, "edges do not form a tree"
    actual = []
    for _ in code:
        leaf = next(v for v in range(1, n + 1) if len(graph[v]) == 1)
        parent = graph[leaf].pop()
        graph[parent].remove(leaf)
        actual.append(parent)
    assert tuple(actual) == code, "re-encoding produced a different Prüfer code"


def check_tree_traversals(data, output):
    n = data.integer()
    preorder, inorder = data.row(n), data.row(n)

    def traverse(before, within):
        if not before:
            return []
        root = before[0]
        end = within.index(root)
        return traverse(before[1:end + 1], within[:end]) + traverse(before[end + 1:], within[end + 1:]) + [root]

    token_answer(output, traverse(preorder, inorder))


def check_course_schedule_ii(data, output):
    n, m = data.row(2)
    edges = data.edges(m)
    candidates = []
    for order in permutations(range(1, n + 1)):
        pos = [order.index(v) for v in range(1, n + 1)]
        if all(pos[a - 1] < pos[b - 1] for a, b in edges):
            candidates.append((pos, order))
    token_answer(output, min(candidates)[1])


def oriented(n, edges, output):
    arcs = edge_tokens(n, output, len(edges))
    assert Counter(tuple(sorted(e)) for e in arcs) == Counter(tuple(sorted(e)) for e in edges), "wrong edges"
    return arcs


def check_acyclic_graph_edges(data, output):
    n, m = data.row(2)
    arcs = oriented(n, data.edges(m), output)
    graph = adjacency(n, arcs, directed=True)
    reachable = [distances(graph, v) for v in range(1, n + 1)]
    assert all(a not in reachable[b - 1] for a, b in arcs), "directed cycle"


def check_strongly_connected_edges(data, output):
    n, m = data.row(2)
    edges = data.edges(m)
    if output.split() == ["IMPOSSIBLE"]:
        connected = lambda es: len(distances(adjacency(n, es), 1)) == n
        assert not connected(edges) or any(not connected(edges[:i] + edges[i + 1:]) for i in range(m))
        return
    graph = adjacency(n, oriented(n, edges, output), directed=True)
    assert all(len(distances(graph, root)) == n for root in range(1, n + 1)), "orientation is not strong"


def check_even_outdegree_edges(data, output):
    n, m = data.row(2)
    edges = data.edges(m)
    if output.split() == ["IMPOSSIBLE"]:
        graph = adjacency(n, edges)
        assert any(sum(a in distances(graph, v) for a, _ in edges) % 2 for v in range(1, n + 1))
        return
    arcs = oriented(n, edges, output)
    assert all(degree % 2 == 0 for degree in Counter(a for a, _ in arcs).values()), "odd outdegree"


def check_graph_girth(data, output):
    n, m = data.row(2)
    edges = data.edges(m)
    best = m + 1
    for i, (a, b) in enumerate(edges):
        rest = adjacency(n, edges[:i] + edges[i + 1:])
        best = min(best, distances(rest, a).get(b, m) + 1)
    token_answer(output, [best if best <= m else -1])


def check_fixed_length_walk_queries(data, output):
    n, m, q = data.row(3)
    graph = adjacency(n, data.edges(m))
    answer = []
    for a, b, length in data.edges(q, 3):
        # Detect repetitions of the full reachable set even for huge lengths.
        state, seen, step = frozenset({a}), {}, 0
        while step < length:
            if state in seen:
                cycle = step - seen[state]
                skip = (length - step) // cycle
                if skip:
                    step += skip * cycle
                    continue
            seen[state] = step
            state = frozenset(to for v in state for to in graph[v])
            step += 1
        answer.append(yes(b in state))
    token_answer(output, answer)


def check_transfer_speeds_sum(data, output):
    n = data.integer()
    graph = [[] for _ in range(n + 1)]
    for a, b, weight in data.edges(n - 1, 3):
        graph[a].append((b, weight))
        graph[b].append((a, weight))
    total = 0
    for root in range(1, n + 1):
        pending = [(root, 0, 10**30)]
        for v, parent, speed in pending:
            if v > root:
                total += speed
            pending.extend((to, v, min(speed, weight)) for to, weight in graph[v] if to != parent)
    token_answer(output, [total])


def spanning_trees(n, edges):
    for chosen in combinations(range(len(edges)), n - 1):
        cost = sum(edges[e][2] for e in chosen)
        graph = adjacency(n, [edges[e][:2] for e in chosen])
        if len(distances(graph, 1)) == n:
            yield cost, set(chosen)


def read_spanning_trees(data, with_queries=False):
    n, m = data.row(2)
    q = data.integer() if with_queries else 0
    trees = list(spanning_trees(n, data.edges(m, 3)))
    return m, q, trees, min(cost for cost, _ in trees)


def check_mst_edge_check(data, output):
    m, _, trees, best = read_spanning_trees(data)
    token_answer(output, [yes(any(i in selected for cost, selected in trees if cost == best)) for i in range(m)])


def check_mst_edge_set_check(data, output):
    _, q, trees, best = read_spanning_trees(data, True)
    solutions = [selected for cost, selected in trees if cost == best]
    answer = []
    for _ in range(q):
        wanted = {i - 1 for i in data.row(data.integer())}
        answer.append(yes(any(wanted <= selected for selected in solutions)))
    token_answer(output, answer)


def check_mst_edge_cost(data, output):
    m, _, trees, _ = read_spanning_trees(data)
    token_answer(output, [min(cost for cost, selected in trees if i in selected) for i in range(m)])


def check_network_breakdown(data, output):
    n, m, k = data.row(3)
    graph = adjacency(n, data.edges(m))
    answer = []
    for a, b in data.edges(k):
        graph[a].remove(b)
        graph[b].remove(a)
        answer.append(component_count(graph))
    token_answer(output, answer)


def coin_checks(data, output, all_coins):
    n, q = data.row(2)
    coins = data.row(n)
    graph = adjacency(n, data.edges(n - 1))
    masks = [0] + [((1 << i) if all_coins else 1) if coin else 0 for i, coin in enumerate(coins)]
    target = sum(masks) if all_coins else 1
    answer = []
    for a, b in data.edges(q):
        pending = [(a, masks[a], 0)]
        seen = {(a, masks[a])}
        for v, collected, length in pending:
            if v == b and collected == target:
                answer.append(length)
                break
            for to in graph[v]:
                key = (to, collected | masks[to])
                if key in seen:
                    continue
                seen.add(key)
                pending.append((*key, length + 1))
    token_answer(output, answer)


def check_tree_coin_collecting_i(data, output):
    coin_checks(data, output, False)


def check_tree_coin_collecting_ii(data, output):
    coin_checks(data, output, True)


def isomorphism_checks(data, output, rooted):
    answers = []
    for _ in range(data.integer()):
        n = data.integer()
        first, second = data.edges(n - 1), data.edges(n - 1)
        a, b = adjacency(n, first), adjacency(n, second)
        if sorted(map(len, a)) != sorted(map(len, b)):
            answers.append("NO")
            continue
        target = {tuple(sorted(edge)) for edge in second}
        candidates = permutations(range(2, n + 1) if rooted else range(1, n + 1))
        possible = False
        for labeling in candidates:
            mapping = (0, 1, *labeling) if rooted else (0, *labeling)
            if all(len(a[i]) == len(b[mapping[i]]) for i in range(1, n + 1)):
                if {tuple(sorted((mapping[u], mapping[v]))) for u, v in first} == target:
                    possible = True
                    break
        answers.append(yes(possible))
    token_answer(output, answers)


def check_tree_isomorphism_i(data, output):
    isomorphism_checks(data, output, True)


def check_tree_isomorphism_ii(data, output):
    isomorphism_checks(data, output, False)


@lru_cache(None)
def all_small_route_networks(n):
    edges = [(a, b) for a in range(1, n + 1) for b in range(1, n + 1) if a != b]
    networks = []
    for length in range(n + 1):
        for chosen in combinations(edges, length):
            graph = adjacency(n, chosen, directed=True)
            reach = {(a, b) for a in range(1, n + 1) for b in distances(graph, a)}
            networks.append((length, reach))
    return networks


def check_flight_route_requests(data, output):
    n, m = data.row(2)
    requests = set(data.edges(m))
    token_answer(output, [next(cost for cost, reach in all_small_route_networks(n) if requests <= reach)])


def check_critical_cities(data, output):
    n, m = data.row(2)
    graph = adjacency(n, data.edges(m), directed=True)
    mandatory = [v for v in range(1, n + 1) if n not in distances(graph, 1, v)]
    token_answer(output, [len(mandatory), *mandatory])


def check_visiting_cities(data, output):
    n, m = data.row(2)
    arcs = data.edges(m, 3)
    best = all_distances(n, arcs)[1][n]
    mandatory = [v for v in range(1, n + 1) if all_distances(n, arcs, v)[1][n] > best]
    token_answer(output, [len(mandatory), *mandatory])


def check_graph_coloring(data, output):
    n, m = data.row(2)
    edges = data.edges(m)
    graph = adjacency(n, edges)
    count, *colors = map(int, output.split())
    assert len(colors) == n and all(1 <= c <= count for c in colors), "invalid coloring format"
    assert all(colors[a - 1] != colors[b - 1] for a, b in edges), "monochromatic edge"

    def possible(vertex, bound, available):
        if vertex > n:
            return True
        blocked = {available[i] for i in graph[vertex] if i < vertex}
        return any(possible(vertex + 1, bound, (*available, color)) for color in range(bound)
                   if color not in blocked)

    assert not possible(1, count - 1, (None,)), "fewer colors suffice"


def check_bus_companies(data, output):
    n, m = data.row(2)
    costs = data.row(m)
    arcs = []
    for cost in costs:
        cities = data.row(data.integer())
        arcs.extend((a, b, cost) for a, b in product(cities, repeat=2) if a != b)
    token_answer(output, all_distances(n, arcs)[1][1:])


def check_split_into_two_paths(data, output):
    n, m = data.row(2)
    edges = set(data.edges(m))
    if output.split() == ["NO"]:
        @lru_cache(None)
        def path_ends(mask):
            if mask == 0:
                return {0}
            result = set()
            for v in range(1, n + 1):
                if mask >> (v - 1) & 1:
                    prev = path_ends(mask ^ (1 << (v - 1)))
                    if any(u == 0 or (u, v) in edges for u in prev):
                        result.add(v)
            return result

        full = (1 << n) - 1
        assert not any(path_ends(mask) and path_ends(full ^ mask) for mask in range(full + 1))
        return
    first, *tokens = output.split()
    assert first == "YES", "expected YES or NO"
    candidate = Input(" ".join(tokens))
    a, b = candidate.row(candidate.integer()), candidate.row(candidate.integer())
    assert next(candidate.tokens, None) is None and sorted(a + b) == list(range(1, n + 1))
    assert all(edge in edges for path in (a, b) for edge in zip(path, path[1:])), "invalid path edge"


def check_network_renovation(data, output):
    n = data.integer()
    edges = data.edges(n - 1)
    added = edge_tokens(n, output)
    tree = adjacency(n, edges)
    assert len(added) == (1 + sum(len(row) == 1 for row in tree)) // 2, "nonminimum edge count"
    all_edges = edges + added
    normalized = {tuple(sorted(edge)) for edge in all_edges}
    assert len(normalized) == len(all_edges), "duplicate connection"
    for i in range(len(all_edges)):
        graph = adjacency(n, all_edges[:i] + all_edges[i + 1:])
        assert len(distances(graph, 1)) == n, "a single edge still disconnects the graph"


def check_forbidden_cities(data, output):
    n, m, q = data.row(3)
    graph = adjacency(n, data.edges(m))
    token_answer(output, [yes(b in distances(graph, a, forbidden)) for a, b, forbidden in data.edges(q, 3)])


def check_creating_offices(data, output):
    n, separation = data.row(2)
    graph = adjacency(n, data.edges(n - 1))
    distance = [None] + [distances(graph, v) for v in range(1, n + 1)]
    count, *offices = map(int, output.split())
    assert count == len(set(offices)) == len(offices) and all(1 <= v <= n for v in offices)
    assert all(distance[a][b] >= separation for a, b in combinations(offices, 2)), "offices are too close"
    assert not any(all(distance[a][b] >= separation for a, b in combinations(chosen, 2))
                   for chosen in combinations(range(1, n + 1), count + 1)), "more offices can be placed"


def check_new_flight_routes(data, output):
    n, m = data.row(2)
    edges = data.edges(m)
    added = edge_tokens(n, output)
    graph = adjacency(n, edges, directed=True)
    reach = [None] + [distances(graph, v) for v in range(1, n + 1)]
    parts = {v: min(u for u in reach[v] if v in reach[u]) for v in range(1, n + 1)}
    vertices = set(parts.values())
    incoming, outgoing = set(), set()
    for a, b in edges:
        if parts[a] != parts[b]:
            incoming.add(parts[b])
            outgoing.add(parts[a])
    minimum = max(len(vertices - incoming), len(vertices - outgoing)) if len(vertices) > 1 else 0
    assert len(added) == minimum, f"expected {minimum} new routes"
    new_graph = adjacency(n, edges + added, directed=True)
    assert all(len(distances(new_graph, v)) == n for v in range(1, n + 1)), "graph is not strongly connected"


def random_tree(rng, n):
    labels = rng.sample(range(1, n + 1), n)
    return [(labels[i], labels[rng.randrange(i)]) for i in range(1, n)]


def random_edges(rng, n, directed=False, connected=False):
    candidates = ([(a, b) for a in range(1, n + 1) for b in range(1, n + 1) if a != b]
                  if directed else list(combinations(range(1, n + 1), 2)))
    edges = {tuple(sorted(edge)) for edge in random_tree(rng, n)} if connected else set()
    density = rng.random()
    edges.update(edge for edge in candidates if rng.random() < density)
    shuffled = sorted(edges)
    rng.shuffle(shuffled)
    return shuffled


def binary_tree_traversals(rng, labels):
    if not labels:
        return (), ()
    root = labels[0]
    pivot = rng.randrange(1, len(labels) + 1)
    pre_left, in_left = binary_tree_traversals(rng, labels[1:pivot])
    pre_right, in_right = binary_tree_traversals(rng, labels[pivot:])
    return (root, *pre_left, *pre_right), (*in_left, root, *in_right)


def generate(slug, rng, case):
    n = rng.randint(2, 8)
    if slug == "nearest_shops":
        edges = random_edges(rng, n)
        shops = rng.sample(range(1, n + 1), rng.randint(1, n))
        return lines((n, len(edges), len(shops)), shops, *edges)
    if slug == "prufer_code":
        n = rng.randint(3, 15)
        return lines(n, rng.choices(range(1, n + 1), k=n - 2))
    if slug == "tree_traversals":
        preorder, inorder = binary_tree_traversals(rng, rng.sample(range(1, n + 1), n))
        return lines(n, preorder, inorder)
    if slug in {"course_schedule_ii", "split_into_two_paths"}:
        if slug == "course_schedule_ii":
            n = min(n, 7)
        order = rng.sample(range(1, n + 1), n)
        density = rng.random()
        edges = [edge for edge in combinations(order, 2) if rng.random() < density]
        if slug == "course_schedule_ii" and not edges:
            edges = [tuple(order[:2])]
        return lines((n, len(edges)), *edges)
    if slug in {"acyclic_graph_edges", "strongly_connected_edges", "even_outdegree_edges", "graph_girth",
                "graph_coloring"}:
        if slug == "graph_coloring":
            n = min(n, 7)
        edges = random_edges(rng, n)
        if not edges and slug != "graph_coloring":
            edges = [(1, 2)]
        return lines((n, len(edges)), *edges)
    if slug in {"fixed_length_walk_queries", "forbidden_cities", "network_breakdown"}:
        edges = random_edges(rng, n, connected=True)
        if slug == "fixed_length_walk_queries":
            queries = [(rng.randint(1, n), rng.randint(1, n), rng.choice([0, 1, rng.randint(2, 35), 10**9]))
                       for _ in range(9)]
        elif slug == "forbidden_cities":
            queries = [tuple(rng.choices(range(1, n + 1), k=3)) for _ in range(10)]
        else:
            removed = rng.sample(edges, rng.randint(1, len(edges)))
            queries = [edge if rng.randrange(2) else edge[::-1] for edge in removed]
        return lines((n, len(edges), len(queries)), *edges, *queries)
    if slug in {"transfer_speeds_sum", "network_renovation", "creating_offices"}:
        if slug == "network_renovation":
            n = max(n, 3)
        edges = random_tree(rng, n)
        if slug == "transfer_speeds_sum":
            return lines(n, *((a, b, rng.choice([1, 2, 3, 10**6])) for a, b in edges))
        if slug == "creating_offices":
            return lines((n, rng.randint(1, n)), *edges)
        return lines(n, *edges)
    if slug in {"mst_edge_check", "mst_edge_set_check", "mst_edge_cost"}:
        n = min(n, 6)
        edges = [(a, b, rng.choice([1, 1, 2, 2, 10**9]))
                 for a, b in random_edges(rng, n, connected=True)]
        m = len(edges)
        if slug != "mst_edge_set_check":
            return lines((n, m), *edges)
        order = rng.sample(range(1, m + 1), m)
        queries = []
        while order:
            size = rng.randint(1, min(len(order), 3))
            queries.extend((size, order[:size]))
            del order[:size]
        return lines((n, m, len(queries) // 2), *edges, *queries)
    if slug in {"tree_coin_collecting_i", "tree_coin_collecting_ii"}:
        edges = random_tree(rng, n)
        marked = [rng.randrange(2) for _ in range(n)]
        marked[rng.randrange(n)] = 1
        queries = [tuple(rng.choices(range(1, n + 1), k=2)) for _ in range(6)]
        return lines((n, len(queries)), marked, *edges, *queries)
    if slug in {"tree_isomorphism_i", "tree_isomorphism_ii"}:
        n = min(n, 7)
        tree = random_tree(rng, n)
        labels = rng.sample(range(2, n + 1), n - 1) if case % 3 == 0 else rng.sample(range(1, n + 1), n)
        permutation = [0, 1, *labels] if case % 3 == 0 else [0, *labels]
        second = ([(permutation[b], permutation[a]) for a, b in reversed(tree)]
                  if case % 3 != 1 else random_tree(rng, n))
        return lines(1, n, *tree, *second)
    if slug == "flight_route_requests":
        n = min(n, 4)
        edges = random_edges(rng, n, directed=True)
        if not edges:
            edges = [(1, 2)]
        return lines((n, len(edges)), *edges)
    if slug in {"critical_cities", "visiting_cities", "new_flight_routes"}:
        edges = random_edges(rng, n, directed=True)
        if slug != "new_flight_routes":
            order = [1, *rng.sample(range(2, n), rng.randrange(n - 1)), n]
            edges = list(dict.fromkeys([*edges, *zip(order, order[1:])]))
        if not edges:
            edges = [(1, 2)]
        if slug == "visiting_cities":
            weighted = [(a, b, rng.choice([1, 2, 3, 10**9])) for a, b in edges]
            return lines((n, len(weighted)), *weighted)
        return lines((n, len(edges)), *edges)
    if slug == "bus_companies":
        companies = [rng.sample(range(1, n + 1), rng.randint(2, n)) for _ in range(rng.randint(1, 8))]
        companies.append(list(range(1, n + 1)))
        costs = [rng.choice([1, 3, 10**9]) for _ in companies]
        return lines((n, len(companies)), costs, *(row for cities in companies for row in (len(cities), cities)))
    raise ValueError(f"unknown Advanced Graph Problems adapter {slug}")


def validate(slug, data, output):
    globals()[f"check_{slug}"](Input(data), output)


def oracle(slug, rng, case):
    data = generate(slug, rng, case)
    return data, lambda output: validate(slug, data, output)
