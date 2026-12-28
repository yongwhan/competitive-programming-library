# Vertex blocks

[Header source](../../../include/graphs/vertex_biconnected_blocks.hpp) · [All reference guides](../../headers.md)

Find the vertex-biconnected blocks of an undirected multigraph using an explicit DFS stack.

## API

Call `cp::vertex_biconnected_blocks(graph)` with adjacency entries `{neighbor, edge_id}`. The two ends of an edge share an ID. Parallel edges have distinct IDs. Pass a pointer to a zero-filled bridge flag vector indexed by edge ID to also mark bridges. Articulation vertices can belong to multiple blocks. Use [biconnectivity](biconnectivity.md) for the full result from endpoint pairs.

## Correctness sketch

A descendant remains pending while its subtree can connect above its parent. If its low-link value reaches only as high as the parent, the pending vertices through that descendant form a block with the parent. A strictly higher low-link value also marks the entering edge as a bridge.

## Runnable example

```cpp
#include <iostream>
#include <utility>
#include <vector>
#include "graphs/vertex_biconnected_blocks.hpp"

int main() {
    std::vector<std::vector<std::pair<int,int>>> graph{
        {{1,0}}, {{0,0},{2,1}}, {{1,1}}
    };
    std::vector<bool> bridge(2);
    const auto blocks = cp::vertex_biconnected_blocks(graph, &bridge);
    std::cout << blocks.size() << ' ' << bridge[0] << '\n';
}
```

```text
2 1
```

## Contest edge cases

- An isolated vertex forms one singleton block. Self-loops do not change the result.
- The traversal takes O(V + E) time and uses O(V) extra memory aside from the output.
