# Advanced DP optimizations

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

Write the slow recurrence first. Choose the tool after identifying whether the transition has monotone splits, nested interval bounds, or affine costs.

## 1. Apply — Subarray squares

**Submission** [`cses_subarray_squares`](../verification.md#cses-subarray-squares)

**Worked solution.** The cost of the last group `[j,i)` is the squared difference of its prefix sums. With nonnegative inputs, the middle and outer interval sums in the quadrangle inequality are nonnegative, which proves the Monge condition. Apply [divide-and-conquer partition DP](../reference/dynamic-programming/divide_conquer_dp.md) for each group count. In `[1,2,3]`, two groups can both sum to 3, for total cost 18.

## 2. Choose — Knuth division

**Submission** [`cses_knuth_division`](../verification.md#cses-knuth-division)

**Worked solution.** The two subintervals from a split are independent, and the parent pays its interval sum regardless of where it splits. Nonnegative interval sums are monotone under inclusion and satisfy the quadrangle inequality with equality. [Knuth optimization](../reference/dynamic-programming/knuth_optimization.md) uses the optimal splits of the two shorter subintervals to bound candidates. The table has quadratic size, and the scan widths telescope to quadratic time.

## 3. Combine — Monster Game II

**Submission** [`cses_monster_game_ii`](../verification.md#cses-monster-game-ii)

**Worked solution.** After killing monster `j` at time `dp[j]`, its skill factor `f[j]` contributes the line `f[j] * x + dp[j]` for future strengths `x`. Insert the initial skill at time zero. Query each strength before adding that monster’s new line, so only earlier decisions contribute. The [Li Chao tree](../reference/data-structures/li_chao_tree.md) allows arbitrary strength and skill order.
