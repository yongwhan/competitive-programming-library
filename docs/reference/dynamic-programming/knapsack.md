# 0/1 knapsack and minimum coins

[Header source](../../../include/dynamic-programming/knapsack.hpp) · [All reference guides](../../headers.md)

Choose a weight-based dynamic program when the capacity or target is small enough to allocate a row.

## API

- `cp::knapsack_01(capacity, items)[c]` gives the maximum value under capacity `c`, with each `cp::KnapsackItem{weight, value}` usable once. Achievable values must fit in a signed 64-bit integer.
- `cp::minimum_coin_counts(target, coins)[s]` gives the fewest coins for exact sum `s` with unlimited copies. Unreachable sums return `cp::unreachable_coin_count`.
- Both require room for a row of `capacity + 1` or `target + 1` elements and take at most one pass over that row per item or coin.

## Correctness sketch

### When to choose it

Choose a weight-indexed row when capacity is small enough and the problem decomposes into taking or skipping identifiable items. For unlimited exact-sum change use ascending sums. For items usable once use descending capacities. Check whether the task asks for exact weight or allows any amount under a budget before choosing initial states.

0/1 knapsack processes capacities in descending order so a transition reads the state from before processing that item. A positive zero-weight item updates each cell once. Minimum coins processes sums in ascending order, allowing the same coin to extend a sum it just reached. Ignore unreachable states before adding one.

### Worked proof

Let prev[b] be the maximum value using only processed items and total weight at most b. A new item with weight w and value v gives next[b]=max(prev[b],prev[b−w]+v) when b≥w. This exhausts all choices for the item. With w>0 and capacities descending, the smaller cell b−w has yet to be written in the current pass. Hence it still equals prev[b−w]. With w=0 a cell reads its old value once and can take a positive-value item once. The empty set gives value zero as an initial at-most state.

For unlimited exact coins, let prev[s] be the best count with the earlier denominations. The recurrence for coin c is next[s]=min(prev[s],1+next[s−c]), where the second term requires a reachable predecessor. Increasing s makes next[s−c] ready. This is correct because every solution either avoids c or can remove one c and still use the same set of denominations. Initialize sum zero to 0 and all positive sums as unreachable.

### Counterexample

With one book of cost 2 and value 5, ascending capacities write 5 at capacity 2 and then incorrectly produce 10 at capacity 4. With unlimited coins {2}, descending sums from 4 leave amount 4 unreachable after one pass. With coins {1,3,4} and amount 6, largest-coin greedy uses 4+1+1 even though 3+3 is shorter.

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

### Checked exercise

Use [Book Shop](../../verification.md#cses-book-shop) and [Minimizing Coins](../../verification.md#cses-minimizing-coins) as a pair. Explain which predecessor belongs to the old row in each problem, then test both loop orders.
