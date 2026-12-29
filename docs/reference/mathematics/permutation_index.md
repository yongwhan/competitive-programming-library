# Permutation ranks and elimination

[Header source](../../../include/mathematics/permutation_index.hpp) · [All reference guides](../../headers.md)

Index small permutations, query step-two Josephus eliminations, and count derangements.

## API

`permutation_rank(permutation)` and `permutation_from_rank(n, rank)` use one-based lexicographic ranks on permutations of 1 through n, where 0 <= n <= 20. `josephus_step_two(n, k)` returns the one-based label of the kth person removed when skipping one person before each removal. `derangement_count_mod(n, mod)` counts permutations without fixed points modulo a positive modulus at most 1,000,000,007.

## Correctness sketch

Each factorial block fixes one more element in the permutation; remove a candidate as soon as its block is chosen. For Josephus, the first pass removes even labels and wraps to label one if n is odd, after which the survivors map back to their original labels. For derangements, selecting the partner for the first element leads to `D(n) = (n − 1) * (D(n − 1) + D(n − 2))`.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/permutation_index.hpp"

int main() {
    std::cout << cp::permutation_rank({2, 1, 3}) << ' ' << cp::josephus_step_two(5, 3) << ' ' << cp::derangement_count_mod(4, 100) << '\n';
}
```

```text
3 1 9
```

## Contest edge cases

Both indexing functions take O(n²), including the empty permutation at rank one. Elimination takes O(log n) time and stack space. Derangements take O(n) time and O(1) extra space; the empty case counts one permutation. [CSES task](https://cses.fi/problemset/task/3397/)

`for_each_derangement_count_mod(n, mod, emit)` calls `emit(size, residue)` for each size from zero to `n`, using constant extra space. [Montmort Number](../../verification.md#montmort-number-mod) prints the positive-size entries.
