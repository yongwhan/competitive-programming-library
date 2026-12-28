// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"
#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) return 0;
    std::vector<std::int64_t> values(count);
    for (auto& value : values) std::cin >> value;

    std::vector<std::vector<std::size_t>> tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    // A vertex contributes to the root path of every vertex in its subtree.
    const cp::HeavyPathLayout layout(tree, 0);
    std::vector<std::int64_t> difference(count + 1);
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        const auto [begin, end] = layout.subtree(vertex);
        difference[begin] += values[vertex];
        difference[end] -= values[vertex];
    }
    cp::FenwickTree sums(difference);
    for (std::size_t i = 0; i < queries; ++i) {
        int kind;
        std::size_t vertex;
        std::cin >> kind >> vertex;
        --vertex;
        const auto [begin, end] = layout.subtree(vertex);
        if (kind == 1) {
            std::int64_t value;
            std::cin >> value;
            const auto delta = value - values[vertex];
            sums.add(begin, delta);
            sums.add(end, -delta);
            values[vertex] = value;
        } else {
            std::cout << sums.prefix_sum(begin + 1) << '\n';
        }
    }
}
