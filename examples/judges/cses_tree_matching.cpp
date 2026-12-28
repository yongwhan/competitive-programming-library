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
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const cp::HeavyPathLayout layout(tree, 0);
    std::vector<bool> matched(count);
    std::size_t answer = 0;
    for (auto i = count; i-- > 1;) {
        const auto vertex = layout.vertex_at(i);
        const auto parent = layout.parent(vertex);
        // In the remaining tree an unmatched vertex has only its parent available.
        if (!matched[vertex] && !matched[parent]) {
            matched[vertex] = matched[parent] = true;
            ++answer;
        }
    }
    std::cout << answer << '\n';
}
