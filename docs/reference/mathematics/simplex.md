# Two-phase simplex

[Header source](../../../include/mathematics/simplex.hpp) · [All reference guides](../../headers.md)

Maximize a linear objective subject to upper-bound inequalities and nonnegative variables.

## API

- Call `cp::simplex(A, b, c, eps)` to maximize `c·x` subject to `A·x <= b` and `x >= 0`. Use finite `long double` entries. The row count must equal `b.size()` and each row length must equal `c.size()`. The combined row and column counts must fit in an `int` with room for two tableau rows and columns.
- The result has status `optimal`, `infeasible`, or `unbounded`. On success, read the optimum from `value` and the maximizing vector from `x`.
- Encode a lower bound by negating a row, an equality by adding both directions, and a free variable as the difference of two nonnegative variables. Minimize by negating the objective and the returned optimum.

## Correctness sketch

Slack variables turn the inequalities into a tableau. With negative right-hand sides, phase I adds an artificial variable to start from a feasible basis for an auxiliary objective. That objective must return to zero to recover a feasible original problem. Phase II chooses a variable that improves the objective and pivots at the minimum eligible ratio. If it has no leaving row the objective is unbounded. If nothing can improve the objective the current feasible basis is optimal. Bland's variable ordering resolves eligible choices and exact ratio ties.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/simplex.hpp"

int main() {
    const auto answer = cp::simplex({{1, 1}, {1, 0}, {0, 1}}, {5, 4, 3}, {3, 2});
    std::cout << answer.value << ' ' << answer.x[0] << ' ' << answer.x[1] << '\n';
}
```

```text
14 4 1
```

## Contest edge cases

- The tolerance is absolute within the working tableau and defaults to `1e-12L`. Scale the model sensibly. Badly conditioned and nearly degenerate problems can be sensitive to floating-point error.
- Tableau storage and work per pivot are `O((R+2)(C+2))`. The number of pivots can be exponential in the worst case.
- CI checks the exact print source against the published data for [Road Times](https://icpcarchive.github.io/ICPC-World-Finals/2016-ICPC-World-Finals/problems/I.html) and [Cheese, If You Please](https://icpc-ecna.ysu.edu/PastResults/2019/problemset.html). The [Road Times adapter](../../../examples/judges/road_times.cpp) solves both minimum and maximum objectives. The [Cheese adapter](../../../examples/judges/cheese_if_you_please.cpp) solves a blend-allocation problem.
