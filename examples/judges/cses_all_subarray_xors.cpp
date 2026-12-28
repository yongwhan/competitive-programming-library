// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/xor_subarrays.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto result = cp::distinct_subarray_xors(values);
    std::cout << result.size() << '\n';
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i] << (i + 1 == result.size() ? '\n' : ' ');
    }
}
