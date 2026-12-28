// SPDX-License-Identifier: MIT
#include <algorithm>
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
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const cp::HeavyPathLayout layout(tree, 0);
    for (std::size_t v = 0; v < count; ++v) {
        const auto [begin, end] = layout.subtree(v);
        auto largest = count - (end - begin);
        for (const auto to : tree[v]) {
            if (to != layout.parent(v)) {
                const auto [left, right] = layout.subtree(to);
                largest = std::max(largest, right - left);
            }
        }
        if (largest <= count / 2) {
            std::cout << v + 1 << '\n';
            return 0;
        }
    }
}
