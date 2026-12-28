// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/modular_power.hpp"
#include "numerical-algorithms/formal_power_series.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    std::vector<std::uint32_t> coefficients(count);
    for (auto& coefficient : coefficients) {
        std::cin >> coefficient;
    }
    const auto answer = cp::invert_formal_power_series(coefficients, count);
    for (std::size_t i = 0; i < answer.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << answer[i];
    }
    std::cout << '\n';
}
