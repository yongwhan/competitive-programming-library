# Reconstruct trees from codes and traversals

[Header source](../../../include/trees/tree_reconstruction.hpp) · [All reference guides](../../headers.md)

Decode a Prüfer code or reconstruct postorder from preorder and inorder.

## API

- `decode_prufer(code)` returns undirected edges on zero-based labels 0 through code.size()+1.
- `binary_tree_postorder(preorder, inorder)` returns the postorder for valid input traversals using distinct zero-based labels.

## Correctness sketch

A label’s degree is its frequency in the Prüfer code plus one. Repeatedly emit the smallest available leaf’s edge to the next code label, then connect the last two leaves. In a binary tree, the root starts its preorder interval and splits the inorder interval. Iterate the resulting intervals in root-right-left order and reverse the output.

## Runnable example

```cpp
#include <iostream>

#include "trees/tree_reconstruction.hpp"

int main() {
    const auto edges = cp::decode_prufer({1, 1});
    std::cout << edges.size() << '\n';
    for (auto v : cp::binary_tree_postorder({1, 0, 2}, {0, 1, 2})) std::cout << v << '\n';
}
```

```text
3
0
2
1
```

## Contest edge cases

Prüfer decoding takes O(n log(n+1)) time. Postorder reconstruction is O(n) and does not use the process stack, even for a straight chain.
