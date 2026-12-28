# Cycle witnesses with edge IDs

[Header source](../../../include/graphs/edge_indexed_cycle.hpp) · [All reference guides](../../headers.md)

Find a simple cycle in a directed or undirected multigraph and recover the original input edges.

## API

- `find_edge_indexed_cycle(vertex_count, edges, directed)` takes zero-based endpoint pairs in input order. Pass `false` for undirected edges.
- A result holds `vertices` and `edge_ids` of equal length. Edge `i` in the witness goes from vertex `i` to the next vertex, wrapping to the start. The closing vertex is implicit. An acyclic graph returns `std::nullopt`.

## Correctness sketch

Iterative depth-first search maintains the current path and each active vertex's depth. An edge to an active vertex closes a cycle with the intervening path edges. For an undirected edge, skip only the edge ID used to enter the current vertex. This preserves a second parallel edge as a valid closing edge.

## Runnable example

```cpp
#include <iostream>

#include "graphs/edge_indexed_cycle.hpp"

int main() {
    const auto cycle = cp::find_edge_indexed_cycle(3, {{0, 1}, {1, 2}, {2, 0}}, true);
    for (auto id : cycle->edge_ids) std::cout << id << '\n';
}
```

```text
0
1
2
```

## Contest edge cases

A self-loop gives a one-edge cycle. Two parallel undirected edges give a two-edge cycle. The traversal checks every component and uses O(V + E) time and space including the edge-indexed adjacency.
