# Greedy algorithms on sorted values

[Header source](../../../include/sorting-searching/sorted_greedy.hpp) · [All reference guides](../../headers.md)

Match nearby values, pack pairs, and compute statistics from sorted value groups.

## API

`distinct_number_count(values)` counts distinct values. `match_with_tolerance(desired, available, tolerance)` maximizes one-to-one matches within a nonnegative tolerance. `minimum_pair_groups(weights, capacity)` packs at most two nonnegative weights each, with all items fitting alone. `minimum_absolute_deviation(values)` minimizes total distance to a common integer. `smallest_missing_subset_sum(coins)` operates on positive coin denominations with one copy per item. `minimum_decreasing_towers(values)` counts towers built in input order using strictly decreasing tops. `distinct_value_subsequence_count<Mod>(values)` counts nonempty indexed subsequences with all values distinct.

## Correctness sketch

Sorted matching either pairs the smallest compatible values or discards the smaller value when it cannot match anything. The heaviest item can pair with the lightest whenever it can pair at all. A median minimizes absolute deviation. Sorted coins extend the reachable interval from zero exactly when the next coin is no larger than the first missing sum. The tower algorithm replaces the smallest strictly larger top to preserve larger tops for later arrivals. For distinct subsequences each value group contributes one choice per index and one choice to skip it.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/sorted_greedy.hpp"

int main() {
    std::cout << cp::match_with_tolerance({4, 10}, {3, 11}, 1) << ' ' << cp::smallest_missing_subset_sum({1, 2, 6}) << '\n';
}
```

```text
2 4
```

## Contest edge cases

Repeated values count once in a distinct-value tally and by position in subsequences. Equal tower tops cannot be reused. Use signed 64-bit inputs whose differences and aggregate results fit. A pass over one array takes O(n log(n+1)) time and O(n) working storage. Matching sorts both arrays and then scans them in linear time. [CSES task](https://cses.fi/problemset/task/3421/)
