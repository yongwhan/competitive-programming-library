# Directed minimum spanning arborescence

[Header source](../../../include/graphs/directed_arborescence.hpp) · [All reference guides](../../headers.md)

Find a minimum-weight set of directed edges that reaches every vertex from a specified root.

## API

- `cp::minimum_arborescence(n, root, edges)` accepts a nonempty vertex set and `cp::ArborescenceEdge{from,to,weight}` edges.
- It returns an optional vector of original incoming edge indices indexed by destination. The root's entry is `edges.size()`. An empty optional means the root cannot span the graph.
- Negative weights, parallel edges, and self-loops are accepted. The algorithm ignores loops and edges into the root. Sum chosen weights in a suitable type.

## Correctness sketch

Take each component's cheapest incoming edge. If these choices form a directed cycle, a rooted solution must enter the cycle from outside. Subtract the chosen incoming cost at each destination before joining the cycle's incoming heaps. A minimum-cost entering edge in the contracted problem then pays exactly the difference for replacing the corresponding cycle edge. Other cycle edges can remain. When expanding contractions in reverse order, identify the child containing the entering edge's original destination and replace its chosen edge.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "graphs/directed_arborescence.hpp"

int main() {
    const std::vector<cp::ArborescenceEdge> edges{{0, 1, 4}, {0, 2, 8}, {1, 2, 1}, {2, 1, 1}};
    const auto chosen = cp::minimum_arborescence(3, 0, edges).value();
    std::cout << edges[chosen[1]].weight + edges[chosen[2]].weight << '\n';
}
```

```text
5
```

## Contest edge cases

- Meldable heaps process each edge at most once after insertion. Heap melds and component lookups give `O((n+m) log(n+m+1))` time and `O(n+m)` space.
- An isolated root is valid on a one-vertex graph. On larger graphs, handle an empty result before accessing the chosen edges.
- Use signed weights whose reduced costs and accumulated heap offsets fit in signed 64 bits. Preserve original edge indices if parallel edges matter.
- The booklet variant stores internal IDs in `int`. Use it when twice the vertex count and the edge count both fit. [Library Checker adapter](../../../examples/library-checker/directedmst.cpp)
