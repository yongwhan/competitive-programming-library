# Integer point predicates

[Header source](../../../include/geometry/integer_point.hpp) · [All reference guides](../../headers.md)

Use two-dimensional integer coordinates with exact comparisons, orientation, and squared distance.

## API

`cp::Point{x,y}` orders coordinates lexicographically. `cp::orientation(a,b,c)` returns the signed cross product of the edges from `a`. `cp::squared_distance(a,b)` returns the squared Euclidean distance.

## Correctness sketch

The determinant gives twice the signed area of a triangle. The sign distinguishes left turns, right turns, and collinearity.

## Runnable example

```cpp
#include <iostream>
#include "geometry/integer_point.hpp"

int main() {
    std::cout << cp::orientation({0,0},{2,0},{1,3}) << '\n';
}
```

```text
6
```

## Contest edge cases

Coordinates must lie in `[-1e9,1e9]` so the signed 64-bit operations stay in range.

Sort by a half-plane test followed by orientation to order vectors by polar angle using integer arithmetic. Treat the origin as angle zero. See the [Library Checker adapter](../../../examples/library-checker/sort_points_by_argument.cpp).
