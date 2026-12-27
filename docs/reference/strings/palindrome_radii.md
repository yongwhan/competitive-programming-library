# Palindrome radii (Manacher)

[Header source](../../../include/strings/palindrome_radii.hpp) · [All reference guides](../../headers.md)

Find the longest palindrome around every character and every gap in linear time.

## API

- `cp::palindrome_radii(text)` returns two vectors of length `n`.
- `odd[i]` is a radius including the character at `i`, so the longest palindrome there has length `2 * odd[i] - 1`.
- `even[i]` is the radius of the palindrome centered immediately before character `i`, so its length is `2 * even[i]`.
- Time and output space are both `O(n)`.

## Correctness sketch

Manacher’s algorithm records the already processed palindrome with the rightmost endpoint. If the next center lies inside it, mirror the center across its middle. The mirrored radius gives a guaranteed starting radius up to the right boundary. Any successful comparisons beyond that boundary extend it, and there are only linearly many such extensions. Odd and even centers use separate passes.

## Runnable example

```cpp
#include <iostream>

#include "strings/palindrome_radii.hpp"

int main() {
    const auto radii = cp::palindrome_radii("abba");
    std::cout << radii.even[2] << ' ' << radii.odd[1] << '\n';
}
```

```text
2 1
```

## Contest edge cases

- An empty string gives two empty vectors. A nonempty string always has `odd[i] >= 1` and `even[0] == 0`.
- Every smaller positive radius with the same parity at that center is a palindrome. Adding the two radius arrays counts all occurrences, including overlapping ones.
- See [Enumerate Palindromes](../../verification.md#enumerate-palindromes).
