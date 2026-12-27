# 3D convex hull

[Header source](../../../include/geometry/convex_hull_3d.hpp) · [All reference guides](../../headers.md)

Construct the boundary of a 3D integer point cloud as oriented triangles.

## API

- Call `cp::convex_hull_3d(points)` with `cp::Point3` coordinates in `[-10^9, 10^9]`. The result is a vector of outward-facing triangles indexed by the original points. Point IDs must fit in signed `int`.
- The result is empty for affine dimension below three. Duplicate positions, interior points, and coplanar boundary points on a full-dimensional hull are allowed. A polygonal facet can be represented by several coplanar triangles, and a boundary point can remain in that triangulation.
- `cp::orientation3(a,b,c,d)` is a signed 128-bit six-times-volume predicate. Positive means `d` lies on the side of the normal `(b-a) × (c-a)`. The implementation requires GCC or Clang support for signed 128-bit arithmetic.

## Correctness sketch

Find a nondegenerate tetrahedron and orient its faces away from the interior. Insert the remaining points. Delete every face whose outward side contains the new point. An edge shared by two deleted faces occurs in opposite directions and cancels. The remaining directed edges are the horizon, where new outward triangles join the retained boundary to the new point. A point with no visible face lies inside or on the existing hull and changes nothing.

## Runnable example

```cpp
#include <iostream>

#include "geometry/convex_hull_3d.hpp"

int main() {
    const auto faces = cp::convex_hull_3d({{0,0,0},{4,0,0},{0,4,0},{0,0,4},{1,1,1}});
    std::cout << faces.size() << '\n';
}
```

```text
4
```

## Contest edge cases

- Face scans and average constant-time horizon hashing give expected `O(n²)` time and `O(n)` extra space. The number of boundary triangles is linear in the input size.
- Handle planar, collinear, or singleton cases separately if a lower-dimensional hull is needed. For surface area or volume, accumulate contributions over the returned triangles. Group equal supporting planes if the task asks for polygonal facet counts.
- The [World Finals adapter](../../../examples/judges/omnicircumnavigation.cpp) tests origin containment and handles flat inputs by projection. CI checks the exact printed code on both [published Google Code Jam judge datasets](https://github.com/google/coding-competitions-archive/tree/main/codejam/2017/world_finals/omnicircumnavigation).
