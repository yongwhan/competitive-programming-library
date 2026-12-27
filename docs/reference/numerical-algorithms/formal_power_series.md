# Formal power series inverse

[Header source](../../../include/numerical-algorithms/formal_power_series.hpp) · [All reference guides](../../headers.md)

Compute the first terms of a reciprocal generating function over the field modulo 998244353.

## API

- `cp::invert_formal_power_series(f, count)` returns exactly `count` coefficients in increasing degree order, with omitted input terms treated as zero. Input coefficients are unsigned 32-bit integers and are reduced modulo 998244353.
- Positive `count` requires a nonzero constant term modulo 998244353. This input requirement is checked with `std::invalid_argument`.
- The limit is `2^22` requested coefficients. Larger requests throw `std::length_error`. Time is `O(count log(count+1))` and auxiliary space is `O(count)`.

## Correctness sketch

Start with the field inverse of the constant term. If `g` satisfies `f*g = 1` through degree `k-1`, the first possible error is a multiple of `x^k`. Set the next coefficients by subtracting `g*(f*g-1)`, truncated at the target degree. Multiplication by `f` leaves a residual equal to the negative square of the old error, so the inverse is valid through degree `2k-1`. The two truncated products use the [modular convolution](modular_convolution.md) header.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/formal_power_series.hpp"

int main() {
    const auto inverse = cp::invert_formal_power_series({1, 998244352}, 4);
    std::cout << inverse[0] << ' ' << inverse[1] << ' '
              << inverse[2] << ' ' << inverse[3] << '\n';
}
```

```text
1 1 1 1
```

## Contest edge cases

- Requesting zero terms returns an empty vector, including for empty input.
- A nonzero constant-only input produces its inverse followed by zero coefficients.
- Negative coefficients need to be normalized before forming the unsigned input vector. See [Inverse of Formal Power Series](../../verification.md#inv-of-formal-power-series).
