# Network flow

Distinguish throughput, throughput with costs and balances, and a cut that certifies maximum throughput.

**Prerequisite check.** Draw the reverse residual edge after sending two units on an arc of capacity three.

## 1. Apply — Download Speed

**Submission** [`download_speed`](../verification.md#download-speed)

<details>
<summary>Worked solution</summary>

Put every directed link and its capacity into a [flow network](../reference/graphs/flow_network.md). For `1→2→4` with capacities 3 and 2, and `1→3→4` with capacities 2 and 3, send 2 on each path. The two edges `2→4` and `1→3` form a cut of capacity 4, so the value 4 is optimal. Dinic’s algorithm augments through the residual graph until no source-to-sink path remains.

The general time bound is `O(n²m)` with `O(n + m)` space. Keep parallel links as separate arcs and sum flow in 64 bits.

</details>

## 2. Choose — Minimum Cost b-flow

**Submission** [`min_cost_b_flow`](../verification.md#min-cost-b-flow)

<details>
<summary>Worked solution</summary>

Choose [minimum-cost flow](../reference/graphs/min_cost_flow.md) when routing prescribed balances at a cost. Suppose a supplier must send two units, with capacity one on a route costing two per unit and capacity two on a route costing five. The cheapest feasible split sends one unit on each for a total of 7. The solver first fixes each arc at its lower bound and uses max flow to find a feasible correction to the balances. It then uses cost scaling to optimize that flow. Its final potentials certify that every residual arc has nonnegative reduced cost, so no residual cycle can reduce the objective.

The solver uses `O(n + m)` space and `O(n²(n + m) log(nC + 2))` worst-case time for maximum absolute arc cost `C`. Lower bounds count toward the balances even when an arc is saturated initially. Return infeasible if the required balance cannot be routed.

</details>

## 3. Combine — Police Chase

**Submission** [`police_chase`](../verification.md#police-chase)

<details>
<summary>Worked solution</summary>

Model each undirected street with one unit arc in each direction. After max flow, find the side still reachable from the source in the residual graph. With streets `1–2, 1–3, 2–4, 3–4, 2–3`, two units can reach 4. After both source streets are saturated, the reachable side is `{1}`, and blocking `1–2` and `1–3` disconnects 4. Each crossing street contributes one forward unit to the cut. Max-flow min-cut proves that printing those streets attains the minimum.

Cut recovery adds `O(n + m)` time to Dinic. Keep the original street list and print each crossing street once. An already disconnected graph needs no closures.

</details>

### Transfer exercise

**Attempt.** In a directed road network with unit capacities, report the maximum number of edge-disjoint routes and list the routes. The input may contain directed cycles.

<details>
<summary>Model solution</summary>

Find maximum unit-capacity flow, then decompose positive-flow arcs into source-to-sink paths and cycles. Output only the path components. Flow conservation bounds the path count by the flow value, and unit capacities prevent any repeated arc.

</details>

### Transfer to another judge

**Attempt.** Answer many minimum-cut queries on an undirected network. Work out which cuts can be reused when the queried endpoints change. [Luogu Gomory–Hu Tree](https://www.luogu.com.cn/problem/P4897)

<details>
<summary>Model solution and verification</summary>

Build a Gomory–Hu tree with a sequence of maximum-flow calls. For each flow, the residual source side partitions the vertices. Use that partition to update which surviving vertices share a parent. In the result, the minimum edge weight on the path between two vertices is their cut value in the original graph. This requires undirected capacities. For a triangle with capacities 2, 3, and 7, a cut between the endpoints of the lightest edge can cost 5, since removing the lightest edge alone leaves an alternate route. [Checked adapter](../verification.md#gomory-hu-min-cut)

</details>
