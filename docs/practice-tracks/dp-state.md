# Dynamic programming state and transition order

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

Decide what each state means and what updates may read before choosing an iteration order.

**Prerequisite check.** State what a knapsack entry means before processing any items and distinguish unreachable states from zero profit.

## 1. Apply — Minimizing coins

**Submission** [`cses_minimizing_coins`](../verification.md#cses-minimizing-coins)

<details>
<summary>Worked solution</summary>

Let `best[s]` be the fewest coins making exactly `s`. For each denomination `c`, sweep sums upward and extend every reachable `s-c` by one coin. With `{4, 6}`, this yields two coins for 8 while 5 stays unreachable. The upward scan allows reuse. See [minimum coin counts](../reference/dynamic-programming/knapsack.md).

</details>

## 2. Choose — Book Shop

**Submission** [`cses_book_shop`](../verification.md#cses-book-shop)

<details>
<summary>Worked solution</summary>

Now each book can be used once and capacity is an upper bound. Sweep capacities downward so the previous cell still describes choices before adding the current book. With one book that costs 3, a budget of 6 can still buy only one copy. See [0/1 knapsack](../reference/dynamic-programming/knapsack.md).

</details>

## 3. Combine — Hamiltonian Flights

**Submission** [`cses_hamiltonian_flights`](../verification.md#cses-hamiltonian-flights)

<details>
<summary>Worked solution</summary>

A budget alone cannot distinguish which cities have been visited. Record their subset and the last city. Removing the last city’s bit gives a strictly smaller mask, so all predecessor states have already been computed. The [Hamiltonian path counter](../reference/dynamic-programming/hamiltonian_paths.md) fixes the endpoints outside the mask and counts transitions to the destination after every intermediate city is visited.

</details>

### Transfer exercise

**Attempt.** You have n activities, each usable once, with positive duration and reward. For each exact duration through H, output the best achievable reward or mark it unreachable.

<details>
<summary>Model solution</summary>

Give duration zero reward zero and keep other states unreachable initially. Iterate capacities downward for each activity, extending only reachable predecessors. An at-most-capacity table initialized with zeros would incorrectly make many exact durations reachable.

</details>

### Transfer to another judge

**Attempt.** Choose a state for two changing prefixes. Test whether a position may be skipped in only one sequence. [Longest Common Subsequence](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_10_C)

<details>
<summary>Model solution and verification</summary>

At state (i,j), equal final characters can extend a best solution for (i-1,j-1). Otherwise skip one of them and take the maximum of the two shorter-prefix states. Iterate both prefix lengths in increasing order. [Checked adapter](../verification.md#longest-common-subsequence)

</details>

### Advanced transfer

**Attempt.** Choose a DP state whose allowed predecessors form one interval. Test an input where the answer exceeds 32 bits. [Flowers](https://atcoder.jp/contests/dp/tasks/dp_q)

<details>
<summary>Model solution and verification</summary>

Read flowers from left to right. At height `h`, query the best score among smaller heights and add the new flower's beauty. Earlier flowers are already in the tree, and only smaller heights can precede the new one. A max segment tree supports this prefix query and a point update in logarithmic time. Use a 64-bit score. [Checked adapter](../verification.md#atcoder-dp-flowers)

</details>
