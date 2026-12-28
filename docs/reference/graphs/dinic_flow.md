# Dinic maximum flow

[Header source](../../../include/graphs/dinic_flow.hpp) · [All reference guides](../../headers.md)

Send flow through a directed capacitated network and inspect its remaining residual arcs.

## API

- Construct `cp::DinicFlow(n)` and add arcs with `add_arc(u, v, capacity)`.
- Call `send(s, t, limit)` to send up to the supplied amount. The default limit is the largest unsigned 64-bit capacity.
- Each call updates the residual network. Further calls can send additional flow or return zero.
- `levels(s)` returns residual distances from s. An unreachable vertex has level −1.

## Correctness sketch

A breadth-first search builds the layers of shortest residual paths. An iterative walk sends blocking flow through those layers. When a layer cannot reach the sink, its incoming paths can backtrack. Once the sink is unreachable, the residual graph certifies a maximum flow.

## Runnable example

```cpp
#include <iostream>
#include "graphs/dinic_flow.hpp"

int main() {
    cp::DinicFlow flow(3);
    flow.add_arc(0, 1, 7);
    flow.add_arc(1, 2, 4);
    std::cout << flow.send(0, 2) << '\n';
}
```

```text
4
```

## Contest edge cases

- A disconnected source and sink yield zero.
- Give parallel arcs separate calls to `add_arc`.
- Vertex IDs and pairs of arc IDs must fit in an `int`. Capacities and the reported amount must fit in an unsigned 64-bit integer.
