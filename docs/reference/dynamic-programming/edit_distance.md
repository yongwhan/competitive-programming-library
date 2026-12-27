# Levenshtein edit distance

[Header source](../../../include/dynamic-programming/edit_distance.hpp) · [All reference guides](../../headers.md)

Find the minimum number of single-byte insertions, deletions, and substitutions.

## API

- `cp::edit_distance(first, second)` returns the distance between two string views.
- Time is `O(nm + n + m)` and extra space is `O(min(n,m)+1)`.

## Correctness sketch

An optimal script between two prefixes ends with a deletion, an insertion, or a match or substitution. These depend on the cell above, the cell to the left, and the previous diagonal. A single row and a saved diagonal preserve those three values.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/edit_distance.hpp"

int main() {
    std::cout << cp::edit_distance("kitten", "sitting") << '\n';
    std::cout << cp::edit_distance("", "abc") << '\n';
}
```

```text
3
3
```

## Contest edge cases

- An empty string costs one edit per byte of the other string. Embedded NULs in a string view are ordinary bytes.
- The result is a distance. Reconstructing the edit script requires extra state.
- See [Edit Distance](../../verification.md#cses-edit-distance).
