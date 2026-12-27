# Polyhedron volume

[Header source](../../../include/geometry/polyhedron_volume.hpp) · [All reference guides](../../headers.md)

Compute the exact signed volume of a closed, triangulated polyhedron with integer vertices.

## API

- `cp::signed_polyhedron_volume_six(points, faces)` returns six times the signed volume as `__int128_t`. Outward triangles give a positive result, reversing the winding negates it, and an empty face list gives zero. Convert to `long double` and divide by six for a floating-point volume.
- Pass `std::vector<cp::Point3>` with coordinates in `[-10^9, 10^9]` and `std::vector<std::array<int,3>>` of valid vertex indices. The running signed 128-bit sum must fit. The face list may come from `cp::convex_hull_3d` or from a consistently oriented mesh, including a concave mesh. The routine assumes a closed boundary and does not validate it.
- Time is `O(F)` for `F` triangles. Extra space is `O(1)`.

## Correctness sketch

Use a vertex as a common origin. Each triangle contributes the signed six-times-volume of a tetrahedron formed with that origin. In the signed sum, the internal sides cancel because each mesh edge has opposite directions in its two incident faces. This also preserves the sign of inward-facing cavity boundaries in a mesh oriented out of the solid.

## Runnable example

```cpp
#include <iostream>

#include "geometry/polyhedron_volume.hpp"

int main() {
    const std::vector<cp::Point3> p{{0,0,0},{2,0,0},{0,3,0},{0,0,4}};
    const auto six = cp::signed_polyhedron_volume_six(p, cp::convex_hull_3d(p));
    std::cout << static_cast<long double>(six) / 6 << '\n';
}
```

```text
4
```

## Contest edge cases

The [Polycut adapter](../../../examples/judges/polycut_total_volume.cpp) constructs the uncut hull and computes its volume. The cuts partition the original solid. CI sums the official output volumes in decimal and recovers the integer six-times-volume for an exact comparison. The [contest archive](https://github.com/wangyenjen/icpc-xuzhou-2019/tree/328b3a05dec588620d6a7258802f720505d543d5/problems/pD/data) publishes 11 judge inputs and 2 samples. Local tests also cover a concave prism, reversed winding, and the coordinate bound.
