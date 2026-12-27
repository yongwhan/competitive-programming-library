# Knuth optimization for interval DP

[Header source](../../../include/dynamic-programming/knuth_optimization.hpp) · [All reference guides](../../headers.md)

Optimize a binary split recurrence when each split pays the same interval cost and optimal split positions satisfy Knuth’s bounds.

## API

- `cp::knuth_interval_cost<T>(size, cost)` minimizes the cost of recursively splitting `[0,size)` into singletons, paying `cost(l,r)` once for splitting each nontrivial interval.
- Empty and singleton intervals cost zero. Rightmost optimal splits must satisfy `opt(l,r-1) <= opt(l,r) <= opt(l+1,r)` wherever these nontrivial states exist.
- A sufficient condition is that `cost(b,c) <= cost(a,d)` and `cost(a,c)+cost(b,d) <= cost(a,d)+cost(b,c)` for `a <= b <= c <= d`.
- Time and extra space are both `O(n²)` with a constant-time cost. The implementation stores a triangular table of costs. Intermediate values must fit in `T`.

## Correctness sketch

For each interval, try only splits between the optimum of its left-shrunk and right-shrunk intervals. In the stored half-open convention, the lower bound is `opt(l,r-1)` and the upper bound is `opt(l+1,r)` capped to a valid split. Summing scan widths for one interval length telescopes to a linear bound. Increasing each row’s right endpoint and visiting left endpoints in descending order supplies both dependencies.

## Runnable example

```cpp
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/knuth_optimization.hpp"

int main() {
    const std::vector<long long> prefix{0, 1, 3, 6, 10};
    std::cout << cp::knuth_interval_cost<long long>(4, [&](std::size_t l, std::size_t r) {
        return prefix[r] - prefix[l];
    }) << '\n';
}
```

```text
19
```

## Contest edge cases

- A nonnegative range sum meets both sufficient conditions. An arbitrary interval cost may not.
- This recurrence models adjacent merging as well as recursive splitting. Budget the cost table even though the split bounds need only linear extra space.
- See [CSES Knuth Division](../../verification.md#cses-knuth-division).
