# Tree distance sums

[Header source](../../../include/trees/tree_distance_sums.hpp) · [All reference guides](../../headers.md)

Maintain vertex weights and sum the weights at distances in a given interval around a query vertex.

## API

- Construct `cp::TreeDistanceSums(tree)` on a connected undirected unweighted tree. The empty tree is also a valid construction. All weights start at zero.
- `add(vertex, delta)` adds a signed 64-bit delta to a vertex. To track active vertices, use weight one for active and zero for inactive, and issue the corresponding delta when a state changes.
- `sum(vertex, lower, upper)` reads the weight at distances in `[lower,upper)`. Distances count edges.

## Correctness sketch

At a centroid, bucket vertices by their distance from it. Maintain a total bucket and a separate bucket for each remaining branch. Along a query vertex's centroid ancestor chain, subtract its distance to the current centroid from the requested distance bounds. Take the total and subtract the bucket of its own branch. A target in a different branch has a path through that centroid and contributes once, at the first level where the two vertices separate. A target in the same branch remains eligible deeper in the decomposition.

## Runnable example

```cpp
#include <iostream>

#include "trees/tree_distance_sums.hpp"

int main() {
    const cp::AdjacencyList chain{{1}, {0, 2}, {1}};
    cp::TreeDistanceSums sums(chain);
    sums.add(0, 2);
    sums.add(2, 7);
    std::cout << sums.sum(1, 1, 2) << '\n';
    sums.add(0, -2);
    std::cout << sums.sum(0, 2, 3) << '\n';
}
```

```text
9
7
```

## Contest edge cases

- Decomposition takes `O(n log(n+1))` time and space. Additions and queries take `O(log²(n+1))` time. The constructor traverses components iteratively.
- Distance zero includes the query vertex. Empty intervals return zero, and bounds may extend beyond the tree diameter.
- Deltas, bucket sums, and intermediate additions and differences must fit in signed 64 bits. Both the topology and the unit edge lengths are fixed. [Library Checker adapter](../../../examples/library-checker/vertex_add_range_contour_sum_on_tree.cpp)
