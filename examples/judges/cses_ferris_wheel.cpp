// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/sorted_greedy.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::int64_t capacity;
    if (!(std::cin >> n >> capacity)) return 0;
    std::vector<std::int64_t> weights(n);
    for (auto& weight : weights) std::cin >> weight;
    std::cout << cp::minimum_pair_groups(std::move(weights), capacity) << '\n';
}
