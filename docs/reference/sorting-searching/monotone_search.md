# Monotone feasibility and previous smaller values

[Header source](../../../include/sorting-searching/monotone_search.hpp) · [All reference guides](../../headers.md)

Search production time or array partition bounds, and locate nearest smaller predecessors.

## API

`minimum_production_time(periods, pieces)` finds the first time periodic machines with positive periods can finish a nonnegative product count. `minimum_largest_partition_sum(values, parts)` splits nonnegative values into exactly the given number of nonempty groups. `nearest_previous_smaller(values)` returns one-based indices of the nearest strictly smaller predecessor, or zero.

## Correctness sketch

Production never falls when time increases. For a candidate partition bound, extend every group as far as possible before opening another, minimizing the group count. Nonnegative values permit splitting a feasible group further when more groups are required. The predecessor stack discards larger or equal candidates because the current value dominates them for every later search.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/monotone_search.hpp"

int main() {
    std::cout << cp::minimum_production_time({3, 2, 5}, 7) << ' ' << cp::minimum_largest_partition_sum({9, 2, 3, 9}, 2) << '\n';
}
```

```text
8 12
```

## Contest edge cases

The fastest period multiplied by the product count and the total array sum must fit in signed 64 bits. Each search takes O(n log(U+2)) time for upper bound U and O(1) auxiliary space. Previous-smaller queries take O(n) time and space. Equal values cannot be predecessors. [CSES task](https://cses.fi/problemset/task/1620/)

[Kth Root (Integer)](../../verification.md#kth-root-integer) finds the first base whose power exceeds the bound. It bounds the search using the exponent and checks multiplication against division before taking each product.
