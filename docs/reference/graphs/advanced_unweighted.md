# Unweighted distances, girth, and two-path covers

[Header source](../../../include/graphs/advanced_unweighted.hpp) · [All reference guides](../../headers.md)

Run source-aware BFS, query the girth or exact-length walks, and construct priority orders or two-path covers.

## API

- `distances_to_other_sources(graph, sources)` finds the closest marked vertex other than the query vertex. Return −1 when missing.
- `earliest_vertex_topological_order(graph)` minimizes the vector of positions of vertices 0, 1, and onward.
- `undirected_girth(graph)` returns the minimum cycle length or −1 for a simple undirected forest.
- `exact_length_walks(graph, queries)` answers batched undirected walk queries. Lengths must be nonnegative.
- `split_into_two_dag_paths(graph)` returns two disjoint directed paths covering the graph, with an optional empty path. The topological routines return an empty optional when no answer exists.

## Correctness sketch

Multi-source BFS stores up to two distinct source labels at each vertex. The girth routine runs BFS from each root and checks non-tree edges. For exact lengths, BFS on (vertex, parity) finds the shortest walk of the requested parity. Traversing an edge back and forth adds two moves whenever the start is not isolated.

For the position-priority order, place the largest available sink last repeatedly. For a two-path cover, scan any topological order and track the possible other endpoint while one path ends at the latest vertex. An edge from that latest vertex preserves the current states, and an edge from any other reachable endpoint creates a state where the old latest vertex is the other endpoint. Generation counters discard invalid states together. Recorded switches reconstruct the paths.

## Runnable example

```cpp
#include <iostream>

#include "graphs/advanced_unweighted.hpp"

int main() {
    std::cout << cp::undirected_girth({{1, 2}, {0, 2}, {0, 1}}) << '\n';
}
```

```text
3
```

## Contest edge cases

Source-aware distances and two-path covers take O(n+m) time. The priority order takes O(m+n log(n+1)). Girth and walk queries take O(n(n+m)) in the worst case, plus O(q) for walk queries. A disconnected or isolated vertex still allows its own zero-length walk.

`for_each_triangle(graph, emit)` calls `emit(u, v, w)` once per triangle of a simple undirected graph. It orients edges by degree, breaking ties by vertex index, and intersects forward neighborhoods. For `n` vertices and `m` edges it uses `O(n + m sqrt(m))` time and `O(n + m)` auxiliary space. See [Enumerate Triangles](../../verification.md#enumerate-triangles).
