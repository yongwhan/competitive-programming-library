# Exact subset GCD and binary substring distributions

[Header source](../../../include/numerical-algorithms/subset_and_substring_distributions.hpp) · [All reference guides](../../headers.md)

Count subsets by greatest common divisor and binary substrings by their number of ones.

## API

- `subset_gcd_distribution<Mod>(values)` takes positive values and counts all nonempty subsets by GCD, with index zero unused.
- `binary_substring_ones_distribution(text)` counts nonempty substrings for every possible number of ones, including zero.

## Correctness sketch

Count divisible elements for each divisor, then subtract counts of larger exact GCDs in descending order. For positive substring counts, differences of prefix-one totals correspond to ordered endpoints. Convolve prefix frequencies with their reversal to count the differences. For zero, remove the diagonal and divide by two.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/subset_and_substring_distributions.hpp"

int main() {
    for (auto value : cp::binary_substring_ones_distribution("101")) std::cout << value << '\n';
}
```

```text
1
4
1
0
```

## Contest edge cases

Exact GCD counting takes O(n + V log(V+1)) time and O(n+V) space for maximum input V. Substring counting uses an exact convolution on the number of ones plus one and a linear input scan. The convolution length and coefficient bounds apply.
