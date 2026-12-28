// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/counting_recurrences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    std::vector<std::size_t> heights(t);
    for (auto& height : heights) std::cin >> height;
    const auto counts = cp::two_column_tower_counts<1'000'000'007>(
        *std::max_element(heights.begin(), heights.end()));
    for (auto height : heights) std::cout << counts[height] << '\n';
}
