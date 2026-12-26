# Gomory–Hu tree

[Header source](../../../include/graphs/gomory_hu_tree.hpp) · [All reference guides](../../headers.md)

Represent every pairwise minimum cut of an undirected capacitated graph with one weighted tree.

## API

- Construct `cp::GomoryHuTree(vertices, edges)` with `cp::GomoryHuEdge{from, to, capacity}` records. Each record is one undirected edge with a nonnegative 64-bit capacity.
- `min_cut(u, v)` returns the minimum cut value between distinct vertices. A minimum-weight edge on their tree path identifies a minimum cut. Removing that edge from the tree gives the two sides of the cut in the original graph.
- `edges()` exposes the weighted tree edges. An empty graph or a one-vertex graph has no tree edges.

## Correctness sketch

Start with every vertex attached to vertex zero. For each nonroot vertex, compute a minimum cut against its current parent using a fresh residual network. Move that parent’s children on the source side under the source. If the parent’s own parent is on the source side, rotate the two parent links and transfer the previous cut weight. Uncrossing undirected cuts justifies these changes and preserves previously established cut values. The resulting tree represents each original cut value as the weakest edge on the path between the terminals. Binary lifting combines path minima to answer queries.

## Runnable example

The triangle has capacities 3 on `0–1`, 1 on `0–2`, and 2 on `1–2`. Separating 0 and 1 costs 4 by cutting both edges incident to 0. Separating vertex 2 from either original vertex costs 3.

```cpp
#include <iostream>

#include "graphs/gomory_hu_tree.hpp"

int main() {
    const cp::GomoryHuTree tree(3, {{0, 1, 3}, {0, 2, 1}, {1, 2, 2}});
    std::cout << tree.min_cut(0, 1) << '\n';
    std::cout << tree.min_cut(0, 2) << '\n';
    std::cout << tree.min_cut(1, 2) << '\n';
}
```

```text
4
3
3
```

## Contest edge cases

- Parallel edges contribute separately. Self-loops and zero-capacity edges have no effect. Disconnected pairs have cut value zero.
- Construction uses `V-1` [Dinic](flow_network.md) runs for a nonempty input, plus linear work in the vertices and edges per run and `O(V log V)` to index the tree. Extra space is `O(E + V log V)` and each query takes `O(log V)`.
- Cut values must fit in `uint64_t`. A cut larger than that range raises `std::overflow_error`. Luogu P4897 labels the vertices from zero through `n`, so its adapter constructs a tree on `n + 1` vertices. [Luogu adapter](../../../examples/judges/gomory_hu_min_cut.cpp)
