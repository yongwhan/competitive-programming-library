# Static range order and frequency

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

All three problems use a fixed array. A minimum alone needs a different index from the kth value or a frequency in an arbitrary subarray.

## 1. Apply — Range minimum

**Submission** [`staticrmq`](../verification.md#staticrmq)

**Worked solution.** Build a [sparse table](../reference/data-structures/sparse_table.md) whose level `j` stores minima of length `2^j`. For a query `[l, r)`, use two blocks of the largest power-of-two length that fits. The blocks cover the interval and taking the minimum twice over the overlap leaves the answer unchanged.

## 2. Choose — Range frequency

**Submission** [`static_range_frequency`](../verification.md#static-range-frequency)

**Worked solution.** Build a [wavelet matrix](../reference/data-structures/wavelet_matrix.md) and use `count(l, r, value)`. An equivalent approach for frequency-only workloads is to store each value's sorted occurrence positions and subtract two lower-bound indices. With `[9, 0, 9, 3, 1, 3]`, the value 9 occurs once in `[1, 6)` because index 0 is outside the interval.

## 3. Combine — Kth smallest in a range

**Submission** [`range_kth_smallest`](../verification.md#range-kth-smallest)

**Worked solution.** Use the wavelet matrix's `kth(l, r, k)` to follow the compressed value bits from high to low. Prefix counts give the number of candidates with a zero bit at each level. If `k` reaches into the one side, subtract the number of zero candidates and continue there. The resulting rank identifies the original value. Duplicates consume separate positions in the order statistic.
