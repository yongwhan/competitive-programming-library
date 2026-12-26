# Hungarian assignment

[Header source](../../../include/graphs/hungarian_assignment.hpp) · [All reference guides](../../headers.md)

Assign every row to a distinct column while minimizing the total cost.

## API

- Call `cp::hungarian_assignment(costs)` with a rectangular matrix of signed 64-bit costs and at least as many columns as rows.
- For rows that arrive over time, construct `cp::IncrementalHungarianAssignment(columns)`. Call `add_row(costs)` with one complete row at a time. The column count stays fixed and the number of rows cannot exceed it.
- `result()` on the incremental solver returns the current prefix optimum by const reference. Copy it if you need to retain it after a later insertion. An insertion can change earlier rows' columns.
- The result contains `cost` and `column_for_row`. Row and column indices are zero-based. All rows receive a column and extra columns may remain unused.

## Correctness sketch

Row and column potentials keep reduced costs nonnegative. Start with each row potential equal to that row's minimum. For each unassigned row, grow an alternating search using tight edges. If the search stalls, the smallest slack determines a potential adjustment that creates another tight edge while keeping the dual feasible. Reaching a free column lets the algorithm flip the alternating path and assign one more row. All assigned edges stay tight and unused columns retain zero potential, so the final assignment attains the dual lower bound. The incremental solver starts the next augmentation from the previous prefix matching and its potentials.

## Runnable example

The first row initially uses column 0 at cost 1. The second row needs that column more. Move the first row to column 1 and give column 0 to the second row for a total cost of 3.

```cpp
#include <iostream>

#include "graphs/hungarian_assignment.hpp"

int main() {
    cp::IncrementalHungarianAssignment solver(3);
    solver.add_row({1, 3, 10});
    std::cout << solver.result().cost << ' ' << solver.result().column_for_row[0] << '\n';

    solver.add_row({0, 10, 10});
    const auto& answer = solver.result();
    std::cout << answer.cost << '\n';
    std::cout << answer.column_for_row[0] << ' ' << answer.column_for_row[1] << '\n';
}
```

```text
1 0
3
1 0
```

## Contest edge cases

- With `R` rows and `C` columns, batch time is `O(R² C)` and extra space is `O(R + C)`. Equal optima can produce different valid assignments under row or column reordering.
- The incremental solver stores the inserted rows in `O(RC)` space. Inserting row `R` costs `O(RC)` in the worst case. Reading the current result by reference takes constant time.
- An empty matrix returns a zero-cost assignment. Ragged matrices and matrices with more rows than columns raise `std::invalid_argument`.
- Negative costs are valid. If a potential, reduced-cost calculation, or running objective exceeds the signed 64-bit range, the solver raises `std::overflow_error`. A rejected incremental insertion leaves the prior assignment available.
- The matrix describes a complete assignment. For forbidden edges or capacities, model the allowed arcs with [minimum-cost flow](min_cost_flow.md). [Library Checker adapter](../../../examples/library-checker/assignment.cpp)
