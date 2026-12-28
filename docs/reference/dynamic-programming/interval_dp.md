# Interval cuts, end games and scheduling

[Header source](../../../include/dynamic-programming/interval_dp.hpp) · [All reference guides](../../headers.md)

Evaluate guillotine rectangle cuts, an optimal end-removal game, and weighted scheduling.

## API

`minimum_rectangle_square_cuts(rows, cols)` counts axis-aligned cuts of one current rectangle at a time until every piece is square. `optimal_end_removal_score(values)` returns the first player's score when each player optimally takes one end of a sequence per turn. `maximum_closed_interval_reward(intervals)` maximizes reward over pairwise disjoint closed intervals.

## Correctness sketch

For cuts, try each split and combine its two smaller optima. In the game, taking an end reverses the scoring advantage of the remaining interval. A one-dimensional table stores the previous interval length. Scheduling sorts by end and uses binary search to find the last compatible prefix before each interval.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/interval_dp.hpp"

int main() {
    std::cout << cp::minimum_rectangle_square_cuts(1, 6) << ' ' << cp::maximum_closed_interval_reward({{1, 2, 7}, {2, 3, 8}, {3, 3, 10}}) << '\n';
}
```

```text
5 17
```

## Contest edge cases

Rectangle dimensions are nonnegative and their product must fit in int. Game values may be negative. The sum of absolute values must be at most half of the signed 64-bit maximum. Schedule intervals sharing an endpoint conflict. Scheduling reward sums must fit in signed 64 bits. The three algorithms cost O(RC(R+C)), O(n²), and O(n log n) time, respectively. [CSES task](https://cses.fi/problemset/task/1140/)
