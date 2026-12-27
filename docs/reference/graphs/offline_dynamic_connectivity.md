# Offline dynamic connectivity

[Header source](../../../include/graphs/offline_dynamic_connectivity.hpp) · [All reference guides](../../headers.md)

Use for undirected graphs when edge lifetimes are known before answering connectivity queries.

## API

- `cp::OfflineDynamicConnectivity(vertices, times)` defines vertices `[0, vertices)` and time steps `[0, times)`.
- `add_edge(begin, end, u, v)` makes an edge active from `begin` through `end - 1`. Convert insertion and deletion events into lifetimes before calling `run`.
- `run(visit)` visits each time exactly once in increasing order. The callback gets the time and a const [rollback disjoint set](../data-structures/rollback_disjoint_set.md) for the active graph. Query component count, component size, or equality of representatives inside the callback.

## Correctness sketch

Decompose each lifetime into disjoint segment-tree intervals. The root-to-leaf path for a time contains an edge exactly when its lifetime includes that time. The traversal unions a node's edges on entry and rolls the disjoint set back on exit, so sibling intervals start with the same ancestor state.

## Runnable example

```cpp
#include <cstddef>
#include <iostream>

#include "graphs/offline_dynamic_connectivity.hpp"

int main() {
    cp::OfflineDynamicConnectivity timeline(3, 3);
    timeline.add_edge(0, 2, 0, 1);
    timeline.add_edge(1, 3, 1, 2);
    timeline.run([](std::size_t time, const auto& sets) {
        std::cout << time << ' ' << sets.components() << '\n';
    });
}
```

```text
0 2
1 1
2 2
```

## Contest edge cases

- Time zero can represent the initial graph. If event `t` deletes an edge, close its lifetime at `t` to report the state after that event.
- A lifetime can be empty. Parallel edges, overlapping lifetimes, and self-loops are safe because redundant unions leave the rollback state intact.
- With `I` lifetimes, `Q` times and `V` vertices, time is `O(V + Q + I log(Q+1) log(V+1))` plus callback work. Space is `O(V + Q + I log(Q+1))`. Finding a representative or component size in a callback costs `O(log(V+1))`.
- [CSES Dynamic Connectivity](https://cses.fi/problemset/task/2133/) · [Complete submission](../../verification.md#cses-dynamic-connectivity)
