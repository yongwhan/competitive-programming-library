# Floyd–Warshall all-pairs shortest paths

[Header source](../../../include/graphs/floyd_warshall.hpp) · [All reference guides](../../headers.md)

Precompute distances for a small directed graph and answer each pair query in constant time.

## API

- Pass the vertex count and directed `cp::BellmanFordEdge{from, to, weight}` edges to `cp::floyd_warshall`. Vertices are zero-based. For undirected input, insert both directions.
- `result.distance[u][v]` is an optional signed 64-bit value. An empty value with `result.negative_infinite[u][v] == false` means unreachable. A true flag means a negative cycle can be reached from `u` and can reach `v`.
- Setup takes `O(V³ + E)` time and `O(V²)` extra space. A query takes `O(1)`.

## Correctness sketch

The matrix starts with the cheapest direct edge for each pair and a zero-length walk at each vertex. A relaxation through pivot `k` combines two walks whose internal vertices were processed earlier. A pivot with negative diagonal already has a negative closed walk, so the relaxation defers it. A negative cycle must encounter a deferred pivot at or before its last vertex is processed, since by then the earlier vertices suffice to construct that closed walk. A pair with a finite distance cannot use any deferred pivot on a route, so deferring those pivots preserves its distance. A second pass admits the deferred pivots for reachability. Every route newly admitted this way can use a negative closed walk, so its distance has no finite lower bound.

## Runnable example

```cpp
#include <iostream>
#include "graphs/floyd_warshall.hpp"

int main() {
    const auto result = cp::floyd_warshall(
        5, {{0, 1, 8}, {0, 2, 4}, {2, 1, -2}, {0, 3, 0}, {3, 3, -1}});
    std::cout << *result.distance[0][1] << ' '
              << result.negative_infinite[0][3] << ' '
              << result.distance[0][4].has_value() << '\n';
}
```

```text
2 1 0
```

## Contest edge cases

- Parallel edges use their minimum weight. A vertex has distance zero to itself unless it can travel through a negative cycle and return.
- A negative undirected edge creates a negative closed walk by going along it and back.
- Attempted relaxation sums must fit in signed 64 bits. An out-of-range sum throws `std::overflow_error`, even if an alternative route would fit. Both signed limits can be exact finite results.
- For a single source on a large graph, start with [Dijkstra](shortest_paths.md) for nonnegative weights or [Bellman–Ford](bellman_ford.md) for signed weights. See the [CSES adapter](../../../examples/judges/cses_shortest_routes_ii.cpp) for a small graph with many pair queries.
