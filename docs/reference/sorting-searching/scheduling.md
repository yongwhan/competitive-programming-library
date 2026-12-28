# Greedy interval and deadline scheduling

[Header source](../../../include/sorting-searching/scheduling.hpp) · [All reference guides](../../headers.md)

Measure occupancy, schedule half-open events, assign rooms to closed bookings, or optimize completion times.

## API

`maximum_half_open_overlap(intervals)` measures peak occupancy of nonempty intervals. `maximum_half_open_schedule(jobs, workers)` maximizes the number of nonempty half-open intervals assigned to interchangeable workers. `assign_closed_intervals(intervals)` returns room count and one-based room IDs in input order. `maximum_deadline_reward(tasks)` accepts (duration, deadline) pairs and sums deadline minus completion time for all tasks. `two_reader_finish_time(durations)` gives the minimum time for both readers to read every book, with at most one reader per book at a time.

## Correctness sketch

At a shared half-open boundary, process departures before arrivals. Choosing jobs by earliest finish allows the latest compatible available worker to accept the job while preserving earlier availabilities. For closed bookings, when the earliest room release is at or after the next arrival all existing rooms are needed. Exchanging inverted durations reduces total completion time. For two readers, the lower bounds are total duration and twice the longest book. One reader starts with the longest book and the other ends with it, both reading the shorter books in the same order, with waiting if needed.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/scheduling.hpp"

int main() {
    std::cout << cp::maximum_half_open_schedule({{1, 2}, {2, 3}}, 1) << ' ' << cp::assign_closed_intervals({{1, 2}, {2, 3}}).room_count << '\n';
}
```

```text
2 2
```

## Contest edge cases

Events may touch at a half-open boundary. Closed bookings conflict on a shared date. Task and book durations are nonnegative, and all time and reward arithmetic must fit in signed 64 bits. The operations use O(n log(n+1)) time or less and O(n) auxiliary space or less. [CSES task](https://cses.fi/problemset/task/1164/)
