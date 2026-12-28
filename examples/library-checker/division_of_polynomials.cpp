// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "numerical-algorithms/polynomial_arithmetic.hpp"

void print(const std::vector<std::uint32_t>& polynomial) {
    for (std::size_t i = 0; i < polynomial.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << polynomial[i];
    }
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, m;
    if (!(std::cin >> n >> m)) {
        return 0;
    }
    std::vector<std::uint32_t> numerator(n), denominator(m);
    for (auto& term : numerator) {
        std::cin >> term;
    }
    for (auto& term : denominator) {
        std::cin >> term;
    }
    const auto [quotient, remainder] = cp::polynomial_divmod(std::move(numerator), std::move(denominator));
    std::cout << quotient.size() << ' ' << remainder.size() << '\n';
    print(quotient);
    print(remainder);
}
