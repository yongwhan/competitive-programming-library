# Packed Hamming and corner counts

[Header source](../../../include/numerical-algorithms/packed_counts.hpp) · [All reference guides](../../headers.md)

Count set bits, minimize pairwise Hamming distance, or detect and count rectangles from matching corners.

## API

`population_count_32(word)` and `population_count_64(word)` count set bits using fixed-width integer arithmetic. `minimum_packed_hamming_distance(words)` compares at least two 32-bit binary words. `count_one_corner_rectangles(grid)` accepts a rectangular binary grid. `same_letter_corner_rectangles(grid)` accepts a rectangular uppercase grid and returns a flag for each of A through Z.

## Correctness sketch

Hamming distance is the population count of xor. For each pair of rows, two common one-bits specify one rectangle. In the uppercase test, a repeated same-letter column pair on another row is exactly a valid rectangle. A letter whose row-pair occurrences exceed the total number of column pairs must repeat by the pigeonhole principle.

## Runnable example

```cpp
#include <iostream>

#include "numerical-algorithms/packed_counts.hpp"

int main() {
    std::cout << cp::minimum_packed_hamming_distance({3, 7, 12}) << ' ' << cp::count_one_corner_rectangles({"111", "111", "011"}) << '\n';
}
```

```text
1 5
```

## Contest edge cases

Every rectangle uses different rows and columns. Duplicate words yield distance zero. Hamming search costs O(n²) time after sorting, one-corner counting O(RC + R² ceil(C/64)) time, and uppercase detection O(26(R+C²) + RC) time and O(C²) auxiliary words for R rows and C columns. [CSES task](https://cses.fi/problemset/task/3360/)
