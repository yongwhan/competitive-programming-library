# Reachability by destination blocks

[Header source](../../../include/graphs/blocked_reachability.hpp) · [All reference guides](../../headers.md)

Count reachable destinations in a DAG or answer offline reachability queries on a directed graph.

## API

`dag_reachable_vertex_counts(graph)` returns for each DAG vertex the number of reachable vertices including itself. `directed_reachability_queries(graph, queries)` accepts any directed graph and zero-based (source, target) pairs, returning answers in query order.

## Correctness sketch

Strong component contraction produces a DAG with topologically numbered vertices. For each block of destinations, seed the destination bits, then propagate each outgoing child's bits to its predecessors in reverse topological order. A query only needs its target block. Counts collect set bits from every block.

## Runnable example

```cpp
#include <iostream>

#include "graphs/blocked_reachability.hpp"

int main() {
    const cp::AdjacencyList graph{{1, 2}, {2}, {}, {}};
    std::cout << cp::dag_reachable_vertex_counts(graph)[0] << ' ' << cp::directed_reachability_queries(graph, {{2, 0}})[0] << '\n';
}
```

```text
3 0
```

## Contest edge cases

Paths of length zero are reachable. Cyclic input is supported by the query API. If C is the number of condensed vertices and M the number of input edges, the worst-case time is O((C+M) ceil(C/64) + (N+M) log(M+2) + Q). Working storage uses at most 16 64-bit words per condensed vertex, plus the graph and queries. [CSES task](https://cses.fi/problemset/task/2143/)
