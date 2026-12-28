# Subarray sums and distinct-value windows

[Header source](../../../include/sorting-searching/subarray_search.hpp) · [All reference guides](../../headers.md)

Count contiguous ranges by sum or distinctness, and maximize a nonempty range sum.

## API

`all_distinct_subarrays(values)` returns the count and longest length of nonempty ranges without repeated values. `subarrays_at_most_distinct(values, limit)` allows repeats but limits the distinct-value count. `positive_subarrays_with_sum(values,target)` requires strictly positive values, while `subarrays_with_sum(values,target)` allows any signs. `divisible_subarray_count(values, modulus)` counts ranges with sum divisible by a positive integer modulus. `maximum_nonempty_subarray_sum(values)` assumes a nonempty input. `maximum_bounded_subarray_sum(values, shortest, longest)` requires length bounds within 1 through n.

## Correctness sketch

Distinctness windows move the left endpoint just far enough to restore validity. Positive sums shrink once they exceed the target. With signed inputs, a target range sum is the difference of two prefix sums. Divisibility needs equal prefix residues. The maximum nonempty sum extends the best positive suffix or starts afresh. For bounded lengths, a monotone deque stores eligible minimum prefixes for each right endpoint.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/subarray_search.hpp"

int main() {
    std::cout << cp::subarrays_with_sum({0, 5, -5, 0}, 0) << ' ' << cp::maximum_bounded_subarray_sum({-8, -5, -6}, 2, 2) << '\n';
}
```

```text
6 -11
```

## Contest edge cases

Prefix differences, counts and sums must fit in signed 64 bits. Negative residues are normalized. All-negative maximum queries return a negative result. With n values, compressed distinctness and signed exact sums take O(n log(n+1)) time and O(n) space. Positive exact sums and maximum queries run in O(n) time. Divisible counts run in O(n + modulus) time and O(modulus) space. [CSES task](https://cses.fi/problemset/task/1644/)
