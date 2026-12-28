# Minimum strong and bridge-free augmentations

[Header source](../../../include/graphs/connectivity_augmentation.hpp) · [All reference guides](../../headers.md)

Add a minimum number of connections to a directed graph or undirected tree.

## API

- `strongly_connected_augmentation(graph)` returns arcs that make a directed graph strongly connected.
- `bridge_free_tree_augmentation(tree)` returns edges that remove every bridge of an undirected tree of at least three vertices.

## Correctness sketch

Contract directed strongly connected components. Search from each source of the resulting DAG, marking vertices globally and stopping a search at its first new sink. These source-to-sink paths form a cycle after connecting each paired sink to the next paired source. Every unpaired source can reach a paired sink, and each unpaired sink is reachable from a paired source. Pair up the remaining sinks and sources and attach any surplus to the cycle. The number of arcs meets the lower bound from the larger of the source and sink counts. In a tree, pair leaves half a DFS leaf order apart. Every tree edge separates a contiguous interval of leaves from its complement, and a pair crosses every such cut.

## Runnable example

```cpp
#include <iostream>

#include "graphs/connectivity_augmentation.hpp"

int main() {
    const cp::AdjacencyList path{{1}, {2}, {}};
    const auto arcs = cp::strongly_connected_augmentation(path);
    std::cout << arcs.size() << ' ' << arcs[0].first << ' ' << arcs[0].second << '\n';
}
```

```text
1 2 0
```

## Contest edge cases

Both constructions take O(n+m) time and space. A strongly connected input needs no arcs. Isolated components count as both sources and sinks. An odd number of leaves requires one leaf to be used twice.
