# Shortest paths in a weighted DAG

[Header source](../../../include/graphs/dag_shortest_paths.hpp) · [All reference guides](../../headers.md)

Use when the graph is directed and acyclic. Edge weights can be negative.

## API

- Build a `std::vector<std::vector<cp::DagEdge>>` with `{to, weight}` pairs and signed 64-bit weights.
- `cp::dag_shortest_paths(graph, source)` returns an optional distance vector. A cycle anywhere makes the outer optional empty. In a DAG, an empty entry marks an unreachable vertex.
- The algorithm takes O(V + E) time and O(V + E) additional space, including the unweighted adjacency lists used for topological sorting.

## Correctness sketch

A topological order puts every predecessor before the vertex it can improve. When visiting a vertex, all reachable incoming edges have already been relaxed. Its stored distance is therefore final, even if an incoming edge was negative.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "graphs/dag_shortest_paths.hpp"

int main() {
    const std::vector<std::vector<cp::DagEdge>> graph{
        {{1, 7}, {2, 3}}, {}, {{1, -5}}, {}
    };
    const auto distance = cp::dag_shortest_paths(graph, 0);
    std::cout << *(*distance)[1] << ' ' << (*distance)[3].has_value() << '\n';
}
```

```text
-2 0
```

## Contest edge cases

- Vertex labels need not be in topological order. Vertex indices and the source must be valid.
- Each attempted sum from a reachable vertex must fit a signed 64-bit integer. An out-of-range sum throws `std::overflow_error`.
- To combine sources with different initial costs, add a virtual source and one edge per initial cost. The [Peddler adapter](../../../examples/judges/atcoder_peddler.cpp) charges the purchase price on the first road, which ensures a valid trade travels at least one road.
