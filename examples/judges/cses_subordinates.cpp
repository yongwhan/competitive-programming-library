// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    std::vector<std::vector<std::size_t>> tree(count);
    for (std::size_t vertex = 1; vertex < count; ++vertex) {
        std::size_t boss;
        std::cin >> boss;
        tree[vertex].push_back(boss - 1);
        tree[boss - 1].push_back(vertex);
    }

    const cp::HeavyPathLayout layout(tree, 0);
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        const auto [begin, end] = layout.subtree(vertex);
        std::cout << end - begin - 1 << (vertex + 1 == count ? '\n' : ' ');
    }
}
