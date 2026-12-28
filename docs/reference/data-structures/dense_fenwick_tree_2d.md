# 2D Fenwick over indexed rows

[Header source](../../../include/data-structures/dense_fenwick_tree_2d.hpp) · [All reference guides](../../headers.md)

Maintain point weights on indexed rows and sparse columns. Register every update location at construction.

## API

- Construct `cp::DenseFenwick2D(row_count, sites)` with zero-based row indices and signed 64-bit column coordinates.
- Call `add(row, column, delta)` only at registered sites.
- `prefix_sum(row_end, column_end)` sums weights on strictly lower rows and columns. Subtract four prefixes for a half-open rectangle.

## Correctness sketch

Each outer Fenwick node keeps the sorted columns of every declared update in its covered rows. An update affects exactly the outer nodes covering the row. Each inner Fenwick query counts registered columns strictly below the bound.

## Runnable example

```cpp
#include <iostream>
#include "data-structures/dense_fenwick_tree_2d.hpp"

int main() {
    cp::DenseFenwick2D sums(3, {{0, 10}, {1, 50}});
    sums.add(0, 10, 3);
    sums.add(1, 50, 7);
    std::cout << sums.prefix_sum(2, 50) << '\n';
}
```

```text
3
```

## Contest edge cases

- A prefix may end at row zero or one past the last row.
- Use the [sparse wrapper](fenwick_tree_2d.md) for arbitrary row coordinates or to detect updates at unregistered sites.
- Each query and update takes O(log X log M), where X is the number of rows and M is the number of declared sites. Intermediate sums must fit signed 64-bit integers.
