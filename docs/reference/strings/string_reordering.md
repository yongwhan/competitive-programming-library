# Runs and string reorderings

[Header source](../../../include/strings/string_reordering.hpp) · [All reference guides](../../headers.md)

Find a longest equal run, build uppercase witnesses, or enumerate distinct string permutations.

## API

`longest_equal_run(text)` returns the longest contiguous run of one byte. `uppercase_palindrome_reorder(text)` returns an optional palindrome. `uppercase_adjacent_distinct_reorder(text)` returns an optional lexicographically least rearrangement with different adjacent letters. `for_each_distinct_string_permutation(text, visit)` visits distinct byte strings in lexicographic order.

## Correctness sketch

A palindrome pairs two copies of each letter except for a possible odd-count center. For an adjacency-constrained suffix, a strict majority must start it. Otherwise the smallest available letter differing from the previous letter leaves counts within the suffix bounds. Beginning enumeration from sorted bytes and taking the next permutation visits every word exactly once, including inputs with repeated letters.

## Runnable example

```cpp
#include <iostream>

#include "strings/string_reordering.hpp"

int main() {
    std::cout << cp::longest_equal_run("AAABBA") << ' ' << *cp::uppercase_adjacent_distinct_reorder("AAABC") << '\n';
}
```

```text
3 ABACA
```

## Contest edge cases

The two reorderers require A–Z only and return an empty optional when no solution exists. The empty string has run length zero and one permutation. The fixed-alphabet routines take O(n) time and O(n) result space or less. Enumerating P distinct permutations of length n costs O(n log(n+1) + Pn) time with one mutable word. [CSES task](https://cses.fi/problemset/task/1743/)
