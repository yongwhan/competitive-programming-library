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

### When to choose it

Use a Fenwick tree for additive point updates and interval sums. A fixed array can use prefix sums for O(1) queries. Choose a segment tree for point updates combined with a range minimum or an order-dependent aggregate.

The internal one-based cell at index `i` holds the final `lowbit(i)` entries of that prefix. A point update walks exactly the containing blocks. A prefix query removes one final block at a time, so it sums disjoint pieces of the requested prefix. A range is the difference of two prefixes. During linear construction, each completed block contributes once to its parent block. Rank selection descends through powers of two, skipping whole blocks while their total fits within the remaining rank. The first unskipped index contains the requested occurrence.

### Worked proof

With one-based internal indices, cell 6 covers positions 5 and 6 because lowbit(6) is 2. The prefix ending at position 7 reads cells 7, 6, and 4, which cover [7,7], [5,6], and [1,4]. Clearing the lowest set bit moves to the end of the remaining prefix, so induction gives an exact disjoint cover. Conversely, adding lowbit at each update step moves to the smallest enclosing block that can contain the position. Every later ancestor still contains it, so changing position 5 updates cells 5, 6, and 8 in a tree of size 8.

For rank selection, let the zero-based rank be k. With counts [0,1,0,2], the prefix counts at the four boundaries are 0,1,1,3. To locate rank 1, skip the length-two block of total 1, then the zero at position 3. The next position contains the rank because extending through it would give a prefix count greater than 1. Nonnegative counts guarantee that a longer prefix cannot undo an exceeded rank.

### Counterexample

Prefix sums remain valid with negative updates. Rank selection does require nonnegative point counts. For counts [2,−2,3], the first prefix already exceeds rank 1, but the next prefix falls to zero. Skipping that whole length-two block would jump past the first crossing.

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

### Checked exercise

Use [List Removals](../../verification.md#cses-list-removals). Try removing ranks 2, 2, and 1 from values [10,20,30]. Track the original indices as flags and predict 20, 30, 10 before running the checked submission.
