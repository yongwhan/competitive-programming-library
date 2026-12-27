# Cartesian tree

[Header source](../../../include/trees/cartesian_tree.hpp) · [All reference guides](../../headers.md)

Build the binary tree whose inorder traversal is the original index order and whose parents have minimal values.

## API

- `cp::cartesian_tree_parents(values, less)` takes a vector and an optional comparator.
- Returns one parent index per input. The root parents itself. Equivalent values prefer the earlier index.
- Construction takes O(n) time and O(n) storage. Empty input returns an empty vector.

## Correctness sketch

While scanning indices left to right, keep the right spine of the current tree. A new value displaces all larger values on that spine. The shallowest displaced vertex becomes its left child, and the nearest remaining spine vertex parents the new vertex. This preserves both the inorder order and the heap property. Each index is pushed once and popped at most once.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "trees/cartesian_tree.hpp"

int main() {
    const auto parent = cp::cartesian_tree_parents(std::vector<int>{3, 1, 5, 2, 4});
    std::cout << parent[0] << ' ' << parent[1] << ' ' << parent[4] << '\n';
}
```

```text
1 1 3
```

## Contest edge cases

- A sorted input gives a linear-depth tree. Use an iterative traversal if the input can be large.
- Equal values still have a unique tree because the lower index wins ties.
- Use the tree to turn interval minima into LCA queries, or use the [linear-space RMQ](../data-structures/static_range_minimum.md) directly.
