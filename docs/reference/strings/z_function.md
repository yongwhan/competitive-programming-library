# Z-function

[Header source](../../../include/strings/z_function.hpp) · [All reference guides](../../headers.md)

For every suffix offset, find its common-prefix length with the original string.

## API

`cp::z_function(text)` returns one length per byte offset, with a zero first entry. Time and storage are linear.

## Correctness sketch

Keep the rightmost interval known to be equal to a prefix. An offset inside that interval inherits the part of its answer that stays within the interval. Explicit comparisons continue from the inherited length and extend the interval as needed.

## Runnable example

```cpp
#include <iostream>

#include "strings/z_function.hpp"

int main() {
    const auto z = cp::z_function("aabaa");
    for (auto length : z) std::cout << length;
    std::cout << '\n';
}
```

```text
01021
```

## Contest edge cases

An empty string returns an empty vector. Matching is byte-exact. If a judge uses the full string length at offset zero, adjust the first entry after computing the array.
