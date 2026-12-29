# Counting with divisibility

[Header source](../../../include/mathematics/divisibility_counts.hpp) · [All reference guides](../../headers.md)

Count shared divisors, coverage by distinct primes, and divisor sums, or convolve sequences by GCD or LCM.

## API

`greatest_shared_divisor(frequency)` scans a frequency table for the greatest divisor shared by two positive values. It returns zero when fewer than two positive values are present. `count_prime_multiples(bound, primes)` counts positive integers up to a nonnegative bound that are divisible by at least one of the distinct primes. `summatory_divisors_mod(n, mod)` sums all positive divisors of the integers from 1 through `n` modulo `mod`.

\`divisibility_convolution<Mod>(a, b, operation)\` expects equal-length unsigned 32-bit vectors indexed from zero. For every positive index \`k\`, it returns the sum of \`a[i] * b[j]\` over pairs whose GCD or LCM is \`k\`, modulo \`Mod\` (default 998244353). Select \`DivisibilityConvolution::Gcd\` or \`DivisibilityConvolution::Lcm\`. Index zero is ignored and returns zero. Empty vectors yield an empty result. The last index must fit in \`uint32_t\`. Time is \`O(n log log n)\` and auxiliary space is \`O(n)\` for largest index \`n\`.

## Correctness sketch

Scan multiples for each divisor from greatest to least. For prime coverage, count numbers by their first dividing prime and recurse on numbers divisible by a later prime. For the divisor sum, use the contribution `d * floor(n/d)` and group consecutive divisors with the same quotient.

For GCD convolution, sum each array over the multiples of every index. Two indices are multiples of \`k\` exactly when their GCD is a multiple of \`k\`. For LCM convolution, sum over divisors, using that two indices divide \`k\` exactly when their LCM divides \`k\`. After pointwise multiplication, undo the sums using the inverse prime transforms. Each prime pass walks the chains of indices that differ by one factor of that prime.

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

Practice with [GCD Convolution](../../verification.md#gcd-convolution) and [LCM Convolution](../../verification.md#lcm-convolution).

`for_each_floor_quotient_range(n, emit)` calls `emit(left, right, quotient)` for consecutive inclusive positive divisor ranges with equal floor division. It produces a decreasing list of quotients in `O(sqrt(n))` time and uses constant extra space. See [Enumerate Quotients](../../verification.md#enumerate-quotients).

The [Sum of Totient Function](../../verification.md#sum-of-totient-function) adapter uses \`sum(phi(d), d divides i) = i\`. Group the repeated floor quotients in the resulting recurrence and memoize bounds above the sieve cutoff.
