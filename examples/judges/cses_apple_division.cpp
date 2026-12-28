// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "introductory/exhaustive_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::int64_t> weights(n);
    for (auto& weight : weights) std::cin >> weight;
    std::cout << cp::minimum_weight_partition_difference(weights) << '\n';
}
