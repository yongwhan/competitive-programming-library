# Closest pair of points

[Header source](../../../include/geometry/closest_pair.hpp) · [All reference guides](../../headers.md)

Find two points of minimum Euclidean distance without square roots.

## API

- `cp::closest_pair(points)` returns an optional `cp::ClosestPair` containing original indices `first < second` and `squared_distance`.
- Ties may return any minimizing pair. Coordinates must lie in `[-10^9, 10^9]`.
- Time is `O(n log(n+1))` with `O(n)` extra space.

## Correctness sketch

Split the points by x, then solve and merge both sides in y order. A pair crossing the split can improve the answer only when both points lie within the current distance of the split. In this strip, each point needs to examine only earlier points within that distance in y. Packing disjoint smaller cells in this rectangle bounds the number of candidates per point.

## Runnable example

```cpp
#include <iostream>

#include "geometry/closest_pair.hpp"

int main() {
    const auto pair = cp::closest_pair({{8, 9}, {-2, 1}, {-2, 3}, {0, -4}});
    std::cout << pair->first << ' ' << pair->second << ' ' << pair->squared_distance << '\n';
}
```

```text
1 2 4
```

## Contest edge cases

- Fewer than two points return `std::nullopt`.
- Duplicate coordinates can give squared distance zero at distinct indices.
- Output indices for [Closest Pair of Points](../../verification.md#closest-pair).
