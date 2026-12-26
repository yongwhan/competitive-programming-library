# Flow decomposition

[Header source](../../../include/graphs/flow_decomposition.hpp) · [All reference guides](../../headers.md)

Recover weighted source-to-sink paths and directed cycles from an existing integral flow.

## API

- Pass one `cp::FlowArc{from, to, flow}` per original directed arc to `cp::decompose_flow(vertices, arcs, source, sink)`. The terminals must be distinct. Every other vertex must conserve flow and the net source flow must be nonnegative and equal to the net sink inflow.
- The result has `paths` and `cycles`. Each piece stores an `amount` and its input arc indices in traversal order. Adding the contributions reconstructs the input flow arc by arc.
- To decompose a [Dinic flow](flow_network.md), keep the handles returned by `add_arc` and read each original arc with `flow_on` after sending flow.

## Correctness sketch

A synthetic arc from the sink to the source, carrying the net flow value, turns the input into a circulation. Follow positive-flow arcs until a vertex repeats. The suffix from its first occurrence is a cycle. Subtract its minimum arc flow and retain the walk prefix up to the first exhausted arc. Each subtraction preserves conservation and empties at least one arc. A cycle using the synthetic arc becomes a source-to-sink path when that arc is removed. Every other cycle is returned intact.

## Runnable example

Three units travel from 0 to 3 through vertex 1. Two more units circulate between vertices 1 and 2. The output lists each piece's amount followed by its arc indices.

```cpp
#include <iostream>
#include <vector>

#include "graphs/flow_decomposition.hpp"

int main() {
    const std::vector<cp::FlowArc> arcs{{0, 1, 3}, {1, 3, 3}, {1, 2, 2}, {2, 1, 2}};
    const auto result = cp::decompose_flow(4, arcs, 0, 3);
    for (const auto& path : result.paths) {
        std::cout << path.amount;
        for (const auto arc : path.arcs) {
            std::cout << ' ' << arc;
        }
        std::cout << '\n';
    }
    for (const auto& cycle : result.cycles) {
        std::cout << cycle.amount;
        for (const auto arc : cycle.arcs) {
            std::cout << ' ' << arc;
        }
        std::cout << '\n';
    }
}
```

```text
3 0 1
2 2 3
```

## Contest edge cases

- Zero-flow arcs are skipped. Parallel and antiparallel arcs keep separate indices, and a positive-flow self-loop is a one-arc cycle.
- A zero-value flow can contain cycles. With unit capacities, every path piece has amount one. For route-printing tasks, output the paths and omit the cycles.
- Time and space are `O(V + E + L)`, where `L` is the total number of arc indices in the output. A weighted piece is emitted once regardless of its amount.
- Invalid endpoints and imbalanced flows raise `std::invalid_argument`. Each vertex's incoming and outgoing totals must fit in `uint64_t`, or the routine raises `std::overflow_error`. [CSES adapter](../../../examples/judges/distinct_routes.cpp)
