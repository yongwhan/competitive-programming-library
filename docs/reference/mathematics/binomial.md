# Exact binomial coefficient

[Header source](../../../include/mathematics/binomial.hpp) · [All reference guides](../../headers.md)

Use for small or sparse choices when the exact result is expected to fit in unsigned 64 bits.

## API

- `cp::binomial(n, k)` takes unsigned 64-bit arguments and returns `std::optional<std::uint64_t>`.
- An engaged zero means `k > n`. A disengaged result means the exact coefficient exceeds the 64-bit limit.

## Correctness sketch

Replace `k` by `min(k, n - k)`. At iteration `i`, multiply the preceding coefficient by `(n - k + i) / i`. Cancel the numerator and denominator by their GCD. The remaining denominator is coprime to the remaining numerator and divides the preceding coefficient, so division is exact. Checking before multiplication detects overflow without performing it.

## Runnable example

The number of five-card hands fits, while the middle coefficient of row 68 overflows the result type.

```cpp
#include <iostream>

#include "mathematics/binomial.hpp"

int main() {
    std::cout << *cp::binomial(52, 5) << '\n';
    std::cout << cp::binomial(68, 34).has_value() << '\n';
    std::cout << *cp::binomial(3, 5) << '\n';
}
```

```text
2598960
0
0
```

## Contest edge cases

- `C(n, 0)` and `C(n, n)` are 1, including `C(0, 0)`.
- Distinguish overflow from a mathematically zero coefficient. Do not dereference an empty result.
- To compute a residue for a coefficient that overflows, use a modular binomial algorithm suited to the modulus.
