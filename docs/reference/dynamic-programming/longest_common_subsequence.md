# Longest common subsequence

[Header source](../../../include/dynamic-programming/longest_common_subsequence.hpp) · [All reference guides](../../headers.md)

Find how many symbols two sequences share in order, or reconstruct one longest subsequence.

## API

- `cp::lcs_length(first, second)` takes two `std::string_view` values and returns the length.
- Time is O(nm), and memory is O(min(n, m)). The shorter string is used for the DP row.
- `cp::longest_common_subsequence(first, second)` takes vectors of equality-comparable, copyable values and returns one optimal sequence in O(nm) time and space.

## Correctness sketch

The DP state is the best LCS length for two prefixes. If their last symbols match, the optimum is one plus the diagonal state. Otherwise it is the maximum obtained by dropping either last symbol. During the in-place row update, the previous diagonal is saved before its cell is overwritten, preserving the same recurrence as the full table. Reconstruction uses the full table to follow matching diagonals or step to a neighboring prefix with the same optimal length.

## Runnable example

The strings share a subsequence of length four even though its symbols need not be adjacent.

```cpp
#include <iostream>

#include "dynamic-programming/longest_common_subsequence.hpp"

int main() {
    std::cout << cp::lcs_length("ABCBDAB", "BDCABA") << '\n';
    std::cout << cp::lcs_length("", "abc") << '\n';
}
```

```text
4
0
```

## Contest edge cases

- An empty input gives length zero. Repeated symbols are matched by occurrence and order.
- When multiple optimal subsequences exist, reconstruction returns one of them. [CSES task](https://cses.fi/problemset/task/3403/)
- The algorithm compares bytes. Decode text first if the problem specifies another unit of comparison.
