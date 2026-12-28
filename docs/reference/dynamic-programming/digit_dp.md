# Decimal digit dynamic programs

[Header source](../../../include/dynamic-programming/digit_dp.hpp) · [All reference guides](../../headers.md)

Optimize repeated digit subtraction and count integers with distinct adjacent digits.

## API

`minimum_digit_subtractions(n)` returns the minimum steps needed to reach zero by repeatedly subtracting a nonzero digit of the current unsigned integer. `count_adjacent_distinct_digits(bound)` counts all unsigned integers in [0, bound] without an equal adjacent pair.

## Correctness sketch

Subtraction leads to a smaller number, so a forward scan over integers has every smaller solution available. For counting, track whether the current prefix still matches the bound and the most recent digit. A separate state for unstarted numbers keeps leading zeroes out of the adjacency test.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/digit_dp.hpp"

int main() {
    std::cout << cp::minimum_digit_subtractions(27) << ' ' << cp::count_adjacent_distinct_digits(12) << '\n';
}
```

```text
5 12
```

## Contest edge cases

Zero needs no steps and counts as one valid integer. For an inclusive interval, subtract the prefix count ending just before the interval and handle a zero lower bound directly. Subtraction takes O(n log(n+1)) digit work and O(n) space. The prefix counter takes O(10² log(bound+2)) time and O(10) space in base ten. [CSES task](https://cses.fi/problemset/task/2220/)
