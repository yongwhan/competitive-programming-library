# Digit budgets and counting with products, averages, and sums

[Header source](../../../include/mathematics/additional_counting.hpp) · [All reference guides](../../headers.md)

Count constrained selections and reconstruct lists from pair sums.

## API

- `multiplication_table_median(n)` takes a positive odd side length.
- `adjacent_lcm_array_count<Mod>(length, lcm)` counts positive arrays of length at least two with the same LCM on each adjacent pair. The LCM must be at most 10^9.
- `square_product_subset_count<Mod>(values)` counts indexed subsets of small positive integers, including the empty subset.
- `subsets_with_average<Mod>(values, target)` counts nonempty indexed subsets that have the given integer average.
- `decimal_digit_frequencies(n)` counts each digit used from 1 to n. `last_number_with_digit_budget(budget)` finds the last writable number. Both accept bounds up to 10^18.
- `reconstruct_pair_sums(n, sums, maximum_value)` reconstructs a positive list, if any exists within the maximum value.

## Correctness sketch

Binary search the multiplication table by counting entries at or below a candidate. Prime exponents make adjacent LCM constraints independent. For each prime, two states track whether the current exponent reaches the required maximum. A product is a square exactly when each prime exponent is even, so binary rank gives the dimension of the valid subset space. For subset averages, count equal sums of positive and negative deviations and multiply by the choices of zero deviations. Digit frequencies count complete and partial decimal cycles. For pair sums, try each possible sum of the second and third smallest values, then recover the remaining list greedily and erase its predicted sums.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/additional_counting.hpp"

int main() {
    std::cout << cp::multiplication_table_median(3) << '\n';
    std::cout << cp::last_number_with_digit_budget(5) << '\n';
}
```

```text
3
12
```

## Contest edge cases

Multiplication median uses O(n log(n+1)) time. The LCM routine trial divides with a bounded prime sieve, then uses a logarithmic recurrence per prime. Subset-average DP benefits from small absolute deviations. Decimal counts omit leading zeros. Pair-sum recovery tracks repeated sums with their multiplicities.
