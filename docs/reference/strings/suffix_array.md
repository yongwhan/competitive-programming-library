# Suffix array and adjacent LCPs

[Header source](../../../include/strings/suffix_array.hpp) · [All reference guides](../../headers.md)

Use to sort all suffixes and compare neighboring suffixes by their common prefix lengths.

## API

- `cp::suffix_array(text)` returns text offsets sorted lexicographically by suffix, comparing unsigned bytes.
- `cp::longest_common_prefixes(text, order)` requires the suffix array of that same text. Output index `i` is the common prefix length of suffixes `order[i]` and `order[i + 1]`.
- Suffix sorting takes `O(n)` time and extra space for a fixed byte alphabet. The LCP pass takes linear time and space.
- The LCP vector has one fewer entry than the suffix array for nonempty text.
- `cp::lowercase_string_from_suffix_array(order)` reconstructs the lexicographically smallest lowercase string with the given zero-based suffix order in linear time and space. Invalid permutations and orders that need more than 26 letters return an empty optional.

## Correctness sketch

A bounded radix-doubling pass first tries to distinguish suffixes by short prefixes. It stops early when the ranks are unique. Inputs with many repeated prefixes proceed to induced sorting, so the doubling pass adds only linear work.

For induced sorting, append a sentinel smaller than any byte. Call a suffix **S-type** if it is smaller than the suffix one position to its right. Equal leading bytes copy the next position’s type. A leftmost S-type position (LMS) has an L-type predecessor. There are at most half as many LMS positions as suffixes.

Sort the suffixes in buckets by their first byte. Within one bucket, L-type suffixes come before S-type suffixes. Given the sorted LMS suffixes, scan forward to place their L-type predecessors at bucket heads, then backward to place S-type predecessors at bucket tails. Prepending the same byte preserves the order of the tails scanned in each pass.

Initially, placing LMS positions in input order is enough for the passes to sort their blocks up to the next LMS position. Assign equal blocks the same rank. Sorting the suffixes of this shorter rank sequence orders the full LMS suffixes, including cases where several consecutive blocks tie. Repeat the two passes with that order. Each level is linear in its input and the recursion shrinks by at least half. Remove the sentinel from the result.

The LCP pass reuses a match when advancing a starting offset by one. Dropping the leading byte leaves a lower bound of the previous match length minus one for the next adjacent comparison.

### Answer LCP queries between arbitrary suffixes

Build inverse ranks so each starting offset maps to its position in the suffix order. If the two ranks are `a < b`, their common-prefix length is the minimum of the adjacent LCP values on `[a,b)`. Every suffix lexicographically between them shares any common prefix of the endpoints. Conversely, if every adjacent pair shares at least k bytes, transitivity gives k bytes at the endpoints. On `banana`, suffixes at offsets 5 and 1 have ranks 0 and 2. Take the minimum of 1 and 3 to get one byte.

Use [linear-space static minimum queries](../data-structures/static_range_minimum.md) for many such comparisons. Equal offsets have LCP `n-offset`. Return that directly, since the adjacent interval is empty in this case.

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
