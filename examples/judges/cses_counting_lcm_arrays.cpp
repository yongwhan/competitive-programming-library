// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/additional_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cases;
    std::cin >> cases;
    while (cases-- > 0) {
        std::uint64_t n;
        std::uint32_t k;
        std::cin >> n >> k;
        std::cout << cp::adjacent_lcm_array_count<1'000'000'007>(n, k) << '\n';
    }
}
