// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string bits;
    if (!(std::cin >> bits)) return 0;
    std::vector<std::uint32_t> values;
    values.reserve(bits.size());
    for (char bit : bits) values.push_back(bit - '0');
    const std::vector<std::uint32_t> reversed(values.rbegin(), values.rend());
    const auto counts = cp::convolve_mod(values, reversed);
    for (std::size_t i = 1; i < bits.size(); ++i) {
        std::cout << counts[bits.size() - 1 + i] << (i + 1 == bits.size() ? '\n' : ' ');
    }
}
