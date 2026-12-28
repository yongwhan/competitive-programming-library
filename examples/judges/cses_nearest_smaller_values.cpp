// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/monotone_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto result = cp::nearest_previous_smaller(values);
    for (std::size_t i = 0; i < n; ++i) std::cout << result[i] << (i + 1 == n ? '\n' : ' ');
}
