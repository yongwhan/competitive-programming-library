// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/knapsack.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, target;
    if (!(std::cin >> n >> target)) {
        return 0;
    }
    std::vector<std::size_t> denominations(n);
    for (auto& coin : denominations) {
        std::cin >> coin;
    }
    const auto answer = cp::minimum_coin_counts(target, denominations)[target];
    if (answer == cp::unreachable_coin_count) {
        std::cout << "-1\n";
    } else {
        std::cout << answer << '\n';
    }
}
