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
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const cp::LowestCommonAncestor paths(tree, 0);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        std::cout << paths.distance(a - 1, b - 1) << '\n';
    }
}
