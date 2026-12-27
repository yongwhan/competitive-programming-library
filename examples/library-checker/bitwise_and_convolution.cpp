// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "numerical-algorithms/bitwise_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned bits;
    if (!(std::cin >> bits)) {
        return 0;
    }
    const std::size_t length = std::size_t{1} << bits;
    std::vector<std::uint32_t> a(length), b(length);
    for (auto& value : a) {
        std::cin >> value;
    }
    for (auto& value : b) {
        std::cin >> value;
    }
    const auto result = cp::bitwise_convolution(
        std::move(a), std::move(b), cp::BitwiseConvolution::And);
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << result[i];
    }
    std::cout << '\n';
}
