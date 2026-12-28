// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "dynamic-programming/grid_histogram_distribution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::int64_t> first(n), second(n);
    for (auto& value : first) std::cin >> value;
    for (auto& value : second) std::cin >> value;
    std::cout << cp::two_row_coin_redistribution_cost(first, second) << '\n';
}
