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
    std::vector<std::uint32_t> points(n), values(n);
    for (auto& point : points) std::cin >> point;
    for (auto& value : values) std::cin >> value;

    const auto coefficients = cp::polynomial_interpolation(points, values);
    for (std::size_t i = 0; i < coefficients.size(); ++i) {
        std::cout << coefficients[i] << (i + 1 == coefficients.size() ? '\n' : ' ');
    }
}
