# Bouncing balls, knight moves, and the mex grid

[Header source](../../../include/mathematics/lattice_motion.hpp) · [All reference guides](../../headers.md)

Compute diagonal reflection states, infinite-board knight distances, and individual mex grid cells.

## API

- `reflected_ball_position(rows, cols, steps)` returns a zero-based position and the number of boundary hits. A corner counts once.
- `reflected_ball_cycle(rows, cols)` returns the time to the first return and the number of distinct cells visited.
- `infinite_knight_distance(x, y)` takes absolute coordinate displacements.
- `mex_grid_value(row, col)` takes zero-based coordinates.

## Correctness sketch

Fold an advancing coordinate over a period of twice its extent. Boundary times are multiples of either extent. For distinct cells, the two unfolded residues must agree up to sign modulo twice the gcd. Knight move counts satisfy the displacement bounds and square-color parity, with two small exceptional displacements. The mex grid recurrence gives row XOR column by induction on the highest differing bit.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/lattice_motion.hpp"

int main() {
    const auto cycle = cp::reflected_ball_cycle(3, 4);
    std::cout << cycle.steps << ' ' << cycle.visited << '\n';
}
```

```text
12 6
```

## Contest edge cases

Grid dimensions must be at least two for reflection. Periods, products, and arithmetic intermediates must fit 64 bits. Each reflection query takes a gcd and constant work. Knight and mex queries take constant time.
