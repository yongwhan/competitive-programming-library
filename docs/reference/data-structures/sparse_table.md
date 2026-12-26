# Sparse table

[Header source](../../../include/data-structures/sparse_table.hpp) · [All reference guides](../../headers.md)

Use for static range queries with an associative, idempotent operation such as minimum, maximum, or GCD.

## API

- Construct `cp::SparseTable(values, combine)` from a fixed sequence.
- `fold(begin, end)` aggregates a nonempty half-open range.

## Correctness sketch

Each row stores aggregates of intervals of a fixed power-of-two length. To answer a query, take the largest such length no greater than the requested length and combine the leftmost and rightmost blocks of that length. They cover the range. Idempotence makes the shared interval harmless, and associativity makes its grouping irrelevant.

## Runnable example

The minimum of indices 1 through 3 is 2. The minimum of the suffix starting at index 2 is 3.

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

#include "data-structures/sparse_table.hpp"

int main() {
    const std::vector<int> values{7, 2, 8, 3, 5};
    cp::SparseTable minima(values, [](int a, int b) { return std::min(a, b); });
    std::cout << minima.fold(1, 4) << '\n';
    std::cout << minima.fold(2, 5) << '\n';
}
```

```text
2
3
```

## Contest edge cases

- A singleton range returns its element. An empty range is outside the query contract.
- The overlap contributes twice to a sum and cancels out in XOR. Use an ordered [segment tree](segment_tree.md) for those operations or when values change.
