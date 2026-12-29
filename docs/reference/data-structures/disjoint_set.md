# Disjoint-set union

[Header source](../../../include/data-structures/disjoint_set.hpp) · [All reference guides](../../headers.md)

Use when undirected connections are added and queries ask whether two elements belong to the same component.

## API

- `cp::DisjointSet(count)` creates `count` singleton components.
- `find(x)` returns a representative. `connected(a, b)` compares representatives.
- `unite(a, b)` joins their components and returns whether a merge occurred.
- `component_size(x)` returns the size of the component containing `x`.

## Correctness sketch

### When to choose it

Choose union-find for undirected connections added online. If edges only disappear and the whole sequence is known, reverse the sequence and add edges. For mixed insertions and deletions known in advance, consider rollback union-find over edge lifetimes.

Parent pointers form a forest with one root per component. Joining two roots merges exactly those two trees. Path halving redirects a node to an ancestor, so it cannot change the node's root. The size kept at each root is updated only when two disjoint components join.

### Worked proof

After each insertion, the sets must equal the graph's connected components. Initially both contain only singletons. An edge inside one component cannot merge any others. For an edge across two components, every vertex in either component gains a path to every vertex in the other. No vertex outside them gains a path, because any newly available path must use the new edge and therefore enter one of these two components. This proves the invariant by induction.

For components of sizes 3 and 2, a merge decreases the component count by one, produces a component of size 5, and connects exactly 6 previously disconnected unordered pairs. Any later road between the same two endpoints leaves all three statistics unchanged.

### Counterexample

Deleting one edge of a triangle keeps all three vertices connected, while deleting an edge of a three-vertex path disconnects a vertex. The union-find sets before deletion are identical. Removing or editing an internal parent pointer cannot recover the missing graph information.

## Runnable example

Two links connect elements 0 through 2. A third link within that component leaves its size unchanged.

```cpp
#include <iostream>

#include "data-structures/disjoint_set.hpp"

int main() {
    cp::DisjointSet sets(4);
    sets.unite(0, 1);
    sets.unite(1, 2);
    std::cout << sets.unite(0, 2) << '\n';
    std::cout << sets.component_size(0) << '\n';
    std::cout << sets.connected(0, 3) << '\n';
}
```

```text
0
3
0
```

## Contest edge cases

- A self-merge or duplicate edge returns false. Use that return value when counting components.
- A representative may change on a later union. Query it again before storing data at the current root.
- Use [rollback disjoint set](rollback_disjoint_set.md) when you need to undo merges in reverse order.

For [complement components](../../verification.md#connected-components-of-complement-graph), union the non-neighbors of a minimum-degree pivot with that pivot. Only its neighbors require pairwise checks. The square of the minimum degree is at most twice the edge count.

Use [offline potential constraints](potential_constraints.md) for group-valued relationships with consistency and relative-potential queries.

The [Range Parallel Unionfind](../../verification.md#range-parallel-unionfind) adapter keeps one disjoint set per power-of-two block length. A new block join propagates to both halves, while a block already connected needs no further work. Each vertex-level merge contributes the product of the two component weight sums.

### Checked exercise

Use [Road Construction](../../verification.md#cses-road-construction). For edges 1–2, 2–3, 1–3 on four vertices, predict the component count and largest size after each operation before running the checked source.
