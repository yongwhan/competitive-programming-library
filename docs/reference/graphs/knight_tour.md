# Knight's tour on an eight-by-eight board

[Header source](../../../include/graphs/knight_tour.hpp) · [All reference guides](../../headers.md)

Number every square in the order a knight visits it.

## API

- `cp::knight_tour(row, column)` takes zero-based coordinates and returns an optional eight-by-eight board of step numbers from 1 to 64.
- A coordinate outside the board returns an empty optional. The search also returns an empty optional if it exhausts all continuations from the start.
- The board is fixed at 64 squares. Search uses at most 64 recursive frames. Backtracking has an exponential worst-case bound on generalized boards.

## Correctness sketch

The search marks the current square and considers every legal move to an unvisited square. Backtracking removes that mark when no continuation succeeds. Reaching step 64 therefore visits every square exactly once using valid moves. Trying moves with the fewest unvisited neighbors first only changes search order.

## Runnable example

```cpp
#include <iostream>
#include "graphs/knight_tour.hpp"

int main() {
    const auto tour = cp::knight_tour(0, 1);
    std::cout << (*tour)[0][1] << '\n';
}
```

```text
1
```

## Contest edge cases

- The CSES problem reads column before row, with one-based coordinates. The adapter converts both.
- A tour can end on any square. Returning to the start is unnecessary.
- Multiple outputs are valid. Check that every step appears once and each consecutive pair forms a legal knight move.
