# Heavy-light decomposition

[Header source](../../../include/trees/heavy_light.hpp) · [All reference guides](../../headers.md)

Use to translate subtree and path queries on a rooted tree into ranges for a segment tree or Fenwick tree.

## API

- Construct `cp::HeavyLight(tree, root)` from a nonempty connected undirected tree using `cp::AdjacencyList`.
- `position(v)` maps a vertex onto the linear layout, `vertex_at(i)` reverses that mapping, and `subtree(v)` returns the half-open interval including `v`.
- `depth(v)` returns the number of edges from the preprocessing root to `v` in constant time.
- `path(a, b, edges)` returns half-open `Segment` objects in traversal order. Reverse traversal within a segment when its `reversed` flag is set. `for_each_path_segment(a, b, edges, visit)` streams the same segments, and `lca(a, b)` returns their lowest common ancestor.

## Correctness sketch

Select the largest child subtree as the heavy child and number its chain before processing the light subtrees. Heavy chains and whole subtrees then occupy contiguous ranges. Moving across a light edge toward the root at least doubles the subtree size, so a path crosses only logarithmically many chains. Emitting the source-side segments before the destination-side segments preserves direction.

## Runnable example

The path from 3 to 2 visits 3, 1, 0, then 2. Recover that order from the segments.

```cpp
#include <iostream>

#include "trees/heavy_light.hpp"

int main() {
    const cp::AdjacencyList tree{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    const cp::HeavyLight layout(tree, 0);
    for (const auto segment : layout.path(3, 2)) {
        for (auto i = segment.begin; i < segment.end; ++i) {
            const auto position = segment.reversed ? segment.end - 1 - (i - segment.begin) : i;
            std::cout << layout.vertex_at(position) << '\n';
        }
    }
}
```

```text
3
1
0
2
```

## Contest edge cases

- For edge queries, store the weight of an edge at its child vertex's position and set `edges` to true. The LCA's position is then omitted. A path from a vertex to itself has no edge segments.
- Honor `reversed` for noncommutative aggregates. Simple sums are insensitive to direction.
- The layout is built for the supplied root. Rebuild if the problem requires a different decomposition.
