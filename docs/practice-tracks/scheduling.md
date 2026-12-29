# Greedy interval scheduling

Determine whether the task asks you to select intervals, allocate resources, or count overlaps. Check the endpoint convention before deciding whether a resource can be reused.

**Prerequisite check.** Decide whether `[1,3]` and `[3,5]` may use the same resource under closed and half-open endpoint conventions.

## 1. Apply — Movie Festival

**Submission** [`cses_movie_festival`](../verification.md#cses-movie-festival)

<details>
<summary>Worked solution</summary>

Sort by ending time and take a movie if its start is at least the last selected end. The first movie in any optimal schedule can be replaced by the earliest-ending movie. Every subsequent movie still starts late enough. Repeat this exchange on the remaining suffix. Sorting takes `O(n log n)`. [Scheduling guide](../reference/sorting-searching/scheduling.md)

</details>

## 2. Choose — Room Allocation

**Submission** [`cses_room_allocation`](../verification.md#cses-room-allocation)

<details>
<summary>Worked solution</summary>

Sort customers by arrival and keep occupied rooms in a min-heap by departure day. Reuse a room only when the earliest departure is strictly before the next arrival. If even the earliest occupied room overlaps the incoming customer, the active customers plus the newcomer certify the need for a new room. Preserve input order when reporting the assignments. Time is `O(n log n)`. [Closed interval assignment](../reference/sorting-searching/scheduling.md)

</details>

## 3. Combine — Movie Festival II

**Submission** [`cses_movie_festival_ii`](../verification.md#cses-movie-festival-ii)

<details>
<summary>Worked solution</summary>

Process movies by end time. For a movie starting at `s`, replace the largest available viewer end time at most `s` with the movie's end. An ordered multiset handles repeated end times and the predecessor query. This preserves the earlier-free viewers for later movies with earlier starts. In an optimal extension that skips this movie, replace the chosen viewer's first movie with it. The earlier finish keeps that viewer's remaining schedule feasible. If the optimal extension puts the movie on another viewer, exchange the two viewers' future schedules. The viewer that gets the chosen viewer's former schedule was free earlier, so it can start those movies too. Sorting and the multiset use `O(n log n)` time overall when the number of viewers is at most `n`. [Multi-viewer scheduling](../reference/sorting-searching/scheduling.md)

</details>

### Transfer exercise

**Attempt.** Each customer has an arrival time and a departure time. Find the maximum simultaneous occupancy when a departure frees space for an arrival at the same timestamp. [CSES Restaurant Customers](https://cses.fi/problemset/task/1619/)

<details>
<summary>Score your solution out of 3</summary>

- **Choice.** Sort boundary events and sweep their signed occupancy changes.
- **Constraints.** Handle departures before arrivals at ties, or batch the net change at each timestamp. Sorting costs `O(n log n)`.
- **Proof.** After applying all events at time `t`, the running sum counts exactly the intervals containing `t` under half-open semantics. It is constant between events.

Replay [`cses_restaurant_customers`](../verification.md#cses-restaurant-customers) after submitting.

</details>
