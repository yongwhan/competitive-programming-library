# Directed cycles and components

Separate cycle detection, strongly connected components, and dynamic programming on the graph of components.

**Prerequisite check.** Draw `0→1→2→0` with a remaining edge `2→3`. Identify which vertices can return to their starting vertex after visiting a different vertex.

## 1. Apply — Round Trip II

**Submission** [`cses_round_trip_ii`](../verification.md#cses-round-trip-ii)

<details>
<summary>Worked solution</summary>

Use directed DFS with an active state and a completed state. An edge to an active ancestor closes a directed cycle, which the parent chain recovers. An edge to a completed vertex can cross between branches without forming a cycle. Keep the cycle in forward edge order, with the starting vertex repeated at the end. An iterative DFS frame stores the current neighbor index. Time and working space are linear in the graph size. [Edge-indexed cycle](../reference/graphs/edge_indexed_cycle.md)

</details>

## 2. Choose — Planets and Kingdoms

**Submission** [`cses_planets_and_kingdoms`](../verification.md#cses-planets-and-kingdoms)

<details>
<summary>Worked solution</summary>

A directed cycle alone may miss other vertices in the same mutually reachable set. Compute [strongly connected components](../reference/graphs/strongly_connected_components.md) and output one label per vertex. Tarjan's DFS maintains a stack of unfinished vertices and uses low-link values to find each component root. The library provides component IDs in topological order, which is useful for the next problem. Total time is `O(V+E)`.

</details>

## 3. Combine — Coin Collector

**Submission** [`cses_coin_collector`](../verification.md#cses-coin-collector)

<details>
<summary>Worked solution</summary>

With positive rewards one can collect every vertex reward in an SCC before leaving through any chosen exit. Contract SCCs and sum rewards within them. If the component graph contained a directed cycle, its components would be mutually reachable and would have formed one SCC. The contracted graph is therefore a DAG. Propagate best sums along its edges in topological order, allowing a walk to start at any component. Duplicate arcs leave a maximum unchanged and sums need 64 bits. [DAG paths over SCCs](../reference/graphs/unweighted_graph.md)

</details>

### Transfer exercise

**Attempt.** Each vertex has exactly one successor. Count how many distinct vertices will be visited from every start before the first repeat. [CSES Planets Cycles](https://cses.fi/problemset/task/1751/)

<details>
<summary>Score your solution out of 3</summary>

- **Choice.** Assign each cycle vertex the cycle length. Propagate answers backward along incoming tree edges.
- **Constraints.** Process every vertex and edge once in `O(n)` time and space. An iterative queue handles a chain of length `n`.
- **Proof.** A cycle first repeats its initial vertex after one lap. An off-cycle start contributes one new vertex and then sees exactly the distinct vertices seen from its successor.

Replay [`cses_planets_cycles`](../verification.md#cses-planets-cycles) after submitting. [Functional graph guide](../reference/graphs/functional_graph.md)

</details>

### Transfer to another judge

**Attempt.** A gold vendor can buy in one town and sell in another after traveling along one or more allowed roads. Decide what to propagate through a chain of towns. [AtCoder Peddler](https://atcoder.jp/contests/abc188/tasks/abc188_e?lang=en)

<details>
<summary>Model solution and verification</summary>

The roads go from smaller to larger town IDs, so visit towns in that order. For each town, keep the minimum price reaching it from a strict predecessor. Compare selling there with that predecessor price before allowing the current price to flow along outgoing edges. A one-edge graph with prices 7 and 3 yields −4. Including the selling town in the minimum before evaluating the sale would incorrectly yield zero. Time is linear in the graph size. [Checked adapter](../verification.md#atcoder-peddler)

</details>
