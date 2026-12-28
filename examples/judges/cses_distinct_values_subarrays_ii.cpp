// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/subarray_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::size_t limit;
    if (!(std::cin >> n >> limit)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::subarrays_at_most_distinct(values, limit) << '\n';
}
