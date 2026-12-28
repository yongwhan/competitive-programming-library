# Surjective sequences and graph component distributions

[Header source](../../../include/mathematics/combinatorial_distributions.hpp) · [All reference guides](../../headers.md)

Count words using every symbol and labeled graphs with a prescribed component count.

## API

- `surjective_sequence_count<Mod>(length, alphabet)` counts sequences using every symbol.
- `tournament_component_distribution<Mod>(n)` counts tournaments by the number of strongly connected components.
- `functional_component_distribution<Mod>(n)` counts functions from n labeled vertices to themselves by the number of weak components.

The distributions are indexed by the component count, including zero. Use a prime modulus greater than the relevant factorial bound.

## Correctness sketch

For surjections, apply inclusion-exclusion to the missing symbols. A tournament’s strongly connected components have a unique topological order, so the first component gives a recurrence for both strong counts and the entire distribution. A functional graph is a permutation on its cycle vertices with rooted trees attached to them. Choose the cyclic set, count permutations by cycles with unsigned Stirling numbers, and use the rooted forest formula for the remaining vertices.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/combinatorial_distributions.hpp"

int main() {
    std::cout << cp::surjective_sequence_count<1'000'000'007>(6, 4) << '\n';
    const auto counts = cp::functional_component_distribution<1'000'000'007>(3);
    std::cout << counts[1] << ' ' << counts[2] << ' ' << counts[3] << '\n';
}
```

```text
1560
17 9 1
```

## Contest edge cases

Loops are allowed in functional graphs. Surjective sequences use O(k log(n+1)) time for alphabet size k and positive length n. The tournament distribution uses O(n³) time and O(n²) space. The functional graph distribution uses O(n²) time and O(n) space.
