# Circle–polygon intersection area

[Header source](../../../include/geometry/circle_polygon_area.hpp) · [All reference guides](../../headers.md)

Compute the shared area of a disk and a simple polygon, including concave polygons.

## API

- Call `cp::circle_polygon_intersection_area(circle, polygon)` with a finite center and nonnegative radius. Pass the polygon's `cp::CirclePoint` vertices in perimeter order. Both windings are allowed, and a repeated endpoint is harmless.
- The result is a nonnegative `long double` area. A disk of radius zero or a polygon with fewer than three vertices gives zero.

## Correctness sketch

Translate to the disk center and divide lengths by its radius. Split each oriented polygon edge where the corresponding line crosses the unit circle. A subsegment inside the disk contributes the signed triangle area between the origin and its endpoints. A subsegment outside contributes the signed sector area between the same endpoint rays. Adding the oriented contributions cancels interior overlaps even for concave polygons. Take the absolute value and restore the radius scale.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "geometry/circle_polygon_area.hpp"

int main() {
    const std::vector<cp::CirclePoint> rectangle{{-1,-1},{2,-1},{2,1},{-1,1}};
    std::cout << cp::circle_polygon_intersection_area({{0,0},5}, rectangle) << '\n';
}
```

```text
6
```

## Contest edge cases

- The algorithm uses `O(n)` time and `O(1)` extra storage. Repeated consecutive vertices contribute zero.
- Keep the polygon simple and ordered. The result uses floating-point arithmetic. Choose coordinate and radius scales for which the normalized differences and products are finite, and allow rounding error for nearly tangent edges or areas close to zero.
- The [AOJ adapter](../../../examples/judges/aoj_circle_polygon_area.cpp) checks the exact printed routine on [CGL_7_H](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_H).
