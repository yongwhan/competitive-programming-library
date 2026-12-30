# Successive shortest paths

[Header source](../../../include/graphs/min_cost_max_flow.hpp) · [All reference guides](../../headers.md)

Send a bounded amount from one source to one sink at minimum cost, in a network with no negative-cost residual cycle.

## API

- Construct `cp::MinCostMaxFlow(n)` and add directed arcs with `add_arc(from, to, capacity, cost)`.
- `send(s, t, limit)` sends up to the requested amount and returns the additional flow and its cost. Inspect `flow` to check whether an exact request was met.
- A negative-cost residual cycle returns `std::nullopt` before sending anything. Use [bounded min-cost flow](min_cost_flow.md) for supplies, lower bounds, or negative-cost circulations.
- Bellman–Ford initializes potentials in O(VE). Then each augmentation takes O(V + E log(E+1)) with a binary heap.

## Correctness sketch

Shortest-path potentials make reduced costs nonnegative, allowing Dijkstra. Each augmentation adds the maximum feasible amount along a cheapest residual path, including reverse arcs that can cancel earlier choices. Updating potentials by the latest distances preserves nonnegative reduced costs on reachable residual arcs.

## Runnable example

```cpp
#include <iostream>

#include "graphs/min_cost_max_flow.hpp"

int main() {
    cp::MinCostMaxFlow graph(3);
    graph.add_arc(0,1,2,-1);
    graph.add_arc(1,2,2,3);
    graph.add_arc(0,2,2,5);
    const auto result = graph.send(0,2,3);
    std::cout << result->flow << ' ' << result->cost << '\n';
}
```

```text
3 9
```

## Contest edge cases

- Use distinct source and sink vertices, with nonnegative capacity and limit. Paired edge IDs must fit `int`.
- Negated costs, finite intermediate distances, potentials, reduced costs, and objective arithmetic must fit signed 64-bit integers.
- A path costing exactly `INT64_MAX` is reachable and can carry flow when the objective fits.
- Sending less than the limit is normal when the network saturates. Repeated sends work from the current residual network using the same terminals.
