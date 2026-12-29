// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "numerical-algorithms/polynomial_summation.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    const auto count = n + 1;
    const auto result = cp::bernoulli_numbers(count);
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i] << (i + 1 == result.size() ? '\n' : ' ');
    }
}
