# Decomposition into four squares

[Header source](../../../include/mathematics/four_squares.hpp) · [All reference guides](../../headers.md)

Construct four nonnegative integers whose squares add to a given number.

## API

Construct a `FourSquares` table and call `decompose(n)` for each integer from 0 to 10,000,000. The return value is an array of four roots.

## Correctness sketch

Remove factors of four, then choose a square below the reduced target so the remaining value avoids the forbidden forms in Legendre’s three-square theorem. This leaves at most 25,300 to decompose. A single scan over the next root and a lookup in the two-square table yield the other roots. Scale the four roots together to undo factors of four.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/four_squares.hpp"

int main() {
    const cp::FourSquares squares;
    int sum = 0;
    for (auto x : squares.decompose(7)) sum += x * x;
    std::cout << sum << '\n';
}
```

```text
7
```

## Contest edge cases

The zero target yields four zeros. Many answers can be valid. The table takes O(B) time and space for B = 25,300, and each query scans O(sqrt(B)) roots after removing factors of four. [CSES task](https://cses.fi/problemset/task/3355/)
