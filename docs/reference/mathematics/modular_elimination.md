# Gaussian elimination and determinants

[Header source](../../../include/mathematics/modular_elimination.hpp) · [All reference guides](../../headers.md)

Solve systems, find rank, and invert square matrices over a prime field. Compute determinants modulo any positive 32-bit modulus, including composite moduli.

## API

- Store rectangular matrices as `cp::ResidueMatrix`, a vector of rows of `std::uint32_t`. All entries must be normalized to `[0, modulus)`.
- `cp::modular_rank<Prime>(a)` returns the matrix rank over the field with prime modulus `Prime`. Zero-row and zero-column matrices have rank zero.
- `cp::solve_modular_system<Prime>(a, variables)` takes an augmented matrix. Each row must contain `variables` coefficients followed by the right-hand side. The result is empty if the system is inconsistent. Otherwise it contains a particular solution and a basis for the homogeneous system in `kernel`. With no equations, `variables` still specifies the dimension.
- `cp::modular_inverse<Prime>(a)` returns the inverse of a square matrix, or an empty optional if singular. The empty square matrix has an empty inverse.
- `cp::modular_determinant(a, mod)` uses a square input and any positive modulus. It returns `1 % mod` for an empty matrix. All four routines default to 998244353, and each accepts its matrix by value so temporary matrices can be moved in.

## Correctness sketch

Field elimination swaps a nonzero pivot into place, scales it to one, and clears its column. These invertible operations preserve the solution set of the augmented matrix. A zero coefficient row with a nonzero right-hand side makes the system inconsistent. Otherwise setting all free variables to zero produces one solution. Setting each free variable to one individually, with a zero right-hand side, gives independent nullspace vectors. To invert, carry an identity matrix through the same row operations. When the coefficient side becomes the identity, the augmented side equals the inverse.

For the determinant, replace a pivot row by its difference with an integer multiple of a lower row and then swap them. The leading entries follow the Euclidean algorithm, so each step reduces the lower entry until it vanishes. Row subtraction preserves the determinant and each swap negates it. The triangular diagonal product with that sign gives the result, including when a pivot has no inverse modulo the chosen modulus.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/modular_elimination.hpp"

int main() {
    const auto answer = cp::solve_modular_system({{1, 0, 1, 4}, {0, 1, 2, 5}}, 3);
    std::cout << answer->particular[0] << ' ' << answer->particular[1] << ' '
              << answer->kernel.size() << '\n';
    std::cout << cp::modular_determinant({{6, 2}, {4, 3}}, 12) << '\n';
}
```

```text
4 5 1
10
```

## Contest edge cases

- For `R` rows and `C` columns, rank and reduction use `O(RC min(R,C))` field operations plus one prime-field inverse per pivot. For a system with `d` free variables, budget an additional `O(Cd + C)` time and storage to construct and return a particular solution and the basis.
- Inversion takes `O(n³)` field operations and `O(n²)` working space.
- The determinant costs `O(n³ log(mod+1))` time and `O(n²)` storage for the working matrix. It uses unsigned 64-bit products so the full 32-bit modulus range fits.
- Elimination requires exact residues in a prime field. For composite moduli use the determinant routine when only the determinant is needed.
- [System of equations adapter](../../../examples/library-checker/system_of_linear_equations.cpp) · [Rank adapter](../../../examples/library-checker/matrix_rank.cpp) · [Determinant adapter](../../../examples/library-checker/matrix_det_arbitrary_mod.cpp)

A Laplacian cofactor counts spanning trees. For trees directed away from a chosen root, put incoming edges on the destination row and omit the root row and column. Parallel edges contribute individually. See the [directed adapter](../../../examples/library-checker/counting_spanning_tree_directed.cpp) and [undirected adapter](../../../examples/library-checker/counting_spanning_tree_undirected.cpp).

For a balanced directed graph, count in-arborescences rooted at the source of edge zero, ignoring isolated vertices. The BEST theorem multiplies this cofactor by the product of \`(outdegree - 1)!\` over active vertices. See the [Library Checker adapter](../../../examples/library-checker/counting_eulerian_circuits.cpp).
