# Minimum spanning forest

[Header source](../../../include/graphs/minimum_spanning_forest.hpp) · [All reference guides](../../headers.md)

Use for the minimum-cost way to connect each connected component of an undirected weighted graph.

## API

- Pass `std::vector<cp::UndirectedWeightedEdge>` to `cp::minimum_spanning_forest(vertices, edges)`. Each edge has endpoints `first`, `second`, and a signed `weight`.
- The returned `SpanningForest` has a `components` count and the selected `edge_indices` in Kruskal's selection order. Equal weights are processed in input order.
- Compute the total from the selected indices using an accumulator sized for the problem.

## Correctness sketch

Process edges from smallest to largest weight and accept an edge only if its endpoints belong to different current components. Each accepted edge is a lightest edge across a cut separating its component from the rest, so the cut property makes it safe. When no edge can join two roots, the selected edges span every original component without cycles.

## Runnable example

The first three vertices have a minimum spanning tree of weight 2. Vertex 3 is isolated.

```cpp
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/minimum_spanning_forest.hpp"

int main() {
    const std::vector<cp::UndirectedWeightedEdge> edges{{0, 1, 4}, {1, 2, -2}, {0, 2, 5}};
    const auto forest = cp::minimum_spanning_forest(4, edges);
    std::int64_t cost = 0;
    for (const auto index : forest.edge_indices) cost += edges[index].weight;
    std::cout << forest.components << ' ' << cost << '\n';
}
```

```text
2 2
```

## Contest edge cases

- For a problem requiring a single tree on a nonempty graph, check that `components == 1`.
- Parallel edges and negative weights work. Self-loops never join two roots.
- The function selects edge indices without summing weights, so overflow in the total is the caller's responsibility.
