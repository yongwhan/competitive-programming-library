// SPDX-License-Identifier: MIT
#include <iostream>
#include <vector>

#include "trees/cartesian_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    std::vector<int> values(count);
    for (auto& value : values) {
        std::cin >> value;
    }
    const auto parent = cp::cartesian_tree_parents(values);
    for (std::size_t i = 0; i < count; ++i) {
        std::cout << parent[i] << (i + 1 == count ? '\n' : ' ');
    }
}
