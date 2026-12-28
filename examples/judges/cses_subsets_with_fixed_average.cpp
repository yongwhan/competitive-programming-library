// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "mathematics/additional_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    int average;
    std::cin >> n >> average;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::subsets_with_average<1'000'000'007>(values, average) << '\n';
}
