# Suffix array and adjacent LCPs

[Header source](../../../include/strings/suffix_array.hpp) · [All reference guides](../../headers.md)

Use to sort all suffixes and compare neighboring suffixes by their common prefix lengths.

## API

- `cp::suffix_array(text)` returns text offsets sorted lexicographically by suffix, comparing unsigned bytes.
- `cp::longest_common_prefixes(text, order)` requires the suffix array of that same text. Output index `i` is the common prefix length of suffixes `order[i]` and `order[i + 1]`.
- Suffix sorting takes `O(n log(n+1))` time and `O(n)` extra space for a fixed byte alphabet. The LCP pass takes linear time and space.
- The LCP vector has one fewer entry than the suffix array for nonempty text.
- `cp::lowercase_string_from_suffix_array(order)` reconstructs the lexicographically smallest lowercase string with the given zero-based suffix order in linear time and space. Invalid permutations and orders that need more than 26 letters return an empty optional.

## Correctness sketch

After ranking length-`k` prefixes, a length-`2k` prefix is ordered lexicographically by the ranks of its two halves. Shifting the previous suffix order by `k` gives the order by second-half rank. A stable counting sort by first-half rank completes the ordering in linear time per round. Doubling and reranking eventually order the entire suffixes. The LCP pass reuses a match when advancing a starting offset by one: up to its first byte disappears, so the next candidate common prefix is at least the previous length minus one. It extends that lower bound by comparing bytes.

## Runnable example

The smallest suffix of `banana` is `a` at offset 5. Its next neighbor is `ana` at offset 3.

```cpp
#include <iostream>

#include "strings/suffix_array.hpp"

int main() {
    const auto order = cp::suffix_array("banana");
    const auto prefixes = cp::longest_common_prefixes("banana", order);
    std::cout << order[0] << ' ' << order[1] << '\n';
    std::cout << prefixes[0] << ' ' << prefixes[1] << '\n';
}
```

```text
5 3
1 3
```

## Contest edge cases

- Both APIs return empty vectors for empty text. A one-byte string has one suffix and no adjacent pair.
- The suffix array has no sentinel entry. High bytes are ordered as unsigned values.
- Use a range minimum over adjacent LCP values when querying the LCP of arbitrary suffix ranks.

With a separator absent from both inputs, concatenate two strings and look for the largest adjacent LCP between suffixes from different inputs. See the [Longest Common Substring adapter](../../../examples/library-checker/longest_common_substring.cpp).

For [Lyndon Factorization](../../verification.md#lyndon-factorization), the first smaller suffix to the right of a position marks the end of the longest Lyndon word starting there. Compute those boundaries with a monotone stack on suffix ranks, then follow them from offset zero.
