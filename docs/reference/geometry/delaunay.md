# Delaunay triangulation

[Header source](../../../include/geometry/delaunay.hpp) · [All reference guides](../../headers.md)

Triangulate planar integer sites using exact orientation and in-circle tests.

## API

- Call `cp::delaunay_triangulation(points)` with `cp::Point` coordinates in `[-10^9, 10^9]`. The result contains undirected `edges` and counterclockwise `triangles`, each expressed as original zero-based indices. Point and internal edge IDs must fit in signed `int`.
- Duplicate positions use the smallest input index. With collinear input the edges link consecutive distinct positions and there are no triangles. Cocircular sites may produce any valid Delaunay triangulation.
- The implementation uses the signed 128-bit integer type available in GCC and Clang. Results use O(n) storage, including the live mesh and recycled edge slots.

## Correctness sketch

A quad-edge records two directions of an edge and the two directions of its dual. Its rotation and incidence links allow constant-time changes to vertex rings. Sort and recursively triangulate each half. From the lower common tangent, stitch the halves upward. Delete a candidate when the in-circle predicate would violate the empty-circle condition, and select the next cross-edge by the same predicate. Strict in-circle comparisons allow cocircular ties without deleting valid edges. Each bounded face is extracted as a counterclockwise triangle.

## Runnable example

```cpp
#include <iostream>

#include "geometry/delaunay.hpp"

int main() {
    const auto mesh = cp::delaunay_triangulation({{0,0},{4,0},{0,3},{4,0}});
    std::cout << mesh.edges.size() << ' ' << mesh.triangles.size() << '\n';
}
```

```text
3 1
```

## Contest edge cases

- Time is `O(n log n)`. One or zero distinct points give an empty mesh. Triangulation of the distinct sites gives candidate edges for a Euclidean MST. Reconnect duplicates separately with zero-weight edges.
- The [Euclidean MST adapter](../../../examples/library-checker/euclidean_mst.cpp) runs Kruskal on the returned edges. The exact booklet code is checked on the pinned [Library Checker Euclidean MST suite](https://judge.yosupo.jp/problem/euclidean_mst). Separate regression tests check the triangle orientation, total covered area, and empty circumcircles.
