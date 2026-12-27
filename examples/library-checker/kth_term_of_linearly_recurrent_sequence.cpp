// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/linear_recurrence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t d;
    std::uint64_t k;
    if (!(std::cin >> d >> k)) return 0;
    std::vector<std::uint32_t> terms(d), coefficients(d);
    for (auto& x : terms) std::cin >> x;
    for (auto& x : coefficients) std::cin >> x;
    std::cout << cp::linear_recurrence_term(terms, coefficients, k) << '\n';
}
