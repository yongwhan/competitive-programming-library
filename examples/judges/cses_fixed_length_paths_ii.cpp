// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "trees/centroid_decomposition.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, lower, upper;
    if (!(std::cin >> count >> lower >> upper)) return 0;
    cp::AdjacencyList tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }
    std::cout << cp::count_tree_paths_in_distance_range(tree, lower, upper) << '\n';
}
