# Strongly connected components

[Header source](../../../include/graphs/strongly_connected_components.hpp) · [All reference guides](../../headers.md)

Group mutually reachable vertices in a directed graph. Contracting each component produces a DAG.

## API

- Pass an adjacency list to `cp::strongly_connected_components(graph)`.
- The result includes `count` and one zero-based `component` ID per vertex. Every edge between distinct components goes from a smaller ID to a larger one.
- Uses iterative Kosaraju in O(V + E) time and auxiliary space.

## Correctness sketch

The first DFS pass finishes every component reachable from it before finishing the component itself, considering only edges between distinct components. Processing vertices in decreasing finish order on the reversed graph therefore discovers each component without reaching another unassigned one. That order assigns component IDs in topological order.

## Runnable example

```cpp
#include <iostream>

#include "graphs/strongly_connected_components.hpp"

int main() {
    const cp::AdjacencyList graph{{1}, {0, 2}, {}};
    const auto result = cp::strongly_connected_components(graph);
    std::cout << result.count << '\n';
    for (auto group : result.component) std::cout << group;
    std::cout << '\n';
}
```

```text
2
001
```

## Contest edge cases

Isolated vertices each form a component. Parallel edges are allowed. An empty graph has no components. Remove repeated component edges when the next algorithm needs a simple condensation graph.
