# Route connectivity and mandatory vertices

[Header source](../../../include/graphs/route_connectivity.hpp) · [All reference guides](../../headers.md)

Answer vertex deletion reachability, find unavoidable vertices, and count arcs for reachability requests.

## API

- `VertexAvoidance(n, edges).reachable(a, b, forbidden)` answers deletion queries in a connected undirected graph.
- `unavoidable_route_vertices(graph, start, finish)` lists mandatory vertices on directed routes. The shortest-route variant `unavoidable_shortest_route_vertices` accepts weighted adjacency lists.
- `minimum_reachability_connection_count(requests)` counts the fewest arcs needed to realize all directed requests.

## Correctness sketch

An articulation vertex separates two vertices exactly when it lies on their path in the block incidence tree. In a directed graph, the target’s dominator ancestors give the mandatory vertices. For shortest paths, keep only tight edges from the start before building the dominator tree. In reachability requests, a weak component with k vertices can use a topological chain of k−1 arcs if acyclic, or a directed cycle of k arcs if any distinct vertices must reach each other. Combining weak components cannot improve that sum.

## Runnable example

```cpp
#include <iostream>

#include "graphs/route_connectivity.hpp"

int main() {
    const cp::VertexAvoidance graph(3, {{0, 1}, {1, 2}});
    std::cout << graph.reachable(0, 2, 1) << ' ' << graph.reachable(0, 1, 2) << '\n';
}
```

```text
0 1
```

## Contest edge cases

A forbidden endpoint always makes the query false. Deletion queries take O(log(n+1)) after block and ancestor preprocessing. The mandatory vertex lists include both reachable endpoints and are sorted. The shortest-route variant adds one Dijkstra run.
