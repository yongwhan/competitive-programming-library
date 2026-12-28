# Nearest sites in Manhattan distance

[Header source](../../../include/geometry/nearest_manhattan.hpp) · [All reference guides](../../headers.md)

Find each query point’s distance to its closest site in an offline batch.

## API

`nearest_manhattan_distances(sites, queries)` takes (x, y) pairs, with at least one site. Distances preserve query order. Coordinates, signed reflections, sums, and distances must fit 64-bit arithmetic.

## Correctness sketch

Reflect each quadrant into a southwest query. In a sweep by x, insert sites before queries at the same coordinate. For each query, an inclusive prefix maximum over y finds the greatest site x+y in that quadrant. Subtract this from the query x+y and minimize across reflections.

## Runnable example

```cpp
#include <iostream>

#include "geometry/nearest_manhattan.hpp"

int main() {
    const auto distances = cp::nearest_manhattan_distances({{0, 0}, {8, 0}}, {{2, 1}, {7, 4}});
    for (auto distance : distances) std::cout << distance << '\n';
}
```

```text
3
5
```

## Contest edge cases

The time is O((n+m) log(n+m+1)) and the space is O(n+m). Equal x or y coordinates belong to both adjacent quadrants. A query on a site has distance zero.
