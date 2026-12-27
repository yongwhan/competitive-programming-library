# Divide-and-conquer partition DP

[Header source](../../../include/dynamic-programming/divide_conquer_dp.hpp) · [All reference guides](../../headers.md)

Optimize a partition into a fixed number of nonempty contiguous groups when optimal split indices move monotonically within each DP layer.

## API

- `cp::monotone_partition_cost<T>(size, groups, cost)` minimizes the sum of `cost(begin,end)` over exactly `groups` half-open nonempty intervals.
- Returns an optional. Zero elements and zero groups cost zero. Impossible group counts return an empty optional.
- Requires nondecreasing leftmost minimizing splits in each layer. A sufficient condition is the Monge inequality `cost(a,c)+cost(b,d) <= cost(a,d)+cost(b,c)` for `a <= b <= c <= d`.
- Time is `O(groups · size · log(size+1))` and extra space is `O(size)` for constant-time cost evaluation. All candidate values must fit in `T`.

## Correctness sketch

Find the best split for the midpoint of the current endpoint range. Earlier endpoints can use only splits at or before that split. Later endpoints can use only splits at or after it. On each recursion level, the total scanned column width is linear. Skip endpoints that leave too few elements to fill the remaining groups.

## Runnable example

```cpp
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/divide_conquer_dp.hpp"

int main() {
    const std::vector<long long> prefix{0, 1, 3, 6};
    const auto answer = cp::monotone_partition_cost<long long>(
        3, 2, [&](std::size_t l, std::size_t r) {
            const auto sum = prefix[r] - prefix[l];
            return sum * sum;
        });
    std::cout << *answer << '\n';
}
```

```text
18
```

## Contest edge cases

- For squared interval sums, the Monge condition holds for nonnegative inputs. Negative inputs can break it.
- Test against the quadratic transition on small inputs while checking the proof of split monotonicity.
- See [CSES Subarray Squares](../../verification.md#cses-subarray-squares).
