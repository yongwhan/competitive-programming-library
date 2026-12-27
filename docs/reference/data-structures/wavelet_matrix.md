# Wavelet matrix

[Header source](../../../include/data-structures/wavelet_matrix.hpp) · [All reference guides](../../headers.md)

Use when the sequence is fixed and queries depend on the sorted order or frequency of values inside arbitrary index ranges.

## API

- `cp::WaveletMatrix(values)` builds the index from a vector. Values must be copyable and comparable with a strict weak ordering via `<`.
- `size()` returns the original number of values.
- `kth(begin, end, k)` returns the zero-based kth smallest value in `[begin, end)`, counting duplicates. Require `k < end - begin`.
- `count(begin, end, value)` counts comparator-equivalent occurrences. `count_less(begin, end, upper)` counts values strictly below the bound. Subtract two `count_less` calls to count values in a half-open value interval.

## Correctness sketch

Coordinate compression preserves order. Each level records one bit of each rank and stably moves zero bits before one bits. Prefix counts map any input interval to its two contiguous child intervals. Selection follows the child containing the requested rank and subtracts the number of zero bits when it enters the one child. For a strict upper bound, entering the one child also adds the whole zero child to the count.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "data-structures/wavelet_matrix.hpp"

int main() {
    const cp::WaveletMatrix index(std::vector<int>{9, -3, 9, 2, -3});
    std::cout << index.kth(1, 5, 2) << '\n';
    std::cout << index.count(0, 5, -3) << '\n';
    std::cout << index.count_less(0, 5, 9) << '\n';
}
```

```text
2
2
3
```

## Contest edge cases

- Empty counting intervals return zero. Empty intervals have no order statistic.
- Signed values and duplicates need no special handling. The index stores the original values in its alphabet.
- For `n` values and `σ` distinct values, construction takes `O(n log(n+1))` time and `O(n)` temporary words beyond the index. Queries take `O(1 + log(σ+1))` time. Each level stores a bit vector and a prefix count per 64 values.
- [Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) · [Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency)
