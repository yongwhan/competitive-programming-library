# Prefix function, KMP, and Z-function

[Header source](../../../include/strings/pattern_matching.hpp) · [All reference guides](../../headers.md)

Use for exact byte-string matching, border lengths, and prefix matches at every offset.

## API

- `cp::prefix_function(text)` returns the longest proper prefix of `text[0..i]` that is also its suffix, for each ending index `i`.
- `cp::kmp_matches(text, pattern)` returns zero-based start positions, including overlapping matches.
- `cp::z_function(text)` returns the common prefix length of the whole string and the suffix at each offset, with `z[0] = 0`.

## Correctness sketch

### When to choose it

Choose KMP when you need to scan a text for one pattern. Use the prefix function for border chains and the Z-function for prefix-match lengths at every offset. For many fixed patterns in one scan, consider Aho–Corasick.

The prefix function follows shorter known borders when the next symbol fails to extend the current one. Every surviving border is a candidate, so KMP can reuse the same transitions while scanning the text and return to a border after a match. The Z-function instead maintains the rightmost interval known to match the prefix and reuses its previously computed offsets before extending the interval.

### Worked proof

After reading a text prefix, let j be the length of its longest suffix matching a pattern prefix. If the next character fails at j, any shorter suffix that can extend must be both a suffix of the j matched characters and a prefix of the pattern. These are precisely the proper borders of the matched prefix. Following the longest proper border repeatedly visits every candidate from longest to shortest, so the first extension is the new longest matching suffix. Each successful character increases the state by at most one, and each fallback strictly decreases it. Thus the total number of fallbacks is bounded by the number of successful extensions.

To count all border occurrences, give each prefix length L one count for the match ending at position L. Every shorter prefix ending at that position occurs exactly once on L's border chain. Pass counts to the longest proper border in decreasing length order. For ABABA, length 5 sends one to 3, then length 3 sends two to 1. The border counts are 1:3, 3:2, and 5:1.

### Counterexample

Searching for AAA in AAAAA must report three matches. After the match ending at the third character, the proper border AA is still matched. Resetting to length zero misses the matches ending at characters four and five.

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

### Checked exercise

Use [Prefixes and Suffixes](../../verification.md#codeforces-prefixes-and-suffixes). For ABABAABABA, predict the four border counts by hand, including the occurrences starting inside each half.
