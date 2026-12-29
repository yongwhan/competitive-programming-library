# Dijkstra shortest paths

[Header source](../../../include/graphs/shortest_paths.hpp) · [All reference guides](../../headers.md)

Use for single-source shortest paths with nonnegative edge weights.

## API

- Build a `std::vector<std::vector<cp::WeightedEdge>>`. Each directed edge stores `to` and an unsigned 64-bit `weight`.
- `cp::shortest_paths(graph, source)` returns a vector of optional distances. An empty entry means there is no representable distance from the source. Use this overload when you only need distances.
- `cp::shortest_paths_with_predecessors(graph, source)` also records one predecessor per vertex. Call `result.path_to(target)` to get the source-to-target vertex sequence, or an empty vector for a target without a representable distance. Reconstruction takes time and space proportional to the number of returned vertices.

## Correctness sketch

**Why the choice is safe.** Tentative distance is the length of the best representable route discovered so far. Each fresh heap minimum has the smallest tentative distance among unsettled vertices. Consider a shortest route to that vertex and let `x` be the first unsettled vertex on the route. Its settled predecessor already relaxed the edge to `x`. The tentative distance at `x` is at most the length of the route's prefix ending at `x`. Nonnegative weights make that prefix no longer than the whole route, so the heap minimum attains the true shortest distance.

**A case that breaks the proof.** If edges from the source to `a` and `b` cost 2 and 3, the heap settles `a` first. An edge `b → a` of weight −4 makes the route through `b` cost −1, even though its prefix costs 3. Choose [Bellman–Ford](bellman_ford.md) or a DAG traversal for signed weights. For nonnegative weights, once an extension overflows the distance type, every continuation is also unrepresentable.

**Cost.** Each outgoing edge of a settled vertex is considered once, and each successful relaxation inserts at most one heap entry. Skipping stale entries avoids rescanning vertices after a shorter route is found. Time is O(V + E log(E+1)) and auxiliary space is O(V+E) in the worst case.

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
