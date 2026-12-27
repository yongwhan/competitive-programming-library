# Rectangle union area and perimeter

[Header source](../../../include/geometry/rectangle_union.hpp) · [All reference guides](../../headers.md)

Use for the area and boundary length of a set of axis-aligned rectangles.

## API

- `cp::rectangle_union(rectangles)` returns `cp::RectangleUnion{area, perimeter}` for a vector of `cp::AxisAlignedRectangle{left, bottom, right, top}`.
- Bounds must be ordered, with coordinates in `[-10^9, 10^9]`. Both results are signed 64-bit integers. The perimeter must fit.
- Time is `O(n log(n+1))` and space is `O(n)`.

## Correctness sketch

Between adjacent event x coordinates, the covered y-intervals stay fixed. The segment tree stores covered length and the number of connected runs, merging runs that touch across child boundaries. Multiplying length by the slab width gives its area. Twice the run count times the width gives the horizontal boundary. At one x, process starts before ends. The length added by starts and removed by ends measures the symmetric difference across the event, so shared edges do not count.

## Runnable example

```cpp
#include <iostream>

#include "geometry/rectangle_union.hpp"

int main() {
    const auto result = cp::rectangle_union({{0, 0, 2, 2}, {2, 1, 4, 3}});
    std::cout << result.area << ' ' << result.perimeter << '\n';
}
```

```text
8 14
```

## Contest edge cases

- Zero-width and zero-height rectangles are ignored. Duplicates do not add area or perimeter.
- Boundaries around holes count toward the perimeter. Touching at a point does not cancel a positive-length edge.
- See [Area of Union of Rectangles](../../verification.md#area-of-union-of-rectangles) and [CSES Area of Rectangles](../../verification.md#cses-area-of-rectangles).
