# Dijkstra shortest paths

[Header source](../../../include/graphs/shortest_paths.hpp) · [All reference guides](../../headers.md)

Use for single-source shortest paths with nonnegative edge weights.

## API

- Build a `std::vector<std::vector<cp::WeightedEdge>>`. Each directed edge stores `to` and an unsigned 64-bit `weight`.
- `cp::shortest_paths(graph, source)` returns a vector of optional distances. An empty entry means there is no representable distance from the source. Use this overload when you only need distances.
- `cp::shortest_paths_with_predecessors(graph, source)` also records one predecessor per vertex. Call `result.path_to(target)` to get the source-to-target vertex sequence, or an empty vector for a target without a representable distance. Reconstruction takes time and space proportional to the number of returned vertices.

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
- Predecessors change only on strict distance improvements from settled vertices, so equal distances and zero-weight cycles cannot form a predecessor cycle. A path from the source to itself contains one vertex. See the [judge adapter](../../../examples/library-checker/shortest_path.cpp) for a complete submission.
