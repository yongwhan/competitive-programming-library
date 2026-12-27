# Closed line segments

[Header source](../../../include/geometry/segment_intersection.hpp) · [All reference guides](../../headers.md)

Use exact integer predicates for crossings, endpoint touches, and collinear overlaps.

## API

- `cp::point_on_segment(p, a, b)` tests whether `p` lies on the closed segment from `a` to `b`.
- `cp::segments_intersect(a, b, c, d)` tests whether two closed segments share any point.
- Both predicates take constant time and extra space. Use coordinates in `[-10^9, 10^9]`, as for `cp::orientation`.

## Correctness sketch

A proper crossing places each segment’s endpoints on opposite sides of the other supporting line. If an orientation is zero, test whether the collinear endpoint lies within the other segment’s coordinate bounds. The sign checks avoid multiplying determinants.

## Runnable example

```cpp
#include <iostream>

#include "geometry/segment_intersection.hpp"

int main() {
    std::cout << cp::segments_intersect({0, 0}, {4, 4}, {0, 4}, {4, 0}) << '\n';
    std::cout << cp::segments_intersect({0, 0}, {1, 0}, {2, 0}, {3, 0}) << '\n';
}
```

```text
1
0
```

## Contest edge cases

- Segments can be reversed or collapse to points.
- Collinearity alone does not imply overlap.
- For a complete example, see [Line Segment Intersection](../../verification.md#cses-segment-intersection).
