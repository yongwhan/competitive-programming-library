# Hungarian assignment

[Header source](../../../include/graphs/hungarian_assignment.hpp) · [All reference guides](../../headers.md)

Assign every row to a distinct column while minimizing the total cost.

## API

- Call `cp::hungarian_assignment(costs)` with a rectangular matrix of signed 64-bit costs and at least as many columns as rows.
- The result contains `cost` and `column_for_row`. Row and column indices are zero-based. All rows receive a column and extra columns may remain unused.

## Correctness sketch

Row and column potentials keep reduced costs nonnegative. Start with each row potential equal to that row's minimum. For each unassigned row, grow an alternating search using tight edges. If the search stalls, the smallest slack determines a potential adjustment that creates another tight edge while keeping the dual feasible. Reaching a free column lets the algorithm flip the alternating path and assign one more row. All assigned edges stay tight and unused columns retain zero potential, so the final assignment attains the dual lower bound.

## Runnable example

Both rows favor column 1. Giving column 1 to row 0 and column 0 to row 1 costs 3. Moving row 0 to its next cheapest column instead costs 4.

```cpp
#include <iostream>

#include "graphs/hungarian_assignment.hpp"

int main() {
    const auto answer = cp::hungarian_assignment({{4, 1, 4}, {2, 0, 5}});
    std::cout << answer.cost << '\n';
    std::cout << answer.column_for_row[0] << ' ' << answer.column_for_row[1] << '\n';
}
```

```text
3
1 0
```

## Contest edge cases

- With `R` rows and `C` columns, time is `O(R² C)` and extra space is `O(R + C)`. Equal optima can produce different valid assignments under row or column reordering.
- An empty matrix returns a zero-cost assignment. Ragged matrices and matrices with more rows than columns raise `std::invalid_argument`.
- Negative costs are valid. If a potential, reduced-cost calculation, or running objective exceeds the signed 64-bit range, the function raises `std::overflow_error`.
- The matrix describes a complete assignment. For forbidden edges or capacities, model the allowed arcs with [minimum-cost flow](min_cost_flow.md). [Library Checker adapter](../../../examples/library-checker/assignment.cpp)
