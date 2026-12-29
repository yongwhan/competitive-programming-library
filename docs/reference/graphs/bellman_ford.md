# Bellman–Ford

[Header source](../../../include/graphs/bellman_ford.hpp) · [All reference guides](../../headers.md)

Find distances from one source when edge weights can be negative, and identify vertices reachable through a negative cycle.

## API

- Supply directed edges as `cp::BellmanFordEdge{from, to, weight}` using signed 64-bit weights.
- `cp::bellman_ford(vertices, edges, source)` returns `distance` as optional signed 64-bit values and `negative_infinite` as a flag per vertex. An absent distance with a false flag means the vertex is unreachable. A true flag means no finite shortest distance exists.

- `cp::difference_constraints(vertices, edges)` treats an edge from `u` to `v` of weight `w` as `x[v] - x[u] <= w`. It returns one feasible assignment or `std::nullopt` for contradictory inequalities. Every variable starts at zero, as if reached by a zero-cost edge from a virtual source. This detects cycles in disconnected components. See the [complete adapter](../../../examples/judges/luogu_difference_constraints.cpp).

## Correctness sketch

### When to choose it

Choose Bellman–Ford for signed weights when the graph can contain cycles and O(VE) time fits. On a DAG, topological relaxation handles signed edges in linear time. If every weight is nonnegative, prefer Dijkstra.

After `p` full passes, every walk of at most `p` edges has had a chance to improve its destination. Any finite shortest distance has a simple shortest path, so `V-1` passes suffice for those vertices. If a reachable negative cycle had no relaxable edge afterward, summing the non-improving edge inequalities around it would contradict its negative total weight. An endpoint that can still improve is downstream of a reachable negative cycle. Reachability from all such endpoints marks exactly the vertices whose distance has no lower bound.

### Worked proof

Every tentative finite distance is the cost of a discovered walk. By the end of pass p, its value is at most the cost of any source walk of at most p edges. The induction follows by relaxing the last edge after the previous pass already found a prefix at least as cheap. In-place passes may discover longer walks earlier, which only tightens the bound.

For a target with a finite optimum, remove cycles from an optimal walk. Any cycle on a source-to-target walk has nonnegative weight or the target would have no lower bound. The remaining simple path has at most V−1 edges, so after those passes every finite target is already exact. On a reachable negative cycle, all its vertices have finite tentative labels at that point. If no cycle edge were relaxable, summing d(v)≤d(u)+w(u,v) would give 0≤the negative cycle weight, a contradiction. A forward search from relaxable endpoints therefore marks every affected target. It cannot mark a finite target because its exact label cannot improve.

### Counterexample

Take edges s→a of cost 1, a→a of cost −1, a→b of cost 2, and s→c of cost 4. The correct labels are 0 at s, −Infinity at a and b, and 4 at c. Flagging only the vertices on the cycle misses b. Flagging all reachable vertices incorrectly includes s and c.

## Runnable example

The cheapest route from 0 to 3 goes through 1 and 2. The edge `1→2` makes its total cost `4 - 3 + 2 = 3`. Vertex 4 is unreachable.

```cpp
#include <iostream>

#include "graphs/bellman_ford.hpp"

int main() {
    const auto result = cp::bellman_ford(
        5, {{0, 1, 4}, {0, 2, 7}, {1, 2, -3}, {2, 3, 2}}, 0);
    std::cout << *result.distance[3] << ' ' << result.distance[4].has_value() << '\n';
}
```

```text
3 0
```

## Contest edge cases

- A negative cycle in an unreachable component leaves all source distances unaffected. A reachable cycle affects only vertices reachable from that cycle.
- All attempted relaxation sums must fit in signed 64 bits. An out-of-range sum throws `std::overflow_error` even if a different route to that vertex would fit. Both signed limits can be returned as exact distances.
- Worst-case time is `O(VE + V)`. Extra space is `O(V + E)` when propagating negative-cycle effects. For nonnegative weights, [Dijkstra](shortest_paths.md) scales better. [Judge adapter](../../../examples/judges/shortest_path_negative_edges.cpp)

### Checked exercise

Use [Single source shortest path, negative weights](../../verification.md#kattis-shortestpath3). Extend the example with an unreachable negative cycle and classify every target before running the adapter.
