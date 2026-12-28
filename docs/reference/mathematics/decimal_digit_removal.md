# Minimum decimal digit subtractions

[Header source](../../../include/mathematics/decimal_digit_removal.hpp) · [All reference guides](../../headers.md)

Reach zero by repeatedly subtracting a nonzero decimal digit of the current integer.

## API

`minimum_digit_subtractions(n)` accepts a nonnegative integer up to 10^18 and returns the minimum number of moves.

## Correctness sketch

The small-state recurrence is nondecreasing, so subtracting the largest current digit minimizes the remaining cost. The recurrence is monotone because the largest digit can increase by at most one between consecutive integers. Group the greedy steps by decimal borrows. A block depends on its number of trailing nines, the largest prefix digit, and its last digit. Cache the steps and resulting last digit.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/decimal_digit_removal.hpp"

int main() {
    std::cout << cp::minimum_digit_subtractions(27) << '\n';
}
```

```text
5
```

## Contest edge cases

The return value can exceed 32 bits. The block cache has a constant number of states per decimal position and each state examines at most ten lower blocks.
