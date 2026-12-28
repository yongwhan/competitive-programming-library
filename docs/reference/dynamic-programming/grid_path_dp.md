# Right and down grid paths

[Header source](../../../include/dynamic-programming/grid_path_dp.hpp) · [All reference guides](../../headers.md)

Count monotone paths past obstacles or find a lexicographically minimum path string.

## API

`monotone_grid_path_count<Mod>(grid, blocked)` counts top-left to bottom-right paths in a rectangular grid modulo a positive constant. `lexicographic_grid_path(grid)` returns the least byte string among right/down paths visiting every position in order, including both endpoints. Its grid has no obstacles.

## Correctness sketch

A counting state combines paths from above and left, clearing the state at obstacles. The lexicographic walk keeps all cells on the current diagonal sharing the smallest prefix, then takes only the successors with the smallest next character. Ordered row indices make it possible to discard duplicate successors directly.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/grid_path_dp.hpp"

int main() {
    std::cout << cp::monotone_grid_path_count<97>({"..", ".."}, '*') << ' ' << cp::lexicographic_grid_path({"AB", "AA"}) << '\n';
}
```

```text
2 AAA
```

## Contest edge cases

A blocked starting or ending cell yields zero paths. An empty grid yields zero paths and an empty string. Both functions take O(RC) time. Counting uses O(C) extra space and lexicographic selection uses O(min(R,C)) extra space plus the result. [CSES task](https://cses.fi/problemset/task/3359/)
