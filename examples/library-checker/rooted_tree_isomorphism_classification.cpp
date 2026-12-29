// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "trees/tree_isomorphism.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    cp::AdjacencyList tree(count);
    for (std::size_t vertex = 1; vertex < count; ++vertex) {
        std::size_t parent;
        std::cin >> parent;
        tree[parent].push_back(vertex);
        tree[vertex].push_back(parent);
    }

    const auto classes = cp::classify_rooted_subtrees(tree, 0);
    std::cout << classes.count << '\n';
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        std::cout << classes.class_id[vertex] << (vertex + 1 == count ? '\n' : ' ');
    }
}
