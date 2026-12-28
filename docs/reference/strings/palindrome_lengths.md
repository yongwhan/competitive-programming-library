# Palindrome lengths

[Header source](../../../include/strings/palindrome_lengths.hpp) · [All reference guides](../../headers.md)

Find the length of the longest palindrome at every center in linear time.

## API

- Call `cp::palindrome_lengths(text)` with a string view.
- Even output indices correspond to characters. Odd output indices correspond to the gaps between consecutive characters.
- A nonempty input of length n gives 2n − 1 values. The empty string gives an empty vector.
- [Palindrome radii](palindrome_radii.md) gives separate arrays for odd and even radii.

## Correctness sketch

Manacher's algorithm mirrors a known radius inside the palindrome that reaches furthest to the right. It then expands beyond the known boundary when possible. Virtual gap centers need no extra characters in the input.

## Runnable example

```cpp
#include <iostream>
#include "strings/palindrome_lengths.hpp"

int main() {
    const auto lengths = cp::palindrome_lengths("abba");
    for (std::size_t i = 0; i < lengths.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << lengths[i];
    }
    std::cout << '\n';
}
```

```text
1 0 1 4 1 0 1
```

## Contest edge cases

- A gap with distinct adjacent characters has length zero.
- A single-character input gives one value equal to one.
- Embedded zero bytes are compared like other input characters.
