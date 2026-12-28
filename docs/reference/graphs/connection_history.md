# Earliest connection under edge insertion

[Header source](../../../include/graphs/connection_history.hpp) · [All reference guides](../../headers.md)

Query when two vertices first become connected as undirected edges are inserted.

## API

`ConnectionHistory(vertices, edges)` builds from the ordered edge sequence. `first_connection(a, b)` returns the one-based insertion index, zero for the same vertex, or an empty optional for vertices that never connect.

## Correctness sketch

Each insertion joining disjoint components creates a parent of their current roots, labeled by the insertion index. Two vertices first connect at their lowest common merge ancestor. A synthetic root connects all final components and marks a pair that remains disconnected.

## Runnable example

```cpp
#include <iostream>

#include "graphs/connection_history.hpp"

int main() {
    const cp::ConnectionHistory history(4, {{0, 1}, {1, 0}, {1, 2}});
    std::cout << *history.first_connection(0, 2) << ' ' << history.first_connection(0, 3).has_value() << '\n';
}
```

```text
3 0
```

## Contest edge cases

Repeated edges and self-loops still advance the insertion index even when there is no new merge. The input indices are zero-based. Preprocessing takes O(M α(N) + N log(N+1)) time and O(N log(N+1)) auxiliary space. Each query takes O(log(N+1)) time. [CSES task](https://cses.fi/problemset/task/2101/)
