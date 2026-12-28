# Exact decimal rounding of count ratios

[Header source](../../../include/mathematics/exact_decimal_ratio.hpp) · [All reference guides](../../headers.md)

Format counting probabilities and expectations to six decimal places using integer arithmetic.

## API

`DecimalCount<Limbs>` stores a nonnegative integer in `Limbs` base-billion digits. It supports addition, nonnegative subtraction, multiplication by a scalar up to `UINT64_MAX / 10^9`, and floor division by a positive 32-bit scalar. `ratio_decimal_six(numerator, denominator, bound)` returns a string representing the ratio rounded to six places, with halfway cases rounded to even.

## Correctness sketch

Binary search isolates the lower millionth by comparing integer multiples of the denominator with the scaled numerator. Doubling the scaled numerator gives an exact comparison with the midpoint. At equality the parity of the lower millionth decides which value to keep.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/exact_decimal_ratio.hpp"

int main() {
    using Count = cp::DecimalCount<2>;
    std::cout << cp::ratio_decimal_six(Count(1), Count(128), 1) << '\n';
}
```

```text
0.007812
```

## Contest edge cases

Require a positive denominator and a whole-number upper bound at most 9000. Reserve capacity for both the input counts and intermediate products up to twice the numerator times one million and the denominator times `2 * bound * 1000000 + 1`. Every scalar or arithmetic operation takes O(Limbs). Formatting uses O(Limbs log(bound * 1000000 + 1)) time. [CSES task](https://cses.fi/problemset/task/1728/)
