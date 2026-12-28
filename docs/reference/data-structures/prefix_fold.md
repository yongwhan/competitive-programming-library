# Prefix fold

[Header source](../../../include/data-structures/prefix_fold.hpp) · [All reference guides](../../headers.md)

Answer static range sums, XORs and other folds when a prefix can be removed from a cumulative result.

## API

- Construct `cp::PrefixFold(values, identity, combine, remove_prefix)`.
- `fold(begin, end)` evaluates the zero-based half-open interval `[begin, end)`.
- Supply an associative `combine` with the given identity. `remove_prefix(prefix, whole)` must recover the suffix when `whole = combine(prefix, suffix)`.

## Correctness sketch

Prefix at index `end` combines all values before that index. Associativity permits splitting it at `begin`. Removing the prefix at `begin` leaves the requested range.

## Runnable example

```cpp
#include <functional>
#include <iostream>
#include <vector>
#include "data-structures/prefix_fold.hpp"

int main() {
    const cp::PrefixFold sums(std::vector<int>{2, 3, -1, 8}, 0, std::plus<>{},
                              [](int prefix, int whole) { return whole - prefix; });
    std::cout << sums.fold(1, 3) << '\n';
}
```

```text
2
```

## Contest edge cases

- Empty ranges return the identity if prefix removal obeys the contract.
- Build time and storage are `O(n)`. Range folds are `O(1)` for constant-time operations.
- Minimum and maximum cannot generally remove a prefix. Use a sparse table or segment tree for those folds.
