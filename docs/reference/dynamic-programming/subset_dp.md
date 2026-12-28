# Subset sums and minimum bins

[Header source](../../../include/dynamic-programming/subset_dp.hpp) · [All reference guides](../../headers.md)

Find reachable sums, count indexed subsets by weight, and pack small item sets.

## API

`subset_sum_reachable(target, weights)` marks all sums through the target. `subset_sum_count<Mod>(target, weights)` counts indexed subsets with exactly that weight modulo a positive constant. Both accept nonnegative weights. `minimum_subset_bins(weights, capacity)` finds the number of equal-capacity bins needed for at most 20 nonnegative items.

## Correctness sketch

Scan weight states backward so each item can contribute only once. In bin packing, the best state for a mask minimizes the number of bins and then the load of the last bin. Extend each smaller mask by one item, opening a bin only when that item would exceed capacity.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/subset_dp.hpp"

int main() {
    std::cout << cp::subset_sum_count<97>(5, {2, 2, 3}) << ' ' << cp::minimum_subset_bins({2, 8, 3, 7, 5}, 10) << '\n';
}
```

```text
2 3
```

## Contest edge cases

The empty subset reaches zero, and a zero item doubles every applicable count. Empty input needs zero bins. A weight greater than the capacity yields -1. The sum algorithms cost O(nT+n+T) time and O(T+1) space. The bin algorithm costs O(n·2^n) time and O(2^n) space. [CSES task](https://cses.fi/problemset/task/1653/)
