# Binomial coefficients modulo a prime

[Header source](../../../include/mathematics/prime_binomial.hpp) · [All reference guides](../../headers.md)

Use factorial tables for many queries with one prime modulus.

## API

- `cp::PrimeBinomial(prime, max_n)` requires a prime `uint32_t` modulus and precomputes through `L = min(max_n, prime-1)`.
- `choose(n, k)` accepts unsigned 64-bit arguments and returns zero when `k > n`. Pass the largest planned `n` to the constructor. A table through `prime-1` supports all 64-bit `n` via Lucas’s theorem.
- `factorial(n)` and `inverse_factorial(n)` expose the precomputed values for 0 ≤ n ≤ L.
- Build time is `O(L + log prime)` and space is `O(L)`. Queries take one step per base-prime digit of `n`.

## Correctness sketch

Below the prime, factorials are invertible. Compute the inverse of the largest stored factorial by Fermat’s little theorem, then walk down to recover the smaller inverse factorials. Lucas’s theorem multiplies binomial coefficients of corresponding base-prime digits. A digit with a larger lower argument makes that product zero.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/prime_binomial.hpp"

int main() {
    const cp::PrimeBinomial binomial(7, 30);
    std::cout << binomial.choose(5, 2) << ' ' << binomial.choose(8, 1) << '\n';
    std::cout << binomial.choose(8, 2) << '\n';
}
```

```text
3 1
0
```

## Contest edge cases

- Primality is an input requirement.
- Memory depends on the table limit. For a large modulus, precompute only through the largest planned `n` when it is smaller than the prime.
- Use [exact binomial coefficients](binomial.md) when the result must be returned as an integer. See [Binomial Coefficient (Prime Mod)](../../verification.md#binomial-coefficient-prime-mod).
