// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/knapsack.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, budget;
    if (!(std::cin >> n >> budget)) {
        return 0;
    }
    std::vector<cp::KnapsackItem> books(n);
    for (auto& book : books) {
        std::cin >> book.weight;
    }
    for (auto& book : books) {
        std::cin >> book.value;
    }
    std::cout << cp::knapsack_01(budget, books)[budget] << '\n';
}
