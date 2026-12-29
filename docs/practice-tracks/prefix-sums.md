# Prefix sums and two pointers

Choose range subtraction, a moving window, or a frequency table based on what changes between queries and whether values can be negative.

**Prerequisite check.** Write the prefix array including its initial zero for `[3, -2, 5]`. Use it to sum the last two entries.

## 1. Apply — Static Range Sum Queries

**Submission** [`cses_static_range_sum`](../verification.md#cses-static-range-sum)

<details>
<summary>Worked solution</summary>

Set `p[0] = 0` and `p[i+1] = p[i] + a[i]`. The sum of a zero-based half-open range `[l,r)` is `p[r] - p[l]` because the terms before `l` cancel. For a one-based inclusive query `[a,b]`, subtract `p[a-1]` from `p[b]`. Build in linear time and answer in constant time. Use 64-bit prefixes and test a query beginning at index 1.

</details>

## 2. Choose — Subarray Sums I

**Submission** [`cses_subarray_sums_i`](../verification.md#cses-subarray-sums-i)

<details>
<summary>Worked solution</summary>

All values are positive, so extending the right edge increases the sum and moving the left edge decreases it. Advance the right edge once per element, then shrink while the sum exceeds the target. Each right endpoint can yield at most one matching start. Each pointer advances at most the array length, for linear total time. [Positive subarray sums](../reference/sorting-searching/subarray_search.md)

</details>

## 3. Combine — Subarray Sums II

**Submission** [`cses_subarray_sums_ii`](../verification.md#cses-subarray-sums-ii)

<details>
<summary>Worked solution</summary>

Negative values can make a discarded start viable again. Count previous prefixes equal to `p[r] - x` before inserting the new prefix `p[r]`. Initialize the count of prefix zero to one so a range beginning at index zero is counted. In `[2,-2,2]` at target 2, the correct count is 3. A hash table gives expected linear time and linear space. Use 64-bit keys and counts. [Signed subarray sums](../reference/sorting-searching/subarray_search.md)

</details>

### Transfer exercise

**Attempt.** Count the nonempty subarrays whose sum is divisible by the array length, including when input values are negative. [CSES Subarray Divisibility](https://cses.fi/problemset/task/1662/)

<details>
<summary>Score your solution out of 3</summary>

- **Choice.** Count earlier prefixes in the same residue class and seed class zero.
- **Constraints.** Use a length-`n` frequency array, normalize negative residues, and store the count in 64 bits. Time and space are linear.
- **Proof.** Two prefixes have equal residue exactly when their difference is divisible by `n`. Counting only earlier prefixes ensures nonempty ranges.

Replay [`cses_subarray_divisibility`](../verification.md#cses-subarray-divisibility) after submitting.

</details>
