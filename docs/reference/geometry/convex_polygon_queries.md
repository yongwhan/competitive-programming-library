# Convex polygon point queries

[Header source](../../../include/geometry/convex_polygon_queries.hpp) · [All reference guides](../../headers.md)

Classify repeated point queries against a fixed convex polygon in logarithmic time.

## API

- Call `cp::point_in_convex_polygon(vertices, point)`. The corners of a nondegenerate polygon must be in perimeter order with no repeated endpoint and no collinear consecutive corners. Both windings and any starting corner are valid.
- The result is `cp::PointLocation::inside`, `boundary`, or `outside`. Both vertices and edges count as boundary. Use integer coordinates in `[-10^9, 10^9]`.
- With zero vertices the result is outside. With one or two vertices the function checks the point or closed segment. Use `cp::convex_hull` once if the corners are unordered, duplicated, or include extra points along the sides.

## Correctness sketch

The two edges from vertex zero bound a wedge. Reject points on the wrong side of either wedge ray. On either ray, segment containment distinguishes the boundary from its extension. In the interior of the wedge, ray orientations are monotone in perimeter order. Binary search selects the adjacent pair whose triangle with vertex zero contains the query ray. The polygon contains the query exactly when it lies on or inward of that pair's edge. The shared rays between triangles are internal diagonals.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "geometry/convex_polygon_queries.hpp"

int main() {
    const std::vector<cp::Point> square{{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    std::cout << (cp::point_in_convex_polygon(square, {2, 2}) == cp::PointLocation::inside) << '\n';
    std::cout << (cp::point_in_convex_polygon(square, {4, 2}) == cp::PointLocation::boundary) << '\n';
}
```

```text
1
1
```

## Contest edge cases

- Each query uses `O(log n)` time and `O(1)` extra space. A general simple polygon needs [point-in-polygon](polygon.md).
- Keep the exact integer orientation tests, including separate handling for the first and last edges. A zero orientation alone also matches the extension of an edge.
- The [AOJ adapter](../../../examples/judges/aoj_convex_polygon_queries.cpp) uses the logarithmic routine on convex cases and the generic routine on concave cases. CI runs all 20 published cases for [CGL_3_C](https://onlinejudge.u-aizu.ac.jp/problems/CGL_3_C), including two convex cases with 44 point queries.
