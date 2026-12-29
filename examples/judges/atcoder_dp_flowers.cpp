// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    std::vector<std::size_t> heights(count);
    for (auto& height : heights) {
        std::cin >> height;
        --height;
    }

    cp::SegmentTree best(std::vector<std::int64_t>(count), std::int64_t{0},
                         [](auto a, auto b) { return std::max(a, b); });
    for (const auto height : heights) {
        std::int64_t beauty;
        std::cin >> beauty;
        best.set(height, beauty + best.fold(0, height));
    }
    std::cout << best.fold(0, count) << '\n';
}
