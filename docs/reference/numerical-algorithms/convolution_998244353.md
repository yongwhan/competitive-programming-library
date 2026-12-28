# Exact 998244353 convolution

[Header source](../../../include/numerical-algorithms/convolution_998244353.hpp) · [All reference guides](../../headers.md)

Multiply polynomials modulo 998244353 in O(n log n) time.

## API

- Call `cp::convolution_998244353(a,b)` with unsigned 32-bit coefficient vectors.
- The result contains coefficients in ascending degree order and reduced into `[0,998244353)`.
- The output length must fit within the maximum transform length of 2²³.

## Correctness sketch

The prime admits a primitive root of order 2²³. A power-of-two number-theoretic transform turns convolution into pointwise multiplication. Reversing nonzero frequencies and applying the same transform, followed by normalization, inverts it.

## Runnable example

```cpp
#include <iostream>
#include "numerical-algorithms/convolution_998244353.hpp"

int main() {
    const auto coefficients = cp::convolution_998244353({1, 2}, {3, 4});
    for (auto value : coefficients) {
        std::cout << value << '\n';
    }
}
```

```text
3
10
8
```

## Contest edge cases

- Empty input produces empty output.
- Full-width unsigned coefficients are reduced by the transform.
- Use [modular convolution](modular_convolution.md) when the modulus differs.
