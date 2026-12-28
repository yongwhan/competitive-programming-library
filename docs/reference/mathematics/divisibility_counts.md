# Counting with divisibility

[Header source](../../../include/mathematics/divisibility_counts.hpp) · [All reference guides](../../headers.md)

Count shared divisors, coverage by distinct primes, or the sum of divisors over a prefix.

## API

`greatest_shared_divisor(frequency)` scans a frequency table for the greatest divisor shared by two positive values. It returns zero when fewer than two positive values are present. `count_prime_multiples(bound, primes)` counts positive integers up to a nonnegative bound that are divisible by at least one of the distinct primes. `summatory_divisors_mod(n, mod)` sums all positive divisors of the integers from 1 through `n` modulo `mod`.

## Correctness sketch

Scan multiples for each divisor from greatest to least. For prime coverage, count numbers by their first dividing prime and recurse on numbers divisible by a later prime. For the divisor sum, use the contribution `d * floor(n/d)` and group consecutive divisors with the same quotient.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/divisibility_counts.hpp"

int main() {
    std::cout << cp::greatest_shared_divisor({0, 0, 1, 0, 1}) << ' ' << cp::count_prime_multiples(10, {2, 3}) << ' ' << cp::summatory_divisors_mod(5, 100) << '\n';
}
```

```text
2 7 21
```

## Contest edge cases

The frequency table uses indices from 1 to its largest value. Repeated values count separately. The sum accepts `0 <= n <= 10^18` and `0 < mod <= 3 * 10^9`. The worst-case time for the three operations is O(L log L), O(k log k + 2^k), and O(sqrt(n)), respectively. [CSES task](https://cses.fi/problemset/task/1082/)
