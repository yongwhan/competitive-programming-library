# Prefix function, KMP, and Z-function

[Header source](../../../include/strings/pattern_matching.hpp) · [All reference guides](../../headers.md)

Use for exact byte-string matching, border lengths, and prefix matches at every offset.

## API

- `cp::prefix_function(text)` returns the longest proper prefix of `text[0..i]` that is also its suffix, for each ending index `i`.
- `cp::kmp_matches(text, pattern)` returns zero-based start positions, including overlapping matches.
- `cp::z_function(text)` returns the common prefix length of the whole string and the suffix at each offset, with `z[0] = 0`.

## Correctness sketch

The prefix function follows shorter known borders when the next symbol fails to extend the current one. Every surviving border is a candidate, so KMP can reuse the same transitions while scanning the text and return to a border after a match. The Z-function instead maintains the rightmost interval known to match the prefix and reuses its previously computed offsets before extending the interval.

## Runnable example

Three overlapping occurrences of `aaa` start in `aaaaa`.

```cpp
#include <iostream>

#include "strings/pattern_matching.hpp"

int main() {
    std::cout << cp::prefix_function("abab").back() << ' '
              << cp::z_function("ababa")[2] << '\n';
    for (const auto position : cp::kmp_matches("aaaaa", "aaa")) {
        std::cout << position << '\n';
    }
}
```

```text
2 3
0
1
2
```

## Contest edge cases

- An empty pattern matches every boundary, including the boundary after the final byte. An empty text therefore has one match for an empty pattern.
- Both prefix and Z functions return empty vectors on empty text.
- Offsets and comparisons operate on bytes, including embedded nulls supplied through a sized string view.
