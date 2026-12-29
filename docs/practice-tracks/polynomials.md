# Polynomial substitution

Work from shifting a finite polynomial to composing and undoing a truncated generating function. Use [counting and convolution](counting.md) first if coefficient multiplication is unfamiliar.

**Prerequisite check.** Substitute `x+2` into `1+2x+3x²` and collect equal powers. The resulting coefficients in ascending order are `17 14 3`. Calculate them by hand before running the first example.

## 1. Apply — Polynomial Taylor Shift

**Submission** [`polynomial_taylor_shift`](../verification.md#polynomial-taylor-shift)

<details>
<summary>Worked solution</summary>

Expand each `(x+c)^i` with the binomial theorem. The coefficient of `x^j` is a sum over `i >= j`. The coefficient weights separate into `i!`, `c^(i-j)/(i-j)!`, and `1/j!`. Reverse the factorial-weighted input to make the middle factor a convolution kernel. Select one output cell per degree, then multiply by that degree’s inverse factorial. [Shift API](../reference/numerical-algorithms/polynomial_arithmetic.md)

This takes `O(n log(n+1))` time. Keep the output length equal to the input length, even if the last coefficients vanish.

</details>

## 2. Choose — Composition of Formal Power Series (Large)

**Submission** [`composition_of_formal_power_series_large`](../verification.md#composition-of-formal-power-series-large)

<details>
<summary>Worked solution</summary>

For `f = 1+2x+3x²+4x³` and `g = x+x²`, the first four coefficients of `f(g)` are `1 2 5 10`. Each power `g^i` starts at degree at least `i`, so higher outer coefficients cannot affect the requested result. At large precision use [formal-series composition](../reference/numerical-algorithms/formal_series_composition.md), which computes the coefficient window in `O(n log²(n+1))` time.

Check `g(0)=0` before discarding the outer tail. When the finite polynomial is fully known and `g(0)=c`, shift the outer polynomial by `c` and compose with `g-c`.

</details>

## 3. Combine — Compositional Inverse of Formal Power Series (Large)

**Submission** [`compositional_inverse_of_formal_power_series_large`](../verification.md#compositional-inverse-of-formal-power-series-large)

<details>
<summary>Worked solution</summary>

To undo `f=x+x²`, solve `g+g²=x` coefficient by coefficient. This starts `g=x-x²+2x³`. At scale, use [series reversion](../reference/numerical-algorithms/formal_series_composition.md), which combines coefficient extraction with logarithm and exponential. Verify the answer on a small prefix by composing in either order. The result should be `0 1 0 ...`.

For this operation, the constant of `f` must be zero and its linear term must be invertible. For a multiplicative reciprocal, the constant must be invertible and the check is `f*g=1`. [Series operations](../reference/numerical-algorithms/formal_power_series.md)

</details>

### Transfer exercise

**Attempt.** A finite polynomial `F` has 100,000 coefficients. A truncated series `G` begins with `7 + x + 2x²`. Compute the first 1,000 coefficients of `F(G(x))`, and explain which coefficients of `F` can be discarded before the Taylor shift.

<details>
<summary>Model solution</summary>

First compute `H(x)=F(x+7)` using a Taylor shift on the complete input. Each coefficient of `F` can contribute to the constant of `H`, so retain the original input coefficients for that step. Then keep the first 1,000 coefficients of `H` and compose with `G(x)-7`. Higher powers of `G-7` start outside the requested precision.

</details>
