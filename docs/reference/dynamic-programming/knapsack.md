# 0/1 knapsack and minimum coins

[Header source](../../../include/dynamic-programming/knapsack.hpp) · [All reference guides](../../headers.md)

Choose a weight-based dynamic program when the capacity or target is small enough to allocate a row.

## API

- `cp::knapsack_01(capacity, items)[c]` gives the maximum value under capacity `c`, with each `cp::KnapsackItem{weight, value}` usable once. Achievable values must fit in a signed 64-bit integer.
- `cp::minimum_coin_counts(target, coins)[s]` gives the fewest coins for exact sum `s` with unlimited copies. Unreachable sums return `cp::unreachable_coin_count`.
- Both require room for a row of `capacity + 1` or `target + 1` elements and take at most one pass over that row per item or coin.

## Correctness sketch

0/1 knapsack processes capacities in descending order so a transition reads the state from before processing that item. A positive zero-weight item updates each cell once. Minimum coins processes sums in ascending order, allowing the same coin to extend a sum it just reached. Ignore unreachable states before adding one.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/knapsack.hpp"

int main() {
    const auto value = cp::knapsack_01(8, {{6, 10}, {4, 8}, {3, 7}});
    const auto coins = cp::minimum_coin_counts(8, {3, 4});
    std::cout << value[8] << ' ' << coins[8] << '\n';
    std::cout << (coins[5] == cp::unreachable_coin_count) << '\n';
}
```

```text
15 2
1
```

## Contest edge cases

- An empty selection is available in 0/1 knapsack. Nonpositive values can be skipped because the constraint is an upper bound.
- Zero denominations can be skipped in minimum coins. The minimum for sum zero is zero.
- See [Book Shop](../../verification.md#cses-book-shop) and [Minimizing Coins](../../verification.md#cses-minimizing-coins).
