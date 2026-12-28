# Eulerian walk from a fixed start

[Header source](../../../include/graphs/eulerian_walk.hpp) · [All reference guides](../../headers.md)

Use a given start to traverse each edge exactly once in directed or undirected adjacency lists.

## API

Call `cp::eulerian_walk(adj, edge_count, start)` with adjacency entries `{destination, edge_id}`. IDs range from zero through `edge_count-1`. Store each directed edge once and each undirected edge twice under the same ID, including loops. A successful result contains the vertices and original edge IDs in order. An empty result indicates that a walk cannot start at the given vertex. Use [Eulerian traversal](eulerian_trail.md) to build the adjacency and select the start from endpoint pairs.

## Correctness sketch

The stack records a traversal prefix. Pop a vertex when its outgoing choices run out, recording its incoming edge. Reading these records backwards splices completed cycles into the route. Each recorded incoming edge must connect to the vertex popped next. The edge count detects unreachable edges.

## Runnable example

```cpp
#include <iostream>
#include "graphs/eulerian_walk.hpp"

int main() {
    cp::EulerAdjacency adj{{{1, 0}}, {{0, 0}, {2, 1}}, {{1, 1}}};
    auto trail = cp::eulerian_walk(adj, 2, 0);
    for (auto v : trail->vertices) std::cout << v;
    std::cout << '\n';
}
```

```text
012
```

## Contest edge cases

- An isolated start can only produce a walk if the graph has no edges.
- A loop uses one edge ID. Parallel edges must have distinct IDs.
- Both time and extra space are O(V + E).
