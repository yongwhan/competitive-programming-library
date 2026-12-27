# Linear recurrences

[Header source](../../../include/numerical-algorithms/linear_recurrence.hpp) · [All reference guides](../../headers.md)

Find a shortest recurrence consistent with a prefix, or evaluate a known recurrence at a distant index. Both routines use normalized residues modulo 998244353.

## API

- `cp::find_linear_recurrence(terms)` returns coefficients in reverse chronological order. A vector `c` of length `d` means `a[i] = c[0]*a[i-1] + ... + c[d-1]*a[i-d]` for `i >= d`. This is a model for the supplied prefix. If the data is known to come from a recurrence of order at most `d`, at least `2*d` terms are sufficient to extend it correctly.
- `cp::linear_recurrence_term(initial, c, k)` returns the zero-based term `k` for a known recurrence and its initial values. The two vectors must have equal length. The empty recurrence represents the zero sequence. Require `2*d+1 <= 2^23` for the convolution sizes.

## Correctness sketch

Berlekamp–Massey maintains the least order consistent with the processed prefix. When the next term disagrees, it subtracts a shifted, scaled copy of an earlier discrepancy polynomial to cancel the error. The order grows exactly when the current degree cannot absorb that correction.

For Bostan–Mori, use `Q(x) = 1 - c[0]x - ... - c[d-1]x^d`. The generating function is `P(x)/Q(x)`, where `P` is the product of the initial prefix and `Q` truncated to degree below `d`. Multiply numerator and denominator by `Q(-x)`. The denominator then has only even coefficients. Keep the numerator coefficients of the parity of `k`, compress both polynomials by a factor of two, and halve `k`. Each step preserves the target coefficient.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "numerical-algorithms/linear_recurrence.hpp"

int main() {
    const auto c = cp::find_linear_recurrence({0, 1, 1, 2, 3, 5, 8, 13});
    std::cout << c.size() << '\n';
    std::cout << cp::linear_recurrence_term({0, 1}, c, 10) << '\n';
}
```

```text
2
55
```

## Contest edge cases

- Inference returns the empty vector for empty or all-zero input. Keep trailing zeros in a nonempty inferred coefficient vector because they still contribute to the order.
- For a prefix of length `N), inference uses `O(N²)` time and `O(N)` space. Evaluating index `k >= d > 0` uses `O(d log(d+1) log(k+1))` time and `O(d)` space.
- [Inference judge adapter](../../../examples/library-checker/find_linear_recurrence.cpp) · [Evaluation judge adapter](../../../examples/library-checker/kth_term_of_linearly_recurrent_sequence.cpp)
