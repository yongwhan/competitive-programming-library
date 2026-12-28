# Minimum spanning tree edge queries

[Header source](../../../include/graphs/mst_edge_queries.hpp) · [All reference guides](../../headers.md)

Check which edges or edge sets can occur in an MST, and compute forced-edge costs.

## API

- `mst_candidate_edges(n, edges)` flags the edges present in some MST.
- `mst_edge_sets(n, edges, sets)` checks whether each set of distinct edge indices fits in one MST.
- `forced_mst_edge_costs(n, edges)` returns the cost of the cheapest tree that includes each particular edge. Input must be connected and loop-free.

## Correctness sketch

A weight group is considered after contracting all lighter edges. An edge between distinct components is individually eligible. A set of edges of the same weight must be acyclic in the contracted graph. A rollback disjoint set isolates each query’s temporary unions. For a forced edge, add it to one MST and remove the heaviest edge on the resulting cycle.

## Runnable example

```cpp
#include <iostream>

#include "graphs/mst_edge_queries.hpp"

int main() {
    const std::vector<cp::UndirectedWeightedEdge> edges{{0, 1, 2}, {1, 2, 3}, {0, 2, 7}};
    for (auto cost : cp::forced_mst_edge_costs(3, edges)) std::cout << cost << '\n';
}
```

```text
5
5
9
```

## Contest edge cases

Group equal weights before committing unions. Edge eligibility is O(m log(m+1)); the set variant sorts O(m+K) events for K queried edges. Forced costs use O(n log(n+1)) preprocessing beyond the MST and O(log(n+1)) per edge. Store weights and totals in signed 64-bit integers.
