# Minimum-cost flow

[Header source](../../../include/graphs/min_cost_flow.hpp) · [All reference guides](../../headers.md)

Use for integral shipments with costs, capacity bounds, or vertex supplies and demands.

## API

- Construct `cp::MinCostFlow(vertices)`. Use `add_arc(from, to, upper, cost)` for zero lower bounds or `add_arc(from, to, lower, upper, cost)` for general bounds. The returned arc ID indexes the result.
- `solve(supply)` takes signed net outgoing flow at each vertex. Negative supply means demand. `send_exact(source, sink, amount)` sets a single source and demand of the same amount.
- An infeasible request returns `std::nullopt`. A result contains `flow` by insertion order and vertex `potential`. Use `total_cost<T>(result)` with a type that fits every product and partial sum.

## Correctness sketch

Fix each arc at its lower bound and adjust the vertex supplies. A maximum-flow feasibility check establishes whether the remaining capacities can support those balances. Cost scaling then restores balanced flow while refining the lower bound on all residual reduced costs. At the final scale, each residual reduced cost is at least −1. A simple cycle has at most V arcs, but scaled cycle costs are multiples of V + 1. A negative cycle would therefore violate that reduced-cost bound. The returned potentials certify the residual inequalities at the original scale.

### Worked proof

With the net-outgoing sign convention, an arc from u to v with lower bound 3 contributes +3 at u and −3 at v before residual optimization. Reduce u's remaining supply by three and increase v's by three. A lower-bound shift is reversible because every residual edge variable ranges from zero to `upper−lower`. If the residual network can meet the adjusted balances, adding the lower bounds back gives a feasible original shipment.

Among feasible shipments with the same balances, their difference is a circulation. It decomposes into cycles of residual arcs. If every residual cycle has nonnegative cost, no feasible change can improve the cost. The returned vertex potentials give the stronger per-arc certificate. Reduced costs telescope around a cycle, leaving its original cost unchanged.

### Counterexample

A required shipment of zero between two vertices can still be infeasible if the only arc has lower bound one and there is no path back. A maximum-flow check that starts every arc at zero would report feasibility on that input. Another boundary case is a feasible circulation with no requested source-to-sink flow and a bounded negative-cost cycle. The optimum sends flow around that cycle. Use the bounded-flow API when those conditions are possible. [Checked problem](../../verification.md#min-cost-b-flow)

## Runnable example

Ship three units. Two fit through the cheaper depot and the third goes directly.

```cpp
#include <cstdint>
#include <iostream>

#include "graphs/min_cost_flow.hpp"

int main() {
    cp::MinCostFlow network(3);
    const auto depot = network.add_arc(0, 1, 2, 1);
    network.add_arc(1, 2, 2, 1);
    const auto direct = network.add_arc(0, 2, 3, 5);
    const auto result = network.send_exact(0, 2, 3);
    if (!result) return 1;
    std::cout << result->flow[depot] << ' ' << result->flow[direct] << '\n';
    std::cout << network.total_cost<std::int64_t>(*result) << '\n';
}
```

```text
2 1
9
```

## Contest edge cases

- Every solve starts fresh. For minimum-cost maximum flow with zero lower bounds, find the maximum value with [Dinic](flow_network.md) and then request that amount.
- Negative costs and bounded negative-cost circulations are supported. A self-loop uses whichever bound is cheaper and does not change vertex balance.
- Costs, bounds, and supplies are signed 64-bit integers. Internal checked arithmetic may throw `std::overflow_error`; the total cost can require a wider accumulator than the arc fields. The Library Checker adapter uses the GCC/Clang 128-bit extension for its objective.
