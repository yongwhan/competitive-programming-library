# Triangle incircle

[Header source](../../../include/geometry/triangle_incircle.hpp) · [All reference guides](../../headers.md)

Find the circle tangent to all three sides inside a triangle.

## API

- Call `cp::triangle_incircle(a, b, c)` with three `cp::CirclePoint` values. It returns a `std::optional<cp::Circle>` with the incenter and inradius as `long double` values.
- Either vertex orientation works. A computed zero area returns `std::nullopt`, including repeated vertices.
- Time and extra space are both `O(1)`.

## Correctness sketch

The incenter's barycentric weights are proportional to the lengths of the opposite sides. Each subtriangle with an original side as its base has height equal to the inradius. Adding their areas gives the original area as half the product of the perimeter and the inradius.

## Runnable example

```cpp
#include <iostream>

#include "geometry/triangle_incircle.hpp"

int main() {
    const auto c = cp::triangle_incircle({0,0}, {4,0}, {0,3});
    std::cout << c->center.x << ' ' << c->center.y << ' ' << c->radius << '\n';
}
```

```text
1 1 1
```

## Contest edge cases

- Use finite coordinates whose differences and products fit in `long double`. When a problem requires exact collinearity detection, use an exact orientation predicate on compatible integer inputs.
- CI checks the [judge adapter](../../../examples/judges/aoj_triangle_incircle.cpp) against all 32 published cases for [AOJ CGL_7_B](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_B).
