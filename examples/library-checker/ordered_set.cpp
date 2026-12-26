// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "data-structures/splay_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }
    cp::SplayTree<std::int64_t> set;
    for (std::size_t i = 0; i < count; ++i) {
        std::int64_t value;
        std::cin >> value;
        set.insert(value);
    }

    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::int64_t value;
        std::cin >> type >> value;
        switch (type) {
            case 0: set.insert(value); break;
            case 1: set.erase(value); break;
            case 2: std::cout << set.kth(static_cast<std::size_t>(value - 1)).value_or(-1) << '\n'; break;
            case 3: std::cout << set.count_through(value) << '\n'; break;
            case 4: std::cout << set.floor(value).value_or(-1) << '\n'; break;
            case 5: std::cout << set.lower_bound(value).value_or(-1) << '\n'; break;
        }
    }
}
