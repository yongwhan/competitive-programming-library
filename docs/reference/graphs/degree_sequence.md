# Simple graph from vertex degrees

[Header source](../../../include/graphs/degree_sequence.hpp) · [All reference guides](../../headers.md)

Reconstruct the game schedule or edge list of a simple undirected graph from prescribed vertex degrees.

## API

`realize_degree_sequence(degrees)` returns the edges of a graph with vertices numbered from zero, or an empty optional if the sequence is impossible. The empty graph returns an engaged result with no edges.

## Correctness sketch

The Havel–Hakimi reduction joins a vertex of maximum residual degree to the vertices of next-largest residual degree. An exchange of endpoints converts any realization to one with those neighbors. Each chosen neighbor leaves the priority queue until the current vertex is finished, so a pair cannot be emitted twice. When every residual degree is zero, the edges realize the input sequence.

## Runnable example

```cpp
#include <iostream>

#include "graphs/degree_sequence.hpp"

int main() {
    const auto cycle = cp::realize_degree_sequence({2, 2, 2, 2});
    std::cout << cycle->size() << '\n';
    std::cout << cp::realize_degree_sequence({1, 1, 1}).has_value() << '\n';
}
```

```text
4
0
```

## Contest edge cases

Zero-degree vertices need no heap entries. A degree outside [0, n) or a vertex that needs more neighbors than remain makes the instance impossible. Time is O((n+m) log(n+1)) and space is O(n+m), where m bounds the number of requested edges.
