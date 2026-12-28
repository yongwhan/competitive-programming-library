// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/formal_series_composition.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    std::vector<std::uint32_t> coefficients(count);
    for (auto& term : coefficients) {
        std::cin >> term;
    }
    std::vector<std::uint32_t> inner(count);
    for (auto& term : inner) {
        std::cin >> term;
    }
    const auto result = cp::compose_formal_power_series(coefficients, inner, count);

    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << result[i];
    }
    std::cout << '\n';
}
