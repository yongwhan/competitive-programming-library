# Range addition and sum

[Header source](../../../include/data-structures/range_add_sum.hpp) · [All reference guides](../../headers.md)

Use when all updates add a signed constant to a range and all queries ask for sums.

## API

- Construct `cp::RangeAddSum(values)` from a vector of signed 64-bit values.
- `add(begin, end, delta)` adds `delta` over `[begin, end)`. `sum(begin, end)` returns the sum over that range.

## Correctness sketch

A node's sum accounts for every addition on its interval. A full-cover update changes the sum by the increment times the length and records the increment for the children. Before descending into a partially covered interval, the tree propagates that increment to both children. After a partial update, the parent sum is rebuilt from its children.

## Runnable example

Start with `[1, 2, 3, 4]`. The two updates produce `[-1, 5, 8, 9]`.

```cpp
#include <iostream>

#include "data-structures/range_add_sum.hpp"

int main() {
    cp::RangeAddSum sums({1, 2, 3, 4});
    sums.add(1, 4, 5);
    sums.add(0, 2, -2);
    std::cout << sums.sum(0, 2) << '\n';
    std::cout << sums.sum(1, 4) << '\n';
}
```

```text
4
22
```

## Contest edge cases

- Empty updates do nothing and empty sums return zero.
- Every node sum, pending delta, delta times length, and query sum must fit in signed 64 bits.
- Use the [generic lazy segment tree](lazy_segment_tree.md) if updates also assign or multiply.
