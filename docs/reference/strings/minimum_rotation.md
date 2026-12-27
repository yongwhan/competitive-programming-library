# Minimum cyclic rotation

[Header source](../../../include/strings/minimum_rotation.hpp) · [All reference guides](../../headers.md)

Find the earliest start of the lexicographically smallest rotation in linear time and constant auxiliary space.

## API

- `cp::minimum_rotation(text)` returns a zero-based start in a `std::string_view`.
- Byte comparison is unsigned. The empty string returns zero.

## Correctness sketch

Compare two candidate starts until a mismatch. If one rotation has the larger byte after k equal bytes, shift both starts by any amount from zero to k. The same mismatch proves that each of those starts on the losing side cannot be minimal. Advance the loser by k+1 and keep candidates distinct. Each mismatch pays for the preceding equal comparisons. If the two surviving rotations are equal for the full length, prefer the earlier start.

## Runnable example

```cpp
#include <iostream>
#include <string_view>

#include "strings/minimum_rotation.hpp"

int main() {
    const std::string_view text = "cdabcdab";
    const auto i = cp::minimum_rotation(text);
    std::cout << i << ' ' << text.substr(i) << text.substr(0, i) << '\n';
}
```

```text
2 abcdabcd
```

## Contest edge cases

- Periodic inputs can have multiple equivalent rotations. Always use the earliest offset for a stable answer.
- Byte order works for embedded zeros. Unicode collation needs a different representation.
- Use a suffix or substring index for queries that need more than a single best rotation.
