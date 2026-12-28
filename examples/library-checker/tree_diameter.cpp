// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "trees/weighted_tree_diameter.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    std::vector<std::vector<cp::WeightedEdge>> tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::uint64_t weight;
        std::cin >> a >> b >> weight;
        tree[a].push_back({b, weight});
        tree[b].push_back({a, weight});
    }

    const auto diameter = cp::weighted_tree_diameter(tree);
    std::cout << diameter.length << ' ' << diameter.path.size() << '\n';
    for (std::size_t i = 0; i < diameter.path.size(); ++i) {
        std::cout << diameter.path[i] << (i + 1 == diameter.path.size() ? '\n' : ' ');
    }
}
