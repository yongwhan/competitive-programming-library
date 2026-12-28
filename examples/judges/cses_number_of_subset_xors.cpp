// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/xor_basis.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    cp::XorBasis basis;
    for (int i = 0; i < n; ++i) {
        std::uint32_t value;
        std::cin >> value;
        basis.insert(value);
    }
    std::cout << basis.distinct_count() << '\n';
}
