# Adjacent swap, letter pair, and water puzzles

[Header source](../../../include/graphs/state_puzzles.hpp) · [All reference guides](../../headers.md)

Solve small board state searches and construct legal letter or water moves.

## API

- `adjacent_board_swap_distance(board)` takes a row-major 3×3 permutation of 1 through 9.
- `sort_letter_pairs(state)` takes equally many A and B letters and two adjacent empty positions marked with dots. It returns the successive boards or an empty optional.
- `can_measure_in_first(a, b, target)` checks feasibility. `minimum_water_movement(a, b, target)` returns legal moves minimizing the amount of water moved into, out of, or between the containers.

## Correctness sketch

Bidirectional BFS finds the shortest adjacent swap path. For the letter game, search the small boards exactly. On larger boards, use the empty pair at the end as temporary storage to replace the first misplaced B with a later A, then handle the two end patterns separately. For water, the target is possible exactly when it is no larger than A and divisible by the capacities’ gcd. Every noninitial reachable state has a full or empty container, so Dijkstra only needs boundary states.

## Runnable example

```cpp
#include <iostream>

#include "graphs/state_puzzles.hpp"

int main() {
    const auto plan = cp::minimum_water_movement(5, 3, 4);
    std::cout << plan->cost << '\n';
}
```

```text
19
```

## Contest edge cases

The board search has at most 9! states. Letter sorting uses at most a linear number of moves, with quadratic time and output storage for full board states. Water reconstruction takes O((a+b) log(a+b+1)) time and O(a+b) space. A target of zero needs no moves.
