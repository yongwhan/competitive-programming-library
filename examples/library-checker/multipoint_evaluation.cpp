// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/multipoint_evaluation.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) {
        return 0;
    }
    std::vector<std::uint32_t> polynomial(n), points(m);
    for (auto& coefficient : polynomial) {
        std::cin >> coefficient;
    }
    for (auto& point : points) {
        std::cin >> point;
    }
    const auto values = cp::multipoint_evaluation(polynomial, points);
    for (std::size_t i = 0; i < m; ++i) {
        std::cout << values[i] << (i + 1 == m ? '\n' : ' ');
    }
}
