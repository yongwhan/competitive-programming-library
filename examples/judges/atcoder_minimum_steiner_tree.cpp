// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "trees/virtual_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, k;
    if (!(std::cin >> n >> k)) {
        return 0;
    }
    cp::AdjacencyList tree(n);
    for (std::size_t i = 1; i < n; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }
    std::vector<std::size_t> terminals(k);
    for (auto& vertex : terminals) {
        std::cin >> vertex;
        --vertex;
    }

    const auto compressed = cp::build_virtual_tree(cp::HeavyLight(tree, 0), std::move(terminals));
    std::size_t answer = 1;
    for (const auto& vertex : compressed.vertices) {
        answer += vertex.distance;
    }
    std::cout << answer << '\n';
}
