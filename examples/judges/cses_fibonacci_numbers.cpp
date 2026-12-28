// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_matrix.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    cp::ModularMatrix<1'000'000'007> transition(2);
    transition(0, 0) = transition(1, 0) = transition(0, 1) = 1;
    std::cout << transition.pow(n)(0, 1) << '\n';
}
