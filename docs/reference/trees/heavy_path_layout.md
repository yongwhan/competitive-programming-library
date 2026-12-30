# Heavy-path layout

[Header source](../../../include/trees/heavy_path_layout.hpp) · [All reference guides](../../headers.md)

Number a rooted tree so each subtree is contiguous and each path covers logarithmically many ranges.

## API

- Construct `cp::HeavyPathLayout(tree, root)` from a nonempty undirected tree with zero-based vertex IDs.
- `position(v)` maps a vertex to its array index. `vertex_at(i)` makes the inverse mapping.
- `subtree(v)` returns its half-open interval. `parent(v)` returns one step toward the root. The root is its own parent.
- `lca(a, b)` finds the lowest common ancestor in O(log n) time after the linear-time layout.
- `for_each_range(a, b, edges, visit)` sends half-open ranges to `visit(begin, end)` in an unspecified order. Store each edge at its child in edge mode. Use [heavy-light decomposition](heavy_light.md) for ordered, directional path folds.

## Correctness sketch

### When to choose it

Use the compact layout for subtree intervals and path operations where segment order is immaterial, such as sum, minimum, or bitwise OR. When composing functions along a directed path, use [the ordered segments](heavy_light.md) with aggregates in both directions.

### Worked proof

Each vertex chooses its largest child as heavy. Along a light edge, the child has at most half the parent's subtree size, so a path crosses logarithmically many light edges. Visit the heavy child first in preorder to make each chain and subtree contiguous.

The logarithmic bound comes from halving. If the chosen path leaves a vertex by a light edge, there is a sibling subtree at least as large as the chosen subtree. The parent contains both subtrees and itself, so the chosen subtree has fewer than half as many vertices as its parent. Applying this argument on both sides of the LCA bounds the number of visited intervals.

### Counterexample

On the path with functions `2x` and `x+1`, traversing in one direction gives `2x+1` and reversing it gives `2x+2`. A callback receiving just unordered half-open ranges cannot recover that direction. For edge queries, store each edge at its child and exclude the LCA position. [Checked directional path query](../../verification.md#vertex-set-path-composite)

## Runnable example

```cpp
#include <iostream>
#include <vector>
#include "trees/heavy_path_layout.hpp"

int main() {
    std::vector<std::vector<std::size_t>> tree{{1}, {0, 2}, {1}};
    cp::HeavyPathLayout layout(tree, 0);
    std::size_t edges = 0;
    layout.for_each_range(0, 2, true, [&](auto l, auto r) { edges += r-l; });
    std::cout << edges << '\n';
}
```

```text
2
```

## Contest edge cases

- A singleton path contributes one vertex or zero edges.
- Build time and storage are O(V). Each path has O(log V) ranges.

In [Point Set Tree Path Composite Sum (Fixed Root)](../../verification.md#point-set-tree-path-composite-sum-fixed-root), each changed edge affects one contiguous subtree. The adapter uses the old and new root-path affine maps to express the change as one affine update on that interval.
