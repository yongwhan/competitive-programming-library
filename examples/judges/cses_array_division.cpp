// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/monotone_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::size_t parts;
    if (!(std::cin >> n >> parts)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::minimum_largest_partition_sum(values, parts) << '\n';
}
