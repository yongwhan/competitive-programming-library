# Fenwick tree

[Header source](../../../include/data-structures/fenwick_tree.hpp) · [All reference guides](../../headers.md)

Use for additive point updates, prefix or range sums, and selecting by rank in a table of nonnegative frequencies.

## API

- `cp::FenwickTree(count)` starts with `count` zeros.
- `cp::FenwickTree(values)` builds from a vector of signed 64-bit values in O(n).
- `add(i, delta)` adds a signed 64-bit increment at index `i`.
- `prefix_sum(end)` sums `[0, end)`. `range_sum(begin, end)` sums `[begin, end)`.

- `find_by_order(rank)` treats each value as a nonnegative multiplicity. It returns the index at the given zero-based rank, or an empty optional if the rank is negative or at least the total multiplicity.

Updates, queries, and rank selection take O(log(n+1)) time. The tree uses O(n) space.

## Correctness sketch

The internal one-based cell at index `i` holds the final `lowbit(i)` entries of that prefix. A point update walks exactly the containing blocks. A prefix query removes one final block at a time, so it sums disjoint pieces of the requested prefix. A range is the difference of two prefixes. During linear construction, each completed block contributes once to its parent block. Rank selection descends through powers of two, skipping whole blocks while their total fits within the remaining rank. The first unskipped index contains the requested occurrence.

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
- Construction partial sums, block sums, query partial sums, and returned differences must fit in `int64_t`.
- Keep every point multiplicity nonnegative when using rank selection. For example, values `[0, 2, 0, 1]` map ranks 0 and 1 to index 1 and rank 2 to index 3.

Interpret a bit vector as multiplicities to find the next or previous present key by rank. See the [Predecessor Problem adapter](../../../examples/library-checker/predecessor_problem.cpp).

For static range queries with inclusive value thresholds, sweep values in sorted order. Maintain one Fenwick tree for counts and another for sums over original indices. See the [bounded range sum adapter](../../../examples/library-checker/static_range_sum_with_upper_bound.cpp).

The [Static Rectangle Add Rectangle Sum](../../verification.md#static-rectangle-add-rectangle-sum) adapter sweeps rectangle corners by x-coordinate. Four Fenwick trees store the moments of corner weights by y-coordinate. These moments evaluate the area-weighted prefix from the identity \`w*(x-a)*(y-b)\` for a corner at \`(a,b)\`.

[Set Xor-Min](../../verification.md#set-xor-min) compresses update keys into a binary radix tree. Fenwick prefix counts determine whether the preferred child contains a live key, including after deletions and repeated updates.
