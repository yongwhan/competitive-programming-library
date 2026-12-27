# Linear-space static range minimum

[Header source](../../../include/data-structures/static_range_minimum.hpp) · [All reference guides](../../headers.md)

Find the minimum or its leftmost index in an immutable array with constant-time queries and linear storage.

## API

- `cp::StaticRangeMinimum(values, less)` owns the input. The comparator defaults to ascending order.
- `argmin(begin, end)` returns the first index with optimal value in a nonempty half-open interval. `minimum(begin, end)` returns the value by reference for ordinary vectors.

Construction and storage are O(n), and queries take O(1) comparisons and word operations on supported targets.

## Correctness sketch

Partition the array into logarithmic-size blocks. For each right endpoint, store a bit mask of the increasing spine after scanning to that endpoint. When a smaller value enters, it dominates all strictly larger values popped from the spine. The first surviving bit at or after the left endpoint is the first minimum. A cross-block query compares the two partial blocks and a sparse-table fold of the complete middle blocks. There are O(n / log n) blocks.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "data-structures/static_range_minimum.hpp"

int main() {
    const cp::StaticRangeMinimum table(std::vector<int>{7, 2, 5, 2, 9, 1});
    std::cout << table.argmin(0, 5) << ' ' << table.minimum(2, 6) << '\n';
}
```

```text
1 1
```

## Contest edge cases

- The array can start empty. Each query must contain at least one element.
- Use `std::greater<>{}` to select a maximum. Ties still prefer the lower index.
- Use a [sparse table](sparse_table.md) for generic idempotent folds such as GCD, or a segment tree if the array can change.
