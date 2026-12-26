# Hopcroft–Karp

[Header source](../../../include/graphs/hopcroft_karp.hpp) · [All reference guides](../../headers.md)

Find a maximum-cardinality matching in an unweighted bipartite graph.

## API

- Store right-side neighbors in `adjacency[left]`, with both partitions numbered from zero independently.
- Call `cp::hopcroft_karp(adjacency, right_count)`. The result contains `size`, `left_to_right`, and `right_to_left`. An unmatched vertex stores the size of the opposite partition.

## Correctness sketch

Breadth-first search layers the alternating graph from every unmatched left vertex. An alternating path ending at an unmatched right vertex is an augmenting path. The layered search finds a maximal set of disjoint shortest augmenting paths, and reversing each path’s matched and unmatched edges increases the cardinality by one. Once no such path exists, the matching is maximum by Berge’s lemma.

## Runnable example

Left vertex 0 can use either right vertex. Left vertex 1 can use only right vertex 0. If vertex 0 initially takes right vertex 0, the augmenting path reassigns it to right vertex 1 and frees right vertex 0 for left vertex 1.

```cpp
#include <iostream>

#include "graphs/hopcroft_karp.hpp"

int main() {
    const cp::AdjacencyList adjacency{{0, 1}, {0}};
    const auto match = cp::hopcroft_karp(adjacency, 2);
    std::cout << match.size << '\n';
    std::cout << match.left_to_right[0] << ' ' << match.left_to_right[1] << '\n';
}
```

```text
2
1 0
```

## Contest edge cases

- Empty partitions, isolated vertices, and repeated edges are allowed. If multiple maximum matchings exist, the chosen one depends on neighbor order.
- Time is `O((V + E) sqrt(V))` for the total number of vertices `V`. Extra space is `O(V)`. Iterative augmentation can handle long alternating paths without recursive stack growth.
- The algorithm maximizes the number of matches. Use [minimum-cost flow](min_cost_flow.md) for costs or capacities. [Judge adapter](../../../examples/library-checker/bipartitematching.cpp)
