// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_matrix.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    cp::ModularMatrix<1'000'000'007> transition(6);
    for (int i = 0; i < 6; ++i) transition(0, i) = 1;
    for (int i = 1; i < 6; ++i) transition(i, i - 1) = 1;
    std::cout << transition.pow(n)(0, 0) << '\n';
}
