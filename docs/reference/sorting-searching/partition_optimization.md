# Isotonic adjustment, assignment, pairing, and stick costs

[Header source](../../../include/sorting-searching/partition_optimization.hpp) · [All reference guides](../../headers.md)

Optimize monotone arrays, circular transfers, hiring, one-dimensional pairs, and stick partitions.

## API

- `isotonic_l1_cost(values)` minimizes the total absolute change to a nondecreasing array.
- `circular_redistribution_cost(have, want)` takes two equally sized vectors of equal total.
- `best_disjoint_role_assignment(skills, programmers, artists)` fills both role quotas from pairs of skills.
- `minimum_pairing_costs(values)` returns the least total absolute difference for each positive feasible pair count.
- `minimum_stick_division_cost(lengths)` minimizes the sum of lengths paid by successive divisions.
- `stick_partition_differences(lengths, cuts)` minimizes the range of integer piece lengths for every cut count from 1 through cuts.

## Correctness sketch

Maintain the slope changes of the isotonic objective in a max heap. On a ring the prefix balances differ from edge flows by one common offset, minimized by a median. Sorting by relative skill permits a boundary between the two roles. Adjacent gaps suffice for pair matching, and choosing a minimum gap contracts its neighbors into an alternating replacement edge. Reversing stick divisions into merges gives the two-shortest-first rule. For the spread problem, walk the decreasing upper bounds where the minimum required cuts changes. Combine each upper bound with the piece-count capacity for a lower bound, then query the best qualifying spread.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/partition_optimization.hpp"

int main() {
    for (auto cost : cp::stick_partition_differences({7, 3, 2}, 3)) std::cout << cost << '\n';
}
```

```text
2
1
2
```

## Contest edge cases

Computations use O(n log(n+1)) time or better, except stick spread, which uses O((n+cuts) log(n+cuts+1)) time. The cut count must be feasible and original lengths must be positive. Skill differences, sums, and accumulated costs must fit signed 64 bits.
