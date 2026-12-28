# Sliding histogram rectangle areas

[Header source](../../../include/sorting-searching/sliding_histogram_area.hpp) · [All reference guides](../../headers.md)

Find the largest rectangle under consecutive unit-width bars in every fixed-width window.

## API

`cp::sliding_histogram_areas(heights, width)` takes nonnegative signed 64-bit heights and `1 <= width <= heights.size()`. The output contains one maximum area per window, in start order.

## Correctness sketch

A monotone stack finds maximal spans for the distinct controlling heights. An optimal rectangle reaches the height of some bar inside it, so intersecting that bar's maximal span with the window gives an equally good or larger valid rectangle. As the window start moves, the overlap of a span and the window is a rising line, a plateau, then a falling line. Insert those three pieces into a segment Li Chao envelope, negating their values for the minimum-query API.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/sliding_histogram_area.hpp"

int main() {
    for (const auto value : cp::sliding_histogram_areas({4, 1, 5, 3, 3, 2, 4, 1}, 3)) {
        std::cout << value << '\n';
    }
}
```

```text
5
6
9
6
6
4
```

## Contest edge cases

Equal adjacent heights share a span, and zero-height bars are allowed. The product of the tallest height and the total number of bars must fit in signed 64 bits. For n bars and w output windows, runtime is O(n log²(w+1)) and extra space is O(n+w). [CSES Sliding Window Advertisement](https://cses.fi/problemset/task/3227/)
