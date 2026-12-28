# Maximum suffix and combined prefix averages

[Header source](../../../include/sorting-searching/prefix_averages.hpp) · [All reference guides](../../headers.md)

Find longest maximum-average ending subarrays and pick a prefix from each of two arrays.

## API

- `maximum_suffix_average_lengths(values)` returns the longest maximum-average subarray length for each right endpoint.
- `maximum_average_prefix_pair(first, second)` returns the lengths of two nonempty prefixes with an approximately maximum combined average.

## Correctness sketch

A subarray average is the slope between two prefix-sum points. Maintain a lower hull of eligible left endpoints. Binary search the best slope to the current right endpoint, keeping the earliest point on a tie. For a pair of prefixes, test a candidate mean by subtracting it from each term. The sum of the best adjusted prefix from each array tells whether that mean is achievable.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/prefix_averages.hpp"

int main() {
    const auto lengths = cp::maximum_suffix_average_lengths({7, 7, 7});
    for (auto length : lengths) std::cout << length << '\n';
}
```

```text
1
2
3
```

## Contest edge cases

Slope cross products must fit signed 64-bit arithmetic. The first routine uses O(n log(n+1)) time. The second uses 64 bisection iterations with linear scans of both inputs. Prefixes must be nonempty even when one array lowers the combined mean.
