// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/multipoint_evaluation.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> coefficients(n), points(n);
    for (auto& value : coefficients) std::cin >> value;
    for (auto& point : points) std::cin >> point;
    const auto result = cp::monomial_to_newton_basis(coefficients, points);
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << result[i] << (i + 1 == n ? '\n' : ' ');
    }
}
