// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/xor_basis.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, k;
    if (!(std::cin >> n >> k)) return 0;
    cp::XorBasis basis;
    for (std::size_t i = 0; i < n; ++i) {
        std::uint32_t value;
        std::cin >> value;
        basis.insert(value);
    }
    const auto answer = basis.smallest_subset_xors(k);
    for (std::size_t i = 0; i < answer.size(); ++i) {
        std::cout << answer[i] << (i + 1 == answer.size() ? '\n' : ' ');
    }
}
