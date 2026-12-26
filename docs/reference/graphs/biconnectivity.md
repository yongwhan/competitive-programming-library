# Biconnectivity

[Header source](../../../include/graphs/biconnectivity.hpp) · [All reference guides](../../headers.md)

Use on an undirected graph to find bridges, articulation vertices, vertex blocks, and components left after removing bridges.

## API

- `cp::biconnectivity(vertices, edges)` takes endpoint pairs and accepts disconnected graphs.
- The result contains `bridge` flags indexed by input edge, `articulation` flags indexed by vertex, `vertex_blocks`, and `edge_components`.
- An articulation vertex can appear in multiple vertex blocks. Edge components partition the vertices.

## Correctness sketch

A DFS subtree's low-link value is the earliest entry time reachable from it through tree edges followed by a back edge. A child's tree edge is a bridge when the child's low-link value exceeds the parent's entry time. Equality still closes a vertex block, because the child's side can reconnect to the rest only through that parent. DFS roots need at least two children to be articulation vertices. A final traversal without bridges forms the edge components.

## Runnable example

The triangle and the parallel-edge pair are joined by one bridge.

```cpp
#include <iostream>

#include "graphs/biconnectivity.hpp"

int main() {
    const auto result = cp::biconnectivity(5, {{0, 1}, {1, 2}, {2, 0},
                                                {2, 3}, {3, 4}, {3, 4}});
    std::cout << result.bridge[3] << ' ' << result.bridge[4] << '\n';
    std::cout << result.articulation[2] << ' ' << result.articulation[3] << '\n';
    std::cout << result.vertex_blocks.size() << ' ' << result.edge_components.size() << '\n';
}
```

```text
1 0
1 1
3 2
```

## Contest edge cases

- Keep parallel edges as separate input entries. The traversal skips the incoming edge by ID, so the other parallel edge can block a bridge.
- Self-loops are ignored and have false bridge flags. Isolated vertices appear as singleton groups.
- Group order is an implementation detail. Compare membership when testing.
