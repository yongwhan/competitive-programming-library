# Dijkstra shortest paths

[Header source](../../../include/graphs/shortest_paths.hpp) · [All reference guides](../../headers.md)

Use for single-source shortest paths with nonnegative edge weights.

## API

- Build a `std::vector<std::vector<cp::WeightedEdge>>`. Each directed edge stores `to` and an unsigned 64-bit `weight`.
- `cp::shortest_paths(graph, source)` returns a vector of optional distances. An empty entry means there is no representable distance from the source. Use this overload when you only need distances.
- `cp::shortest_paths_with_predecessors(graph, source)` also records one predecessor per vertex. Call `result.path_to(target)` to get the source-to-target vertex sequence, or an empty vector for a target without a representable distance. Reconstruction takes time and space proportional to the number of returned vertices.

## Correctness sketch

### When to choose it

Choose heap Dijkstra for nonnegative edge costs on a sparse graph. Use 0–1 BFS if the allowed costs are only zero and one, or signed DAG relaxation when you have a topological order. For a coupon, parity, or other rule affecting future moves, apply the shortest-path method to the expanded state.

**Why the choice is safe.** Tentative distance is the length of the best representable route discovered so far. Each fresh heap minimum has the smallest tentative distance among unsettled vertices. Consider a shortest route to that vertex and let `x` be the first unsettled vertex on the route. Its settled predecessor already relaxed the edge to `x`. The tentative distance at `x` is at most the length of the route's prefix ending at `x`. Nonnegative weights make that prefix no longer than the whole route, so the heap minimum attains the true shortest distance.

**A case that breaks the proof.** If edges from the source to `a` and `b` cost 2 and 3, the heap settles `a` first. An edge `b → a` of weight −4 makes the route through `b` cost −1, even though its prefix costs 3. Choose [Bellman–Ford](bellman_ford.md) or a DAG traversal for signed weights. For nonnegative weights, once an extension overflows the distance type, every continuation is also unrepresentable.

**Cost.** Each outgoing edge of a settled vertex is considered once, and each successful relaxation inserts at most one heap entry. Skipping stale entries avoids rescanning vertices after a shorter route is found. Time is O(V + E log(E+1)) and auxiliary space is O(V+E) in the worst case.

### Worked proof

To account for a coupon used exactly once, let state (v,unused) allow full-price movement within the unused layer and discounted movement into the used layer. State (v,used) allows only full-price movement within the used layer. Every legal coupon route determines exactly one walk to the target in the used layer, with identical total cost. Conversely, every walk there crosses an unused-to-used edge once. Because prices and discounted prices are nonnegative, the settlement proof applies to both states of each vertex.

A memory-saving alternative computes ordinary distances from s and distances to t via Dijkstra on reversed arcs. For each candidate discounted edge u→v, the best compatible route costs dist(s,u)+floor(w/2)+dist(v,t). The prefix and suffix can be optimized independently after fixing the discounted edge. Skip a candidate if either side is unreachable.

### Counterexample

With a direct edge of price 13 and an alternative path of three edges priced 4 each, the latter wins at full price 12. Discounting one of its edges yields 10, whereas discounting the direct edge gives 6. Applying the coupon after fixing the full-price optimum gives the wrong answer.

## Runnable example

Going through vertex 1 is cheaper than taking the direct edge to vertex 2. Vertex 3 is unreachable.

```cpp
#include <iostream>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    const std::vector<std::vector<cp::WeightedEdge>> graph{
        {{1, 2}, {2, 7}}, {{2, 1}}, {}, {}
    };
    const auto distance = cp::shortest_paths(graph, 0);
    std::cout << *distance[2] << '\n';
    std::cout << distance[3].has_value() << '\n';
}
```

```text
3
0
```

## Contest edge cases

- A distance of `UINT64_MAX` is representable and distinct from an empty entry.
- Reject negative input before converting it to an unsigned weight. Add both directions for an undirected edge.
- Predecessors change only on strict distance improvements from settled vertices, so equal distances and zero-weight cycles cannot form a predecessor cycle. A path from the source to itself contains one vertex. See the [judge adapter](../../../examples/library-checker/shortest_path.cpp) for a complete submission.

### Checked exercise

Use [Flight Discount](../../verification.md#cses-flight-discount). Compare the two-layer result and the forward/reverse split on a graph with a parallel edge and a vertex that cannot reach the destination.
