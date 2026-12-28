# Ranked subset sums and disjoint equal sums

[Header source](../../../include/sorting-searching/subset_sum_enumeration.hpp) · [All reference guides](../../headers.md)

Enumerate the smallest signed subset sums or construct two disjoint subsets of equal weight.

## API

- `smallest_subset_sums(values, k)` includes the empty subset and preserves indexed multiplicity.
- `smallest_fixed_subset_sums(values, cardinality, k)` restricts the enumeration to a given subset size.
- `equal_sum_disjoint_subset_masks(values)` returns two disjoint nonempty masks. Values must be positive, there can be at most 40, and the sum must be at most 2^n−2.

## Correctness sketch

Start unrestricted enumeration by selecting the negative values. Each change has nonnegative cost, and each subset has one parent obtained by undoing the rightmost change. For fixed cardinality, the parent moves the leftmost selected index after a gap one slot left. Both parent rules give at most two children, which a heap visits in cost order. For equal sums, split the input in half and sort both sets of partial sums. Pair counting identifies a subinterval with more subsets than integer sums. At a single repeated sum, remove the intersection of the two masks.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/subset_sum_enumeration.hpp"

int main() {
    const auto sums = cp::smallest_fixed_subset_sums({-3, -3, 1}, 2, 3);
    for (auto sum : sums) std::cout << sum << '\n';
}
```

```text
-6
-2
-2
```

## Contest edge cases

Ranked enumeration takes O(n log(n+1) + k log(k+1)) time and O(n+k) space. Equal sums uses O(2^ceil(n/2) log(sum+1)) time and O(2^ceil(n/2)) space. Signed intermediate sums and the negation of each negative value must fit signed 64 bits.
