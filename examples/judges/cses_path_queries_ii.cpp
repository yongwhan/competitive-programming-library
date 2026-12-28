// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>

#include "data-structures/segment_tree.hpp"
#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) return 0;
    std::vector<int> values(count);
    for (auto& value : values) std::cin >> value;

    std::vector<std::vector<std::size_t>> tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const cp::HeavyPathLayout layout(tree, 0);
    std::vector<int> flat(count);
    for (std::size_t i = 0; i < count; ++i) flat[i] = values[layout.vertex_at(i)];
    const auto maximum = [](int a, int b) { return std::max(a, b); };
    constexpr auto identity = std::numeric_limits<int>::lowest();
    cp::SegmentTree ranges(flat, identity, maximum);
    bool first = true;
    for (std::size_t i = 0; i < queries; ++i) {
        int kind;
        std::size_t vertex;
        std::cin >> kind >> vertex;
        --vertex;
        if (kind == 1) {
            int value;
            std::cin >> value;
            ranges.set(layout.position(vertex), value);
        } else {
            std::size_t other;
            std::cin >> other;
            int answer = identity;
            layout.for_each_range(vertex, other - 1, false, [&](std::size_t begin, std::size_t end) {
                answer = std::max(answer, ranges.fold(begin, end));
            });
            if (!first) std::cout << ' ';
            first = false;
            std::cout << answer;
        }
    }
    std::cout << '\n';
}
