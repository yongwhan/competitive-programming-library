# Sparse formal power series

[Header source](../../../include/numerical-algorithms/sparse_formal_power_series.hpp) · [All reference guides](../../headers.md)

Compute the first `count` coefficients of inverse, logarithm, or exponential over F998244353 from a sparse input.

## API

- A `cp::SparseSeries` is a vector of pairs of degree and coefficient. Degrees must be strictly increasing. Missing coefficients are zero, and supplied coefficients are reduced modulo 998244353.
- `cp::invert_sparse_formal_power_series(f, count)` requires a nonzero constant. `cp::log_sparse_formal_power_series(f, count)` requires a constant of one. `cp::exp_sparse_formal_power_series(f, count)` requires a constant of zero.
- For nonempty output, invalid degrees or constants throw `std::invalid_argument`. A request above the field characteristic throws `std::length_error`. A zero count returns an empty vector.

## Correctness sketch

For the inverse, extract coefficients in order from `f g = 1` and divide by the nonzero constant. The logarithm integrates `f'/f`, using the sparse derivative and the computed inverse. The exponential uses `g' = f'g` to compute the next coefficient of `g` from earlier ones. These identities only require iterating over the nonzero coefficients of the input.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/sparse_formal_power_series.hpp"

int main() {
    const auto inverse = cp::invert_sparse_formal_power_series({{0, 1}, {2, 998244352}}, 5);
    std::cout << inverse[0] << ' ' << inverse[1] << ' ' << inverse[2] << ' '
              << inverse[3] << ' ' << inverse[4] << '\n';
}
```

```text
1 0 1 0 1
```

## Contest edge cases

- With `K` supplied terms and `N` output coefficients, time is `O(N(K+1))` and temporary storage is `O(N+K)`. Terms at degree `N` or higher do not contribute.
- An empty input denotes the zero series, whose exponential is one. The logarithm of the constant one is zero.
- Practice with [Sparse Inverse](../../verification.md#inv-of-formal-power-series-sparse), [Sparse Logarithm](../../verification.md#log-of-formal-power-series-sparse), and [Sparse Exponential](../../verification.md#exp-of-formal-power-series-sparse).
