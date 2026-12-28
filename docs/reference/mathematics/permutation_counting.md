# Counting permutations with local constraints

[Header source](../../../include/mathematics/permutation_counting.hpp) · [All reference guides](../../headers.md)

Count permutation inversions, descents, score comparisons, and orderings with forbidden neighbors.

## API

- `permutations_with_inversions<Mod>(n, k)` counts permutations with k inversions.
- `eulerian_distribution<Mod>(n)` returns the counts by number of descents, starting at zero.
- `ComparisonGameCounts<Mod>(limit).count(n, wins, losses)` counts ordered pairs of plays with the given scores.
- `permutations_without_consecutive_neighbors<Mod>(n)` excludes adjacent values whose difference is one.
- `reorders_without_equal_neighbors<Mod>(text)` counts distinct orderings of a lowercase string with no equal neighbors.

The factorial-based routines require a prime modulus greater than the precomputation bound.

## Correctness sketch

Inserting the next largest element contributes any inversion count from zero to its current length minus one, and a sliding sum applies that transition. The Eulerian recurrence tracks how an insertion changes descents. For card comparisons, choose the moved labels and use inclusion-exclusion on fixed points in the Eulerian table. Multiplying by n! restores the order of play.

Forbidding consecutive values uses inclusion-exclusion over the n−1 value bonds. Each run of selected bonds becomes a reversible block. For repeated letters, choose temporary bonds among consecutive copies of each letter in their occurrence order. Weight each resulting block count by its inverse factorial, multiply the letter polynomials, and multiply the coefficient for a total block count by its factorial.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/permutation_counting.hpp"

int main() {
    std::cout << cp::permutations_with_inversions<1'000'000'007>(4, 3) << '\n';
    std::cout << cp::reorders_without_equal_neighbors<1'000'000'007>("aabc") << '\n';
}
```

```text
6
6
```

## Contest edge cases

Inversion DP uses O(n·min(k, n(n−1)/2−k)) time for positive attainable k and O(k+1) space. The other recurrences take O(n²) time. Card comparisons use O(limit²) table space and O(n) time per query. The remaining routines use O(n) working space.
