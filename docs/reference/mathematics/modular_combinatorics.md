# Surjective sequences modulo a prime

[Header source](../../../include/mathematics/modular_combinatorics.hpp) · [All reference guides](../../headers.md)

Count sequences using every symbol in a labeled alphabet.

## API

`surjective_sequence_count<Mod>(length, alphabet)` accepts a prime modulus greater than the alphabet size and returns the number of sequences of the given length whose symbols all occur at least once.

## Correctness sketch

For each subset of allowed symbols of size i, there are i^length unrestricted sequences. Group by i and apply inclusion-exclusion with binomial coefficients from the factorial table. Shared modular helpers also let the related counting implementations reuse that table for signed sums and products.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/modular_combinatorics.hpp"

int main() {
    std::cout << cp::surjective_sequence_count<1'000'000'007>(6, 4) << '\n';
}
```

```text
1560
```

## Contest edge cases

An alphabet larger than the length gives zero. The empty sequence uses the empty alphabet in one way. The time is O(k log(n+1)) for positive length n and alphabet size k. The factorial table uses O(k) storage.
