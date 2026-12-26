// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/binomial.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n, k;
    while (std::cin >> n >> k && (n != 0 || k != 0)) {
        // UVa 369 guarantees that the result fits in a signed 32-bit integer.
        const auto count = cp::binomial(n, k);
        std::cout << n << " things taken " << k << " at a time is " << *count << " exactly.\n";
    }
}
