# Weighted tree diameter and path

[Header source](../../../include/trees/weighted_tree_diameter.hpp) · [All reference guides](../../headers.md)

Find the maximum distance in a weighted tree and recover a path attaining it.

## API

- `weighted_tree_diameter(tree)` accepts an adjacency list of `cp::WeightedEdge` entries with both directions of every edge. Weights are nonnegative.
- The result contains the total `length` and the zero-based `path` in order, including both endpoints.

## Correctness sketch

A farthest vertex from any root is an endpoint of some diameter when weights are nonnegative. Traverse again from that endpoint to find a farthest vertex and retain predecessor indices on the second traversal. Reversing the predecessor chain recovers the path in endpoint order.

## Runnable example

```cpp
#include <iostream>

#include "trees/weighted_tree_diameter.hpp"

int main() {
    const auto diameter = cp::weighted_tree_diameter({{{1, 5}}, {{0, 5}, {2, 8}}, {{1, 8}}});
    std::cout << diameter.length << ' ' << diameter.path.size() << '\n';
}
```

```text
13 3
```

## Contest edge cases

A singleton returns length zero and a one-vertex path. An empty tree returns an empty path. Ties can choose any optimum. The input must be connected and acyclic when nonempty, and path lengths must fit `std::uint64_t`. Both traversals are iterative and take O(n) total time and space.
