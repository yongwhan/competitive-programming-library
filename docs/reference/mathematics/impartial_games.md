# Impartial heap games

[Header source](../../../include/mathematics/impartial_games.hpp) · [All reference guides](../../headers.md)

Evaluate normal-play Nim, stair moves, subset decrements, subtraction moves, and unequal splits.

## API

`nim_value(piles, limit)` evaluates taking up to a positive limit from one pile. `stair_game_value(stairs)` moves stones from index i to i−1. Their zero values mean the next player loses. `subset_decrement_wins(piles)` tests a game that removes exactly one coin from each of any chosen nonempty subset. `subtraction_winners(maximum, moves)` tabulates winning heaps for positive moves. `unequal_split_grundy(maximum)` evaluates every heap through the bound when splits must have unequal positive parts.

## Correctness sketch

Bounded Nim uses residues modulo limit plus one. Stair moves reduce to Nim on odd zero-based stairs. In the subset game, clearing every odd pile’s parity moves to all even piles, and every move from an all-even position creates odds. The two tables enumerate legal moves. The split table applies mex to the xor of the two new heap values.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/impartial_games.hpp"

int main() {
    const auto wins = cp::subtraction_winners(6, {1, 3});
    std::cout << wins[5] << ' ' << wins[6] << '\n';
}
```

```text
1 0
```

## Contest edge cases

Terminal positions lose. The first three functions run in linear time. The subtraction table costs O(Lk + k log k) and the split table O(L²). Both use O(L) table space for heaps through L. The CSES Grundy’s Game adapter uses computed losing-position evidence over the contest range. [Computed sequence](https://oeis.org/A036685), [Grundy values](https://oeis.org/A002188) [CSES task](https://cses.fi/problemset/task/2207/)
