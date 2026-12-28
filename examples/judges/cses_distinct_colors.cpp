// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"
#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    std::vector<int> color(count);
    for (auto& value : color) std::cin >> value;

    std::vector<std::vector<std::size_t>> tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const cp::HeavyPathLayout layout(tree, 0);
    auto palette = color;
    std::sort(palette.begin(), palette.end());
    palette.erase(std::unique(palette.begin(), palette.end()), palette.end());
    std::vector<std::size_t> first_position(palette.size(), count);
    cp::FenwickTree first_occurrences(count);
    std::vector<std::int64_t> answer(count);
    for (auto i = count; i-- > 0;) {
        const auto vertex = layout.vertex_at(i);
        const auto id = std::lower_bound(palette.begin(), palette.end(), color[vertex]) - palette.begin();
        auto& previous = first_position[id];
        if (previous != count) first_occurrences.add(previous, -1);
        previous = i;
        first_occurrences.add(i, 1);
        // Exactly the first suffix occurrence of each color is marked.
        answer[vertex] = first_occurrences.prefix_sum(layout.subtree(vertex).second);
    }
    for (std::size_t i = 0; i < count; ++i) {
        std::cout << answer[i] << (i + 1 == count ? '\n' : ' ');
    }
}
