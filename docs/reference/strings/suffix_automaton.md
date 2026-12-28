# Suffix automaton

[Header source](../../../include/strings/suffix_automaton.hpp) · [All reference guides](../../headers.md)

Index a fixed lowercase text when patterns arrive one at a time or when the number of distinct substrings is needed.

## API

- Construct `cp::SuffixAutomaton(text)` from a string view. The index owns its state and can outlive the input.
- `count_occurrences(pattern)` counts overlapping matches in `O(pattern length)` time. The empty pattern matches at all `n+1` boundaries.
- `first_occurrence(pattern)` returns the smallest zero-based starting position, or an empty optional if the pattern is absent. The empty pattern starts at zero.
- `kth_substring_with_multiplicity(k)` returns the one-based lexicographic selection with each substring counted once per occurrence. Zero and out-of-range ranks return an empty optional. One selection takes linear time and space for the fixed alphabet.
- `distinct_substrings()` returns the number of distinct nonempty substrings as a 64-bit unsigned integer in `O(1)` time.
- Construction uses `O(n)` time and space for the fixed alphabet of 26 lowercase letters.

## Correctness sketch

Each state represents substrings with the same set of ending positions. Its suffix link leads to the class of the longest proper suffix with a strictly larger set of endings. Extending the text registers one new ending at the state for the full prefix. A clone splits a class and registers zero new endings. Propagating counts along suffix links in decreasing order of longest length gives each state the size of its ending set. The lengths represented by a non-root state range from one past its suffix link's length through its own longest length. Summing these interval sizes counts all distinct nonempty substrings. The first ending stored by a new state is the earliest one, and a clone inherits that ending. For lexicographic selection, count each transition subtree in decreasing state-length order. At a prefix, its own occurrences come before any longer extension, with next letters in alphabet order.

## Runnable example

```cpp
#include <iostream>

#include "strings/suffix_automaton.hpp"

int main() {
    const cp::SuffixAutomaton index("ababa");
    std::cout << index.count_occurrences("aba") << '\n';
    std::cout << index.count_occurrences("bb") << '\n';
    std::cout << index.distinct_substrings() << '\n';
}
```

```text
2
0
9
```

## Contest edge cases

- Use lowercase English letters for both the text and patterns. The empty text contains zero nonempty substrings.
- Each state reserves 26 transition slots. Budget for up to twice the text length in states. A [suffix array](suffix_array.md) uses more compact storage and provides sorted suffixes.
- If the pattern set is fixed and the text is streamed through it, consider [Aho–Corasick](aho_corasick.md).
- Practice with [CSES Counting Patterns](https://cses.fi/problemset/task/2103/) and its [complete adapter](../../../examples/judges/cses_counting_patterns.cpp).
