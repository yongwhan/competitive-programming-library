# Polynomial multipoint evaluation

[Header source](../../../include/numerical-algorithms/multipoint_evaluation.hpp) · [All reference guides](../../headers.md)

Evaluate one polynomial at many points or interpolate it from point-value pairs over the field modulo 998244353.

## API

- `cp::multipoint_evaluation(coefficients, points)` returns `f(points[i])` in the supplied order. Both inputs are vectors of unsigned 32-bit integers. Coefficients appear from constant to highest degree and both inputs are reduced modulo 998244353.
- Empty coefficients represent the zero polynomial. Trailing zero coefficients and repeated points are allowed. An empty point list returns an empty vector.
- For a nonempty point list, each input may have up to `2^22` entries. Larger inputs throw `std::length_error`.
- With `n` coefficients and `m` points, time is `O(n log(n+1) + m log²(m+1))` and auxiliary space is `O(n + m log(m+1))`. Small inputs use Horner evaluation directly.

- \`cp::polynomial_interpolation(points, values)\` returns exactly one coefficient per point, in ascending degree order, including trailing zeros. Both vectors are reduced modulo 998244353 and must have equal lengths. Duplicate point residues and unequal lengths throw \`std::invalid_argument\`. Empty inputs give an empty vector. The \`2^22\` point limit and \`std::length_error\` also apply.
- Interpolation uses \`O(m log²(m+1))\` time and \`O(m log(m+1))\` space for \`m\` points.

- \`cp::multipoint_evaluation_geometric(coefficients, first, ratio, count)\` returns evaluations at \`first * ratio^i\` for \`0 <= i < count\`. It supports repeated points and zero ratios. Each input count is capped at \`2^21\`. Its time is \`O((n + count) log(n + count + 1))\` with \`O(n + count)\` space.
- \`cp::polynomial_interpolation_geometric(values, first, ratio)\` returns exactly one coefficient per sample at these geometric points, in ascending degree order. Points must be distinct modulo 998244353. Repeated points throw \`std::invalid_argument\`. It supports up to \`2^22\` samples in \`O(n log(n+1))\` time and \`O(n)\` space. Both routines reduce inputs modulo 998244353, and oversize inputs throw \`std::length_error\`.

- `cp::monomial_to_newton_basis(coefficients, points)` returns coefficients in the basis `1, (x-p[0]), (x-p[0])(x-p[1]), ...`. The vectors must have equal lengths. Repeated points are supported, trailing zeros are preserved, and empty inputs yield an empty vector. All inputs are reduced modulo 998244353. It supports up to `2^22` coefficients in `O(n log²(n+1))` time and `O(n log(n+1))` space.

## Correctness sketch

Each node of a balanced product tree stores the product of `(x - point)` over its points. Replacing the polynomial by its remainder modulo a node product preserves its value at every point in that node. Pass these remainders down the tree and use Horner evaluation for the small leaf groups.

To compute a large remainder, reverse the high coefficients of the dividend and the monic divisor. Dividing the reversed series and truncating to the quotient length gives the reversed quotient because the original remainder has degree below the divisor. Reverse the quotient, multiply it by the divisor, and subtract the low coefficients. The implementation uses the existing [series inverse](formal_power_series.md) and [modular convolution](modular_convolution.md).

For interpolation, let \`P(x)\` be the root product. Scale each value by \`1 / P'(point)\` to obtain its Lagrange weight. Interpolating a leaf group sums its weighted quotients by \`(x - point)\`. At each internal node, multiply each child's sum by the sibling product and add. At the root, each weighted quotient is zero at every other point and gives its supplied value at its own point.

For geometric evaluation, write \`r^(ij)\` as \`h[i+j]/(h[i] h[j])\` with \`h[k] = r^(k(k-1)/2)\`. Reversing the weighted coefficients turns this sum into a convolution. A zero ratio gives the first point followed by zeros.

Geometric interpolation first normalizes the points to \`r^i\`. Use the products of \`(1-r^j)\` to factor the denominators in each Newton divided difference, then compute every divided difference with one convolution. The finite q-binomial formula gives the coefficients of the geometric Newton basis and turns the expansion into a second convolution. Rescale each monomial by \`first^(-i)\` to recover the original polynomial.

To convert to Newton form, divide by the left child's monic product. The remainder gives the coefficients for the left half. The quotient gives the coefficients for the right half since each of its basis elements contains the left product. Repeat the split, using synthetic division at small leaves.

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
- Practice with [Library Checker Multipoint Evaluation](../../verification.md#multipoint-evaluation) and [Polynomial Interpolation](../../verification.md#polynomial-interpolation).

[Background on product trees and multipoint evaluation](https://cp-algorithms.com/algebra/polynomial.html#multi-point-evaluation)

Practice with [Geometric Evaluation](../../verification.md#multipoint-evaluation-on-geometric-sequence) and [Geometric Interpolation](../../verification.md#polynomial-interpolation-on-geometric-sequence).

Practice with [Conversion from Monomial Basis to Newton Basis](../../verification.md#conversion-from-monomial-basis-to-newton-basis).
