# Mo’s algorithm

[Header source](../../../include/data-structures/mo_algorithm.hpp) · [All reference guides](../../headers.md)

Reorder offline queries on a fixed array so that each answer reuses most of the current range. This is useful when a statistic supports adding and removing one element at a time.

## API

- Store each query as `cp::MoQuery{begin, end}` using zero-based, half-open endpoints. Empty ranges are allowed.
- Call `cp::mo_algorithm(size, queries, add_left, add_right, remove_left, remove_right, answer)`. The four movement functions receive the index entering or leaving the current window. Initialize your state for the empty window before the call.
- `answer(id)` receives the zero-based query index in the original vector. Save results at that index to restore input order. With zero queries, the function makes no callbacks.
- For an array of length `n` and `q > 0` queries, sorting takes `O(q log(q+1))` time and `O(q)` auxiliary space. The chosen block width yields `O(n sqrt(q) + q)` movement callbacks. Each query also makes one answer callback. Multiply the movement bound by the cost of each update.

## Correctness sketch

Sort left endpoints by block, then alternate the direction of right endpoints in adjacent blocks. Within one block, consecutive left endpoints differ by at most the block width and the right endpoint traverses the array at most once. For each query, expand the current interval to include the target first, then shrink away extra positions. Every callback sees a valid insertion or removal, and the window equals the requested interval when the answer callback runs.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "data-structures/mo_algorithm.hpp"

int main() {
    const std::vector<int> values{4, 1, 9, 2};
    const std::vector<cp::MoQuery> queries{{2, 4}, {0, 1}, {1, 1}};
    std::vector<int> answers(queries.size());
    int sum = 0;
    const auto add = [&](std::size_t i) { sum += values[i]; };
    const auto remove = [&](std::size_t i) { sum -= values[i]; };
    cp::mo_algorithm(values.size(), queries, add, add, remove, remove,
                     [&](std::size_t id) { answers[id] = sum; });
    std::cout << answers[0] << ' ' << answers[1] << ' ' << answers[2] << '\n';
}
```

```text
11 4 0
```

## Contest edge cases

- The example shows the callback contract. Use a prefix sum for static sum queries.
- Plain frequency counts can share the same callback on both sides. For inversions, an insertion on the left counts strictly smaller elements and one on the right counts strictly larger elements. Equal values contribute zero.
- All queries must be available before processing. Keep the array unchanged during the call.
- Practice with [Static Range Count Distinct](../../verification.md#static-range-count-distinct) and [Static Range Inversions Query](../../verification.md#static-range-inversions-query).

[Background on square-root ordering and Mo’s algorithm](https://cp-algorithms.com/data_structures/sqrt_decomposition.html#mos-algorithm)

The [Static Range Mode Query](../../verification.md#static-range-mode-query) adapter keeps one list of keys per positive frequency. A point entering or leaving the window changes one key by one, so both the frequency lists and the current maximum update in constant time per move.

The [Prefix Sum of Binomial Coefficient](../../verification.md#prefix-sum-of-binomial-coefficient) adapter uses \`(k, n)\` as the window endpoints for \`S(n,k) = sum(C(n,i), i=0..k)\`. Pascal’s identity gives \`S(n+1,k) = 2S(n,k) - C(n,k)\`. Changing \`k\` adds or removes one coefficient.
