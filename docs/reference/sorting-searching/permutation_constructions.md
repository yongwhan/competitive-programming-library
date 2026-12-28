# Constrained permutation constructions

[Header source](../../../include/sorting-searching/permutation_constructions.hpp) · [All reference guides](../../headers.md)

Build permutations of 1 through n with prescribed inversions, monotone subsequence lengths, forbidden positions, or prime sums.

## API

- `permutation_with_inversions(n, k)` builds a permutation with exactly k inversions. The target must be between zero and n(n−1)/2.
- `permutation_with_monotone_length(n, k)` builds a permutation whose longest increasing or decreasing subsequence has length k, or returns an empty optional. Require 1 ≤ k ≤ n.
- `permutation_avoiding_two(a, b)` builds a permutation that agrees with neither input at any position, or returns an empty optional. The inputs must be nonempty permutations of the same size and must differ at every position.
- `prime_sum_permutation(n)` returns b with i + b[i−1] prime for each i in 1 through n. It requires a sieve up to 2n.

## Correctness sketch

Placing the largest free value first spends one inversion per remaining value. Once the target is smaller than that, place the value of rank k+1 followed by the other free values in ascending order. For the monotone target, fill ascending blocks of at most k values and reverse each block. A decreasing subsequence fits inside one block and an increasing one uses at most one element per block. The Erdős–Szekeres theorem gives the impossibility bound n > k².

For forbidden positions, begin with the identity and swap each conflicting value into a position that accepts it and provides a legal replacement. The two predicates rule out at most four indices together. Try all permutations for sizes below five. For prime sums, take a prime in (end, 2end], reflect the suffix [prime−end, end] around that sum, and continue with the remaining prefix. Bertrand’s postulate supplies a prime at each step.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/permutation_constructions.hpp"

int main() {
    const auto permutation = cp::permutation_with_inversions(4, 2);
    for (int value : permutation) std::cout << value << '\n';
}
```

```text
3
1
2
4
```

## Contest edge cases

Use a 64-bit inversion target. The first three routines take O(n) time and O(n) output space. The prime construction takes O(n) time and space, including the sieve. Its suffix endpoints shrink strictly, so a cursor through the prime list moves only backward.
