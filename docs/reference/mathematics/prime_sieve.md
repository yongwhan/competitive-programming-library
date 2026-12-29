# Bounded prime and divisor queries

[Header source](../../../include/mathematics/prime_sieve.hpp) · [All reference guides](../../headers.md)

Precompute smallest prime factors when you have many queries below one affordable bound.

## API

- `cp::PrimeSieve(limit)` builds through `limit` inclusive in `O(limit)` time and space. The bound must leave room for `limit + 1` elements.
- `primes()` returns the ordered list. `is_prime(n)` and `smallest_prime_factor(n)` take constant time. Request a factor only for `n >= 2`.
- `divisor_count(n)` requires positive `n` and takes `O(log(n+1))` time. All queried values must lie within the precomputed range.

## Correctness sketch

The sieve writes each composite `i * p` only when `p` is at most the smallest prime factor of `i`. Its smallest prime factor is therefore `p`, and this decomposition is unique. If the prime exponents of a value are `e_i`, each divisor chooses one exponent from zero through `e_i`, so the answer is the product of `e_i + 1`.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/prime_sieve.hpp"

int main() {
    const cp::PrimeSieve sieve(100);
    std::cout << sieve.smallest_prime_factor(49) << ' ' << sieve.divisor_count(72) << '\n';
    std::cout << sieve.is_prime(97) << '\n';
}
```

```text
7 12
1
```

## Contest edge cases

- One has one divisor. Zero is outside the divisor-count domain.
- For sparse queries with targets too large for the table, use methods that do not allocate by the maximum target.
- See [Counting Divisors](../../verification.md#cses-counting-divisors).

The [Enumerate Primes](../../verification.md#enumerate-primes) adapter precomputes primes up to the square root of the limit. It uses those primes to mark odd composites in bounded blocks and samples the resulting prime indices.
