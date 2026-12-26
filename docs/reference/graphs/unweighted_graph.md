# Unweighted graph algorithms

[Header source](../../../include/graphs/unweighted_graph.hpp) · [All reference guides](../../headers.md)

Use an adjacency list for unweighted distances, topological ordering, or strongly connected components.

## API

- `cp::AdjacencyList` is a vector of outgoing neighbor lists. Insert both directions for undirected edges.
- `breadth_first_distances(graph, source)` returns optional edge counts. Unreachable vertices have empty entries.
- `topological_order(graph)` returns an ordering of all vertices, or `std::nullopt` on a cycle.
- `strongly_connected_components(graph)` returns a component count and an ID per vertex. IDs increase along edges between different components.

## Correctness sketch

BFS discovers vertices in distance layers, so the first discovery uses the fewest edges. Topological sorting removes vertices with zero remaining indegree; if some remain, all have a predecessor in the remaining graph and there is a cycle. Kosaraju's SCC pass processes decreasing DFS finish times on the reversed graph, grouping vertices that are mutually reachable.

## Runnable example

Vertices 1 and 2 form a cycle. There is a three-edge path from 0 to 3.

```cpp
#include <iostream>

#include "graphs/unweighted_graph.hpp"

int main() {
    const cp::AdjacencyList graph{{1}, {2}, {1, 3}, {}, {}};
    const auto distance = cp::breadth_first_distances(graph, 0);
    const auto components = cp::strongly_connected_components(graph);
    std::cout << *distance[3] << ' ' << distance[4].has_value() << '\n';
    std::cout << cp::topological_order(graph).has_value() << '\n';
    std::cout << (components.component[1] == components.component[2]) << '\n';
}
```

```text
3 0
0
1
```

## Contest edge cases

- BFS needs a valid source; the source distance is zero.
- A self-loop makes a topological order impossible. An empty graph has a valid empty order.
- SCCs include isolated vertices. When building the condensation graph, remove intra-component edges and deduplicate parallel ones if the task needs a simple DAG.
