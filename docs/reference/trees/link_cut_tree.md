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
- To enable updates, pass a [lazy action](../data-structures/lazy_action.md) as the fourth constructor argument. `apply_path(u, v, action)` updates every vertex on the path, including both endpoints. It returns false for disconnected endpoints and preserves the component root.

## Correctness sketch

Auxiliary splay trees store preferred paths in path order. Exposing a vertex exchanges preferred children until its represented root-to-vertex path forms one auxiliary tree. Rerooting at `u` reverses this exposed path, and then exposing `v` isolates the path from `u` to `v`. Each node stores both fold orders so a lazy reversal can swap them with its children. At a cut, the exposed path contains exactly the two endpoints if and only if the endpoints are directly adjacent.

For rooted operations, exposing a vertex puts all its ancestors on the left. Detaching that left subtree removes just the represented edge to the vertex's parent. After exposing `u`, the final splice while exposing `v` occurs where the two root paths first meet, which is their lowest common ancestor.

A path update maps the value and both fold orders of the exposed auxiliary tree using its vertex count. Splaying pushes the pending action before rotating or replacing preferred children. The auxiliary tree contains only vertices on the exposed path, so off-path branches keep their values.

## Runnable example

Start with the path `0–1–2` and isolated vertex 3. Apply `2x + 1` to the path from 0 to 2, then add 4 from 2 to 1. The path values are now 3, 9, and 11. Move vertex 2 next to vertex 3 and query the new path sum.

```cpp
#include <functional>
#include <iostream>
#include <vector>

#include "trees/link_cut_tree.hpp"

struct Affine {
    long long multiplier;
    long long offset;
};

int main() {
    const auto update = cp::make_lazy_action<Affine>(
        [](Affine action, long long sum, std::size_t length) {
            return action.multiplier * sum + action.offset * static_cast<long long>(length);
        },
        [](Affine newer, Affine older) {
            return Affine{newer.multiplier * older.multiplier,
                          newer.multiplier * older.offset + newer.offset};
        });

    cp::LinkCutTree forest(std::vector<long long>{1, 2, 3, 4}, 0LL, std::plus<>{}, update);
    forest.link(0, 1);
    forest.link(1, 2);
    forest.apply_path(0, 2, {2, 1});
    forest.apply_path(2, 1, {1, 4});
    std::cout << forest.path_fold(0, 2).value() << '\n';

    forest.cut(1, 2);
    forest.link(2, 3);
    std::cout << forest.path_fold(2, 3).value() << '\n';
}
```

```text
23
15
```

## Contest edge cases

- Appending an isolated vertex takes amortized constant time with constant-time value operations. Tree operations take amortized `O(log n)` time with constant-time value operations and `O(n)` space. Splaying and propagation use iterative traversal. Individual operations can exceed the amortized bound.
- Linking a vertex to itself or forming a cycle fails. Cutting a nonedge fails. A path from a vertex to itself folds just that vertex.
- Queries can change the auxiliary trees. Use a sufficiently wide value type for sums with repeated updates. [Library Checker path-sum adapter](../../../examples/library-checker/dynamic_tree_vertex_add_path_sum.cpp) · [SPOJ DYNALCA adapter](../../../examples/judges/dynamic_lca.cpp)
- An enabled path update takes amortized `O(log n)` time with constant-time callbacks. Each vertex on the path is updated once, including on a singleton path. [Luogu Tree II adapter](../../../examples/judges/tree_path_affine_sum.cpp)
