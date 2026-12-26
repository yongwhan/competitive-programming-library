// SPDX-License-Identifier: MIT
#include <iostream>

#include "trees/lowest_common_ancestor.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    cp::AdjacencyList tree(vertices);
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t parent;
        std::cin >> parent;
        tree[i].push_back(parent);
        tree[parent].push_back(i);
    }
    const cp::LowestCommonAncestor ancestors(tree, 0);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        std::cout << ancestors.lca(a, b) << '\n';
    }
}
