# Packed binary matrix operations

[Header source](../../../include/mathematics/binary_matrix_operations.hpp) · [All reference guides](../../headers.md)

Multiply packed matrices and intersect subspaces given by independent binary bases.

## API

- `cp::binary_product(a, b)` returns the product over F2. The inner dimensions must agree. It accepts rectangular matrices and returns the appropriate zero matrix when the inner dimension is zero.
- `cp::binary_basis_intersection(x, y)` takes two independent bases of subspaces of F2^32, encoded as vectors of unsigned 32-bit integers. It returns an independent basis for their intersection.

## Correctness sketch

Multiplication precomputes subset XORs of eight rows of the right matrix at a time. A block of eight bits of a left row selects the subtotal contributed by those rows.

To intersect the bases, start with packed rows `[x | x]` and `[y | 0]`. Reduce on the left half only. A zero-left row encodes equal XOR combinations of the two bases. Those combinations map to the right halves, and independence of the inputs makes the map injective. Every common vector arises from one such combination.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/binary_matrix_operations.hpp"

int main() {
    const auto common = cp::binary_basis_intersection({1, 2}, {2, 4});
    std::cout << common.front() << '\n';
}
```

```text
2
```

## Contest edge cases

- For `R × M` and `M × C` inputs, multiplication takes `O(ceil(M/8) (R + 256) ceil(C/64))` word operations with up to `256 ceil(C/64)` scratch words.
- An empty basis spans the zero space. Reduce dependent input generators to a basis before calling the intersection routine.
- Practice with [Matrix Product Mod 2](../../verification.md#matrix-product-mod-2) and [Intersection of F2 Vector Spaces](../../verification.md#intersection-of-f2-vector-spaces).
