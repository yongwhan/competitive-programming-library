# Line–hull intersection

[Header source](../../../include/geometry/line_hull_intersection.hpp) · [All reference guides](../../headers.md)

Query a fixed convex polygon with an infinite directed line. The routine classifies the intersection and returns the relevant vertices or edges.

## API

- Construct `cp::LineHull(hull)` from at least three strictly convex corners in counterclockwise order with no repeated endpoint. For unordered points or redundant collinear vertices, build the hull with `cp::convex_hull` first. The class rotates the corner sequence. Use `vertices()` to interpret returned indices.
- Call `hull.intersect(a, b)` with two distinct points on the line. All supplied point coordinates must lie in `[-10^9, 10^9]`.
- For `LineHullKind::disjoint`, there is no contact. For `tangent`, both indices identify the touching vertex. For `overlap`, the indices identify the endpoints of the coincident hull edge in counterclockwise order.
- For `crossing`, `first` and `second` are the starts of the edges where the counterclockwise traversal enters and leaves the closed left half-plane. The endpoints of edge `i` are vertices `i` and `(i+1) % n`. When the line goes through a vertex, the reported edge ends at that vertex.
- `whole_left` tells whether every vertex lies on or to the left of the directed line. Indices are irrelevant for a disjoint result.

## Correctness sketch

The edge directions of a strict convex polygon are cyclically sorted by angle. Rotate once to put the minimum angle first. For a line direction `d`, the change in signed side value on a polygon edge is the cross product of `d` with that edge. Binary searches for `d` and `-d` therefore locate minimum and maximum side values. They decide disjointness and identify any supporting vertex or edge. If the polygon has vertices on both sides, its two chains between the extrema are monotone in signed side value. Binary search each chain for the first point on or beyond the line.

## Runnable example

```cpp
#include <iostream>

#include "geometry/line_hull_intersection.hpp"

int main() {
    const cp::LineHull hull({{0, 0}, {6, 0}, {6, 4}, {0, 4}});
    const auto hit = hull.intersect({2, -1}, {2, 5});
    std::cout << (hit.kind == cp::LineHullKind::crossing) << '\n';
    std::cout << hull.vertices()[hit.first].x << ' ' << hull.vertices()[hit.second].x << '\n';
}
```

```text
1
6 0
```

## Contest edge cases

- The constructor costs `O(n)` time and storage for an already strict, ordered hull. Each query uses `O(log n)) time and `O(1)` extra space.
- The API takes an infinite directed line. Reversing its direction swaps the left and right half-planes. Compute crossing coordinates by interpolating the two signed side values on each returned edge.
- The [AOJ adapter](../../../examples/judges/aoj_line_hull_intersection.cpp) combines the crossing edges with shoelace prefix sums to answer [CGL_4_C Convex Cut](https://onlinejudge.u-aizu.ac.jp/problems/CGL_4_C). This includes lines through corners and lines parallel to the sides.
