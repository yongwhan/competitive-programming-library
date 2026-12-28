# Integer convex hull

[Header source](../../../include/geometry/convex_hull.hpp) · [All reference guides](../../headers.md)

Use to find the extreme vertices enclosing a set of integer points.

## API

- `cp::Point{x, y}` stores signed 64-bit coordinates. `orientation(a, b, c)` is positive for a counterclockwise turn, zero for collinearity, and negative for a clockwise turn.
- `cp::convex_hull(points)` returns the extreme vertices counterclockwise from the lexicographically smallest point. Each hull vertex occurs once.
- `cp::convex_hull_boundary(points)` also retains every distinct point on a hull edge. If all points are collinear, it returns the distinct points in lexicographic order.

## Correctness sketch

Sort and deduplicate the input. While building each monotone chain, remove middle points of non-left turns. Those points are interior to the chain or lie on an edge. The forward and reverse scans give the two hull chains, and joining them once at each endpoint yields the convex boundary.

## Runnable example

A duplicate corner, an interior point, and an edge point are omitted.

```cpp
#include <iostream>

#include "geometry/convex_hull.hpp"

int main() {
    const auto hull = cp::convex_hull({{0, 0}, {0, 0}, {1, 0}, {2, 0},
                                       {2, 2}, {0, 2}, {1, 1}});
    for (const auto& point : hull) {
        std::cout << point.x << ' ' << point.y << '\n';
    }
}
```

```text
0 0
2 0
2 2
0 2
```

## Contest edge cases

- Empty input produces an empty hull. One distinct point is returned by itself, and a collinear set returns its two endpoints.
- Coordinates must lie in `[-1'000'000'000, 1'000'000'000]` so the implemented cross products fit.
- If the judge wants every boundary point, this extreme-vertex hull omits collinear edge points by design.
