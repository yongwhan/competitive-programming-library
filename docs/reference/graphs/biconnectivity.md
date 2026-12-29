# Biconnectivity

[Header source](../../../include/graphs/biconnectivity.hpp) · [All reference guides](../../headers.md)

Use on an undirected graph to find bridges, articulation vertices, vertex blocks, and components left after removing bridges.

## API

- `cp::biconnectivity(vertices, edges)` takes endpoint pairs and accepts disconnected graphs.
- The result contains `bridge` flags indexed by input edge, `articulation` flags indexed by vertex, `vertex_blocks`, and `edge_components`.
- An articulation vertex can appear in multiple vertex blocks. Edge components partition the vertices.

## Correctness sketch

**The invariant.** The DFS records when each vertex is first visited. After finishing a child, its low-link value is the minimum entry time reached by descending zero or more tree edges inside its subtree and then taking at most one back edge. Initialize the value to the child's own entry time, lower it on back edges, and propagate the minimum from each finished child.

**Bridge versus block boundaries.** An edge from parent `p` to child `c` is a bridge when `low[c] > entry[p]`. Then no edge from the child's subtree reaches `p` or one of its ancestors. A vertex block closes when `low[c] >= entry[p]`. In the equality case, the subtree can return to `p`, but it still needs `p` to connect to any earlier ancestor. Two triangles joined at one vertex give that equality case. The vertex is an articulation point and none of the triangle edges is a bridge. A DFS root is an articulation point when it has at least two DFS children. Finally, traversing without bridges produces the edge components.

**Cost.** Each adjacency entry is visited a constant number of times, each vertex enters and leaves its DFS stack once, and the final traversal is linear. Time and space are O(V+E).

## Runnable example

The triangle and the parallel-edge pair are joined by one bridge.

```cpp
#include <iostream>

#include "graphs/biconnectivity.hpp"

int main() {
    const auto result = cp::biconnectivity(5, {{0, 1}, {1, 2}, {2, 0},
                                                {2, 3}, {3, 4}, {3, 4}});
    std::cout << result.bridge[3] << ' ' << result.bridge[4] << '\n';
    std::cout << result.articulation[2] << ' ' << result.articulation[3] << '\n';
    std::cout << result.vertex_blocks.size() << ' ' << result.edge_components.size() << '\n';
}
```

```text
1 0
1 1
3 2
```

## Contest edge cases

- Keep parallel edges as separate input entries. The traversal skips the incoming edge by ID, so the other parallel edge can block a bridge.
- Self-loops are ignored and have false bridge flags. Isolated vertices appear as singleton groups.
- Group order is an implementation detail. Compare membership when testing.
