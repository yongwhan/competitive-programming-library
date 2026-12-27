# Line–circle intersection

[Header source](../../../include/geometry/line_circle_intersection.hpp) · [All reference guides](../../headers.md)

Intersect an infinite line with a circle using long-double coordinates.

## API

- Call `cp::intersect_line_circle(circle, a, b, eps)` with a `cp::Circle` and two `cp::CirclePoint` values. The radius and `eps` are nonnegative. `eps` defaults to `1e-12L` and is relative to the radius.
- The `cp::CircleIntersection` result has `count` 0, 1, or 2. A tangent repeats the point in both slots. Two intersections are ordered along the direction from `a` to `b`. Identical line endpoints return zero intersections.
- Time and extra space are both `O(1)`.

## Correctness sketch

The signed cross product divided by the line length is the signed distance from the center to the line. Project the center along the line normal to get the midpoint of the chord. If the distance is smaller than the radius by more than the tolerance, move along the unit line direction by the square root of the difference of squares. Factoring that difference as a product reduces cancellation near tangency.

## Runnable example

```cpp
#include <iostream>

#include "geometry/line_circle_intersection.hpp"

int main() {
    const auto result = cp::intersect_line_circle({{0,0},2}, {-1,0}, {1,0});
    std::cout << result.count << '\n';
}
```

```text
2
```

## Contest edge cases

- This is an infinite line. For a segment, filter returned intersections against the segment endpoints.
- Cases within `eps * radius` of tangency return the projected point. A zero-radius circle uses a zero distance tolerance. Use finite inputs whose intermediate products and coordinate differences fit in `long double`.
- The [judge adapter](../../../examples/judges/aoj_line_circle_intersection.cpp) sorts the coordinates as required by [AOJ CGL_7_D](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_D). CI tests the exact booklet code on 510 queries across all 12 published files. Local tests also cover disjoint input, coincident endpoints, and a point circle.
