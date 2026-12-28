# Generated sliding window folds

[Header source](../../../include/data-structures/sliding_window_folds.hpp) · [All reference guides](../../headers.md)

Fold every width-k window of a seed-generated stream and xor the results.

## API

Construct `cp::LinearCongruentialSequence(seed, multiplier, increment, modulus)` with unsigned 32-bit parameters and a positive modulus. Call `xor_generated_window_sums(n, k, source)`, `xor_generated_window_minima(n, k, source)`, `xor_generated_window_xors(n, k, source)`, or `xor_generated_window_ors(n, k, source)`, with `1 <= k <= n`.

## Correctness sketch

The generator emits the original seed and advances with `(multiplier * value + increment) % modulus`. For sum and xor, a copy of the stream regenerates the value leaving each window so the oldest contribution can be undone. For minimum and or, the aggregate queue removes the oldest element and combines its two stack aggregates. Xor each complete window result exactly once.

## Runnable example

```cpp
#include <iostream>

#include "data-structures/sliding_window_folds.hpp"

int main() {
    const cp::LinearCongruentialSequence source(1, 2, 0, 256);
    std::cout << cp::xor_generated_window_sums(4, 2, source) << ' '
              << cp::xor_generated_window_minima(4, 2, source) << '\n';
}
```

```text
9 7
```

## Contest edge cases

The first value is the seed even when it exceeds the modulus. Window sums must fit in unsigned 64 bits. All four algorithms take O(n) time. Sum and xor take O(1) extra space, while minimum and or take O(k). [CSES Sliding Window Sum](https://cses.fi/problemset/task/3220/)
