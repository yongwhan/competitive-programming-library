# 0–1 BFS

[Header source](../../../include/graphs/zero_one_bfs.hpp) · [All reference guides](../../headers.md)

Use for directed or undirected shortest paths where each edge costs zero or one.

## API

- `cp::zero_one_bfs(vertices, source, visit_edges)` takes a valid zero-based source and returns a distance vector.
- `visit_edges(u, emit)` calls `emit(v, weight)` synchronously for each outgoing edge. Weights must be 0 or 1. The callback can read an adjacency list or generate moves on demand.
- Unreachable vertices have distance `cp::zero_one_unreachable`. Time is `O(V+E)` when graph enumeration is linear, with `O(V)` auxiliary space.

## Correctness sketch

### When to choose it

Choose ordinary BFS for unit weights, a deque for weights in {0,1}, and heap Dijkstra for arbitrary nonnegative weights. If the rules may change which edges exist, first put every rule-dependent variable needed for future moves into the vertex state.

Keep candidate distances in a deque. A weight-zero relaxation has the current distance, so it goes at the front. A weight-one relaxation is one larger and goes at the back. Candidates therefore leave in nondecreasing distance order. Skip stale entries when a cheaper candidate has already been discovered. The first live removal finalizes its distance.

### Worked proof

Suppose the next fresh deque entry has distance d. Unprocessed entries are in order, with stored keys d or d+1. An improvement using weight zero has key d and can go in front. Using weight one has key d+1 and can go at the back. This preserves the two-layer invariant. Skip stale entries when an improvement has replaced their key. A fresh pop settles a vertex because a cheaper path would have a first unsettled vertex with a smaller tentative key, set by relaxing its settled predecessor. Therefore each vertex's outgoing edges are scanned once.

If edges s→t, s→a, and a→t cost 1, 0, and 0, expanding s records t at distance 1 and pushes a in front at distance 0. Expanding a improves t to 0 and pushes a new t entry in front. The old t entry is stale. This trace needs improvements after discovery even though ordinary BFS can mark a vertex on first discovery.

### Counterexample

Consider s→u of weight 9, s→v of weight 1, and v→u of weight 1. Adding every positive-cost transition to one end can put u ahead of v. Their keys differ by eight and there is no two-layer argument for settling u at 9. Use Dijkstra for these weights.

## Runnable example

```cpp
#include <cstddef>
#include <iostream>

#include "graphs/zero_one_bfs.hpp"

int main() {
    const auto distances = cp::zero_one_bfs(3, 0, [](std::size_t u, const auto& emit) {
        if (u == 0) {
            emit(2, 1);
            emit(1, 0);
        }
        if (u == 1) {
            emit(2, 0);
        }
    });
    std::cout << distances[2] << '\n';
}
```

```text
0
```

## Contest edge cases

- Marking a vertex finished on insertion can miss a later zero-cost improvement.
- Generate neighbors on demand for a grid to avoid storing every possible move. For general nonnegative weights, use [Dijkstra](shortest_paths.md).
- See [Wizard in Maze](../../verification.md#atcoder-wizard-in-maze).

### Checked exercise

Use [Crystal Switches](../../verification.md#atcoder-crystal-switches). Find a four-road input that needs a switch at the source and another switch in the middle. Check which of the two target layers the route reaches.
