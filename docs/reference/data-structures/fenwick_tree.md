# Fenwick tree

[Header source](../../../include/data-structures/fenwick_tree.hpp) · [All reference guides](../../headers.md)

Use for additive point updates and prefix or range sums.

## API

- `cp::FenwickTree(count)` starts with `count` zeros.
- `add(i, delta)` adds a signed 64-bit increment at index `i`.
- `prefix_sum(end)` sums `[0, end)`. `range_sum(begin, end)` sums `[begin, end)`.

## Correctness sketch

The internal one-based cell at index `i` holds the final `lowbit(i)` entries of that prefix. A point update walks exactly the containing blocks. A prefix query removes one final block at a time, so it sums disjoint pieces of the requested prefix. A range is the difference of two prefixes.

## Runnable example

The point at index 1 is incremented twice. Both queries use exclusive right endpoints.

```cpp
#include <iostream>

#include "data-structures/fenwick_tree.hpp"

int main() {
    cp::FenwickTree sums(4);
    sums.add(1, 5);
    sums.add(3, 2);
    sums.add(1, -3);
    std::cout << sums.prefix_sum(3) << '\n';
    std::cout << sums.range_sum(1, 4) << '\n';
}
```

```text
2
4
```

## Contest edge cases

- `prefix_sum(0)` and an empty range return zero. `prefix_sum(count)` includes the last element.
- Assignment needs a delta computed from the current value, which you can track separately.
- Internal block sums, query partial sums, and returned differences must fit in `int64_t`.
