# Constructive permutations, partitions, and moves

[Header source](../../../include/introductory/constructive_sequences.hpp) · [All reference guides](../../headers.md)

Construct nonconsecutive permutations, equal-sum groups, card scores, Gray codes, and optimal Hanoi moves.

## API

`nonconsecutive_permutation(n)` returns an optional permutation of 1 through n with adjacent labels differing by at least two. `equal_sum_partition(n)` returns an optional partition of those labels. `raab_card_orders(n, first_score, second_score)` returns optional play orders for both decks. `reflected_gray_code(index)` returns an encoded Gray word as an unsigned integer. `for_each_hanoi_move(disks, visit)` emits the source and destination peg of each move, from peg 1 to peg 3.

## Correctness sketch

Evens and odds each differ by at least two once grouped by parity. For an even triangular total, greedily selecting the largest available value at most the remaining target fills the target because the remaining labels cover every sum through their own total. Raab rotates a block of decisive rounds and leaves equal cards in all other rounds. Reflected Gray code xors adjacent binary bits so each increment flips one output bit. Hanoi moves the smaller stack aside before transferring the largest disk and repeating on the smaller stack.

## Runnable example

```cpp
#include <iostream>

#include "introductory/constructive_sequences.hpp"

int main() {
    const auto orders = cp::raab_card_orders(4, 1, 2);
    std::cout << orders->second[0] << ' ' << cp::reflected_gray_code(7) << '\n';
}
```

```text
2 4
```

## Contest edge cases

Use nonnegative sizes and scores with each score at most n. Sizes 2 and 3 have no nonconsecutive permutation. A player cannot win every unequal comparison when both decks contain the same labels. Each returned vector takes O(n) time and space, Gray lookup takes O(1), and Hanoi emits O(2^n) moves using O(n) stack space. [CSES task](https://cses.fi/problemset/task/3399/)
