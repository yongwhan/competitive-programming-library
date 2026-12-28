# Palindromic tree (eertree)

[Header source](../../../include/strings/palindromic_tree.hpp) · [All reference guides](../../headers.md)

Index every distinct nonempty palindromic substring while appending letters. The [eertree paper](https://www.sciencedirect.com/science/article/pii/S0195669817301294) describes the underlying data structure.

## API

- `cp::PalindromicTree tree` starts empty. `append(letter)` accepts lowercase English letters and returns the new distinct count. Invalid letters throw `std::invalid_argument`.
- `distinct_count()` returns the number of distinct nonempty palindromes in constant time.
- `longest_suffix_id()` returns the current longest suffix ID, or zero for empty text. Nonempty palindrome IDs start at one in first-discovery order. `links(id)` accepts one of those IDs and returns the inner-palindrome parent and the longest proper palindromic suffix. ID zero is the even root of length zero and ID minus one is the odd root of length minus one.
- `palindromes()` returns a snapshot with one record per palindrome in first-discovery order. Each record gives `first_begin`, `length`, and the total `occurrences`, including overlaps.
- Appending all `n` letters takes amortized `O(n)` time. A snapshot takes `O(d)` time for `d` distinct palindromes. The stored memory is `O(n + 26d)`.
- Node indices are 32-bit. The text length is limited by the smaller of `UINT32_MAX - 1` and `PTRDIFF_MAX`. Exceeding the limit throws `std::length_error`.
- `longest_suffix_length()` gives the length of the longest palindromic suffix of the current text in constant time. For an empty text it returns zero.

## Correctness sketch

Any new palindrome must end at the new character. A shorter palindromic suffix of the longest one also appears as its prefix, so only the longest suffix can be new. Follow suffix links until a suffix can be wrapped by the appended letter, then take or create its extension. Every ending position contributes first to its longest suffix. Propagating these counts through shorter suffix links in reverse creation order counts every occurrence at that ending position once.

## Runnable example

```cpp
#include <iostream>
#include <string>

#include "strings/palindromic_tree.hpp"

int main() {
    const std::string text = "ababa";
    cp::PalindromicTree tree;
    for (char letter : text) {
        tree.append(letter);
    }
    std::cout << tree.distinct_count() << '\n';
    for (const auto& palindrome : tree.palindromes()) {
        if (palindrome.length == 3) {
            std::cout << text.substr(palindrome.first_begin, palindrome.length)
                      << ' ' << palindrome.occurrences << '\n';
        }
    }
}
```

```text
5
aba 2
bab 1
```

## Contest edge cases

- The empty palindrome is excluded. The empty text has zero records.
- Take a snapshot after processing the required prefix. Taking one after every append can cost quadratic time. Use the return value of `append` for per-prefix distinct counts.
- Use [Manacher](palindrome_radii.md) for per-center radii. See [Timus 1960](../../verification.md#timus-palindromes) for an online-counting example.
- [Library Checker Eertree](../../verification.md#eertree) exercises discovery order, parent links, suffix links, and longest suffixes across the whole text.
