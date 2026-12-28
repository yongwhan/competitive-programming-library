// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/partition_optimization.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::isotonic_l1_cost(values) << '\n';
}
