// SPDX-License-Identifier: MIT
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
    std::cout << cp::maximum_subarray_xor(values) << '\n';
}
