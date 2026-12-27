# Polygon centroid

[Header source](../../../include/geometry/polygon_centroid.hpp) · [All reference guides](../../headers.md)

Compute the area centroid of a uniform simple polygon, including concave polygons.

## API

- Call `cp::polygon_centroid(vertices)` with a `std::vector<cp::CirclePoint>` in cyclic boundary order. Either winding works. A repeated closing vertex is allowed.
- The `std::optional<cp::CirclePoint>` result is empty for fewer than three vertices or a computed signed area of zero. Coordinates, intermediate products, and sums must fit in `long double`.
- Time is `O(n)` and extra space is `O(1)`.

## Correctness sketch

Use the first vertex as the origin and form a triangle from it and each consecutive pair of remaining vertices. Each triangle contributes its centroid weighted by its signed area. Exterior pieces of a concave fan cancel. Both the numerator and denominator change sign when the winding reverses, leaving the same centroid.

## Runnable example

```cpp
#include <iostream>

#include "geometry/polygon_centroid.hpp"

int main() {
    const auto c = cp::polygon_centroid({{0,0}, {6,0}, {0,3}});
    std::cout << c->x << ' ' << c->y << '\n';
}
```

```text
2 1
```

## Contest edge cases

- The area centroid can lie outside a concave polygon. Translation to the first vertex reduces cancellation with large offsets, but almost-zero area can still be ill-conditioned.
- The [Hag's Khashba adapter](../../../examples/judges/codeforces_polygon_balance.cpp) uses the area centroid to update the resting orientation of the pinned polygon. The [problem](https://codeforces.com/problemset/problem/975/E) uses a uniform-density lamina.
- CI compares the exact booklet implementation against two statement samples, three archived judge cases, and 55 generated cases from [Google DeepMind CodeContests](https://huggingface.co/datasets/deepmind/code_contests/tree/802411c3010cb00d1b05bad57ca77365a3c699d6). The [vendored inputs and outputs](../../../tests/fixtures/codeforces_polygon_balance.codecontests.json) preserve the original numeric data and are available under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
