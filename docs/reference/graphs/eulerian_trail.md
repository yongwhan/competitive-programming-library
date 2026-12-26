# Eulerian traversal

[Header source](../../../include/graphs/eulerian_trail.hpp) · [All reference guides](../../headers.md)

Find a walk that uses every edge exactly once in a directed or undirected multigraph.

## API

- Call `cp::eulerian_trail(vertices, edges, kind, start)` with zero-based endpoint pairs and `cp::EulerianKind::directed` or `cp::EulerianKind::undirected`. Omit `start` to let the algorithm pick the first vertex.
- The result contains the visited `vertices` and the original `edges` indices in walk order. An empty optional means no trail satisfies the graph and start constraints.

## Correctness sketch

In a directed open trail, the start has one extra outgoing edge and the end has one extra incoming edge. The other vertices balance. In an undirected open trail, only the endpoints have odd degree. Closed trails have no imbalances. Hierholzer’s algorithm starts at a valid endpoint and follows unused edges. When a vertex runs out of edges, it adds that vertex and its arriving edge to the output in reverse order. This splices closed excursions into the walk. If some edge is still unused, one walk could not cover the entire graph.

## Runnable example

Start at vertex 3, the endpoint of the bridge to the triangle on 0, 1, and 2. Cross the bridge first, then follow all three triangle edges back to 0. The second line shows the corresponding input edge IDs.

```cpp
#include <iostream>

#include "graphs/eulerian_trail.hpp"

int main() {
    const auto trail = cp::eulerian_trail(
        4, {{0, 1}, {1, 2}, {2, 0}, {0, 3}}, cp::EulerianKind::undirected, 3).value();
    std::cout << "vertices";
    for (const auto v : trail.vertices) {
        std::cout << ' ' << v;
    }
    std::cout << '\n';
    std::cout << "edges";
    for (const auto edge : trail.edges) {
        std::cout << ' ' << edge;
    }
    std::cout << '\n';
}
```

```text
vertices 3 0 1 2 0
edges 3 0 1 2
```

## Contest edge cases

- Time and extra space are `O(V + E)`. The walk uses an explicit stack, so a long trail does not grow the call stack.
- Parallel edges have distinct indices. An undirected self-loop contributes two to its vertex's degree, and every self-loop is traversed once.
- Isolated vertices do not affect a nonempty trail unless they are the requested start. With vertices and no edges, the result contains only the chosen start. A zero-vertex graph has no start. [Library Checker adapter](../../../examples/library-checker/eulerian_trail_directed.cpp)
