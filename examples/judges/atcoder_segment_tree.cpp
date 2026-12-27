// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<int> values(n);
    for (auto& value : values) {
        std::cin >> value;
    }
    const auto maximum = [](int a, int b) { return std::max(a, b); };
    cp::SegmentTree tree(values, std::numeric_limits<int>::min(), maximum);
    for (std::size_t k = 0; k < q; ++k) {
        int type, argument;
        std::size_t start;
        std::cin >> type >> start >> argument;
        --start;
        if (type == 1) {
            tree.set(start, argument);
        } else if (type == 2) {
            std::cout << tree.fold(start, static_cast<std::size_t>(argument)) << '\n';
        } else {
            const auto below = [argument](int value) { return value < argument; };
            std::cout << tree.max_right(start, below) + 1 << '\n';
        }
    }
}
