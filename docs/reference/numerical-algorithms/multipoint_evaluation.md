# Polynomial multipoint evaluation

[Header source](../../../include/numerical-algorithms/multipoint_evaluation.hpp) · [All reference guides](../../headers.md)

Evaluate one polynomial at many points over the field modulo 998244353.

## API

- `cp::multipoint_evaluation(coefficients, points)` returns `f(points[i])` in the supplied order. Both inputs are vectors of unsigned 32-bit integers. Coefficients appear from constant to highest degree and both inputs are reduced modulo 998244353.
- Empty coefficients represent the zero polynomial. Trailing zero coefficients and repeated points are allowed. An empty point list returns an empty vector.
- For a nonempty point list, each input may have up to `2^22` entries. Larger inputs throw `std::length_error`.
- With `n` coefficients and `m` points, time is `O(n log(n+1) + m log²(m+1))` and auxiliary space is `O(n + m log(m+1))`. Small inputs use Horner evaluation directly.

## Correctness sketch

Each node of a balanced product tree stores the product of `(x - point)` over its points. Replacing the polynomial by its remainder modulo a node product preserves its value at every point in that node. Pass these remainders down the tree and use Horner evaluation for the small leaf groups.

To compute a large remainder, reverse the high coefficients of the dividend and the monic divisor. Dividing the reversed series and truncating to the quotient length gives the reversed quotient because the original remainder has degree below the divisor. Reverse the quotient, multiply it by the divisor, and subtract the low coefficients. The implementation uses the existing [series inverse](formal_power_series.md) and [modular convolution](modular_convolution.md).

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/multipoint_evaluation.hpp"

int main() {
    const auto values = cp::multipoint_evaluation({2, 3, 4}, {0, 2, 2, 998244352});
    std::cout << values[0] << ' ' << values[1] << ' ' << values[2] << ' ' << values[3] << '\n';
}
```

```text
2 24 24 3
```

## Contest edge cases

- Normalize negative inputs before forming the unsigned input vectors.
- Repeated points yield repeated values. No divisions by point differences are needed.
- Budget memory for the product tree. When you need only a handful of evaluations, Horner's rule is sufficient.
- Practice with [Library Checker Multipoint Evaluation](../../verification.md#multipoint-evaluation).

[Background on product trees and multipoint evaluation](https://cp-algorithms.com/algebra/polynomial.html#multi-point-evaluation)
