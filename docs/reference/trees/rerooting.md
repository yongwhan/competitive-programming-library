# Tree rerooting

[Header source](../../../include/trees/rerooting.hpp) · [All reference guides](../../headers.md)

Compute a tree DP result for every choice of root without solving the tree again for each vertex.

## API

- `cp::reroot_tree(vertices, edges, identity, merge, finish, lift)` accepts a tree of undirected zero-based pairs and returns one value per root. The empty tree returns an empty vector.
- `merge(a,b)` combines contributions associatively with the supplied identity. Neighbor contributions are merged in edge insertion order.
- `finish(u, aggregate)` adds the effect of vertex u. `lift(value, from, to)` turns a finalized value into the contribution across the specified directed edge.
- Time and space are `O(V)` for constant-size values and constant-time callbacks. The traversal is iterative.

## Correctness sketch

A directed edge message depends on all incoming messages to its source except the message from its destination. A bottom-up pass computes child-to-parent messages. In the top-down pass, prefix and suffix merges give the aggregate excluding any one neighbor in constant time per edge. Finishing the aggregate of all neighbors gives the result at that root.

## Runnable example

```cpp
#include <cstddef>
#include <iostream>

#include "trees/rerooting.hpp"

int main() {
    const auto sizes = cp::reroot_tree(
        3, {{0, 1}, {1, 2}}, 0,
        [](int a, int b) { return a + b; },
        [](std::size_t, int subtotal) { return subtotal + 1; },
        [](int value, std::size_t, std::size_t) { return value; });
    std::cout << sizes[0] << ' ' << sizes[1] << ' ' << sizes[2] << '\n';
}
```

```text
3 3 3
```

## Contest edge cases

- The graph must be a connected tree. Each edge appears once in the input vector.
- Associativity is required. Commutativity is optional. Keep the documented neighbor order if your operation is order-sensitive.
- See [Subtree](../../verification.md#atcoder-dp-subtree) for modular products and [Tree Distances II](../../verification.md#cses-tree-distances-ii) for additive distance state.

For an affine map on each edge, carry the pair (sum, count). Crossing an edge with map x ↦ bx+c sends the sum to b·sum+c·count. See the [Tree Path Composite Sum adapter](../../../examples/library-checker/tree_path_composite_sum.cpp).
