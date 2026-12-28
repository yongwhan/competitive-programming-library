// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "numerical-algorithms/xor_pyramid.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, row;
    if (!(std::cin >> n >> row)) return 0;
    std::vector<std::uint32_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto result = cp::xor_pyramid_row(std::move(values), row);
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i] << (i + 1 == result.size() ? '\n' : ' ');
    }
}
