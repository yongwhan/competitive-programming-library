# Grid covers, recoloring, and row-column quotas

[Header source](../../../include/graphs/grid_assignment.hpp) · [All reference guides](../../headers.md)

Find a smallest line cover, change all grid colors, or optimize a weighted quota selection.

## API

- `minimum_grid_line_cover(grid, marked)` returns zero-based row and column indices covering every marked cell.
- `recolor_three_letter_grid(grid)` takes a rectangular A/B/C grid and returns a changed grid with different orthogonal neighbors, or an empty optional.
- `maximum_weight_grid_selection(rows, columns, weights)` returns an optimum for exact nonnegative quotas, or an empty optional. Selected cells are X and unselected cells are dots.

## Correctness sketch

Rows and columns form the two sides of a bipartite graph. Marked cells form matching edges, and alternating reachability gives a minimum cover. For recoloring each cell has two choices, and every forbidden equal adjacency is one 2-SAT clause. Quota selection makes each cell a unit-capacity arc from its row to its column, with negative weight as cost.

## Runnable example

```cpp
#include <iostream>

#include "graphs/grid_assignment.hpp"

int main() {
    const auto cover = cp::minimum_grid_line_cover({"..o", "o.o", "..."}, 'o');
    std::cout << cover.rows.size() + cover.columns.size() << '\n';
}
```

```text
2
```

## Contest edge cases

Grid inspection takes O(rows × columns). The line cover adds matching time, recoloring adds linear 2-SAT time, and the quota routine adds minimum-cost flow. Quota totals and objective arithmetic must fit the flow solver's integer types.
