// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/linear_recurrence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> terms(n);
    for (auto& x : terms) std::cin >> x;
    const auto coefficients = cp::find_linear_recurrence(terms);
    std::cout << coefficients.size() << '\n';
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        std::cout << (i ? " " : "") << coefficients[i];
    std::cout << '\n';
}
