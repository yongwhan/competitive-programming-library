// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }
    cp::FenwickTree tree(count);
    for (std::size_t i = 0; i < count; ++i) {
        std::int64_t value;
        std::cin >> value;
        tree.add(i, value);
    }
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t first;
        std::cin >> type >> first;
        if (type == 0) {
            std::int64_t delta;
            std::cin >> delta;
            tree.add(first, delta);
        } else {
            std::size_t end;
            std::cin >> end;
            std::cout << tree.range_sum(first, end) << '\n';
        }
    }
}
