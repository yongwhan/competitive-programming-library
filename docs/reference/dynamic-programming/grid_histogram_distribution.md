# Rectangle size distribution and ladder transport

[Header source](../../../include/dynamic-programming/grid_histogram_distribution.hpp) · [All reference guides](../../headers.md)

Count clear rectangles by both dimensions or rebalance coins in two rows.

## API

- `clear_rectangle_size_distribution(grid, clear)` returns counts indexed by height−1 and width−1.
- `two_row_coin_redistribution_cost(top, bottom)` returns the minimum number of adjacent unit coin moves to leave one coin per cell. The nonnegative rows have equal lengths and their combined total equals the number of cells.

## Correctness sketch

For each bottom row, vertical runs give histogram heights. A monotone stack assigns each interval to one minimum bar, with ties resolved consistently. Each assigned count is a piecewise linear function of width and contributes four second differences. Sum across eligible heights and integrate widths twice. On the ladder, opposite row balances can be canceled by a vertical move. Remaining balances have the same sign, so the number of horizontal moves across the next boundary is forced by the combined balance.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/grid_histogram_distribution.hpp"

int main() {
    const auto counts = cp::clear_rectangle_size_distribution({"..", ".."}, '.');
    std::cout << counts[0][0] << ' ' << counts[1][1] << '\n';
}
```

```text
4 1
```

## Contest edge cases

Rectangle counting uses O(rows × columns) time and space. Ladder rebalancing is linear in the row length with constant auxiliary space. Counts and transport costs can exceed 32 bits.
