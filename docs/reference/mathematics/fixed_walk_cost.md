# Minimum cost with an exact walk length

[Header source](../../../include/mathematics/fixed_walk_cost.hpp) · [All reference guides](../../headers.md)

Find costs for walks using exactly a specified number of directed edges.

## API

`fixed_walk_costs(graph, start, k)` accepts a square cost matrix, a zero-based source, and an unsigned edge count. It returns the minimum cost to every destination. Use `fixed_walk_inf` for absent edges and for unreachable results. Keep edge weights nonnegative and all desired finite distances below the sentinel.

## Correctness sketch

One min-plus product combines two walks by minimizing over their common vertex. Binary exponentiation uses powers for block lengths that are powers of two, applying the set bits to a vector of current distances.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/fixed_walk_cost.hpp"

int main() {
    const auto missing = cp::fixed_walk_inf;
    std::cout << cp::fixed_walk_costs({{missing, 3}, {5, missing}}, 0, 2)[0] << '\n';
}
```

```text
8
```

## Contest edge cases

A zero-length walk reaches only the source. Self edges count toward the requested length. For parallel edges, store the cheapest cost. Time is O(n^3 log(k+1) + n^2) and space is O(n^2). [CSES task](https://cses.fi/problemset/task/1724/)
