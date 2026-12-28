# Distinct subsequences

[Header source](../../../include/strings/distinct_subsequences.hpp) · [All reference guides](../../headers.md)

Count distinct strings that can be formed by deleting positions without rearranging the remaining bytes.

## API

- `cp::count_distinct_nonempty_subsequences(text, modulus)` returns the count modulo a positive 32-bit modulus.
- The empty subsequence is excluded.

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
- Time is `O(n + alphabet size)` and storage is proportional to the byte alphabet.
