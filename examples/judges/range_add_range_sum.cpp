// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/range_add_sum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }
    cp::RangeAddSum tree{std::vector<std::int64_t>(count)};
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t first, last;
        std::cin >> type >> first >> last;
        if (type == 0) {
            std::int64_t delta;
            std::cin >> delta;
            tree.add(first - 1, last, delta);
        } else {
            std::cout << tree.sum(first - 1, last) << '\n';
        }
    }
}
