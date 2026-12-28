# Counting with rolling dynamic programs

[Header source](../../../include/dynamic-programming/counting_recurrences.hpp) · [All reference guides](../../headers.md)

Count ordered and unordered coin sums, arrays with bounded neighbor differences, and two-column towers.

## API

`coin_sum_count<Mod>(target, coins, ordered)` counts sums using distinct positive denominations with unlimited copies. `adjacent_difference_one_count<Mod>(description, alphabet)` fills zero entries with values in 1 through `alphabet` and requires adjacent values to differ by at most one. `two_column_tower_counts<Mod>(maximum_height)` tabulates partitions of width-two rectangles into integer rectangles for all heights up to the bound.

## Correctness sketch

Process sum first when each transition appends a coin, or denomination first when solutions are multisets. The array recurrence extends only from the same value and its two neighbors. Tower states track whether the top row is split into one-column blocks or joined by a two-column block. A split row can stay split in four ways or join in one. A joined row can stay joined in two ways or split in one. Either state gives a valid finished tower.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/counting_recurrences.hpp"

int main() {
    std::cout << cp::coin_sum_count<97>(6, {2, 4}, true) << ' ' << cp::coin_sum_count<97>(6, {2, 4}, false) << '\n';
}
```

```text
3 2
```

## Contest edge cases

There is one empty construction for sum zero, an empty description, or height zero. Fixed array values must be within the alphabet. Coin counts take O(k log k + kT) time and O(T + k) space for k coins and target T. The array pass costs O(nm) time and O(m) extra space for an alphabet of size m. A tower table takes O(H) time and space. [CSES task](https://cses.fi/problemset/task/1635/)
