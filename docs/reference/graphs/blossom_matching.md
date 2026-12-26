# Blossom matching

[Header source](../../../include/graphs/blossom_matching.hpp) · [All reference guides](../../headers.md)

Find a maximum-cardinality matching in an undirected graph that may contain odd cycles.

## API

- Call `cp::blossom_matching(graph)` with an undirected `cp::AdjacencyList`. Add each edge in both directions.
- The result stores the partner of each zero-based vertex. An unmatched vertex stores `graph.size()`. To list each matching edge once, emit partners with `u < mate[u] < graph.size()`, using two comparisons in C++.

## Correctness sketch

Grow an alternating search tree from an unmatched vertex. Reaching a second unmatched vertex yields an augmenting path. An edge between two even-depth vertices in different contracted groups instead forms an odd alternating cycle, called a blossom. Contracting it preserves the existence of an augmenting path. The cycle has an alternating route of the needed parity from its base to the point where the path exits. The search stores predecessors that recover this route when it flips the matching. By Berge’s lemma, a matching with no augmenting path is maximum.

## Runnable example

The triangle on vertices 0, 1, and 2 has an extra edge `1–3`. If the search first matches `0–1`, the next augmentation follows `2–0–1–3`. Flipping those edges yields `0–2` and `1–3`.

```cpp
#include <iostream>

#include "graphs/blossom_matching.hpp"

int main() {
    const cp::AdjacencyList graph{{1, 2}, {0, 2, 3}, {0, 1}, {1}};
    const auto mate = cp::blossom_matching(graph);
    for (std::size_t u = 0; u < graph.size(); ++u) {
        if (u < mate[u] && mate[u] < graph.size()) {
            std::cout << u << ' ' << mate[u] << '\n';
        }
    }
}
```

```text
0 2
1 3
```

## Contest edge cases

- Isolated vertices remain unmatched. Self-loops are ignored, and repeated edges do not change the answer. The selected matching can depend on adjacency order.
- The algorithm takes `O(V³ + VE)` time and `O(V)` extra space, which is cubic for a simple graph.
- For bipartite inputs, [Hopcroft–Karp](hopcroft_karp.md) has a better time bound. This API maximizes cardinality and does not use edge weights. [Library Checker adapter](../../../examples/library-checker/general_matching.cpp)
