# Dense grid range sums

[Header source](../../../include/data-structures/grid_range_sum.hpp) · [All reference guides](../../headers.md)

Use a rectangular grid for static rectangle sums or point additions followed by rectangle sums.

## API

- Construct `cp::GridPrefixSum(values)` or `cp::GridFenwickTree(values)` from a rectangular vector of signed 64-bit rows.
- Both expose `sum(top, left, bottom, right)` over rows `[top, bottom)` and columns `[left, right)`.
- `GridFenwickTree::add(row, column, delta)` adds a signed value at a zero-based cell.

## Correctness sketch

A rectangle is the difference of four sums anchored at the origin. The static grid stores every anchored sum. The Fenwick grid stores sums of low-bit blocks and obtains each anchored sum by partitioning rows and columns into those blocks. The constructor fills the blocks from the static grid in linear time.

## Runnable example

```cpp
#include <iostream>
#include "data-structures/grid_range_sum.hpp"

int main() {
    cp::GridFenwickTree grid({{1, 2}, {-2, 5}});
    grid.add(1, 0, 3);
    std::cout << grid.sum(0, 0, 2, 2) << '\n';
}
```

```text
9
```

## Contest edge cases

- Both builds use `O(RC)` time and storage for a nonempty grid. Static queries take `O(1)`. Fenwick updates and queries take `O(log(R + 1) log(C + 1))`.
- Prefix totals, update deltas, and intermediate sums must fit in signed 64 bits.
- Convert one-based inclusive rectangles by subtracting one from the top and left coordinates. Empty rectangles return zero before evaluating any prefixes.
