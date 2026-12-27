# Spherical distance

[Header source](../../../include/geometry/spherical_distance.hpp) · [All reference guides](../../headers.md)

Compute the shortest great-circle arc length between two locations on a sphere.

## API

- `cp::spherical_distance(lat1, lon1, lat2, lon2, radius)` returns a `long double` distance in the units of `radius`.
- Use geographic angles in radians. Latitude is measured from the equator and lies in `[-π/2, π/2]`. Either east longitude convention `[-π, π]` or `[0, 2π]` works. Supply a finite nonnegative radius.
- Time and extra space are both `O(1)`.

## Correctness sketch

Rotate the first longitude to zero. For the two unit direction vectors, `x` and `y` in the code give the cross-product magnitude via `hypot`, and `z` is the dot product. The angle is `atan2(cross_magnitude, dot_product)`, which works across `[0, π]`. The sine of the latitude difference and the squared half-angle sine avoid subtracting nearly equal products for nearby locations.

## Runnable example

```cpp
#include <cmath>
#include <iostream>

#include "geometry/spherical_distance.hpp"

int main() {
    const auto pi = std::acos(-1.0L);
    std::cout << cp::spherical_distance(0, 0, 0, pi/2, 2) << '\n';
}
```

```text
3.14159
```

## Contest edge cases

The [AOJ adapter](../../../examples/judges/aoj_spherical_distance.cpp) converts degrees to radians and rounds the distance for [AOJ 0177](https://onlinejudge.u-aizu.ac.jp/problems/0177). CI checks all 23 routes in the published judge file. Local tests cover equal locations, the poles, the antimeridian, and nearly antipodal points.
