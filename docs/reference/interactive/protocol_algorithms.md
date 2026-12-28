# Interactive search and reconstruction

[Header source](../../../include/interactive/protocol_algorithms.hpp) · [All reference guides](../../headers.md)

Solve ordered, permutation, and adjacent-pair tasks while keeping judge I/O separate from the search strategy.

## API

Use `InteractiveChannel(input, output)` to send newline-terminated, flushed queries and read replies. `send(fields...)` writes a line, `ask<Reply>(fields...)` also reads one reply, and `report_permutation(values)` sends a final one-based permutation.

- `find_hidden_integer(upper, compare)` finds a value in 1 through upper when `compare(probe)` reports whether the probe is smaller.
- `find_ranked_permutation(n, less)` recovers the hidden ranks from comparisons between one-based positions.
- `kth_highest_two_score_lists(n, k, score)` queries a one-based index into either of two descending lists of n distinct scores, using country names F and S.
- `find_binary_permutation(n, scramble)` recovers a permutation from replies to binary probe strings.
- `find_matching_chairs(n, color)` finds the first index of an equal-color adjacent pair on an odd cycle with colors R and B.
- `sort_with_inversion_feedback(n, reverse_and_count)` sorts a hidden permutation via inclusive one-based reversals and terminates as soon as the callback reports zero inversions.

## Correctness sketch

Binary search narrows the hidden integer interval and the number of scores selected from the first list. Merge sort orders the positions by hidden value and gives each its rank. Permuting a bit-plane of the index only reorders the index bits, so one probe per bit recovers every position. Flipping the chair color at alternate indices makes a matching adjacent pair equivalent to a change in the transformed color. The two endpoints of the unrolled odd cycle transform differently, so bisection finds a change.

Reversing a prefix turns every pair inside it from an inversion into a non-inversion or vice versa. Pairs across the prefix boundary retain their relative positions. Use the change in total inversions to find the inversion count within each prefix. Successive differences reveal how many earlier positions are greater than each value. Recover ranks right to left, then reverse each remaining target value into place.

## Runnable example

```cpp
#include <iostream>

#include "interactive/protocol_algorithms.hpp"

int main() {
    const auto found = cp::find_hidden_integer(100, [](int probe) {
        return probe < 37;
    });
    std::cout << found << '\n';
}
```

```text
37
```

## Contest edge cases

Hidden Integer needs at most 30 queries for the specified range. Hidden Permutation needs at most `n * ceil(log2(n))` comparisons, and the binary-string variant needs at most ten probes. The score search uses at most `2 * ceil(log2(n+1)) + 2` queries. The chair search uses at most `1 + ceil(log2(n))`, including a possible matching pair across the last and first chairs. Inversion Sorting asks for the initial count by reversing one position, then uses at most two queries per remaining proper prefix and at most n−1 sorting reversals. Its local reconstruction and sorting take O(n²) time. [CSES Interactive Problems](https://cses.fi/problemset/#interactive-problems)
