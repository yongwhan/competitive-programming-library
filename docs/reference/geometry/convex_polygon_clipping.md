# Convex polygon clipping

[Header source](../../../include/geometry/convex_polygon_clipping.hpp) · [All reference guides](../../headers.md)

Clip a convex polygon against a directed line or another convex polygon.

## API

- `cp::clip_convex_polygon(polygon, a, b)` keeps the closed left half-plane of the line from `a` to `b`. It returns a `std::vector<cp::CirclePoint>` in the subject's boundary order. Cost is `O(n)) time and output space.
- `cp::intersect_convex_polygons(subject, window)` applies that cut for each edge of a nondegenerate, counterclockwise convex window. Cost is `O(m(n+m))` time and `O(n+m)` extra space for an `n`-vertex subject and `m`-vertex window.
- Use finite coordinates and distinct line endpoints. Polygon inputs use a single cyclic traversal with no repeated closing vertex. Either subject winding works. Empty, point, and segment subjects are supported.

## Correctness sketch

Visit each subject edge in order. Emit a strict crossing of the clip line, followed by the next vertex if it lies in the closed half-plane. A vertex already on the line is emitted once as an input vertex. The resulting boundary is convex. A counterclockwise convex window is the intersection of the closed left half-planes of its edges.

## Runnable example

```cpp
#include <iostream>

#include "geometry/convex_polygon_clipping.hpp"

int main() {
    const auto clipped = cp::clip_convex_polygon(
        {{0,0},{4,0},{4,4},{0,4}}, {0,0}, {4,4});
    std::cout << clipped.size() << '\n';
}
```

```text
3
```

## Contest edge cases

- A tangent intersection can be a segment or a single point. Collinear boundary vertices are retained. The side test uses the computed `long double` sign, so near-collinear edges can be sensitive to coordinate rounding.
- The [convex cut adapter](../../../examples/judges/aoj_convex_polygon_clipping.cpp) checks the returned polygon's area on all 16 published [AOJ CGL_4_C](https://onlinejudge.u-aizu.ac.jp/problems/CGL_4_C) judge files. Local tests cover repeated cuts, shared-edge contact, and disjoint windows.
