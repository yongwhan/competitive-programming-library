// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "dynamic-programming/counting_recurrences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, target;
    if (!(std::cin >> n >> target)) return 0;
    std::vector<std::size_t> coins(n);
    for (auto& coin : coins) std::cin >> coin;
    std::cout << cp::coin_sum_count<1'000'000'007>(target, std::move(coins), false) << '\n';
}
