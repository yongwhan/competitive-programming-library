# Exact rooted and unrooted tree isomorphism

[Header source](../../../include/trees/tree_isomorphism.hpp) · [All reference guides](../../headers.md)

Compare tree shapes or classify every rooted subtree by its exact shape.

## API

- `rooted_tree_isomorphic(a, root_a, b, root_b)` compares two rooted shapes.
- `tree_isomorphic(a, b)` compares two unrooted shapes.
- `classify_rooted_subtrees(tree, root)` returns a `count` and a dense zero-based `class_id` per vertex for the subtrees oriented away from `root`. Labels apply within that call. An empty tree produces zero classes.

## Correctness sketch

Assign each subtree a shared integer identifier keyed by its sorted vector of child identifiers. Trees are equal exactly when their root identifiers match. For unrooted trees, peel leaf layers to find the one or two centers and test the possible center alignments.

## Runnable example

```cpp
#include <iostream>

#include "trees/tree_isomorphism.hpp"

int main() {
    const cp::AdjacencyList a{{1}, {0, 2}, {1}}, b{{1, 2}, {0}, {0}};
    std::cout << cp::tree_isomorphic(a, b) << ' ' << cp::rooted_tree_isomorphic(a, 0, b, 0) << '\n';
}
```

```text
1 0
```

## Contest edge cases

The routines use exact map keys and take O(n log(n+1)) time and O(n) space. A two-center tree can map either center to the other tree’s chosen center. Traversals are iterative on deep trees.
