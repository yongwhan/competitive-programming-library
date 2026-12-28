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
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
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
            std::size_t other;
            std::cin >> other;
            std::int64_t answer = 0;
            paths.for_each_path_segment(vertex, other, false, [&](cp::HeavyLight::Segment segment) {
                answer += sums.range_sum(segment.begin, segment.end);
            });
            std::cout << answer << '\n';
        }
    }
}
