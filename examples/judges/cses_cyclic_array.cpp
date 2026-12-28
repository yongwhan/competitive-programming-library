// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/interval_array_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::uint64_t limit;
    std::cin >> n >> limit;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::minimum_circular_sum_segments(values, limit) << '\n';
}
