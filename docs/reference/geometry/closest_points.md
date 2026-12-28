# Closest points by sweep

[Header source](../../../include/geometry/closest_points.hpp) · [All reference guides](../../headers.md)

Find a closest pair of point values in O(n log n) time and O(n) space.

## API

- Call `cp::closest_points(points)` with at least two integer points in the range supported by `cp::Point`.
- The result contains any two point values at minimum distance. Equal values are returned when duplicate points are closest.
- Use [closest pair](closest_pair.md) when a result needs original input indices.

## Correctness sketch

The sweep visits points in increasing y-coordinate. It removes earlier points separated by at least the current search radius vertically and uses the ordered set to limit the horizontal search. Any improving pair lies within both limits. A zero distance is already optimal.

## Runnable example

```cpp
#include <iostream>
#include "geometry/closest_points.hpp"

int main() {
    const auto [a, b] = cp::closest_points({{0, 0}, {3, 4}, {0, 2}});
    std::cout << cp::squared_distance(a, b) << '\n';
}
```

```text
4
```

## Contest edge cases

- Check the input size before calling with a collection that might contain fewer than two points.
- With duplicate coordinates, compare the returned values before mapping them back to two distinct source indices.
- Exact squared-distance comparisons rely on the documented integer coordinate bounds.
