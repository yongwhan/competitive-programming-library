# 0–1 BFS

[Header source](../../../include/graphs/zero_one_bfs.hpp) · [All reference guides](../../headers.md)

Use for directed or undirected shortest paths where each edge costs zero or one.

## API

- `cp::zero_one_bfs(vertices, source, visit_edges)` takes a valid zero-based source and returns a distance vector.
- `visit_edges(u, emit)` calls `emit(v, weight)` synchronously for each outgoing edge. Weights must be 0 or 1. The callback can read an adjacency list or generate moves on demand.
- Unreachable vertices have distance `cp::zero_one_unreachable`. Time is `O(V+E)` when graph enumeration is linear, with `O(V)` auxiliary space.

## Correctness sketch

Keep candidate distances in a deque. A weight-zero relaxation has the current distance, so it goes at the front. A weight-one relaxation is one larger and goes at the back. Candidates therefore leave in nondecreasing distance order. Skip stale entries when a cheaper candidate has already been discovered. The first live removal finalizes its distance.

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
