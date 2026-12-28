// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) return 0;
    std::vector<std::vector<std::size_t>> tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const cp::HeavyPathLayout layout(tree, 0);
    std::vector<std::int64_t> delta(count);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        --a;
        --b;
        const auto ancestor = layout.lca(a, b);
        ++delta[a];
        ++delta[b];
        --delta[ancestor];
        if (ancestor != 0) --delta[layout.parent(ancestor)];
    }
    for (auto i = count; i-- > 1;) {
        const auto vertex = layout.vertex_at(i);
        delta[layout.parent(vertex)] += delta[vertex];
    }
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        std::cout << delta[vertex] << (vertex + 1 == count ? '\n' : ' ');
    }
}
