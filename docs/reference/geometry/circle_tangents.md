# Circle tangents

[Header source](../../../include/geometry/circle_tangents.hpp) · [All reference guides](../../headers.md)

Find common tangents of two circles, or tangents to a circle through a point.

## API

- Call `cp::circle_tangents(a, b, eps)` with two `cp::Circle` values. Give the first circle a positive radius. A zero second radius represents a point. All coordinates and radii must be finite.
- Each entry in `lines` gives the contact points `first` and `second` and the unit `normal` pointing from the first center toward its contact. The line passes through `first` perpendicular to `normal`, including when both contacts coincide. `inner` is true when the circle centers lie on opposite sides of the tangent.
- `coincident` indicates two identical circles, which have infinitely many common tangents. Distinct concentric circles have no common tangents. A point inside, on, or outside the first circle gives zero, one, or two tangents respectively.

## Correctness sketch

Project the center difference onto the tangent's unit normal. For an outer tangent the projection equals the radius difference, since both contact offsets point the same way. For an inner tangent it equals the radius sum, since the second offset points the other way. Dividing by the center distance fixes the component of the normal along that direction. Its perpendicular component has two signs or vanishes at tangency. The two families coincide for a point, so the routine visits just one family in that case.

## Runnable example

```cpp
#include <iostream>

#include "geometry/circle_tangents.hpp"

int main() {
    const auto common = cp::circle_tangents({{0, 0}, 3}, {{10, 0}, 3});
    const auto from_point = cp::circle_tangents({{0, 0}, 3}, {{5, 0}, 0});
    std::cout << common.lines.size() << ' ' << from_point.lines.size() << '\n';
}
```

```text
4 2
```

## Contest edge cases

- Time and extra storage are constant. Output order is unspecified. Keep the normal when tangency makes the two contact points coincide.
- Epsilon applies to the normalized projection and defaults to `1e-12L`. Near a tangency threshold the two solutions can be treated as one.
- The exact booklet code is checked on [AOJ CGL_7_F](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_F) and [AOJ CGL_7_G](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_G). The adapters use the same routine for [point tangents](../../../examples/judges/aoj_point_circle_tangents.cpp) and [common tangents](../../../examples/judges/aoj_common_circle_tangents.cpp).
