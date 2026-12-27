# Real linear systems

[Header source](../../../include/mathematics/real_linear_system.hpp) · [All reference guides](../../headers.md)

Solve a rectangular real system with row scaling and partial pivoting.

## API

- Call `cp::solve_real_system(a, variables, eps)` with a `cp::RealMatrix` of finite `long double` entries. Each row has `variables` coefficients followed by the right-hand side.
- The optional is empty for an inconsistent system. Otherwise `particular` is one solution, and the rows in `kernel` form a nullspace basis. Basis vectors correspond to the free columns in order and have a one on their corresponding free coordinate. An empty kernel means the computed solution is unique.
- The matrix is passed by value. Move the matrix in when the caller no longer needs it. Use a positive `eps`. It defaults to `1e-12L` and is applied to the scaled elimination.

## Correctness sketch

Scale each nonzero coefficient row by its largest absolute coefficient. Pick the largest remaining candidate pivot in each column. Row swaps, division by a nonzero pivot, and row subtraction preserve the solution set in exact arithmetic. A zero coefficient row paired with a nonzero right-hand side makes the system inconsistent. In the reduced matrix each free variable can be set independently. Set them all to zero for one solution, then set each to one separately with a zero right-hand side to obtain a basis.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/real_linear_system.hpp"

int main() {
    const auto result = cp::solve_real_system({{1, 1, 5}, {2, -1, 4}}, 2);
    std::cout << result->particular[0] << ' ' << result->particular[1] << '\n';
}
```

```text
3 2
```

## Contest edge cases

- A system with no equations has every variable free. A zero-column system is feasible if every right-hand side is numerically zero.
- Treat rank and inconsistency decisions near the tolerance as numerical decisions. Verify residuals against the original system when the input is poorly conditioned or scales vary greatly.
- For `R` equations, `C` variables, and nullity `d`, elimination costs `O(R(C+1)(1+min(R,C)))`. Producing the returned basis costs an additional `O(Cd+C)` time and storage.
- The [Road Times adapter](../../../examples/judges/road_times.cpp) uses the particular solution and kernel to eliminate observed route equations. CI checks the exact printed code on the [published 2016 World Finals data](https://icpcarchive.github.io/ICPC-World-Finals/2016-ICPC-World-Finals/problems/I.html).
