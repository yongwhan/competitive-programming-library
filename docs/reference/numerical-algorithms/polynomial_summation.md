# Polynomial summation

[Header source](../../../include/numerical-algorithms/polynomial_summation.hpp) · [All reference guides](../../headers.md)

Compute Bernoulli numbers and a polynomial whose forward difference is a given polynomial over F998244353.

## API

- `cp::bernoulli_numbers(count)` returns `B[0]` through `B[count-1]` with `B[1] = -1/2`.
- `cp::polynomial_prefix_sum(f)` returns `f.size()+1` coefficients in ascending degree order. The output `g` satisfies `g(0) = 0` and `g(x+1) - g(x) = f(x)`.
- Both APIs accept up to `2^22` requested numbers or input coefficients. Larger inputs throw `std::length_error`.

## Correctness sketch

The Bernoulli exponential generating function is the reciprocal of `(exp(x)-1)/x`. Its coefficients are therefore `B[i]/i!`. The derivative operator `D` represents the forward difference as `exp(D)-1\). Applying the Bernoulli series in `D` to `f` gives `g'`. Reverse the factorial-weighted input to compute this coefficient sum with a convolution, then integrate with zero constant.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/polynomial_summation.hpp"

int main() {
    const auto sum = cp::polynomial_prefix_sum({6, 2});
    std::cout << sum[0] << ' ' << sum[1] << ' ' << sum[2] << '\n';
}
```

```text
0 5 1
```

## Contest edge cases

- Empty input to polynomial summation returns the constant zero, and requesting zero Bernoulli numbers returns an empty vector.
- For input length `n`, both routines take `O(n log(n+1))` time and linear auxiliary space.
- Practice with [Bernoulli Number](../../verification.md#bernoulli-number) and [Prefix Sum of Polynomial](../../verification.md#prefix-sum-of-polynomial).
