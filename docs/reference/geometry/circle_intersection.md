# Circle–circle intersection

[Header source](../../../include/geometry/circle_intersection.hpp) · [All reference guides](../../headers.md)

Intersect two circumferences and recover their common points.

## API

- Call `cp::intersect_circles(a, b, eps)` with two `cp::Circle` values. Each has a `CirclePoint` center and a nonnegative radius, with finite `long double` coordinates.
- The result's `count` is zero for no intersection, one for tangency, two for a crossing, or `-1` for coincident positive-radius circles. In the one-point case both array entries contain that point. Two identical zero-radius circles intersect in one point.
- The first `count` elements of `points` give the finite intersection points when the count is positive. The order is unspecified.
- The default tolerance is `1e-12L` relative to the larger of the two radii and the center distance. Supply a small nonnegative epsilon suitable for the input.

## Correctness sketch

Subtract the circle equations to locate the chord midpoint on the line of centers. The distances from a center to the chord midpoint and to either intersection form a right triangle. The perpendicular distance is computed from a factored expression in the sum and difference of the radii. A center distance outside those bounds gives no intersection. Attaining either bound gives tangency. Equal centers are handled separately because their direction is undefined.

## Runnable example

```cpp
#include <iostream>

#include "geometry/circle_intersection.hpp"

int main() {
    const auto hit = cp::intersect_circles({{0, 0}, 5}, {{6, 0}, 5});
    std::cout << hit.count << '\n';
    std::cout << hit.points[0].x << ' ' << hit.points[0].y << '\n';
}
```

```text
2
3 4
```

## Contest edge cases

- Time and extra space are constant. The implementation normalizes the distances before computing the perpendicular height.
- Classification and returned coordinates are floating-point results. Near a separation or tangency threshold, epsilon can change the classification. Large absolute center coordinates can lose precision when adding small offsets.
- The [AOJ adapter](../../../examples/judges/aoj_circle_intersection.cpp) sorts the finite points lexicographically for [CGL_7_E Cross Points of Circles](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_E).
