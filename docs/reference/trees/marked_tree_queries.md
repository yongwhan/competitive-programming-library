# Marked walks and separated vertices in trees

[Header source](../../../include/trees/marked_tree_queries.hpp) · [All reference guides](../../headers.md)

Connect endpoints while visiting selected vertices, or choose a maximum separated subset of a tree.

## API

- `VisitAnyMarkedTreeVertex(tree, marks).distance(a, b)` finds the shortest walk visiting at least one marked vertex.
- `VisitAllMarkedTreeVertices(tree, marks).distance(a, b)` finds the shortest walk visiting every marked vertex.
- `maximum_separated_tree_vertices(tree, separation)` returns a maximum subset of vertices with that minimum pairwise distance.

## Correctness sketch

For one mark, minimize the nearest-mark distance along the simple endpoint path, using a heavy-light decomposition and range minima. For all marks, peel unmarked leaves to get the connecting core. Count each core edge twice except those on the path between the endpoint attachments, and add the two attachment distances. For separation, root the tree and consider deepest remaining vertices first. Any two conflicting future neighbors of the current deepest vertex conflict with each other, by comparing their lowest common ancestors with it. The resulting greedy rule is optimal, and centroid distances test adjacency to the selected set.

## Runnable example

```cpp
#include <iostream>

#include "trees/marked_tree_queries.hpp"

int main() {
    const cp::AdjacencyList path{{1}, {0, 2}, {1}};
    const cp::VisitAnyMarkedTreeVertex visits(path, {2});
    std::cout << visits.distance(0, 0) << '\n';
}
```

```text
4
```

## Contest edge cases

The walk queries require at least one mark and take O(log(n+1)) time after O(n log(n+1)) preprocessing. The separation routine takes O(n log(n+1)) time and space. Walks may revisit edges.
