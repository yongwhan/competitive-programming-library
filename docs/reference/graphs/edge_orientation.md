# Strong and even-outdegree graph orientations

[Header source](../../../include/graphs/edge_orientation.hpp) · [All reference guides](../../headers.md)

Direct each undirected edge exactly once while preserving input indices.

## API

- `strong_orientation(n, edges)` returns strongly connected directed edges, or an empty optional.
- `even_outdegree_orientation(n, edges)` returns an orientation with even outdegree at every vertex, or an empty optional.

## Correctness sketch

A strong orientation requires a connected graph with no bridge. Orient DFS tree edges away from the root and back edges toward ancestors. For even outdegree, orient non-tree edges first, then process vertices in reverse DFS order and use each parent edge to fix its child’s parity. A root with odd parity certifies impossibility.

## Runnable example

```cpp
#include <iostream>

#include "graphs/edge_orientation.hpp"

int main() {
    std::cout << cp::strong_orientation(3, {{0, 1}, {1, 2}, {2, 0}}).has_value() << '\n';
    std::cout << cp::even_outdegree_orientation(2, {{0, 1}}).has_value() << '\n';
}
```

```text
1
0
```

## Contest edge cases

Each algorithm takes O(n+m) time and space. Even outdegree requires an even number of edges in each component. Isolated vertices already meet the parity requirement.
