# Disjoint sparse table

[Header source](../../../include/data-structures/disjoint_sparse_table.hpp) · [All reference guides](../../headers.md)

Answer static range folds for associative operations, including those where order matters.

## API

- Construct `cp::DisjointSparseTable(values, combine)`. The operation must be associative. Values must be copyable and assignable.
- `fold(begin, end)` combines the nonempty half-open range `[begin, end)` in array order. `size()` returns the array size.

## Correctness sketch

At each level, divide each block into two halves. Precompute suffix folds on the left half and prefix folds on the right. For distinct endpoints `begin` and `end - 1`, their highest differing bit identifies the level where both lie in one block on opposite sides of its midpoint. The left suffix followed by the right prefix partitions the query without overlap. Singleton folds return their value directly.

## Runnable example

To concatenate `[1, 5)`, use the suffix `BCD` to the left of the split at index 4 and the prefix `E` to its right. Reordering those terms would change the answer.

```cpp
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/disjoint_sparse_table.hpp"

int main() {
    const std::vector<std::string> letters{"A", "B", "C", "D", "E", "F"};
    const cp::DisjointSparseTable table(letters, std::plus<>{});
    std::cout << table.fold(1, 5) << '\n';
    std::cout << table.fold(4, 5) << '\n';
}
```

```text
BCDE
E
```

## Contest edge cases

- Building takes `O(n log n)` time and space, and a query takes `O(1)`, assuming constant-size values and a constant-time combine. Concatenation here demonstrates order. Its cost grows with string length.
- An empty table can be constructed and has no valid queries. No identity is needed. If values change, rebuild the table or use a [segment tree](segment_tree.md).
- The judge adapter uses 64-bit sums. For static sums alone, prefix sums use linear space. [Library Checker adapter](../../../examples/library-checker/static_range_sum.cpp)
