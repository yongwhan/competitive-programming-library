# Dijkstra shortest paths

[Header source](../../../include/graphs/shortest_paths.hpp) · [All reference guides](../../headers.md)

Use for single-source shortest paths with nonnegative edge weights.

## API

- Build a `std::vector<std::vector<cp::WeightedEdge>>`. Each directed edge stores `to` and an unsigned 64-bit `weight`.
- `cp::shortest_paths(graph, source)` returns a vector of optional distances. An empty entry means there is no representable distance from the source. Use those distances to reconstruct a path when the task needs one.

## Correctness sketch

The heap extracts a vertex with the smallest tentative distance. Once a fresh heap entry is extracted, no alternative route through an unsettled vertex can improve it, because all remaining edge weights are nonnegative. Relaxations maintain the best distance found, and stale heap entries are skipped. An overflowing extension cannot lead to a representable distance through later nonnegative edges.

## Runnable example

Going through vertex 1 is cheaper than taking the direct edge to vertex 2. Vertex 3 is unreachable.

```cpp
#include <iostream>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    const std::vector<std::vector<cp::WeightedEdge>> graph{
        {{1, 2}, {2, 7}}, {{2, 1}}, {}, {}
    };
    const auto distance = cp::shortest_paths(graph, 0);
    std::cout << *distance[2] << '\n';
    std::cout << distance[3].has_value() << '\n';
}
```

```text
3
0
```

## Contest edge cases

- A distance of `UINT64_MAX` is representable and distinct from an empty entry.
- Reject negative input before converting it to an unsigned weight. Add both directions for an undirected edge.
- Zero-weight cycles can complicate path reconstruction. The [judge adapter](../../../examples/library-checker/shortest_path.cpp) traverses edges tight under the computed distances and records each vertex once.
