// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/subset_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned bits;
    if (!(std::cin >> bits)) {
        return 0;
    }
    const auto n = std::size_t{1} << bits;
    std::vector<std::uint32_t> a(n), b(n);
    for (auto& value : a) {
        std::cin >> value;
    }
    for (auto& value : b) {
        std::cin >> value;
    }
    const auto result = cp::subset_convolution(a, b);
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << result[i] << (i + 1 == n ? '\n' : ' ');
    }
}
