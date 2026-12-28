// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/additional_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t budget;
    std::cin >> budget;
    std::cout << cp::last_number_with_digit_budget(budget) << '\n';
}
