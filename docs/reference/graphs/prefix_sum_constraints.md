# Constructing arrays from interval sums

[Header source](../../../include/graphs/prefix_sum_constraints.hpp) · [All reference guides](../../headers.md)

Solve a set of exact subarray-sum constraints and return one array.

## API

`realize_subarray_sums(size, constraints)` accepts half-open intervals [begin,end) with signed sums. It returns an array or an empty optional if the constraints contradict each other.

## Correctness sketch

Treat each prefix sum as a vertex. An interval gives a difference between two vertices, represented by two opposite weighted arcs. Assign an origin independently in each connected component and propagate potentials. An edge naming a different value for an already assigned potential certifies a contradiction. Adjacent potential differences recover the array.

## Runnable example

```cpp
#include <iostream>

#include "graphs/prefix_sum_constraints.hpp"

int main() {
    const auto values = cp::realize_subarray_sums(2, {{0, 1, 7}, {0, 2, 3}});
    std::cout << (*values)[0] << ' ' << (*values)[1] << '\n';
}
```

```text
7 -4
```

## Contest edge cases

The traversal takes O(n+m) time and space. All differences and intermediate potentials must fit signed 64-bit integers. Repeated constraints with different sums are rejected.
