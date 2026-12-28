// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"
#include "trees/heavy_light.hpp"
#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    std::vector<std::int64_t> values(vertices);
    for (auto& value : values) {
        std::cin >> value;
    }
    cp::AdjacencyList tree(vertices);
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t parent;
        std::cin >> parent;
        tree[i].push_back(parent);
        tree[parent].push_back(i);
    }
    const cp::HeavyLight paths(tree, 0);
    cp::FenwickTree sums(vertices);
    for (std::size_t i = 0; i < vertices; ++i) {
        sums.add(paths.position(i), values[i]);
    }

    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t vertex;
        std::cin >> type >> vertex;
        if (type == 0) {
            std::int64_t delta;
            std::cin >> delta;
            sums.add(paths.position(vertex), delta);
        } else {
            const auto [begin, end] = paths.subtree(vertex);
            std::cout << sums.range_sum(begin, end) << '\n';
        }
    }
}
