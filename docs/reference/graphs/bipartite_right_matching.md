# Bipartite matching and right mates

[Header source](../../../include/graphs/bipartite_right_matching.hpp) · [All reference guides](../../headers.md)

Find a maximum cardinality matching in an unweighted bipartite graph.

## API

- Call `cp::bipartite_right_matching(left_neighbors, right_count)`.
- Each neighbor is a zero-based right vertex. A row is a zero-based left vertex.
- The returned pair holds the matching size and one left mate per right vertex. An unmatched right vertex has mate equal to the left partition size.

## Correctness sketch

Add unit arcs from the source to the left vertices, from each left vertex to its neighbors, and from the right vertices to the sink. An integral flow uses each vertex at most once. The reverse residual arc from a right vertex to a matched left vertex identifies the chosen edge.

## Runnable example

```cpp
#include <iostream>
#include "graphs/bipartite_right_matching.hpp"

int main() {
    cp::AdjacencyList neighbors{{0, 1}, {0}};
    const auto [count, mate] = cp::bipartite_right_matching(neighbors, 3);
    std::cout << count << '\n';
    for (auto u : mate) {
        std::cout << u << '\n';
    }
}
```

```text
2
1
0
2
```

## Contest edge cases

- An isolated right vertex remains unmatched.
- Empty partitions yield an empty matching.
- Vertex and paired arc IDs must fit in an `int`.
