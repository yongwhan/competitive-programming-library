# Subset XOR basis

[Header source](../../../include/mathematics/xor_basis.hpp) · [All reference guides](../../headers.md)

Find maximum, distinct, or smallest subset xors of indexed unsigned words.

## API

Insert unsigned 32-bit values into `cp::XorBasis`. The insertion returns whether the rank increased. Call `maximum_xor()` for the largest attainable result, `distinct_count()` for the number of distinct results, or `smallest_subset_xors(limit)` for up to that many values in sorted order. The last operation preserves multiplicity from different indexed subsets.

## Correctness sketch

The largest set bit of each stored basis vector identifies its pivot. Eliminate existing pivots to decide if a new word increases the rank. Greedily setting the largest available bit gives the maximum. Each distinct xor has the same number of indexed preimages, which doubles for every dependent insertion. To enumerate in order, remove lower pivot bits from higher vectors. Then the largest differing coefficient determines the order of two encoded integers.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/xor_basis.hpp"

int main() {
    cp::XorBasis basis;
    basis.insert(3);
    basis.insert(5);
    basis.insert(6);
    std::cout << basis.maximum_xor() << ' ' << basis.distinct_count() << '\n';
    for (auto value : basis.smallest_subset_xors(5)) std::cout << value << '\n';
}
```

```text
6 4
0
0
3
3
5
```

## Contest edge cases

The empty subset contributes one zero. Duplicate values and zeroes affect multiplicities even when they leave the rank unchanged. Counts fit in 64 bits for a 32-bit basis, and multiplicities are capped at the requested output size during enumeration. For B bits and k requested results, insertion and maximum queries take O(B) time, and sorted enumeration takes O(B² + kB) time and O(B+k) space. [CSES K Subset Xors](https://cses.fi/problemset/task/3192/)
