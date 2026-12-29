# Sparse table

[Header source](../../../include/data-structures/sparse_table.hpp) · [All reference guides](../../headers.md)

Use for static range queries with an associative, idempotent operation such as minimum, maximum, or GCD.

## API

- Construct `cp::SparseTable(values, combine)` from a fixed sequence.
- `fold(begin, end)` aggregates a nonempty half-open range.

## Correctness sketch

### When to choose it

Choose a sparse table for an immutable array and an associative, idempotent operation when space for O(n log n) entries is affordable. For static sums, use prefix sums. For point updates and minima, use a segment tree.

Each row stores aggregates of intervals of a fixed power-of-two length. To answer a query, take the largest such length no greater than the requested length and combine the leftmost and rightmost blocks of that length. They cover the range. Idempotence makes the shared interval harmless, and associativity makes its grouping irrelevant.

### Worked proof

For [1,7), the width is 6 and the largest power of two that fits is 4. The query combines [1,5) and [3,7). They cover the entire interval, and their overlap is [3,5). Write the ordered fold as A followed by B followed by C, with B the overlap. Combining the two stored folds evaluates A·B·B·C. Associativity lets us group the consecutive B terms, and idempotence reduces B·B to B. This argument also preserves order when the operation is associative and idempotent but order-dependent.

Each power-of-two interval is built by combining its two adjacent half intervals. The length-one row is exact, so induction proves all rows are exact before any query reads them.

### Counterexample

For [2,4,8], adding overlapping blocks of width 2 counts 4 twice and returns 18 instead of 14. For [5,1,4], taking the two prefix minima around suffix [2,3) gives 1 in both prefixes, so the answer 4 cannot be recovered from them.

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

### Checked exercise

Use [Static Range Minimum Queries](../../verification.md#cses-static-range-minimum). Try an interval of width 6 whose only minimum falls inside the overlap, plus a one-element interval and a query ending at n.
