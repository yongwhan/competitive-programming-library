# Virtual tree

[Header source](../../../include/trees/virtual_tree.hpp) · [All reference guides](../../headers.md)

Compress the subtree connecting a subset of vertices so that a query or tree DP visits only the terminals and their branching ancestors.

## API

- `cp::build_virtual_tree(layout, terminals)` takes a preprocessed [heavy-light decomposition](heavy_light.md) and a vector of original zero-based vertex IDs. Duplicates are allowed.
- The result's `vertices` are in heavy-light preorder. Each entry has its original `vertex`, its optional `parent` index in the result, and the number of original edges `distance` to its parent. The root's parent is empty and its distance is zero.
- Preprocess a tree with `n` vertices in `O(n)) time and space. For `k` supplied terminals, building a virtual tree takes `O(k log(k+1) + k log(n+1))` time and `O(k)` space. There are at most `2u-1` entries for `u > 0` distinct terminals.

## Correctness sketch

A branching vertex in the connecting subtree has terminals in at least two of its child subtrees. Their preorder intervals are consecutive at some boundary in the sorted terminal list, so the branching vertex appears as the LCA of a consecutive pair. In the augmented preorder, a stack of subtree intervals finds the nearest retained ancestor. The difference in depths gives the length of each compressed edge.

## Runnable example

```cpp
#include <iostream>

#include "trees/virtual_tree.hpp"

int main() {
    const cp::AdjacencyList graph{{1}, {0, 2, 3}, {1}, {1, 4}, {3}};
    const cp::HeavyLight layout(graph, 0);
    const auto tree = cp::build_virtual_tree(layout, {2, 4});
    std::size_t edges = 0;
    for (const auto& entry : tree.vertices) {
        edges += entry.distance;
    }
    std::cout << tree.vertices.size() << ' ' << edges << '\n';
}
```

```text
3 3
```

## Contest edge cases

- Empty terminals yield an empty result. A single distinct terminal is the virtual root.
- The virtual root is the LCA of the terminals. Include the original root as a terminal if the query must retain it.
- Use original root-distance differences for weighted edges. The reported distance counts edges.
- Practice with [AtCoder Minimum Steiner Tree](https://atcoder.jp/contests/abc368/tasks/abc368_d?lang=en). For an application to per-color tree DP, see the [USACO Guide](https://usaco.guide/plat/VT).
