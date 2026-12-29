# Exact modular convolution

[Header source](../../../include/numerical-algorithms/modular_convolution.hpp) · [All reference guides](../../headers.md)

Use for polynomial multiplication with exact residues modulo a positive 32-bit modulus or exact nonnegative coefficients up to a known bound.

## API

- `cp::convolve_mod(first, second, modulus)` takes two `std::vector<std::uint32_t>` inputs. The default modulus is 998244353.
- Inputs are reduced modulo the target. The output contains canonical residues and has length `n + m - 1` for nonempty inputs.
- `cp::convolve_bounded_nonnegative(first, second)` returns exact `std::uint64_t` coefficients. Require every integer coefficient to be below `998244353 * 469762049`.

## Correctness sketch

Short inputs use direct multiplication. For longer inputs the number-theoretic transform computes the product under a suitable prime using modular arithmetic. For a general target, three transform primes give residues of each integer coefficient. The product of those primes exceeds the largest possible coefficient under the length and input bounds, so mixed-radix reconstruction determines its residue exactly. Bounded integer coefficients need at most two transform primes. If the maximum possible coefficient is smaller than the first prime, its residue is already the exact answer.

## Runnable example

Multiply `1 + 2x` by `3 + 4x + 5x²` modulo 7.

```cpp
#include <iostream>

#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    const auto product = cp::convolve_mod({1, 2}, {3, 4, 5}, 7);
    for (const auto coefficient : product) std::cout << coefficient << '\n';
}
```

```text
3
3
6
3
```

## Contest edge cases

- Empty input returns an empty vector. Modulus 1 gives zero coefficients. Modulus zero throws `std::invalid_argument`.
- The output can have at most 2²³ coefficients. Larger products throw `std::length_error`.
- Convert signed coefficients to nonnegative residues before calling, such as `modulus - 1` for −1.
- A single transform residue is too small for high multiplicities in frequency tables. [CSES Apples and Bananas](https://cses.fi/problemset/task/2111/)

For a product of many polynomials, multiply constant factors separately and merge the two shortest remaining factors at each step. See the [polynomial product adapter](../../../examples/library-checker/product_of_polynomial_sequence.cpp).

[Stirling numbers of the second kind](../../verification.md#stirling-number-of-the-second-kind) reduce inclusion-exclusion over empty blocks to one convolution. [Wildcard Pattern Matching](../../verification.md#wildcard-pattern-matching) uses three exact convolutions to compute a nonnegative mismatch sum, using code zero for wildcards in either input.

[Shift of Sampling Points of Polynomial](../../verification.md#shift-of-sampling-points-of-polynomial) uses inverse factorials for the Lagrange weights of consecutive samples, then convolves with reciprocal distances. Copy points already present in the input and split at field wraparound to avoid zero denominators.

The [Stirling Number of the First Kind](../../verification.md#stirling-number-of-the-first-kind) adapter multiplies the factors of the falling factorial in a balanced product tree. Its monomial coefficients are the signed Stirling row.
