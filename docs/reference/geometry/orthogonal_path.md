# First repeat on an orthogonal path

[Header source](../../../include/geometry/orthogonal_path.hpp) · [All reference guides](../../headers.md)

Find how far an integer walk moves before visiting a point twice.

## API

- `cp::orthogonal_path_before_repeat(vertices)` takes the visited segment endpoints in travel order. Adjacent vertices must differ on exactly one axis.
- The result includes the distance traveled to the first repeated point. If the walk never repeats a point, it returns the full length.
- Coordinate differences and total path length must fit in signed 64 bits.

## Correctness sketch

Represent each traversed segment by the integer points it newly steps onto, excluding its start and including its end. Record the initial point separately. Collinear intervals are swept in coordinate order. For perpendicular intersections, two sweeps find the earliest command that crosses a lower-numbered command. Once that command is known, scan the earlier segments to locate its nearest intersection in travel order.

## Runnable example

```cpp
#include <iostream>
#include "geometry/orthogonal_path.hpp"

int main() {
    std::cout << cp::orthogonal_path_before_repeat(
        {{0, 0}, {6, 0}, {6, 4}, {3, 4}, {3, -2}}) << '\n';
}
```

```text
17
```

## Contest edge cases

- Empty and singleton inputs travel zero distance.
- No repeat is recorded for a command's shared endpoint with the preceding command until the walk enters that point again.
- The sweeps take `O(n log n)` time and `O(n)` storage. Running time depends on commands and is independent of individual move lengths.
