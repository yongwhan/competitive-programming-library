# Exact graph coloring on small graphs

[Header source](../../../include/graphs/exact_coloring.hpp) · [All reference guides](../../headers.md)

Compute the chromatic number and reconstruct an optimal coloring of a simple graph.

## API

`minimum_graph_coloring(graph)` returns the minimum count and colors numbered from one. Use it for graphs with at most 16 vertices.

## Correctness sketch

Precompute independent subsets. For each vertex mask, choose an independent color class containing its first vertex and combine it with the best coloring of the remaining mask. Recording the chosen class for each mask reconstructs a minimum witness.

## Runnable example

```cpp
#include <iostream>

#include "graphs/exact_coloring.hpp"

int main() {
    const auto result = cp::minimum_graph_coloring({{1, 2}, {0, 2}, {0, 1}});
    std::cout << result.count << '\n';
}
```

```text
3
```

## Contest edge cases

The subset DP takes O(3^n) time and O(2^n) space. An edgeless nonempty graph needs one color, and an empty graph needs zero.
