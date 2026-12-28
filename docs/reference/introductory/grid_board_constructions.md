# Distinct-sum grids and L-tromino tilings

[Header source](../../../include/introductory/grid_board_constructions.hpp) · [All reference guides](../../headers.md)

Construct a square grid with distinct line sums or tile a rectangle with labeled L-trominos.

## API

- `grid_with_distinct_line_sums(n)` returns an n by n grid in which each value from 1 through n occurs n times and the n row sums and n column sums are all different.
- `fill_l_trominos(rows, cols)` returns uppercase rows. Two edge-adjacent cells have the same letter exactly when they belong to the same L-tromino.

Pass positive dimensions. An empty optional represents impossibility.

## Correctness sketch

For line sums, start with every row constant. Let S = n(n+1)/2. Each opposite diagonal swap outside the center gives two columns sums S±d, with d running from the core size plus one to n−1 in steps of two. The affected rows take the distinct sums S±d(n−2)/2 farther from S. Rearranging the central four or five constant-row blocks preserves multiplicities. The three fixed patterns give the following line-sum deviations from S.

| Size | Central rows | Central columns |
| --- | --- | --- |
| n divisible by 4 | −3n/2+2, −n/2+6, n/2−4, 3n/2−4 | 3, −1, 1, −3 |
| n congruent to 2 modulo 4 | −3n/2+2, −n/2−1, n/2+1, 3n/2−2 | −2, 2, 1, −1 |
| n odd | −2n+13, −n−1, −3, n−4, 2n−5 | 2, 0, 4, −4, −2 |

The affected outer rows lie beyond the central deviations. The central columns use smaller absolute deviations than the outer columns. Each central row either has a different parity from the outer column deviations or lies outside their range.

For tiling, a 2×3 block and its transpose each take two L-trominos. An even-by-odd rectangle whose even side is divisible by six can first use a strip of width three. When both sides are odd and each is at least five, orient the odd multiple of three vertically and use a 9×5 core. The right and bottom rectangles then use the even-side cases. Finally, color each tile against its already colored neighbors. Each L-tromino has at most eight exposed edges.

## Runnable example

```cpp
#include <iostream>

#include "introductory/grid_board_constructions.hpp"

int main() {
    const auto tile = cp::fill_l_trominos(2, 3);
    for (const auto& row : *tile) std::cout << row << '\n';
    std::cout << cp::grid_with_distinct_line_sums(3).has_value() << '\n';
}
```

```text
AAB
ABB
0
```

## Contest edge cases

For n=1 or 2 there are too few possible sums. At n=3, six distinct sums in [3,9] must include both 3 and 9 because their total is 36. These extreme lines must be parallel, leaving three equal perpendicular sums. Tromino tiling requires area divisible by three. A side of length one cannot fit an L. With three rows and odd width, each tile must cover a middle cell. The number of tiles equals the width, so each must use exactly one middle cell and contribute two cells to an outer row of odd length. Both constructions take time and space linear in the output area.
