# Undirected Euler trail vertices

[Header source](../../../include/graphs/undirected_euler_vertices.hpp) · [All reference guides](../../headers.md)

Find the vertex sequence of a trail that uses every edge of an undirected graph once.

## API

- Call `cp::undirected_euler_vertices(graph, edge_count, start)`.
- Each adjacency entry holds a destination and an edge ID in `[0, edge_count)`. Enter each edge twice with the same ID, including a loop.
- The result is empty if the graph has no such trail from `start`. Otherwise it contains `edge_count + 1` vertices.

## Correctness sketch

A valid start is an odd-degree vertex when there are two odd vertices. Otherwise all degrees must be even. Hierholzer's algorithm builds a walk and adds vertices to the result as their unused incident edges run out. Reversing that result yields the trail. The length check detects edges in components unreachable from the start.

## Runnable example

```cpp
#include <iostream>
#include "graphs/undirected_euler_vertices.hpp"

int main() {
    cp::EulerAdjacency graph{{{1, 0}}, {{0, 0}, {2, 1}}, {{1, 1}}};
    for (auto vertex : cp::undirected_euler_vertices(graph, 2, 0)) {
        std::cout << vertex << '\n';
    }
}
```

```text
0
1
2
```

## Contest edge cases

- An edgeless graph with a valid start returns that start.
- Several edges between two vertices need separate IDs.
- For original edge IDs in the result, use [Eulerian walk from a fixed start](eulerian_walk.md).
