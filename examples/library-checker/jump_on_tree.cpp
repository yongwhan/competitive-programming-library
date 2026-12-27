// SPDX-License-Identifier: MIT
#include <cstddef>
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
        std::size_t u, v;
        std::cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    const cp::LowestCommonAncestor paths(tree, 0);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t first, second, steps;
        std::cin >> first >> second >> steps;
        if (const auto vertex = paths.kth_on_path(first, second, steps)) {
            std::cout << *vertex << '\n';
        } else {
            std::cout << "-1\n";
        }
    }
}
