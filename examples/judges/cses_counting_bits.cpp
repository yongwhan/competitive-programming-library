// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "numerical-algorithms/mask_transforms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    std::cout << cp::prefix_set_bit_count(n) << '\n';
}
