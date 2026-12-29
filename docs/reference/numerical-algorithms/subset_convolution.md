# Subset convolution

[Header source](../../../include/numerical-algorithms/subset_convolution.hpp) · [All reference guides](../../headers.md)

Combine weights over all ordered partitions of a bitmask into two disjoint pieces.

## API

- `cp::subset_convolution<Modulus>(a, b)` returns a vector whose entry at `mask` is the sum of `a[sub] * b[mask ^ sub]` over all submasks `sub` of `mask`, reduced modulo `Modulus`.
- Inputs are vectors of unsigned 32-bit values. They must have equal power-of-two lengths or both be empty. Other lengths throw `std::invalid_argument`. The default modulus is 998244353. A compile-time modulus of at least two can be prime or composite.
- For `N = 2^d`, time is `O(N(d+1)²)` and working space is `O(N(d+1))`. The two transform tables together use `8N(d+1)` bytes.

## Correctness sketch

Split the inputs into layers by popcount and take the subset zeta transform of each layer. Multiply the transformed rank polynomials at each mask, then use subset Möbius inversion to retain only pairs whose union equals the mask. The coefficient at the rank of that mask keeps pairs whose sizes add to the union size. These are exactly the disjoint pairs.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/subset_convolution.hpp"

int main() {
    const auto result = cp::subset_convolution({1, 2, 3, 4}, {5, 6, 7, 8});
    std::cout << result[3] << '\n';
}
```

```text
60
```

## Contest edge cases

- Include mask zero in each input. A singleton vector produces one modular product.
- Budget about 168 MiB for the two rank tables alone at 20 bits.
- Use [bitwise OR convolution](bitwise_convolution.md) if overlapping pairs should also contribute.
- Practice with [Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution).

`cp::exp_set_power_series(f)` and `cp::log_set_power_series(f)` use the same mask indexing, modulo 998244353, with constants zero and one respectively. A nonempty input must have power-of-two length. For `k` variables, both take `O(k² 2^k)` time and `O(k 2^k)` space. Splitting off a square-zero variable `x` gives `exp(a + xb) = exp(a) + xb exp(a)` and `log(a + xb) = log(a) + xb/a`. See [Set Exponential](../../verification.md#exp-of-set-power-series) and [Set Logarithm](../../verification.md#log-of-set-power-series).
