// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "trees/lowest_common_ancestor.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) return 0;
    cp::AdjacencyList tree(count);
    for (std::size_t vertex = 1; vertex < count; ++vertex) {
        std::size_t boss;
        std::cin >> boss;
        tree[vertex].push_back(boss - 1);
        tree[boss - 1].push_back(vertex);
    }

    const cp::LowestCommonAncestor hierarchy(tree, 0);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        std::cout << hierarchy.lca(a - 1, b - 1) + 1 << '\n';
    }
}
