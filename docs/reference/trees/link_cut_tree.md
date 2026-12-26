# Link-cut tree

[Header source](../../../include/trees/link_cut_tree.hpp) · [All reference guides](../../headers.md)

Maintain a dynamic forest with ordered path folds and rooted queries and updates.

## API

- Construct `cp::LinkCutTree(values, identity, combine)`. The vertices are zero-based and initially isolated. The binary operation must be associative, with `identity` neutral on both sides.
- `link(u, v)` joins different components with an edge and keeps the root of `v`'s component. `cut(u, v)` removes a direct edge and roots the two resulting components at their respective endpoints. Both return whether the operation succeeded.
- `link_root(child, parent)` requires `child` to be the root of a different component. `cut_parent(vertex)` detaches the subtree at `vertex` and makes it a root. Both return false if their precondition fails.
- `reroot(vertex)` makes that vertex the root. `root(vertex)` reads the current root. `parent(vertex)` returns an optional parent. `lca(u, v)` returns an empty optional for different components. `is_ancestor(u, v)` includes equality.
- `add_vertex(value)` appends an isolated vertex and returns its new zero-based index. Existing indices remain valid.
- `connected(u, v)` checks component membership. `set(v, value)` replaces one vertex value. `path_fold(u, v)` returns an optional result in order from `u` to `v`, including both endpoints. Disconnected endpoints yield an empty optional. The fold preserves the current root.

## Correctness sketch

Auxiliary splay trees store preferred paths in path order. Exposing a vertex exchanges preferred children until its represented root-to-vertex path forms one auxiliary tree. Rerooting at `u` reverses this exposed path, and then exposing `v` isolates the path from `u` to `v`. Each node stores both fold orders so a lazy reversal can swap them with its children. At a cut, the exposed path contains exactly the two endpoints if and only if the endpoints are directly adjacent.

For rooted operations, exposing a vertex puts all its ancestors on the left. Detaching that left subtree removes just the represented edge to the vertex's parent. After exposing `u`, the final splice while exposing `v` occurs where the two root paths first meet, which is their lowest common ancestor.

## Runnable example

Start with the path `0–1–2` and isolated vertex 3. Replace edge `1–2` with `1–3` and `3–2`. Both directions cover the same vertices, and concatenation shows their different orders. Then root the tree at 0. Moving the subtree at 3 from parent 1 to parent 0 changes the LCA of 1 and 2 from 1 to 0.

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

    forest.reroot(0);
    std::cout << forest.lca(1, 2).value() << '\n';
    forest.cut_parent(3);
    forest.link_root(3, 0);
    std::cout << forest.lca(1, 2).value() << '\n';
}
```

```text
ABC
ABDC
CDBA
1
0
```

## Contest edge cases

- Appending an isolated vertex takes amortized constant time with constant-time value operations. Tree operations take amortized `O(log n)` time with constant-time value operations and `O(n)` space. Splaying and propagation use iterative traversal. Individual operations can exceed the amortized bound.
- Linking a vertex to itself or forming a cycle fails. Cutting a nonedge fails. A path from a vertex to itself folds just that vertex.
- Queries can change the auxiliary trees. Use a sufficiently wide value type for sums with repeated updates. [Library Checker path-sum adapter](../../../examples/library-checker/dynamic_tree_vertex_add_path_sum.cpp) · [SPOJ DYNALCA adapter](../../../examples/judges/dynamic_lca.cpp)
