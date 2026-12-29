# Packed binary Gaussian elimination

[Header source](../../../include/mathematics/binary_elimination.hpp) · [All reference guides](../../headers.md)

Find rank, solve linear systems, invert matrices, and multiply matrices over the two-element field. A row operation XORs 64 coefficients at a time.

## API

- Construct a zero matrix with `cp::BinaryMatrix(rows, cols)`. Set an in-range bit to one with `set(i, j)` and read it with `test(i, j)`.
- `a.reduce(limit)` changes the matrix in place and returns the pivot columns in order. It picks pivots in the first `limit` columns and applies the same row operations to trailing columns. Use `limit <= a.cols()`.
- `cp::binary_rank(a)` returns the rank. `cp::solve_binary_system(a)` expects the final column to be the right-hand side. It returns an empty optional if inconsistent. In a successful result, row zero is one solution and the remaining rows form a basis for the kernel. The rank and system routines accept a matrix by value.
- `cp::binary_inverse(a)` takes a square binary matrix and returns its inverse, or an empty optional if singular.

- \`cp::binary_product(a, b)\` returns the packed product over F2. The inner dimensions must agree. For an \`R × M\` and an \`M × C\` input, it uses \`O(ceil(M/8) (R + 256) ceil(C/64))\` word operations and up to \`256 ceil(C/64)\` scratch words.

## Correctness sketch

A nonzero binary pivot is already one. Swapping its row into place and XORing it into rows with a one in that column clears the column without changing the system. The reduced rows expose pivot variables in terms of the free variables. Assigning zero to every free variable gives one solution, and turning on one free variable at a time gives the kernel basis for the homogeneous equations. To invert, row operations that turn the left side of `[A | I]` into `I` turn the right side into the inverse.

Multiplication precomputes subset XORs of eight rows of the right matrix at a time. A block of eight bits of a left row selects the corresponding subtotal. XOR all blocks to obtain the product row.

For independent input bases \`X\` and \`Y\`, reduce a matrix with rows \`[x | x]\` for \`x\` in \`X\` and \`[y | 0]\` for \`y\` in \`Y\`, pivoting only on the left. The zero-left rows encode equal combinations of both bases. Their right sides form a basis of the intersection.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/binary_elimination.hpp"

int main() {
    cp::BinaryMatrix a(2, 3);
    a.set(0, 0);
    a.set(0, 1);
    a.set(0, 2);
    a.set(1, 1);
    const auto answer = cp::solve_binary_system(a);
    std::cout << answer->test(0, 0) << answer->test(0, 1) << '\n';
}
```

```text
10
```

## Contest edge cases

- For `R` rows and `C` stored columns, reduction uses `O(RC + R min(R,C) ceil(C/64))` operations and stores `R ceil(C/64)` words. With `d` free variables the system routine also writes a packed basis and checks up to `C(d+1)` bits. Inversion uses `O(n² + n³/64)` operations.
- Packed storage handles dimensions that fall on either side of word boundaries. The row count times the packed row stride must fit in `std::size_t`. Empty matrices have rank zero. A system with no equations has every variable free. An empty square matrix has an empty inverse.
- [System adapter](../../../examples/library-checker/system_of_linear_equations_mod_2.cpp) · [Rank adapter](../../../examples/library-checker/matrix_rank_mod_2.cpp) · [Inverse adapter](../../../examples/library-checker/inverse_matrix_mod_2.cpp)

The determinant of a square binary matrix over F2 is one exactly when its rank equals its dimension. See the [binary determinant adapter](../../../examples/library-checker/matrix_det_mod_2.cpp).

Practice with [Matrix Product Mod 2](../../verification.md#matrix-product-mod-2) and [Intersection of F2 Vector Spaces](../../verification.md#intersection-of-f2-vector-spaces).
