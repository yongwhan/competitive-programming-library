// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/modular_matrix.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t size;
    std::uint64_t exponent;
    if (!(std::cin >> size >> exponent)) {
        return 0;
    }
    cp::ModularMatrix<998'244'353> base(size);
    for (std::size_t i = 0; i < size; ++i) {
        for (std::size_t j = 0; j < size; ++j) {
            std::cin >> base(i, j);
        }
    }
    const auto power = base.pow(exponent);
    for (std::size_t i = 0; i < size; ++i) {
        for (std::size_t j = 0; j < size; ++j) {
            if (j != 0) {
                std::cout << ' ';
            }
            std::cout << power(i, j);
        }
        std::cout << '\n';
    }
}
