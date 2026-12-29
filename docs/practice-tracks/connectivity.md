# Connectivity

Start with incremental components, then use them to make greedy edge choices and to traverse a history of versions.

**Prerequisite check.** Explain what same-component means before the first edge and after adding a redundant edge.

## 1. Apply — Unionfind

**Submission** [`unionfind`](../verification.md#unionfind)

<details>
<summary>Worked solution</summary>

Give each vertex its own set in a [disjoint-set union](../reference/data-structures/disjoint_set.md). After merging 0 with 1 and 2 with 3, querying 0 and 3 finds different representatives. Merging 1 with 2 makes all four share a representative. A merge combines exactly the two components joined by the new edge, so comparing representatives answers connectivity at every step.

Initialization is `O(n)` and operations take amortized `O(α(n))` time. Duplicate merges change nothing.

</details>

## 2. Choose — Road Reparation

**Submission** [`road_reparation`](../verification.md#road-reparation)

<details>
<summary>Worked solution</summary>

The goal is to connect every vertex cheaply, so run [Kruskal’s algorithm](../reference/graphs/minimum_spanning_forest.md). Sort edges by weight and use disjoint sets to skip edges whose endpoints are already connected. In a triangle with edge costs 2, 3, and 8, the first two edges connect all vertices at cost 5. At each accepted edge, the current component boundary is a cut and the chosen edge is a cheapest edge crossing it. The cut property makes that choice safe.

Sorting takes `O(m log m)`, plus `O(n + m α(n))` for disjoint sets. If multiple components remain, print `IMPOSSIBLE`. Accumulate the total in 64 bits.

</details>

## 3. Combine — Persistent Unionfind

**Submission** [`persistent_unionfind`](../verification.md#persistent-unionfind)

<details>
<summary>Worked solution</summary>

Treat each version-creating union as a child of the version it names. Attach queries to the versions they read. Traverse the version tree with a [rollback DSU](../reference/data-structures/rollback_disjoint_set.md), taking a snapshot on entry and restoring it on exit. If two children of the empty version add edges `0–1` and `1–2` respectively, the second child sees 1 connected to 2 while 0 is still separate. At any node the active merges are exactly the edges on the root-to-node version path.

With `q` operations the traversal takes `O(n + q log n)` time and `O(n + q)` space. Use an explicit stack for deep version histories and keep answers in input order.

</details>

### Transfer exercise

**Attempt.** A road shuts down and later reopens. At each event, report whether two cities are connected. You know the event list in advance. Bound the number of times each road is inserted.

<details>
<summary>Model solution</summary>

Record each active interval in a segment tree over time. Traverse it with a rollback DSU, undoing each node's changes on exit. Each interval is stored in O(log q) nodes. Ordinary path compression makes rollback more involved. Process every query in the leaf's current state.

</details>

### Transfer to another judge

**Attempt.** Read the removal order before choosing what to maintain. Explain why a 32-bit count of disconnected pairs can overflow. [Decayed Bridges](https://atcoder.jp/contests/abc120/tasks/abc120_d?lang=en)

<details>
<summary>Model solution and verification</summary>

Process the removals backward, starting with no edges and all pairs disconnected. Joining components of sizes a and b reconnects exactly a*b pairs. Record the count before restoring each bridge. A redundant bridge reconnects zero pairs. [Checked adapter](../verification.md#atcoder-decayed-bridges)

</details>
