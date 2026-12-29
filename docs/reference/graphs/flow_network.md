# Dinic maximum flow

[Header source](../../../include/graphs/flow_network.hpp) · [All reference guides](../../headers.md)

Use for maximum flow or a minimum cut in a directed network with nonnegative integral capacities.

## API

- `cp::FlowNetwork(vertices)` creates an empty network. `add_arc(from, to, capacity)` takes an unsigned 64-bit capacity and returns an arc handle.
- `send(source, sink, limit)` augments the current network and returns the additional flow sent during that call. The default limit is the largest unsigned 64-bit value.
- `flow_on(handle)` reads the net flow on that original directed arc. Keep handles with the same network. Handles remain valid as more arcs are added.
- `residual_reachable(source)` returns a Boolean vector. After the maximum flow is exhausted, its true entries form the source side of a minimum cut.

## Correctness sketch

Every augmentation follows a residual path and preserves flow conservation and capacity bounds. Dinic uses BFS to build a level graph and sends a blocking flow before rebuilding it. When no residual path reaches the sink, the reachable vertices define a cut with every outgoing edge saturated and every incoming edge carrying zero flow. Its capacity equals the flow already sent.

## Runnable example

Send one unit first, then finish the maximum flow using the residual state.

```cpp
#include <iostream>

#include "graphs/flow_network.hpp"

int main() {
    cp::FlowNetwork network(4);
    network.add_arc(0, 1, 3);
    network.add_arc(1, 3, 2);
    network.add_arc(0, 2, 2);
    network.add_arc(2, 3, 2);
    const auto first = network.send(0, 3, 1);
    const auto rest = network.send(0, 3);
    const auto cut = network.residual_reachable(0);
    std::cout << first << ' ' << rest << '\n';
    std::cout << cut[0] << ' ' << cut[3] << '\n';
}
```

```text
1 3
1 0
```

## Contest edge cases

- Keep the same source and sink across calls. They must be different vertices.
- A call ending at its limit can leave an augmenting path. Check that the sink is unreachable before reading a cut.
- Parallel arcs are separate capacity contributions. Self-loops do not affect source-to-sink flow and are ignored.
- If you sum results from multiple calls, the cumulative value must fit the type you use. For unit-capacity matching, see the [bipartite example](../../../examples/bipartite_matching.cpp).

Recover a maximum bipartite independent set by taking reachable left vertices and unreachable right vertices after max flow. Give left-to-right graph arcs capacity above the largest possible matching. See the [bipartite independent-set adapter](../../../examples/library-checker/bipartite_independent_set.cpp).
