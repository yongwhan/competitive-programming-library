// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/subset_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> input(std::size_t{1} << n);
    for (auto& value : input) std::cin >> value;
    const auto result = cp::log_set_power_series(input);
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i] << (i + 1 == result.size() ? '\n' : ' ');
    }
}
