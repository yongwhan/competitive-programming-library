# Static weighted rectangle sums

[Header source](../../../include/geometry/static_rectangle_sum.hpp) · [All reference guides](../../headers.md)

Answer a batch of geometric range sums when all weighted points are fixed.

## API

- `cp::static_rectangle_sums(points, queries)` accepts `cp::WeightedPoint{x, y, weight}` and `cp::RectangleSumQuery{left, bottom, right, top}`.
- Bounds must be ordered. Query rectangles are `[left,right) × [bottom,top)`. Results follow input query order.
- Time is `O((P+Q) log(P+Q+1))` and space is `O(P+Q)`. Fenwick partial sums, prefix differences, and results must fit in signed 64-bit storage.

## Correctness sketch

Write each answer as the difference of two x-prefix strip sums. Sweep the prefixes by increasing x, adding points with strictly smaller x to a Fenwick tree indexed by compressed y. A Fenwick range sum supplies the strip’s y restriction. Subtracting the left strip removes exactly the points west of the rectangle.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "geometry/static_rectangle_sum.hpp"

int main() {
    const std::vector<cp::WeightedPoint> points{{0, 0, 1}, {1, 2, 5}, {1, 2, -2}, {3, 2, 9}};
    const auto answer = cp::static_rectangle_sums(points, {{0, 0, 3, 3}, {1, 2, 2, 3}});
    std::cout << answer[0] << ' ' << answer[1] << '\n';
}
```

```text
4 3
```

## Contest edge cases

- Repeated positions add their weights. Negative weights and empty rectangles are supported.
- Points on the right or top boundary are excluded. If updates and queries interleave, use the [2D Fenwick tree](../data-structures/fenwick_tree_2d.md) when update sites are known.
- See [Rectangle Sum](../../verification.md#rectangle-sum).
