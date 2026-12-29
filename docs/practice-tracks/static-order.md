# Static range order and frequency

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

All three problems use a fixed array. A minimum alone needs a different index from the kth value or a frequency in an arbitrary subarray.

**Prerequisite check.** Explain why the third smallest value of [2,2,5,9] is 5 when duplicates count.

## 1. Apply — Range minimum

**Submission** [`cses_static_range_minimum`](../verification.md#cses-static-range-minimum)

<details>
<summary>Worked solution</summary>

Build a [sparse table](../reference/data-structures/sparse_table.md) whose level `j` stores minima of length `2^j`. For a query `[l, r)`, use two blocks of the largest power-of-two length that fits. The blocks cover the interval and taking the minimum twice over the overlap leaves the answer unchanged.

</details>

## 2. Choose — Range frequency

**Submission** [`static_range_frequency`](../verification.md#static-range-frequency)

<details>
<summary>Worked solution</summary>

Build a [wavelet matrix](../reference/data-structures/wavelet_matrix.md) and use `count(l, r, value)`. An equivalent approach for frequency-only workloads is to store each value's sorted occurrence positions and subtract two lower-bound indices. With `[9, 0, 9, 3, 1, 3]`, the value 9 occurs once in `[1, 6)` because index 0 is outside the interval.

</details>

## 3. Combine — Kth smallest in a range

**Submission** [`range_kth_smallest`](../verification.md#range-kth-smallest)

<details>
<summary>Worked solution</summary>

Use the wavelet matrix's `kth(l, r, k)` to follow the compressed value bits from high to low. Prefix counts give the number of candidates with a zero bit at each level. If `k` reaches into the one side, subtract the number of zero candidates and continue there. The resulting rank identifies the original value. Duplicates consume separate positions in the order statistic.

</details>

### Transfer exercise

**Attempt.** On a static array, report how many entries in a range are below x and, if any qualify, report the largest qualifying value.

<details>
<summary>Model solution</summary>

Use the wavelet matrix to count values strictly below x. If c is nonzero, request rank c-1 within the same interval. This uses two logarithmic queries and counts duplicates consistently.

</details>
