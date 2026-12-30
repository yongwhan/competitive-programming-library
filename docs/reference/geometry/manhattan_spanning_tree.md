# Manhattan minimum spanning tree

[Header source](../../../include/geometry/manhattan_spanning_tree.hpp) · [All reference guides](../../headers.md)

Connect all points with the smallest total cost when each edge costs the sum of its horizontal and vertical lengths.

## API

- `cp::manhattan_spanning_tree(points)` returns weighted edges of a minimum spanning tree on the original zero-based indices. Each edge has `first`, `second`, and signed 64-bit `weight` fields.
- Every coordinate must lie in `[-10^9, 10^9]`. Duplicate positions are allowed and can connect by zero-cost edges.
- Time is `O(n log(n+1))` with `O(n)` auxiliary space. Empty and singleton inputs return no edges.

## Correctness sketch

### Why nearby edges are enough

Partition the directions from each point into eight half-open octants. For two distinct points in the same octant from a third point, their distance to each other is strictly less than the larger distance from that third point. To see the inequality, reflect and swap the axes so the octant has `0 ≤ dx < dy` or `0 < dx ≤ dy`. Order the points by x coordinate and expand the absolute differences according to the order of their y coordinates. The half-open boundary rules exclude the case where one point lies on the axis and the other lies on the diagonal.

Choose a minimum tree containing as many retained edges as possible. Suppose it uses an edge from p to a point q other than the nearest point r in q's octant. Deleting that edge creates two components. If r lies with p, the edge r–q would be strictly cheaper, which contradicts minimality. If r lies with q, then p–r reconnects the components for at most the same cost. Replacing edges this way shows that a minimum tree can be chosen from the retained nearest candidates. Zero-cost edges first attach duplicates to one representative.

### Worked sweep

Within an octant in which both coordinates increase, minimizing edge weight is equivalent to minimizing the candidate's `x+y`. Sweep in decreasing x and keep minima indexed by `x-y`. For the octant `0 ≤ dx < dy`, query a strict prefix of these keys. For `0 < dx ≤ dy`, include the equal key and defer insertions until every point at the same x has queried. Reflections and axis swaps give four sweeps, one from each pair of opposite octants. Every undirected edge can be oriented to lie in one of the four swept octants. Run [Kruskal](../graphs/minimum_spanning_forest.md) on the linear-size result. [Octant method background](https://cp-algorithms.com/geometry/manhattan-distance.html#manhattan-minimum-spanning-tree)

## Runnable example

The three locations are distance 2 and 1 apart along their cheapest connections. The duplicate attaches for free.

```cpp
#include <cstdint>
#include <iostream>

#include "geometry/manhattan_spanning_tree.hpp"

int main() {
    const auto edges = cp::manhattan_spanning_tree({{0, 0}, {2, 0}, {2, 1}, {2, 1}});
    std::int64_t cost = 0;
    for (const auto& edge : edges) cost += edge.weight;
    std::cout << edges.size() << ' ' << cost << '\n';
}
```

```text
3 3
```

## Contest edge cases

- The complete graph on 200,000 points has almost 20 billion edges. Budget for the retained candidates rather than materializing every pair.
- Squared Euclidean distance orders some edges differently. For example, from the origin, `(3, 3)` wins under Euclidean distance against `(5, 0)`, and `(5, 0)` wins under Manhattan distance.
- When multiple trees have the same weight, return any valid tree and use a checker that compares both cost and connectivity. [Pinned Manhattan MST checker](../../verification.md#manhattanmst)
