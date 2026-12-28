// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "data-structures/order_update_metrics.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::size_t m;
    std::cin >> text >> m;
    cp::BinaryRunTracker tracker(text);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t position;
        std::cin >> position;
        if (i != 0) std::cout << ' ';
        std::cout << tracker.flip(position - 1);
    }
    std::cout << '\n';
}
