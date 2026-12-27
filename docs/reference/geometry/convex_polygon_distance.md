# Convex polygon distance

[Header source](../../../include/geometry/convex_polygon_distance.hpp) · [All reference guides](../../headers.md)

Find the minimum Euclidean distance between two filled convex hulls.

## API

- Call `cp::convex_polygon_distance(a, b)` with two `std::vector<cp::Point>` hulls. Use strict counterclockwise corners and integer coordinates in `[-10^12, 10^12]`. Singletons and segments with distinct endpoints are accepted.
- Return type is `long double`. Contact, overlap, and containment give zero. An empty input gives positive infinity.
- Time and extra space are `O(n+m)`.

## Correctness sketch

Reflect the second hull through the origin and compute the Minkowski sum. Every point of that sum is a difference of one point from each hull. If the origin lies inside the sum, the sets meet. Otherwise the nearest point is on an edge or at a corner. Each edge contributes its closest point to the origin, using the perpendicular projection when it falls on the edge and the nearer endpoint otherwise.

## Runnable example

```cpp
#include <iostream>

#include "geometry/convex_polygon_distance.hpp"

int main() {
    std::cout << cp::convex_polygon_distance(
        {{0,0},{1,0},{1,1},{0,1}}, {{3,0},{4,0},{4,1},{3,1}}) << '\n';
}
```

```text
2
```

## Contest edge cases

- Distances measure filled sets. If one polygon lies inside another, the result is zero even when their boundaries are separated.
- The [AOJ CGL_2_D adapter](../../../examples/judges/aoj_segment_distance.cpp) tests the exact routine on 3,064 published segment-distance queries. Local tests cover the POJ 3608 sample and compare random polygon pairs against an independent edge-pair scan.
