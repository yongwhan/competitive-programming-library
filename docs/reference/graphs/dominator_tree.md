# Dominator tree

[Header source](../../../include/graphs/dominator_tree.hpp) · [All reference guides](../../headers.md)

Find the closest unavoidable predecessor of every reachable vertex in a directed graph.

## API

- Call `cp::dominator_tree(graph, source)` with a nonempty `cp::AdjacencyList` and a valid zero-based source.
- The return vector contains one optional immediate dominator per vertex. The source maps to itself and unreachable vertices return empty optionals.
- A reachable vertex `u` dominates `v` if every path from the source to `v` contains `u`. The immediate dominator is the closest strict dominator in the dominator tree.

## Correctness sketch

Work in DFS preorder. A vertex's semidominator is the earliest DFS vertex that can reach it on a path whose internal vertices have later preorder numbers than the target. Processing vertices backward lets Lengauer–Tarjan find each semidominator from incoming edges. Path compression supplies the smallest semidominator label along the relevant linked DFS ancestors. The bucket step resolves provisional dominators once their semidominator subtree is linked, and the final forward pass corrects any provisional parent that is deeper than the semidominator.

## Runnable example

The source reaches vertex 3 through either 1 or 2, so 0 immediately dominates 3. Every route to 4 must go through 3. Vertex 5 is unreachable.

```cpp
#include <iostream>

#include "graphs/dominator_tree.hpp"

int main() {
    const cp::AdjacencyList graph{{1, 2}, {3}, {3}, {4}, {}, {}};
    const auto parent = cp::dominator_tree(graph, 0);
    std::cout << parent[3].value() << ' ' << parent[4].value() << ' '
              << parent[5].has_value() << '\n';
}
```

```text
0 3 0
```

## Contest edge cases

- Parallel edges, self-loops, and cycles are allowed. Incoming edges from unreachable vertices cannot affect dominators from the chosen source.
- This simple Lengauer–Tarjan implementation uses `O((V + E) log(V+1))` time and `O(V + E)` space. Both DFS and compression are iterative.
- For several starting vertices, introduce a synthetic source linked to each of them. Interpret the new source as the absence of an original common dominator when it is returned as a parent. [Library Checker adapter](../../../examples/library-checker/dominatortree.cpp)
