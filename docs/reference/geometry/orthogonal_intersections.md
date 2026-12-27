# Orthogonal segment intersections

[Header source](../../../include/geometry/orthogonal_intersections.hpp) · [All reference guides](../../headers.md)

Count all intersecting horizontal-vertical pairs in a batch.

## API

- `cp::count_orthogonal_intersections(horizontal, vertical)` counts pairs of `cp::HorizontalSegment{left, right, y}` and `cp::VerticalSegment{x, bottom, top}` with ordered endpoints.
- Endpoints are closed. Duplicate segments contribute separate pairs. The answer must fit in signed 64-bit storage.
- Time is `O((H+V) log(H+V+1))` and space is `O(H+V)`.

## Correctness sketch

At each vertical segment, keep one count in a Fenwick tree for every horizontal segment spanning that x. Process horizontal starts before queries and horizontal ends after queries at the same x. A range sum between the lower and upper compressed y bounds counts exactly the intersecting horizontal segments.

## Runnable example

```cpp
#include <iostream>

#include "geometry/orthogonal_intersections.hpp"

int main() {
    const auto count = cp::count_orthogonal_intersections(
        {{0, 5, 2}, {0, 5, 4}}, {{5, 0, 4}, {9, 0, 4}});
    std::cout << count << '\n';
}
```

```text
2
```

## Contest edge cases

- A zero-length input represents a point in the given orientation. Parallel intersections are outside this API.
- Use an inclusive upper y bound. Converting it to `y + 1` can overflow at a coordinate limit.
- See [CSES Intersection Points](../../verification.md#cses-orthogonal-intersections).
