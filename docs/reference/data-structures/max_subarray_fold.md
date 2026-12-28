# Maximum-subarray summary

[Header source](../../../include/data-structures/max_subarray_fold.hpp) · [All reference guides](../../headers.md)

Combine adjacent segments in order to recover their total, maximum prefix sum, maximum suffix sum, and maximum subarray sum.

## API

- `cp::MaxSubarraySummary::single(value)` creates a one-element summary.
- `cp::CombineMaxSubarray{}(left, right)` joins adjacent summaries in left-to-right order.
- The default summary is the empty identity. Its four signed 64-bit fields are `sum`, `prefix`, `suffix`, and `best`.

## Correctness sketch

An optimal subarray lies entirely in the left side, entirely in the right side, or crosses the boundary as a left suffix followed by a right prefix. Prefixes and suffixes obey the analogous boundary split. This computes the unique summary of the concatenated segments, so the ordered combination is associative.

## Runnable example

```cpp
#include <iostream>
#include "data-structures/max_subarray_fold.hpp"

int main() {
    using Summary = cp::MaxSubarraySummary;
    const auto result = cp::CombineMaxSubarray{}(Summary::single(-3), Summary::single(5));
    std::cout << result.sum << ' ' << result.best << '\n';
}
```

```text
2 5
```

## Contest edge cases

- Empty prefixes, suffixes, and subarrays are allowed. An all-negative segment has `best == 0`.
- Ordering matters and each combination takes constant time. Keep every intermediate sum in signed 64 bits.
