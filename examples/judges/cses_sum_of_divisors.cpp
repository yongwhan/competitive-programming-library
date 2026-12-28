// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/divisibility_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::int64_t n;
    if (!(std::cin >> n)) return 0;
    std::cout << cp::summatory_divisors_mod(n, 1'000'000'007) << '\n';
}
