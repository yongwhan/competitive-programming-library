# Furthest pair by rotating calipers

[Header source](../../../include/geometry/furthest_pair.hpp) · [All reference guides](../../headers.md)

Find the diameter of a planar point set and recover a pair of original input indices.

## API

- `cp::furthest_pair(points)` accepts a vector of `cp::Point` with coordinates in `[-1'000'000'000, 1'000'000'000]`.
- It returns `std::optional<cp::FurthestPair>`. The result holds distinct zero-based indices `first < second` and the exact signed 64-bit `squared_distance`. Any maximum-distance pair is valid.
- Time is `O(n log(n+1))` and auxiliary space is `O(n)`. After the hull is built, the scan takes linear time in its vertex count.

## Correctness sketch

With one endpoint fixed, the distance to a convex combination of hull vertices cannot exceed the farthest vertex distance. Apply this fact to both endpoints to find a diameter among hull vertices. A diameter pair is antipodal, so it lies on parallel supporting lines. As the edge on one supporting line traverses the hull, the opposite support vertex advances in cyclic order. Compare both endpoints of each edge against the far support, including both far vertices when the support is an edge.

## Runnable example

```cpp
#include <iostream>

#include "geometry/furthest_pair.hpp"

int main() {
    const auto answer = cp::furthest_pair({{0, 0}, {3, 0}, {0, 2}, {1, 1}});
    std::cout << answer->first << ' ' << answer->second << ' ' << answer->squared_distance << '\n';
}
```

```text
1 2 13
```

## Contest edge cases

- Fewer than two points return an empty result. Two or more identical points yield indices 0 and 1 at distance zero.
- A collinear set reduces to the two extreme vertices. Parallel hull edges can produce ties.
- Use [Closest pair](closest_pair.md) for a minimum-distance witness. See [Furthest Pair](../../verification.md#furthest-pair) for a complete judge adapter.
