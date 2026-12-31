# Sliding window order statistics

[Header source](../../../include/data-structures/sliding_window_statistics.hpp) · [All reference guides](../../headers.md)

Compute distinct counts, modes, mex values, lower medians, adjustment costs, and inversion counts for fixed-width windows.

## API

Call `sliding_distinct_counts(values, width)`, `sliding_modes(values, width)`, `sliding_mex(values, width)`, `sliding_median_costs(values, width)`, or `sliding_inversion_counts(values, width)` on a signed 64-bit value vector and a width from one through its length. All return one result per window in start order. The median routine returns both the lower median and the minimum sum of absolute adjustments as fields `median` and `cost`.

## Correctness sketch

Frequency updates remove the oldest item before adding the new one. Distinct counts track changes between zero and positive frequency. Modes order keys by descending frequency and ascending value. For mex, maintain a missing indicator for each value from zero through the width and select the first missing index. Fenwick frequency and value sums recover the lower median and the adjustment costs on its two sides. Inversions gain one pair for every existing value strictly above the incoming value and lose one for every remaining value strictly below the outgoing front value.

## Runnable example

```cpp
#include <iostream>

#include "data-structures/sliding_window_statistics.hpp"

int main() {
    for (const auto result : cp::sliding_median_costs({1, 7, 3}, 2)) {
        std::cout << result.median << ' ' << result.cost << '\n';
    }
}
```

```text
1 6
3 4
```

## Contest edge cases

Modes break ties toward the smaller value. Even windows use the lower median. Equal values never form an inversion. Mex ignores negative numbers and numbers beyond the window width. Coordinate compression and ordered updates take O(n log(n+1)) time and O(n) space. Mex uses O(n log(width+1)) time and O(width) working space beyond its result. For median costs, width one takes O(n) time and accepts the entire signed 64-bit range. For wider windows, the Fenwick value sums and all cost arithmetic must fit in signed 64 bits. [CSES Sliding Window Cost](https://cses.fi/problemset/task/1077/)
