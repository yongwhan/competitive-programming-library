// SPDX-License-Identifier: MIT
#include <iostream>

#include "dynamic-programming/digit_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned n;
    if (!(std::cin >> n)) return 0;
    std::cout << cp::minimum_digit_subtractions(n) << '\n';
}
