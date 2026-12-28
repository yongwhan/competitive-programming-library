# Polynomial shift and division

[Header source](../../../include/numerical-algorithms/polynomial_arithmetic.hpp) · [All reference guides](../../headers.md)

Translate the variable or compute a Euclidean quotient and remainder over the field modulo 998244353.

## API

- `cp::polynomial_taylor_shift(f, c)` returns the coefficients of `f(x+c)`, preserving `f.size()`.
- `cp::polynomial_divmod(f, g)` returns `{quotient, remainder}` with `f = quotient*g + remainder` and remainder degree below divisor degree. Each output omits trailing zeros. The zero polynomial is an empty vector.
- Coefficients and the shift are reduced modulo 998244353. A zero divisor throws `std::invalid_argument`. Taylor shift and division with a nonzero quotient support up to `2^22` coefficients in the input or trimmed dividend respectively. Larger requests throw `std::length_error`.
- Time is `O(n log(n+1))` and auxiliary space is `O(n)` for `n` coefficients, after scanning the input.

## Correctness sketch

The coefficient of `x^j` after shifting is the sum of `f[i] * i! * c^(i-j)/(i-j)! / j!` over `i >= j`. Reverse the factorial-scaled coefficients, convolve with the geometric sequence scaled by inverse factorials, then read the required cells in reverse order.

For division, reverse the dividend and divisor. Their high terms become low terms, where a truncated [formal-series reciprocal](formal_power_series.md) recovers the quotient. Reverse that result and subtract its product with the divisor to recover the remainder.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/polynomial_arithmetic.hpp"

int main() {
    const auto shifted = cp::polynomial_taylor_shift({1, 2, 3}, 2);
    std::cout << shifted[0] << ' ' << shifted[1] << ' ' << shifted[2] << '\n';

    const auto [quotient, remainder] = cp::polynomial_divmod({7, 5, 2}, {1, 1});
    std::cout << quotient[0] << ' ' << quotient[1] << ' ' << remainder[0] << '\n';
}
```

```text
17 14 3
3 2 4
```

## Contest edge cases

- A shift by zero preserves the coefficients after normalization, including their vector length.
- If the dividend degree is smaller than the divisor degree, the quotient is zero and the remainder is the trimmed dividend.
- Trailing zeros are stripped before dividing. A nonzero constant divisor leaves zero remainder.
- Practice with [Polynomial Taylor Shift](../../verification.md#polynomial-taylor-shift) and [Division of Polynomials](../../verification.md#division-of-polynomials).
