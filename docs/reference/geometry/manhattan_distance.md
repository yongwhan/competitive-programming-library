# Manhattan distances

[Header source](../../../include/geometry/manhattan_distance.hpp) · [All reference guides](../../headers.md)

Maintain the largest Manhattan distance in an insertion-only set, or sum the distances between every unordered pair.

## API

- `cp::ManhattanBounds::add(point)` inserts a point. `diameter()` returns the maximum distance, or zero for an empty or singleton set.
- `cp::sum_manhattan_distances(points)` returns the exact total as a decimal string. Use up to 200,000 points within the `cp::Point` coordinate bounds.

## Correctness sketch

The largest distance is the wider of the ranges of `x+y` and `x-y`. For the pairwise total, the two axes contribute separately. A sorted coordinate at index `i` exceeds the preceding coordinates by a total of `i * coordinate - preceding_sum`. Add that contribution for both axes, using two decimal limbs for the full result.

## Runnable example

```cpp
#include <iostream>
#include <vector>
#include "geometry/manhattan_distance.hpp"

int main() {
    const std::vector<cp::Point> points{{0, 0}, {1, 0}, {1, 2}};
    cp::ManhattanBounds bounds;
    for (const auto point : points) bounds.add(point);
    std::cout << bounds.diameter() << ' ' << cp::sum_manhattan_distances(points) << '\n';
}
```

```text
3 6
```

## Contest edge cases

- To connect all points at minimum total cost, use the [Manhattan MST](manhattan_spanning_tree.md).
- Duplicate coordinates are allowed. Pairs of equal points contribute zero.
- Diameter updates and queries take constant time and storage. The total takes `O(n log n)` time and `O(n)` scratch storage.
- The exact total can exceed an unsigned 64-bit integer even when every individual coordinate fits its documented bound.
