# Letter subgrid counts

[Header source](../../../include/dynamic-programming/letter_subgrid_counts.hpp) · [All reference guides](../../headers.md)

Count filled, border-only, or alphabet-covering squares and rectangles.

## API

- `monochromatic_filled_squares(grid)` and `monochromatic_filled_rectangles(grid)` count subgrids whose entire contents are one letter.
- `monochromatic_border_squares(grid)` and `monochromatic_border_rectangles(grid)` count subgrids whose perimeter is one letter.
- `all_letter_subgrid_squares(grid, letters)` and `all_letter_subgrid_rectangles(grid, letters)` count subgrids containing every letter in the alphabet, which must consist of the first `letters` uppercase letters.

Pass a rectangular grid of uppercase letters. The monochromatic routines return 26 exact counts in alphabet order. The all-letter routines return one exact count.

## Correctness sketch

For filled squares, propagate the largest matching square ending at each cell. For filled rectangles, find the sum of suffix minima of equal-letter vertical runs with a monotone stack. For alphabet coverage, the largest square missing any one letter ends immediately before the first valid square size. For rectangles, fix the top and bottom rows, accumulate column letter masks, and slide an OR window.

For square borders, sweep the top-left and bottom-right corners along diagonals. A top-left corner stays eligible as long as its two forward runs reach the current diagonal position, and the two backward runs at that position give the earliest usable corner. A packed active set with a Fenwick tree counts eligible corners. For rectangular borders, fix the top and bottom rows and extend equal-letter horizontal runs, counting each pair of columns with full vertical runs.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/letter_subgrid_counts.hpp"

int main() {
    const std::vector<std::string> grid{"AAA", "ABA", "AAA"};
    std::cout << cp::monochromatic_filled_squares(grid)[0] << ' '
              << cp::monochromatic_border_squares(grid)[0] << '\n';
    std::cout << cp::all_letter_subgrid_rectangles(grid, 2) << '\n';
}
```

```text
8 9
15
```

## Contest edge cases

A single row or column belongs entirely to the perimeter. The filled routines use O(RC) time and O(C) space. All-letter squares take O(KRC) time and O(KC) working space, rounded to fixed alphabet lane sizes. Border squares take O(RC log(min(R,C)+1)) time and O(RC) space. The two row-pair methods use O(R²C) time.
