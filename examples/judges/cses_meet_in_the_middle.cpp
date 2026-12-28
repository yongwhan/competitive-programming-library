// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "introductory/exhaustive_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::int64_t target;
    if (!(std::cin >> n >> target)) return 0;
    std::vector<std::int64_t> weights(n);
    for (auto& weight : weights) std::cin >> weight;
    std::cout << cp::count_subsets_with_sum(weights, target) << '\n';
}
