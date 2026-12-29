# Range queries

Work through an immutable array, point updates, and then updates over whole intervals. Keep ranges half-open throughout.

**Prerequisite check.** Convert an inclusive one-based range [2,5] to a zero-based half-open range and name an idempotent combine.

## 1. Apply — Static RMQ

**Submission** [`cses_static_range_minimum`](../verification.md#cses-static-range-minimum)

<details>
<summary>Worked solution</summary>

Build a [sparse table](../reference/data-structures/sparse_table.md) of minima over blocks of power-of-two lengths. For an interval of length five, the first and last blocks of length four cover it. For example, querying `[1, 6)` of `[8, 5, 3, 7, 2, 6]` takes the minimum of 2 and 2. An element covered twice has no effect because minimum is idempotent.

Build in `O(n log n)` time and answer in `O(1)`. A length-one interval uses a single array value. Every query must be nonempty.

</details>

## 2. Choose — Point Add Range Sum

**Submission** [`point_add_range_sum`](../verification.md#point-add-range-sum)

<details>
<summary>Worked solution</summary>

Updates invalidate precomputed blocks, and sums can be recovered from the difference of two prefixes. Use a [Fenwick tree](../reference/data-structures/fenwick_tree.md). Adding 4 at index 1 in `[2, 1, 3]` gives `[2, 5, 3]`. Query `[1, 3)` by subtracting the first prefix (2) from the full prefix (10), giving 8. Each prefix query combines disjoint blocks that partition that prefix.

The submission initializes the tree with point additions and takes `O(log n)` per operation. Use a sum type wide enough for the whole array.

</details>

## 3. Combine — Range Affine Range Sum

**Submission** [`range_affine_range_sum`](../verification.md#range-affine-range-sum)

<details>
<summary>Worked solution</summary>

Store a sum in a [lazy segment tree](../reference/data-structures/lazy_segment_tree.md) and use the segment length to apply each affine action. On `[1, 2, 3]`, apply `2x + 1` to `[0, 2)`, then `3x + 4` to `[1, 3)`. The result is `[3, 19, 13]`, so the whole sum is 35. At the overlapping index the composed action is `6x + 7`. In general `ax+b` followed by `cx+d` sends a segment of length `k` and sum `S` to `caS + (cb+d)k`. Pushing that composition yields the same values as both updates in order.

Build in `O(n)` and take `O(log n)` per operation. Reduce sums and action coefficients modulo 998244353. Test an action with multiplier zero to catch reversed composition.

</details>

### Transfer exercise

**Attempt.** Maintain 200,000 array values with up to 200,000 operations that copy an array, replace a point in one copy, or sum a subrange of one copy. Choose a representation, give the cost of each operation, and prove why changing a copy leaves its predecessor's sums intact. [CSES Range Queries and Copies](https://cses.fi/problemset/task/1737/)

<details>
<summary>Score your solution out of 3</summary>

- **1 point for the choice.** Give each array a root handle in a persistent segment tree. Model point replacement as a length-one assignment, for example the affine action `0x + value`. [Persistent lazy segment tree](../reference/data-structures/persistent_lazy_segment_tree.md)
- **1 point for the constraints.** Copy the handle in constant time. Each update and query takes logarithmic time. Build plus all edited versions use `O(n + q log(n+1))` space. Use signed 64-bit sums.
- **1 point for the proof.** An edit allocates the changed path and shares untouched subtrees. A shared node is immutable. Query both roots over the changed point to check isolation.

</details>

### Transfer to another judge

**Attempt.** Find a representation that answers the three query types. Explain what to report when the search has no answer. [Segment Tree](https://atcoder.jp/contests/practice2/tasks/practice2_j)

<details>
<summary>Model solution and verification</summary>

Store the maximum. On a suffix starting at l, the predicate “maximum < target” stays false after the first qualifying value enters the range. Use max_right and convert the returned position to the judge’s indexing. [Checked adapter](../verification.md#atcoder-segment-tree)

</details>

### Advanced transfer

**Attempt.** Find the smallest summary that lets you concatenate two bracket ranges in order. Check what happens when you reverse the two ranges. [Sereja and Brackets](https://codeforces.com/problemset/problem/380/C)

<details>
<summary>Model solution and verification</summary>

Store the matched pairs and the unmatched opens and closes. When merging two reduced ranges, only opens from the left can pair with closes from the right. Take the smaller of those counts, add it to the pair total, and subtract it from both unmatched counts. The summary is defined by reducing the concatenated string, so the merge is associative and depends on order. Build in linear time and query in logarithmic time. [Checked adapter](../verification.md#codeforces-sereja-and-brackets)

</details>

### Advanced transfer

**Attempt.** As values are placed at either end, decide which positions can still contribute to the next swap count. [Turbo](https://open.kattis.com/problems/turbo)

<details>
<summary>Model solution and verification</summary>

Keep a one at each original index whose value is still active. Moving the smallest value left costs one swap for each active index before it. Moving the largest right costs one per active index after it. Removing the moved value preserves the relative order of everything still active, so the remaining values can keep their original indices. Use a Fenwick tree for both counts and deletions in logarithmic time. [Checked adapter](../verification.md#kattis-turbo)

</details>
