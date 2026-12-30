# 2D Fenwick tree

[Header source](../../../include/data-structures/fenwick_tree_2d.hpp) · [All reference guides](../../headers.md)

Maintain point weights and rectangle sums on a sparse plane with signed coordinates.

## API

- Construct `cp::FenwickTree2D(locations)` with the coordinates of every point that may receive an update. Points start at zero. Duplicate locations are deduplicated.
- `add(x, y, delta)` adds a signed weight and returns whether the update site was declared. An undeclared site returns false without changing the tree.
- `prefix_sum(x_end, y_end)` sums points with `x < x_end` and `y < y_end`. `rectangle_sum(x_begin, y_begin, x_end, y_end)` sums `[x_begin, x_end) × [y_begin, y_end)`. Query boundaries can be any coordinates.

## Correctness sketch

Compress the x-coordinates and give each outer Fenwick bucket an inner Fenwick tree compressed to the y-coordinates of its own points. An update changes exactly the outer buckets covering its x-coordinate. Each prefix query covers its x-range with disjoint buckets and asks each for the y-prefix. Inclusion–exclusion of four such prefixes gives the rectangle sum in the original coordinate system.

## Runnable example

Add weights at three sites. A rectangle bounded above by `y = 4` excludes the point on that boundary. Adding a second weight at an existing site changes its total.

```cpp
#include <iostream>

#include "data-structures/fenwick_tree_2d.hpp"

int main() {
    cp::FenwickTree2D points({{-2, 1}, {3, 1}, {3, 4}});
    points.add(-2, 1, 5);
    points.add(3, 1, 7);
    points.add(3, 4, 11);
    std::cout << points.rectangle_sum(-2, 1, 4, 4) << '\n';
    points.add(3, 1, 3);
    std::cout << points.rectangle_sum(0, 0, 4, 5) << '\n';
}
```

```text
12
21
```

## Contest edge cases

- With `P` declared points, preprocessing takes `O(P log²(P+1))` time and `O(P log(P+1))` space. Updates and queries take `O(log²(P+1))` time, independent of the magnitude of coordinates.
- Collect all potential update sites first, then replay operations in their original order. Initial weights are updates too.
- Empty rectangles return zero before evaluating any prefixes. Weights, bucket sums, and intermediate arithmetic must fit in signed 64 bits. [Library Checker adapter](../../../examples/library-checker/point_add_rectangle_sum.cpp)

For rectangle-add point queries, register each half-open rectangle’s four corners as signed updates. An inclusive prefix at the query point gives the sum of covering rectangles. See the [Library Checker adapter](../../../examples/library-checker/rectangle_add_point_get.cpp).
