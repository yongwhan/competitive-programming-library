# Offline potential constraints

[Header source](../../../include/data-structures/potential_constraints.hpp) · [All reference guides](../../headers.md)

Process a sequence of group-valued constraints and relative-potential queries.

## API

- Each `cp::PotentialQuery<Value>{u, v, constraint}` requests `potential[u] = potential[v] * constraint` when `constraint` has a value. With an empty optional it asks for `inverse(potential[v]) * potential[u]`.
- `cp::process_potential_queries(n, queries, identity, multiply, inverse, accept, report)` calls `accept(bool)` for each constraint and `report(optional<Value>)` for each query, in input order. A false result rejects an inconsistent constraint. An empty report means the vertices are disconnected at that point.
- Vertex indices must be in `[0,n)`. The group must provide an associative multiplication, an identity, inverses, and equality on its representation. Multiplication order is significant.

## Correctness sketch

Build a spanning forest using the first constraints that join components. Every such constraint is consistent because one whole component can shift to satisfy it. Assign potentials on the forest, then replay the queries with a second disjoint set. During replay, a connected pair already has a forest path. Its relative potential depends only on that path, even if later constraints connect the pair to another component.

## Runnable example

```cpp
#include <iostream>
#include <optional>
#include <vector>

#include "data-structures/potential_constraints.hpp"

int main() {
    const std::vector<cp::PotentialQuery<int>> queries{{1, 0, 5}, {0, 1, std::nullopt}};
    cp::process_potential_queries(2, queries, 0,
        [](int a, int b) { return a + b; }, [](int a) { return -a; },
        [](bool accepted) { std::cout << accepted << '\n'; },
        [](std::optional<int> value) { std::cout << *value << '\n'; });
}
```

```text
1
-5
```

## Contest edge cases

- The full query list must be available before processing. Future connections do not affect when a relative value becomes known.
- With constant-time group operations, time is `O((n + q) alpha(n))` and auxiliary storage is `O(n)` beyond the input.
- Practice with [Unionfind with Potential](../../verification.md#unionfind-with-potential) and its [noncommutative variant](../../verification.md#unionfind-with-potential-non-commutative-group).
