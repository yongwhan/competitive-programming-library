# Find two-, three-, and four-value sum witnesses

[Header source](../../../include/sorting-searching/sum_witnesses.hpp) · [All reference guides](../../headers.md)

Recover distinct input positions whose selected values add up to a target.

## API

`two_sum_indices(values, target)`, `three_sum_indices(values, target)`, and `four_sum_indices(values, target)` return optional arrays of original zero-based indices. Different positions can hold equal values.

## Correctness sketch

Sorted two-pointer search discards an endpoint when the sum is too large or too small. For three positions, fix the earliest position in sorted order and search its suffix. For four positions, sort pair sums and order equal sums by smallest second index. The complementary pair must end before the third chosen index. If the first pair with the needed sum fails this ordering, all pairs with that sum fail.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/sum_witnesses.hpp"

int main() {
    std::cout << cp::four_sum_indices({1, -1, 2, -2, 10}, 0).has_value() << '\n';
}
```

```text
1
```

## Contest edge cases

All intermediate sums and differences must fit in signed 64 bits. Missing witnesses return an empty optional. Two-sum takes O(n log(n+1)) time, three-sum O(n²), and four-sum O(n² log(n+1)). The two-pointer methods store O(n) indices, while four-sum stores O(n²) pairs. [CSES task](https://cses.fi/problemset/task/1642/)
