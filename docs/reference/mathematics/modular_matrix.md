# Modular square matrices

[Header source](../../../include/mathematics/modular_matrix.hpp) · [All reference guides](../../headers.md)

Use when one transition matrix applies repeatedly, including walk counts with a prescribed length.

## API

- `cp::ModularMatrix<Mod>(size)` constructs a zero-filled square matrix. `Mod` is a positive compile-time 32-bit modulus.
- `matrix(i,j)` accesses entries. Store reduced residues in `[0, Mod)`. `a * b` requires equal matrix dimensions.
- `matrix.pow(exponent)` accepts an unsigned 64-bit exponent. `identity(size)` returns the identity, also the result for exponent zero.
- Multiplication takes `O(n³)` time. Power takes `O(n³ log(exponent+1) + n²)` time, and both use `O(n²)` space.

## Correctness sketch

Matrix multiplication sums over all choices of the intermediate state. Powers compose repeated transitions and use binary exponentiation, starting with the identity. Products use unsigned 64-bit arithmetic, with the accumulation batch size determined by the modulus so intermediate sums fit before reduction.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/modular_matrix.hpp"

int main() {
    cp::ModularMatrix<1'000'000'007> step(2);
    step(0, 0) = step(0, 1) = step(1, 0) = 1;
    std::cout << step.pow(5)(0, 1) << '\n';
}
```

```text
5
```

## Contest edge cases

- Matrix order matters. With a row-to-column adjacency matrix, entry `(u,v)` of the kth power counts exactly k-edge walks from u to v.
- Use the sum of edge multiplicities for parallel edges. Composite moduli are supported because multiplication and exponentiation use no inverses.
- See [Pow of Matrix](../../verification.md#pow-of-matrix) and [Graph Paths I](../../verification.md#cses-graph-paths-i).

The [Matrix Product](../../verification.md#matrix-product) adapter partitions rectangular inputs into tiles, pads each tile with zeros, and adds the square tile products into the corresponding output region.
