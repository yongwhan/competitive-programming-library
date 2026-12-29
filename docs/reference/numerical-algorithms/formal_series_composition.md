# Formal series composition and reversion

[Header source](../../../include/numerical-algorithms/formal_series_composition.hpp) · [All reference guides](../../headers.md)

Substitute one generating function into another, or invert a substitution. Both operations truncate modulo a power of x over the field modulo 998244353.

## API

- `cp::compose_formal_power_series(outer, inner, count)` returns the first `count` coefficients of `outer(inner(x))`. For positive `count`, the inner constant must be zero modulo the field prime. An empty input denotes the zero series.
- `cp::revert_formal_power_series(f, count)` returns the first `count` coefficients of `g` with `f(g(x)) = g(f(x)) = x mod x^count`. For positive `count`, `f` must have constant zero and a nonzero linear coefficient.
- Both treat omitted terms as zero, reduce input coefficients modulo 998244353, and return an empty vector for `count == 0`. Invalid constants or linear terms throw `std::invalid_argument`. Counts above `2^19` throw `std::length_error`.
- For `n` requested coefficients, time is `O(n log²(n+1))`. Composition uses `O(n log(n+1))` auxiliary space to retain denominators on the recursion stack. Reversion uses `O(n)` auxiliary space.

## Correctness sketch

Let `m` be the number of relevant outer coefficients and let `P(y)` be those coefficients in reverse order. The coefficient of `y^(m-1)` in `P(y)/(1-y inner(x))` equals the desired substitution. Multiply the numerator and denominator by the denominator reflected in x. The new denominator contains only even powers of x, so halving those exponents halves the required x precision. Keep only the window of y degrees that can feed the desired coefficient on the way back up. The product of the x and y bounds stays linear in the requested precision. Padded rows let one convolution compute each bivariate product. This is the coefficient-window method of Kinoshita and Li. [Power Series Composition in Near-Linear Time](https://arxiv.org/abs/2404.05177)

For reversion, use the same even/odd reduction to find `[x^k]f(x)^j` for `k = count-1` and `j = 1,...,k`. Lagrange inversion identifies these with the coefficients of `(g(x)/x)^(-k)` after multiplying each by `k/j`. Normalize the constant to one, take the logarithm, multiply it by `-1/k`, and exponentiate. Restore the required linear term and prepend the zero constant.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "numerical-algorithms/formal_series_composition.hpp"

int main() {
    const std::vector<std::uint32_t> f{0, 1, 1};
    const auto reverse = cp::revert_formal_power_series(f, 4);
    const auto composed = cp::compose_formal_power_series(f, reverse, 4);
    std::cout << reverse[1] << ' ' << reverse[2] << ' ' << reverse[3] << '\n';
    std::cout << composed[0] << ' ' << composed[1] << ' '
              << composed[2] << ' ' << composed[3] << '\n';
}
```

```text
1 998244352 2
0 1 0 0
```

## Contest edge cases

- Reversion solves substitution by the identity x. Use [series reciprocal](formal_power_series.md) to invert multiplication instead.
- If the inner constant is nonzero and the outer function is a finite polynomial, shift the outer polynomial by that constant first. Then substitute the remainder of the inner series using this API.
- A zero outer or inner series is allowed for composition. A zero linear coefficient prevents reversion.
- Practice with [Composition of Formal Power Series (Large)](../../verification.md#composition-of-formal-power-series-large) and [Compositional Inverse of Formal Power Series (Large)](../../verification.md#compositional-inverse-of-formal-power-series-large).

The standard [composition](../../verification.md#composition-of-formal-power-series) and [reversion](../../verification.md#compositional-inverse-of-formal-power-series) tasks share the same adapter sources as the large variants. Each task has its own pinned cases and local fixtures.
