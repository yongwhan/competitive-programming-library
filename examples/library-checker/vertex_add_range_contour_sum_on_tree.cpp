// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "trees/tree_distance_sums.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<std::int64_t> values(n);
    for (auto& value : values) {
        std::cin >> value;
    }
    cp::AdjacencyList tree(n);
    for (std::size_t i = 1; i < n; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }
    cp::TreeDistanceSums sums(tree);
    for (std::size_t i = 0; i < n; ++i) {
        sums.add(i, values[i]);
    }
    for (std::size_t i = 0; i < q; ++i) {
        int type;
        std::size_t vertex;
        std::cin >> type >> vertex;
        if (type == 0) {
            std::int64_t delta;
            std::cin >> delta;
            sums.add(vertex, delta);
        } else {
            std::size_t lower, upper;
            std::cin >> lower >> upper;
            std::cout << sums.sum(vertex, lower, upper) << '\n';
        }
    }
}
