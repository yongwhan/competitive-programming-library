# Missing subsequences and balanced letter substrings

[Header source](../../../include/strings/balanced_substrings.hpp) · [All reference guides](../../headers.md)

Find a shortest absent subsequence and count substrings balanced across the input alphabet.

## API

- `shortest_missing_subsequence(text, alphabet)` returns a shortest word over a nonempty alphabet of distinct byte values that is absent as a subsequence.
- `balanced_alphabet_substring_count(text)` counts substrings containing the same number of each lowercase letter that occurs anywhere in the input.

## Correctness sketch

Split the string greedily into the shortest blocks that contain the full alphabet. Any word with at most that many letters is present, since each block can provide its next letter. The sequence of block-closing letters followed by a letter absent from the leftover suffix is missing. For balanced substrings, subtract the first letter’s prefix count from every other letter’s prefix count. Two equal difference vectors delimit a balanced substring.

## Runnable example

```cpp
#include <iostream>

#include "strings/balanced_substrings.hpp"

int main() {
    std::cout << cp::shortest_missing_subsequence("AAAA", "ACGT") << '\n';
    std::cout << cp::balanced_alphabet_substring_count("abccabab") << '\n';
}
```

```text
C
5
```

## Contest edge cases

The subsequence routine is linear. Balanced substring counting sorts exact vectors in O(26n log(n+1)) time and O(26n) space. It includes every letter that appears in the input even if a candidate substring omits it.
