# Rollback union-find

[Header source](../../../include/data-structures/rollback_union_find.hpp) · [All reference guides](../../headers.md)

Merge components and undo merges in last-in, first-out order.

## API

- Construct `cp::RollbackUnionFind(n)` for n vertices. Vertex IDs and component sizes fit in an `int`.
- `find(v)` returns its representative. `unite(a,b)` merges distinct components and reports whether a merge occurred.
- `component_size(v)` returns the size of the component containing v.
- `snapshot()` returns the current undo position. `rollback(snapshot)` restores that ancestor state.

## Correctness sketch

Union by size keeps parent chains logarithmic. A successful merge records the losing root and its size. Rollback visits merges in reverse order, subtracting the saved size from the receiving component and restoring the losing root.

## Runnable example

```cpp
#include <iostream>
#include "data-structures/rollback_union_find.hpp"

int main() {
    cp::RollbackUnionFind sets(3);
    auto saved = sets.snapshot();
    sets.unite(0, 1);
    std::cout << sets.component_size(0) << '\n';
    sets.rollback(saved);
    std::cout << sets.component_size(0) << '\n';
}
```

```text
2
1
```

## Contest edge cases

- Snapshot positions refer to ancestors of the current state.
- Joining two vertices already in the same component leaves the snapshot position unchanged.
- Path compression would require logging additional parent changes.
