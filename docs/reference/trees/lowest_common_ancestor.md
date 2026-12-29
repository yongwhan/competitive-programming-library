# Binary-lifting LCA

[Header source](../../../include/trees/lowest_common_ancestor.hpp) · [All reference guides](../../headers.md)

Use for common ancestors, ancestor jumps, and edge distances in a fixed rooted tree.

## API

- Construct `cp::LowestCommonAncestor(tree, root)` from a nonempty connected undirected tree using `cp::AdjacencyList`.
- `lca(a, b)` returns the lowest common ancestor. `distance(a, b)` returns the number of edges on their path.
- `kth_ancestor(v, steps)` returns an optional vertex. A zero-step jump returns `v`; a jump beyond the root returns an empty result.
- `kth_on_path(a, b, steps)` returns the vertex that many edges along the path from `a` to `b`, or an empty result if the path is shorter. It takes `O(log(n+1))` time.

## Correctness sketch

The table entry at level `j` jumps up `2^j` edges, obtained by applying the previous level twice. Binary digits combine these jumps for an arbitrary distance. To find an LCA, align depths, then take the largest jumps that keep the vertices distinct. The parent they reach next is their first common ancestor.

A path jump up to the LCA starts at the source. A jump past the LCA is an ancestor query from the destination, counting backward from the full path length. [Jump on Tree](../../verification.md#jump-on-tree)

## Runnable example

Vertices 3 and 4 share parent 1. The path from 3 to 2 crosses three edges.

```cpp
#include <iostream>

#include "trees/lowest_common_ancestor.hpp"

int main() {
    const cp::AdjacencyList tree{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    const cp::LowestCommonAncestor jumps(tree, 0);
    std::cout << jumps.lca(3, 4) << ' ' << jumps.distance(3, 2) << '\n';
    std::cout << *jumps.kth_ancestor(3, 2) << ' ' << jumps.kth_ancestor(3, 3).has_value() << '\n';
}
```

```text
1 3
0 0
```

## Contest edge cases

- A vertex is its own LCA with itself and the edge distance is zero.
- Preprocessing assumes one connected tree. Handle each component separately in a forest.
- Distances count edges, so weighted path lengths require a separate root-to-vertex distance array.

The [Persistent Queue](../../verification.md#persistent-queue) adapter records each append as a child of that version’s old tail. A queue version keeps a tail and length. To remove its front, look up the ancestor at distance length minus one, then shorten the version’s suffix.
