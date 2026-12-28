# Ordered updates and Josephus elimination

[Header source](../../../include/sorting-searching/ordered_updates.hpp) · [All reference guides](../../headers.md)

Sell the highest affordable item, track gaps and collecting passes, or generate a Josephus order.

## API

`BudgetMultiset(prices).remove_at_most(budget)` removes one copy of the greatest affordable value and returns an optional price. `LargestGapAfterInsert(end).insert(point)` splits a gap at a position strictly between 0 and end and reports the new maximum gap. `CollectingRounds(permutation)` accepts a permutation of 1 through n. Call `rounds()` or `swap_positions(i,j)` with zero-based indices. `josephus_elimination_order(count, skipped)` returns one-based labels in removal order, skipping the given number of live people before each removal.

## Correctness sketch

For a price query, take the predecessor of the first unaffordable value. A new point replaces one old adjacent gap with two shorter gaps. A collecting pass restarts whenever consecutive values appear in reverse position order, and a swap can change only four such relations. The Josephus cursor advances by rank modulo the live count, with Fenwick order selection mapping rank to position.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    cp::LargestGapAfterInsert gaps(12);
    std::cout << gaps.insert(6) << ' ' << gaps.insert(3) << ' ' << gaps.insert(9) << '\n';
}
```

```text
6 6 3
```

## Contest edge cases

Each ticket sale consumes one copy. Repeated point insertion and swapping a position with itself are supported. A Josephus skip of zero removes labels in order. Ordered multiset updates take O(log(n+1)) per operation after initialization. Collecting-round swaps take O(1) after O(n) setup. Full circle elimination costs O(n log(n+1)) time and O(n) space. [CSES task](https://cses.fi/problemset/task/2163/)
