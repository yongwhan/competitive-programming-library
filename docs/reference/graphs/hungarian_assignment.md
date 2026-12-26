# Hungarian assignment

[Header source](../../../include/graphs/hungarian_assignment.hpp) · [All reference guides](../../headers.md)

Assign every row to a distinct column while minimizing the total cost.

## API

- Call `cp::hungarian_assignment(costs)` with a rectangular matrix and at least as many columns as rows. The matrix can use a signed integer or floating-point cost type. Braced matrix calls still default to signed 64-bit integers.
- For rows that arrive over time, construct `cp::IncrementalHungarianAssignment(columns)`. Call `add_row(costs)` with one complete row at a time. Use `cp::BasicIncrementalHungarianAssignment<Cost>(columns)` to choose a different cost type. The column count stays fixed and the number of rows cannot exceed it.
- `result()` on the incremental solver returns the current prefix optimum by const reference. Copy it if you need to retain it after a later insertion. An insertion can change earlier rows' columns.
- The result contains `cost` and `column_for_row`. Row and column indices are zero-based. All rows receive a column and extra columns may remain unused.
- The result also includes `row_potential` and `column_potential`, in input index order. For integer costs, their sum equals the reported cost. Each row-plus-column potential is a lower bound on that entry and equals its cost on matched edges. Column potentials are nonpositive, and unused columns have zero potential.

## Correctness sketch

Row and column potentials keep reduced costs nonnegative. Start with each row potential equal to that row's minimum. For each unassigned row, grow an alternating search using tight edges. If the search stalls, the smallest slack determines a potential adjustment that creates another tight edge while keeping the dual feasible. Reaching a free column lets the algorithm flip the alternating path and assign one more row. All assigned edges stay tight and unused columns retain zero potential, so the final assignment attains the dual lower bound. The incremental solver starts the next augmentation from the previous prefix matching and its potentials.

## Runnable example

Use double costs. The first row initially uses column 0 at cost 0.5. Adding the second row moves the first to column 1 and gives the second row column 0, for a total of 1.5. The final row potentials are 1.5 and 1, and column 0 has potential −1. The other column potentials are zero, so the potentials also sum to 1.5.

```cpp
#include <iostream>

#include "graphs/hungarian_assignment.hpp"

int main() {
    cp::BasicIncrementalHungarianAssignment<double> solver(3);
    solver.add_row({0.5, 1.5, 5.0});
    std::cout << solver.result().cost << ' ' << solver.result().column_for_row[0] << '\n';

    solver.add_row({0.0, 5.0, 5.0});
    const auto& answer = solver.result();
    std::cout << answer.cost << '\n';
    std::cout << answer.column_for_row[0] << ' ' << answer.column_for_row[1] << '\n';
    std::cout << answer.row_potential[0] << ' ' << answer.row_potential[1]
              << ' ' << answer.column_potential[0] << '\n';
}
```

```text
0.5 0
1.5
1 0
1.5 1 -1
```

## Contest edge cases

- With `R` rows and `C` columns, batch time is `O(R² C)` and extra space is `O(R + C)`. Equal optima can produce different valid assignments under row or column reordering.
- The incremental solver stores the inserted rows in `O(RC)` space. Inserting row `R` costs `O(RC)` in the worst case. Reading the current result by reference takes constant time.
- An empty matrix returns a zero-cost assignment. Ragged matrices and matrices with more rows than columns raise `std::invalid_argument`.
- Negative costs are valid. An out-of-range integer calculation or non-finite floating-point intermediate raises `std::overflow_error`. Non-finite input costs raise `std::invalid_argument`. A rejected incremental insertion leaves the prior assignment available. For floating-point costs, allow for rounding when checking dual equalities.
- The matrix describes a complete assignment. For forbidden edges or capacities, model the allowed arcs with [minimum-cost flow](min_cost_flow.md). [Library Checker adapter](../../../examples/library-checker/assignment.cpp)
