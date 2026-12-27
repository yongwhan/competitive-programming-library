# Hamiltonian path counts with fixed endpoints

[Header source](../../../include/dynamic-programming/hamiltonian_paths.hpp) · [All reference guides](../../headers.md)

Count directed paths that visit every vertex exactly once in a small graph.

## API

- `cp::count_hamiltonian_paths(vertices, edges, start, finish, modulus)` accepts directed pairs of zero-based vertex indices and any positive 32-bit modulus.
- Parallel edges are separate choices. For one vertex the empty path counts once. Equal start and finish give zero for larger graphs.
- With `k = vertices - 2` intermediate vertices, space is `O(2^k k + E + V)` and time is `O(2^k(k+E) + V)`. Budget for the exponential table and ensure its size fits `size_t`.

## Correctness sketch

A state records the visited intermediate vertices and the last such vertex. Remove the last vertex from the mask and sum the predecessor states along incoming edges. The start and finish are fixed, so neither needs a bit. Connect to the finish only after every intermediate vertex has been visited.

## Runnable example

```cpp
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "dynamic-programming/hamiltonian_paths.hpp"

int main() {
    const std::vector<std::pair<std::size_t, std::size_t>> edges{
        {0, 1}, {0, 2}, {1, 2}, {2, 1}, {1, 3}, {2, 3}};
    std::cout << cp::count_hamiltonian_paths(4, edges, 0, 3, 1'000'000'007) << '\n';
}
```

```text
2
```

## Contest edge cases

- Ignore self-loops and edges into the start or out of the finish.
- A two-vertex instance counts direct edges. Use explicit directions for undirected input.
- See [Hamiltonian Flights](../../verification.md#cses-hamiltonian-flights).
