# Linear program optimum

[Header source](../../../include/mathematics/simplex_value.hpp) · [All reference guides](../../headers.md)

Maximize a linear objective with nonnegative variables and upper-bound linear constraints.

## API

- Call `cp::simplex_value(A,b,c,x)` to maximize `c*x` subject to `A*x <= b` and `x >= 0`.
- A finite result is the optimum, and `x` contains the maximizing variables.
- Negative infinity indicates infeasibility. Positive infinity indicates an unbounded objective.
- Pass a tolerance as the final optional argument. It is absolute.

## Correctness sketch

A zero-objective dual simplex pass finds a feasible basis. The same pivots update the original objective row, so it is ready when primal simplex starts. Both passes use Bland's rule to choose among eligible variables.

## Runnable example

```cpp
#include <iostream>
#include "mathematics/simplex_value.hpp"

int main() {
    cp::RealVector x;
    const auto optimum = cp::simplex_value({{-1}, {1}}, {-2, 5}, {1}, x);
    std::cout << optimum << ' ' << x[0] << '\n';
}
```

```text
5 5
```

## Contest edge cases

- A negative right-hand side can still leave the constraints feasible.
- When the result is infinite, ignore the output vector.
- Coefficients and finite tableau entries must fit in `long double`. Scaling very different magnitudes can improve numerical accuracy.
