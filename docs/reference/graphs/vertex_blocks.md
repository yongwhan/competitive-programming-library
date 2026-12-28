# Vertex-block decomposition

[Header source](../../../include/graphs/vertex_blocks.hpp) · [All reference guides](../../headers.md)

Find the maximal vertex-biconnected blocks of an undirected graph in O(V+E) time.

## API

- Pass adjacency lists of pairs `(neighbor, edge_id)` to `cp::vertex_blocks(graph)`.
- The two directions of one undirected edge use the same ID.
- The result contains one list of vertex IDs per block, including isolated vertices and bridges.

## Correctness sketch

A depth-first search computes the earliest reachable ancestor for each tree subtree. A child whose low-link cannot reach an ancestor of its parent closes one block. A stack stores vertices waiting for that block, and the parent may occur in several blocks.

## Runnable example

```cpp
#include <iostream>
#include <utility>
#include <vector>
#include "graphs/vertex_blocks.hpp"

int main() {
    using Arc = std::pair<std::size_t,std::size_t>;
    const std::vector<std::vector<Arc>> graph{{{1,0}}, {{0,0}}, {}};
    std::cout << cp::vertex_blocks(graph).size() << '\n';
}
```

```text
2
```

## Contest edge cases

- An isolated vertex forms a singleton block.
- Give parallel edges distinct IDs so both directions of the parent edge can be identified.
- Use [vertex blocks with bridge flags](vertex_biconnected_blocks.md) when a caller also needs to identify individual bridges.
