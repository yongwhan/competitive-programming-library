# Centroid decomposition

[Header source](../../../include/trees/centroid_decomposition.hpp) · [All reference guides](../../headers.md)

Split an undirected tree into balanced components for path queries and counting.

## API

- `cp::centroid_decomposition(tree, visit)` returns the parent of every vertex in the centroid tree. The root parent is `tree.size()`.
- The callback `visit(centroid, removed)` runs before the centroid is removed. Start traversals at the centroid and skip vertices marked in the read-only `removed` view. The view changes as decomposition proceeds.
- `cp::count_tree_paths_at_distance(tree, k)` counts unordered pairs of distinct vertices at distance `k`, measured in edges.
- `cp::count_tree_paths_in_distance_range(tree, lower, upper)` counts the same pairs for an inclusive range of edge counts.

## Correctness sketch

When a rooted component has a child subtree larger than half its size, move into that child. After the move the opposite side is smaller than half. At the stopping vertex every resulting component has at most half the original vertices. For path counting, charge each path to the first centroid on it. At that centroid its endpoints lie in different branches, or one is the centroid itself. Query each branch against distances from the centroid and earlier branches before inserting its own distances. This counts every endpoint pair exactly once. For a distance range, use depth histograms and their prefix sums to count pairs whose depths add to a value in the range. Subtract the pairs from each individual branch to keep exactly the paths passing through the centroid.

## Runnable example

On the chain `0–1–2–3–4`, the first centroid is 2. The paths at distance two have endpoints `(0, 2)`, `(1, 3)`, and `(2, 4)`.

```cpp
#include <iostream>

#include "trees/centroid_decomposition.hpp"

int main() {
    const cp::AdjacencyList tree{{1}, {0, 2}, {1, 3}, {2, 4}, {3}};
    const auto parent = cp::centroid_decomposition(
        tree, [](std::size_t, const std::vector<bool>&) {});
    for (std::size_t vertex = 0; vertex < tree.size(); ++vertex) {
        if (parent[vertex] == tree.size()) {
            std::cout << vertex << '\n';
        }
    }
    std::cout << cp::count_tree_paths_at_distance(tree, 2) << '\n';
}
```

```text
2
3
```

## Contest edge cases

- Pass a connected undirected tree with valid indices, or an empty adjacency list. Each undirected edge appears once in each direction.
- Two centroids may tie. Root choice and callback order can vary with adjacency order, while the path count is invariant.
- Decomposition and both path counters take `O(n log n)` time and `O(n)` extra space, excluding custom callback work. Counting returns a 64-bit result and handles deep paths with iterative traversals. Zero-length paths are excluded. [Exact distance adapter](../../../examples/judges/fixed_length_paths.cpp) · [Distance range adapter](../../../examples/judges/cses_fixed_length_paths_ii.cpp)

For an exact histogram of unordered pair distances, subtract the within-branch self-convolutions and add the self-convolution of all depths at each centroid. Divide positive-distance counts by two. See the [Library Checker adapter](../../../examples/library-checker/frequency_table_of_tree_distance.cpp).
