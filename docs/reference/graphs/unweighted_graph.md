# Unweighted graph algorithms

[Header source](../../../include/graphs/unweighted_graph.hpp) · [All reference guides](../../headers.md)

Use an adjacency list for unweighted distances, topological ordering, cycle witnesses, longest paths in DAGs, or [strongly connected components](strongly_connected_components.md).

## API

- `cp::AdjacencyList` is a vector of outgoing neighbor lists. Insert both directions for undirected edges.
- `breadth_first_distances(graph, source)` returns optional edge counts. Unreachable vertices have empty entries.
- `multi_source_breadth_first_distances(graph, sources)` finds the fewest edges from any listed source. Duplicate sources are harmless and an empty source list leaves every vertex unreachable. The callback overload `(vertex_count, sources, visit_edges)` accepts a visitor that calls `emit(to)` for each outgoing neighbor. See the [Monsters adapter](../../../examples/judges/cses_monsters.cpp) for generating grid neighbors on demand.
- `topological_order(graph)` returns an ordering of all vertices, or `std::nullopt` on a cycle.
- `dag_longest_path(graph, source, target)` returns the vertices of a maximum-length directed path, including both endpoints. A cycle anywhere returns `std::nullopt`. A valid DAG with no route returns an engaged optional holding an empty vector. It takes O(V + E) time and O(V) additional space.
- `strongly_connected_components(graph)` returns a component count and an ID per vertex. IDs increase along edges between different components.
- `cp::find_graph_cycle(graph, directed)` returns a simple cycle with its first vertex repeated, or an empty vector. For undirected input, pass a symmetric adjacency list without parallel edges. Iterative depth-first search uses `O(V + E)` time and `O(V)` auxiliary space. An edge to the active path closes a cycle. Undirected traversal skips the edge to the DFS parent.

## Correctness sketch

BFS discovers vertices in distance layers, so the first discovery uses the fewest edges. Topological sorting removes vertices with zero remaining indegree. If some remain, all have a predecessor in the remaining graph and there is a cycle. For a longest path, processing vertices in topological order finalizes all incoming choices before extending the best path from a vertex. Predecessors reconstruct one optimal route. Kosaraju's SCC pass processes decreasing DFS finish times on the reversed graph, grouping vertices that are mutually reachable.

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
- For a longest path, the source and target must be valid vertex indices. In a DAG, equal endpoints produce a one-vertex path. Any tied optimum is allowed. See the [Longest Flight Route adapter](../../../examples/judges/cses_longest_flight_route.cpp) for one-based contest input and output.
- SCCs include isolated vertices. When building the condensation graph, remove intra-component edges and deduplicate parallel ones if the task needs a simple DAG.
