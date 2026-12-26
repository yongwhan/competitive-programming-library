# Rollback disjoint set

[Header source](../../../include/data-structures/rollback_disjoint_set.hpp) · [All reference guides](../../headers.md)

Use for offline connectivity when a traversal needs to add edges on entry and undo them on exit.

## API

- `cp::RollbackDisjointSet(count)` starts with singleton components. `unite(a, b)` reports whether it merged roots.
- `find(x)` gives the current representative. Compare two representatives for connectivity. `component_size(x)` and `components()` report the current sizes and count.
- `snapshot()` records the current history depth. `rollback(snapshot)` reverses merges until that depth.

## Correctness sketch

Union by size changes one root pointer, one root size, and the component count. The history records the attached root. Undoing merges in reverse order restores its parent and the old size and count. A read-only `find` leaves that history sufficient; union by size keeps tree height logarithmic.

## Runnable example

A temporary edge joins element 2 to the first component. Rolling back retains the earlier edge.

```cpp
#include <iostream>

#include "data-structures/rollback_disjoint_set.hpp"

int main() {
    cp::RollbackDisjointSet sets(4);
    sets.unite(0, 1);
    const auto saved = sets.snapshot();
    sets.unite(1, 2);
    std::cout << sets.component_size(0) << ' ' << sets.components() << '\n';
    sets.rollback(saved);
    std::cout << sets.component_size(0) << ' ' << sets.components() << '\n';
}
```

```text
3 2
2 3
```

## Contest edge cases

- Snapshots identify ancestors in the active history. After switching branches, an old token at the same depth can refer to a different state.
- A redundant union records no merge. Roll back to a snapshot rather than counting all attempted unions.
- Store a snapshot on entry to each node of a version tree, and restore it before visiting a sibling.
