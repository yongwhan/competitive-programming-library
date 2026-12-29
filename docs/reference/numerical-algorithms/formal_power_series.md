# Formal power series

[Header source](../../../include/numerical-algorithms/formal_power_series.hpp) · [All reference guides](../../headers.md)

Compute reciprocal, logarithm, exponential, nonnegative integer powers, and square roots of generating functions over the field modulo 998244353.

## API

- `cp::invert_formal_power_series(f, count)` computes `1/f`. Positive `count` requires a nonzero constant coefficient.
- `cp::log_formal_power_series(f, count)` computes `log(f)`. Positive `count` requires constant coefficient one.
- `cp::exp_formal_power_series(f, count)` computes `exp(f)`. Positive `count` requires constant coefficient zero.
- `cp::pow_formal_power_series(f, exponent, count)` computes `f^exponent` for a `std::uint64_t` exponent, including shifted series. Exponent zero returns the unit series.
- `cp::sqrt_formal_power_series(f, count)` returns an optional square root modulo `x^count`. An odd leading degree or a nonsquare leading coefficient produces `std::nullopt`. The smaller leading root is selected when both signs work.
- Each operation returns exactly `count` coefficients in increasing degree order. Unsigned 32-bit coefficients are reduced modulo 998244353, and omitted terms are treated as zero.
- Invalid constants throw `std::invalid_argument`. Requests above `2^22` terms throw `std::length_error`. Time is `O(count log(count+1))` and auxiliary space is `O(count)`.

## Correctness sketch

Start with the field inverse of the constant term. If `g` satisfies `f*g = 1` through degree `k-1`, the first possible error is a multiple of `x^k`. Set the next coefficients by subtracting `g*(f*g-1)`, truncated at the target degree. Multiplication by `f` leaves a residual equal to the negative square of the old error, so the inverse is valid through degree `2k-1`. The two truncated products use the [modular convolution](modular_convolution.md) header.

For the logarithm, compute and integrate `f'/f` with zero integration constant. For the exponential, if `g` agrees with `exp(f)` through degree `k-1`, the first possible error in `f-log(g)` has degree `k`. Multiplying `g` by `1 + f-log(g)` gives the next `k` terms via a truncated product. For powers, write the input as `x^d a h` with `h(0)=1`, then compute `x^(d exponent) a^exponent exp(exponent log(h))`.

For a square root, strip the leading even power of x and find a square root of the new leading coefficient using Tonelli–Shanks. After normalizing the constant to one, compute `exp(log(f)/2)` and restore the leading factor and shift.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/formal_power_series.hpp"

int main() {
    const auto inverse = cp::invert_formal_power_series({1, 998244352}, 4);
    std::cout << inverse[0] << ' ' << inverse[1] << ' '
              << inverse[2] << ' ' << inverse[3] << '\n';
    const auto square = cp::pow_formal_power_series({1, 1}, 2, 3);
    std::cout << square[0] << ' ' << square[1] << ' ' << square[2] << '\n';
}
```

```text
1 1 1 1
1 2 1
```

## Contest edge cases

- Requesting zero terms returns an empty vector, including for empty input.
- A nonzero constant-only input produces its inverse followed by zero coefficients.
- Negative coefficients need to be normalized before forming the unsigned input vector. See [Inverse of Formal Power Series](../../verification.md#inv-of-formal-power-series).
- A positive power of the zero series vanishes. If the shifted leading term is past the truncation bound, the entire result is zero.
- If all input terms before the truncation are zero, the square root returned is zero. See [Sqrt of Formal Power Series](../../verification.md#sqrt-of-formal-power-series).

The [Partition Function](../../verification.md#partition-function) adapter inverts Euler's pentagonal series to count integer partitions. The [Bell Number](../../verification.md#bell-number) adapter exponentiates the nonempty-block series and multiplies each coefficient by its factorial to count set partitions.

Use the [sparse-series routines](sparse_formal_power_series.md) when a long prefix has few nonzero input coefficients.

The [first-kind](../../verification.md#stirling-number-of-the-first-kind-fixed-k) and [second-kind](../../verification.md#stirling-number-of-the-second-kind-fixed-k) fixed-column adapters raise normalized exponential generating functions to the requested power and restore the factorial scale of each coefficient.

The [Subset Sum Counting](../../verification.md#sharp-p-subset-sum) adapter counts repeated weights, adds their contributions to the logarithm of the subset generating function, and exponentiates it once.
