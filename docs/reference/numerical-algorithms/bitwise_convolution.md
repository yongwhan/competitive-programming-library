# Bitwise convolution

[Header source](../../../include/numerical-algorithms/bitwise_convolution.hpp) · [All reference guides](../../headers.md)

Compute weighted pair counts grouped by the AND, OR, or XOR of two array indices.

## API

- `cp::bitwise_convolution(a, b, operation, modulus)` returns the sum of `a[i] * b[j]` at index `i OP j`, reduced modulo `modulus`.
- Choose `cp::BitwiseConvolution::And`, `Or`, or `Xor`. Inputs are equal-length vectors of unsigned 32-bit values. Their length is a power of two, or both vectors may be empty.
- The default modulus is 998244353. Use a modulus of at least two and an odd modulus for XOR. Values are reduced on entry. Invalid lengths and moduli throw `std::invalid_argument`.
- Time is `O(n log(n+1))` and auxiliary space is `O(n)`. Pass vectors by move when you can release the input storage.

## Correctness sketch

For OR the forward transform sums over subsets of each mask. OR pairs whose result is a subset of that mask have both operands in that same subset transform. Pointwise products therefore give the subset sums of the convolution, and subtracting reverses the transform. AND uses the dual argument with supersets. For XOR each butterfly computes a sum and a difference, corresponding to the two character values of one bit. Each resulting character factors across XOR, so pointwise products multiply the transformed arrays. Two successive XOR transforms multiply by the array length. The length has an inverse modulo every odd modulus.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/bitwise_convolution.hpp"

int main() {
    const auto result = cp::bitwise_convolution({1, 2}, {3, 4}, cp::BitwiseConvolution::Xor);
    std::cout << result[0] << ' ' << result[1] << '\n';
}
```

```text
11 10
```

## Contest edge cases

- A one-element result is the modular product at index zero.
- AND and OR accept composite and even moduli. XOR accepts composite odd moduli.
- Pad an array with zeros when expanding to a wider mask domain.
- Practice with Library Checker [Bitwise AND Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) and [Bitwise XOR Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution).
