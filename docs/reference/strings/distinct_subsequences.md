# Distinct subsequences

[Header source](../../../include/strings/distinct_subsequences.hpp) · [All reference guides](../../headers.md)

Count distinct subsequences of a byte string or an integer sequence.

## API

- `cp::count_distinct_nonempty_subsequences(text, modulus)` returns the count modulo a positive 32-bit modulus.
- `cp::count_distinct_nonempty_subsequences(symbols, alphabet_size, modulus)` takes integer IDs in `[0, alphabet_size)`. Coordinate-compress sparse or large input values first. See the [integer subsequences adapter](../../../examples/library-checker/number_of_subsequences.cpp).
- Both overloads exclude the empty subsequence.

## Correctness sketch

Appending a character doubles the number of ways to form a subsequence before accounting for duplicates. A newly extended subsequence was already present precisely when it could have been extended at the character's preceding occurrence. Subtract the count that was available before that preceding occurrence. Keeping one previous count per character gives a linear scan.

## Runnable example

```cpp
#include <iostream>
#include "strings/distinct_subsequences.hpp"

int main() {
    std::cout << cp::count_distinct_nonempty_subsequences("aba", 100) << '\n';
}
```

```text
6
```

## Contest edge cases

- An empty input returns zero. An input of identical characters has one nonempty subsequence per possible length.
- A zero modulus throws `std::invalid_argument`.
- Time is `O(n + alphabet size)` and storage is proportional to the alphabet. The byte overload uses a fixed-size table.
