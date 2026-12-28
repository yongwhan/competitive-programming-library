// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/formal_power_series.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t count;
    std::uint64_t exponent;
    if (!(std::cin >> count >> exponent)) {
        return 0;
    }
    std::vector<std::uint32_t> coefficients(count);
    for (auto& coefficient : coefficients) {
        std::cin >> coefficient;
    }
    const auto answer = cp::pow_formal_power_series(coefficients, exponent, count);
    for (std::size_t i = 0; i < answer.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << answer[i];
    }
    std::cout << '\n';
}
