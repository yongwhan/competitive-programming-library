# Binary-lifting LCA

[Header source](../../../include/trees/lowest_common_ancestor.hpp) · [All reference guides](../../headers.md)

Use for common ancestors, ancestor jumps, and edge distances in a fixed rooted tree.

## API

- Construct `cp::LowestCommonAncestor(tree, root)` from a nonempty connected undirected tree using `cp::AdjacencyList`.
- `lca(a, b)` returns the lowest common ancestor. `distance(a, b)` returns the number of edges on their path.
- `kth_ancestor(v, steps)` returns an optional vertex. A zero-step jump returns `v`; a jump beyond the root returns an empty result.
- `kth_on_path(a, b, steps)` returns the vertex that many edges along the path from `a` to `b`, or an empty result if the path is shorter. It takes `O(log(n+1))` time.

## Correctness sketch

### When to choose it

Choose binary lifting for repeated ancestor jumps, lowest common ancestor, or distances on a fixed rooted tree. If edges can change, use a dynamic tree structure. If you only need one ancestor query, walking parent chains avoids preprocessing.

The table entry at level `j` jumps up `2^j` edges, obtained by applying the previous level twice. Binary digits combine these jumps for an arbitrary distance. To find an LCA, align depths, then take the largest jumps that keep the vertices distinct. The parent they reach next is their first common ancestor.

A path jump up to the LCA starts at the source. A jump past the LCA is an ancestor query from the destination, counting backward from the full path length. [Jump on Tree](../../verification.md#jump-on-tree)

### Worked proof

The jump table is exact by induction. Two jumps of 2^(j−1) edges form a jump of 2^j. To find the LCA, lift the deeper vertex until the depths agree. This cannot move it above the LCA because the aligned depth is the original shallower depth. If the vertices now agree, that vertex is the answer.

Otherwise let r be the common distance from the two vertices to their LCA. Equal-length jumps land at distinct vertices exactly when their length is less than r. A larger jump reaches the shared ancestor chain. Taking powers in descending order therefore advances r−1 edges toward the LCA, and the next parent is exactly the LCA. In a tree with edges 0–1, 1–2, 1–3, 3–4 and root 0, lift 4 to 3 to align it with 2. Their parents agree at 1, so the path from 2 to 4 has (2−1)+(3−1)=3 edges.

### Counterexample

Vertices 2 and 3 in that example have equal depth but are two edges apart. Distances using only the absolute depth difference work when one query vertex is an ancestor of the other and fail for sibling branches.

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

### Checked exercise

Use [Distance Queries](../../verification.md#cses-distance-queries). Try a same-vertex query, an ancestor-to-descendant query, and a query crossing two branches.
