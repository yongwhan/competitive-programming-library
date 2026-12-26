# Real convolution with FFT

[Header source](../../../include/numerical-algorithms/convolution.hpp) · [All reference guides](../../headers.md)

Use to multiply polynomials or convolve finite real-valued signals when rounding error is acceptable.

## API

- `cp::convolve(first, second)` takes two vectors of `double` and returns their linear convolution.
- Result index `i` sums products whose input indices add to `i`. Two nonempty inputs of lengths `n` and `m` yield `n + m - 1` coefficients.

## Correctness sketch

Pad the inputs to a power of two at least as large as the output. The discrete Fourier transform turns circular convolution into pointwise multiplication. With sufficient padding the circular result has no wraparound in the linear output range. An inverse transform recovers the coefficients up to floating-point error.

## Runnable example

For these small integer coefficients, rounding gives the expected polynomial product.

```cpp
#include <cmath>
#include <iostream>

#include "numerical-algorithms/convolution.hpp"

int main() {
    const auto product = cp::convolve({1, 2}, {3, 4});
    for (const auto coefficient : product) std::cout << std::llround(coefficient) << '\n';
}
```

```text
3
10
8
```

## Contest edge cases

- An empty input returns an empty result. The returned length excludes padding.
- Large coefficients and poorly scaled data can amplify error. Only round to integers when the problem's bounds and an error margin support it.
- Use [exact modular convolution](modular_convolution.md) for modular coefficients.
