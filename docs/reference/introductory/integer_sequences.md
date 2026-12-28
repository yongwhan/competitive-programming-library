# Integer sequences and digit positions

[Header source](../../../include/introductory/integer_sequences.hpp) · [All reference guides](../../headers.md)

Visit a Collatz trajectory, recover a missing value, count increments or factorial zeroes, and query integer constructions.

## API

`for_each_collatz_value(n, visit)` emits the positive trajectory through 1. `missing_positive_integer(n, values)` finds the sole missing label in 1 through n. `minimum_nondecreasing_increments(values)` minimizes unit increments to make the sequence nondecreasing. `number_spiral_value(row, col)` uses one-based coordinates. `factorial_trailing_zeroes(n)` counts trailing zeroes of n factorial. `can_empty_coin_piles(a, b)` checks moves that remove (1,2) or (2,1). `concatenated_positive_digit(index)` returns the character at a one-based position in the concatenation of positive integers.

## Correctness sketch

Xor cancels every label that appears in both sequences. Every array entry must meet the prefix maximum. The spiral advances one square layer at a time, with opposite directions on odd and even sides. Factorial zeroes count powers of five because factors of two are more plentiful. For coin piles, the two move counts solve a pair of linear equations and must be nonnegative integers. Digit lookup skips blocks of equal-width numbers, then indexes inside the selected number.

## Runnable example

```cpp
#include <iostream>

#include "introductory/integer_sequences.hpp"

int main() {
    std::cout << cp::number_spiral_value(2, 3) << ' ' << cp::factorial_trailing_zeroes(100) << ' ' << cp::concatenated_positive_digit(190) << '\n';
}
```

```text
8 24 1
```

## Contest edge cases

Use a Collatz input whose trajectory reaches 1 and stays within unsigned 64-bit arithmetic. Spiral side squared must fit in unsigned 64 bits, and all increments and their total must fit in signed 64 bits. The first three operations take linear time in their trajectory or input. The factorial and digit routines take logarithmic time in their numeric inputs. Spiral and coin pile queries take constant time. [CSES task](https://cses.fi/problemset/task/2431/)
