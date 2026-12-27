# Polygon area and point location

[Header source](../../../include/geometry/polygon.hpp) · [All reference guides](../../headers.md)

Classify a point against a simple polygon or compute its exact signed doubled area.

## API

- `cp::point_in_polygon(vertices, p)` returns `cp::PointLocation::inside`, `boundary`, or `outside`.
- `cp::signed_polygon_area_twice(vertices)` returns a signed 64-bit integer, positive for counterclockwise input.
- Both functions take linear time and constant extra space. Use a simple polygon with coordinates in `[-10^9, 10^9]`. The functions close the polygon implicitly.

## Correctness sketch

Point location casts a horizontal ray. It checks the boundary first and flips the inside bit at each crossing. Including the lower endpoint and excluding the upper endpoint prevents double-counting shared vertices. The shoelace formula sums the oriented doubled areas of triangles with the origin. Unsigned accumulation permits cancellation across large intermediate sums. The final signed area fits because the polygon lies within its bounding square.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "geometry/polygon.hpp"

int main() {
    const std::vector<cp::Point> polygon{{0, 0}, {4, 0}, {4, 2}, {0, 2}};
    std::cout << cp::signed_polygon_area_twice(polygon) << '\n';
    std::cout << (cp::point_in_polygon(polygon, {4, 1}) == cp::PointLocation::boundary) << '\n';
}
```

```text
16
1
```

## Contest edge cases

- Reversing the vertices flips the area sign and preserves point location.
- An empty polygon has zero area and every query point is outside.
- Take the absolute value for [Polygon Area](../../verification.md#cses-polygon-area). See [Point in Polygon](../../verification.md#cses-point-in-polygon) for the three-way classification.
