# Convex hull diameter

[Header source](../../../include/geometry/hull_diameter.hpp) · [All reference guides](../../headers.md)

Find a pair of points with maximum distance among the vertices of a given convex hull.

## API

Call `cp::hull_diameter(hull)` with a nonempty counterclockwise hull. Consecutive vertices must be distinct, and the hull must contain no middle collinear points. The result contains two indices into the hull.

## Correctness sketch

As each hull edge advances, its opposite support vertex advances around the hull. Rotate that vertex while the triangle area increases. Check both opposite vertices when the support is an edge. Every diameter has an antipodal pair of endpoints.

## Runnable example

```cpp
#include <iostream>
#include "geometry/hull_diameter.hpp"

int main() {
    std::vector<cp::Point> hull{{0,0},{3,0},{3,4},{0,4}};
    auto [a,b] = cp::hull_diameter(hull);
    std::cout << cp::squared_distance(hull[a],hull[b]) << '\n';
}
```

```text
25
```

## Contest edge cases

- A one-point hull returns the same point twice.
- Use [furthest pair](furthest_pair.md) for arbitrary input points and original indices.
- Time is O(n) for a hull of n vertices.
