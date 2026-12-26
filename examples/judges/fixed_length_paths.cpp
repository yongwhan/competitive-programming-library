// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "trees/centroid_decomposition.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, distance;
    if (!(std::cin >> vertices >> distance)) {
        return 0;
    }
    cp::AdjacencyList tree(vertices);
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        --a;
        --b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }
    std::cout << cp::count_tree_paths_at_distance(tree, distance) << '\n';
}
