// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "data-structures/order_update_metrics.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    cp::RankedStackWeights stacks(n);
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t coin;
        int side;
        std::cin >> coin >> side;
        std::cout << stacks.add(coin - 1, side == 1) << '\n';
    }
}
