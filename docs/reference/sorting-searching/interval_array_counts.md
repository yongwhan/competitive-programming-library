# Distinct intervals, circular partitions, and rectangle maxima

[Header source](../../../include/sorting-searching/interval_array_counts.hpp) · [All reference guides](../../headers.md)

Count distinct values and partitions, split a circular array, or compute a largest rectangle.

## API

- `distinct_subarray_value_sum(values)` sums the number of distinct values over every nonempty subarray.
- `distinct_segment_partition_count<Mod>(values)` counts partitions into subarrays with no repeats.
- `minimum_circular_sum_segments(values, limit)` counts the fewest segments of sum at most the limit. Values must be nonnegative and individually no larger than the limit.
- `largest_histogram_rectangle(heights)` takes nonnegative heights. `largest_clear_grid_rectangle(grid, clear)` finds the largest rectangle of the chosen character.

## Correctness sketch

The previous occurrence of a value fixes the starting positions for which the current occurrence is counted first. It also moves the left boundary of the distinct segment window. A prefix sum of partition counts gives the transitions in that window. For the circular problem, compute the longest feasible segment starting at each position of a duplicated array, then count greedy jumps from every circular start. A monotone histogram stack keeps each height until the first shorter bar. Vertical runs of clear cells turn each grid row into a histogram.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/interval_array_counts.hpp"

int main() {
    std::cout << cp::distinct_subarray_value_sum({1, 2, 3, 1, 1}) << '\n';
    std::cout << cp::minimum_circular_sum_segments({1, 1, 1, 4, 3}, 6) << '\n';
}
```

```text
29
2
```

## Contest edge cases

Distinct interval counting uses O(n log(n+1)) time and O(n) space. Circular partitioning uses O(n log(n+1)) time and space. Histogram and grid rectangles are linear in the input size. Counts and areas can exceed signed 32-bit range.
