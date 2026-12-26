# Link-cut tree

[Header source](../../../include/trees/link_cut_tree.hpp) · [All reference guides](../../headers.md)

Maintain an undirected forest with edge insertions and deletions, point assignments, and ordered path queries.

## API

- Construct `cp::LinkCutTree(values, identity, combine)`. The vertices are zero-based and initially isolated. The binary operation must be associative, with `identity` neutral on both sides.
- `link(u, v)` inserts an edge between different components and returns whether it succeeded. `cut(u, v)` removes an existing direct edge and returns whether it succeeded.
- `connected(u, v)` checks component membership. `set(v, value)` replaces one vertex value. `path_fold(u, v)` returns an optional result in order from `u` to `v`, including both endpoints. Disconnected endpoints yield an empty optional.

## Correctness sketch

Auxiliary splay trees store preferred paths in path order. Exposing a vertex exchanges preferred children until its represented root-to-vertex path forms one auxiliary tree. Rerooting at `u` reverses this exposed path, and then exposing `v` isolates the path from `u` to `v`. Each node stores both fold orders so a lazy reversal can swap them with its children. At a cut, the exposed path contains exactly the two endpoints if and only if the endpoints are directly adjacent.

## Runnable example

Start with the path `0–1–2` and isolated vertex 3. Replace edge `1–2` with `1–3` and `3–2`. Both directions cover the same vertices, and concatenation shows their different orders.

```cpp
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "trees/link_cut_tree.hpp"

int main() {
    const std::vector<std::string> values{"A", "B", "C", "D"};
    cp::LinkCutTree forest(values, std::string{}, std::plus<>{});
    forest.link(0, 1);
    forest.link(1, 2);
    std::cout << forest.path_fold(0, 2).value() << '\n';

    forest.cut(1, 2);
    forest.link(1, 3);
    forest.link(3, 2);
    std::cout << forest.path_fold(0, 2).value() << '\n';
    std::cout << forest.path_fold(2, 0).value() << '\n';
}
```

```text
ABC
ABDC
CDBA
```

## Contest edge cases

- Operations take amortized `O(log n)` time with constant-time value operations and `O(n)` space. Splaying and propagation use iterative traversal. Individual operations can exceed the amortized bound.
- Linking a vertex to itself or forming a cycle fails. Cutting a nonedge fails. A path from a vertex to itself folds just that vertex.
- Queries can change the auxiliary trees. Use a sufficiently wide value type for sums with repeated updates. [Library Checker adapter](../../../examples/library-checker/dynamic_tree_vertex_add_path_sum.cpp)
