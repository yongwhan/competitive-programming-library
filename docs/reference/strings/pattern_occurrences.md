# Find occurrences of a pattern

[Header source](../../../include/strings/pattern_occurrences.hpp) · [All reference guides](../../headers.md)

Find every match of a pattern using the Knuth–Morris–Pratt algorithm.

## API

- Call `cp::pattern_occurrences(text, pattern)` with two string views.
- It returns match start offsets in increasing order, including overlapping matches.
- The empty pattern matches every boundary from zero through the text length.

## Correctness sketch

The failure table records the longest proper border of each pattern prefix. When the next byte fails to extend the current match, the table points to the next possible shorter border. Each successful extension or failure step changes the tracked length, yielding linear time.

## Runnable example

```cpp
#include <iostream>
#include "strings/pattern_occurrences.hpp"

int main() {
    const auto offsets = cp::pattern_occurrences("ababa", "aba");
    for (auto offset : offsets) {
        std::cout << offset << '\n';
    }
}
```

```text
0
2
```

## Contest edge cases

- A pattern longer than the text has no matches.
- Embedded zero bytes are treated like any other byte.
- Auxiliary storage is proportional to the pattern length. The returned offsets occupy space proportional to the number of matches.
