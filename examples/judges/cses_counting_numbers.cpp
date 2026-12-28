// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "dynamic-programming/digit_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t a, b;
    if (!(std::cin >> a >> b)) return 0;
    const auto before = a > 0 ? cp::count_adjacent_distinct_digits(a - 1) : 0;
    std::cout << cp::count_adjacent_distinct_digits(b) - before << '\n';
}
