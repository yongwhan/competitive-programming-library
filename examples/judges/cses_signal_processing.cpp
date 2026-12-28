// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::uint32_t> signal(n), mask(m);
    for (auto& value : signal) std::cin >> value;
    for (auto& value : mask) std::cin >> value;
    std::reverse(mask.begin(), mask.end());
    const auto result = cp::convolve_bounded_nonnegative(signal, mask);
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i] << (i + 1 == result.size() ? '\n' : ' ');
    }
}
