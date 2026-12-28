# Bit counts and mask transforms

[Header source](../../../include/numerical-algorithms/mask_transforms.hpp) · [All reference guides](../../headers.md)

Count set bits over a prefix, aggregate mask-indexed frequencies, and recover exact pair or subset counts.

## API

`prefix_set_bit_count(n)` returns the number of set bits over the integers from zero through n. `subset_zeta_sum(values)` and `superset_zeta_sum(values)` accumulate sums by subset and superset, respectively. `subset_zeta_xor(values)` uses xor for the subset aggregate. Missing larger masks are treated as zero. `exact_and_subset_counts<Mod>(frequency)` returns the number of nonempty indexed subsets with each exact AND. `xor_autocorrelation_counts(frequency)` returns exact ordered pair counts grouped by xor difference, for a nonnegative power-of-two histogram.

## Correctness sketch

In a binary prefix, a bit alternates between equal-length blocks of zeroes and ones. Add the complete one-blocks and the final partial block. Mask transforms combine an index with its bit partner along one dimension at a time. A subset has AND containing mask x exactly when every chosen element contains x, so count its nonempty choices and apply superset Möbius inversion. The XOR transform turns pair counts into products of frequency coefficients. Square each transformed coefficient, transform again, and divide by the domain size.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/mask_transforms.hpp"

int main() {
    std::cout << cp::prefix_set_bit_count(7) << ' '
              << cp::exact_and_subset_counts<97>({1, 1})[0] << ' '
              << cp::xor_autocorrelation_counts({2, 1, 1, 0})[1] << '\n';
}
```

```text
12 2 4
```

## Contest edge cases

Prefix bit counting takes O(log(n+1)) time. For m mask slots, mask transforms take O(m log(m+1)) time. AND counting also uses O(n) time and space to tabulate choices among n indexed elements, with total frequency fitting unsigned 32-bit arithmetic. XOR pair counting requires the domain size times squared total frequency to fit signed 64-bit arithmetic. The prefix total and sum transforms must fit their result types. [CSES SOS Bit Problem](https://cses.fi/problemset/task/1654/)
