# Bipartite two-coloring

[Header source](../../../include/graphs/bipartite_coloring.hpp) · [All reference guides](../../headers.md)

Split the vertices of an undirected graph into two groups so that every edge joins different groups.

## API

- Call `cp::bipartite_coloring(graph)` with a zero-based `cp::AdjacencyList`. Include each undirected edge in both endpoints' lists.
- The result holds a vector of colors `0` and `1`, or `std::nullopt` if a component has an odd cycle.
- Time is `O(V + E)` and extra space is `O(V)`. The iterative traversal handles long paths without call stack growth.

## Correctness sketch

Breadth-first search assigns a root color and flips it across every edge to a new vertex. The color of each vertex is the parity of its distance from the root. An edge between vertices of equal parity closes an odd cycle with their tree paths after canceling the shared prefix. If every checked edge crosses between colors, the resulting assignment satisfies the problem. Starting a search at every uncolored vertex covers disconnected graphs.

## Runnable example

```cpp
#include <iostream>
#include "graphs/bipartite_coloring.hpp"

int main() {
    const auto colors = cp::bipartite_coloring({{1}, {0, 2}, {1}, {}});
    std::cout << (*colors)[0] << ' ' << (*colors)[1] << ' '
              << (*colors)[2] << ' ' << (*colors)[3] << '\n';
}
```

```text
0 1 0 0
```

## Contest edge cases

- A self-loop makes the graph infeasible. Parallel edges repeat the same constraint.
- The empty graph returns a present, empty coloring. An isolated vertex receives color zero.
- Add one to each color for one-based team labels, as in the [CSES adapter](../../../examples/judges/cses_building_teams.cpp).
