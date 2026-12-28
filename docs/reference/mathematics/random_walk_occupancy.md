# Empty vertices after independent walks

[Header source](../../../include/mathematics/random_walk_occupancy.hpp) · [All reference guides](../../headers.md)

Compute expected empty vertices after one independent random walk starts at each vertex.

## API

`expected_empty_after_walks(neighbors, steps)` returns a long-double expectation. The adjacency lists must contain valid zero-based vertex IDs. Each vertex must have at least one outgoing edge when the number of steps is positive, and each robot chooses uniformly from its current adjacency list.

## Correctness sketch

For one starting vertex at a time, propagate its probability distribution along the edges. Multiply the probabilities that each walk avoids a destination to obtain that destination’s probability of being empty. Sum these empty probabilities by linearity of expectation.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/random_walk_occupancy.hpp"

int main() {
    std::cout << cp::expected_empty_after_walks({{1}, {0, 2}, {1}}, 1) << '\n';
}
```

```text
1
```

## Contest edge cases

Zero steps give an expectation of zero. A repeated edge gives its destination proportionally more weight. With V vertices and E edges, the time is O(V² + steps * VE) and the auxiliary space is O(V). The result uses floating-point arithmetic. [CSES task](https://cses.fi/problemset/task/1726/)
