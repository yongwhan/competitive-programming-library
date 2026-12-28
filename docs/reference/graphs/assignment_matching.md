# Minimum-cost assignment

[Header source](../../../include/graphs/assignment_matching.hpp) · [All reference guides](../../headers.md)

Assign every row to a distinct column in a complete rectangular cost matrix.

## API

Call `cp::assignment_matching(costs)` with a signed integer or floating-point matrix and at least as many columns as rows. It returns the minimum cost and the chosen column index for each row.

## Correctness sketch

Each row extends the matching along a shortest alternating path. Column potentials convert path lengths to reduced costs while preserving their order. The shortest path to a free column yields an optimum for the next prefix.

## Runnable example

```cpp
#include <iostream>

#include "graphs/assignment_matching.hpp"

int main() {
    std::vector<std::vector<long long>> a{{4, 2, 7}, {3, 6, 1}};
    auto [value, columns] = cp::assignment_matching(a);
    std::cout << value << ' ' << columns[0] << ' ' << columns[1] << '\n';
}
```

```text
3 1 2
```

## Contest edge cases

- The empty matrix has cost zero and an empty matching.
- Use [Hungarian assignment](hungarian_assignment.md) for the dual certificate or incremental interface.
- Cost and reduced-cost intermediates must fit the working type in the printed implementation.
