// SPDX-License-Identifier: MIT
#include <iostream>

#include "mathematics/additional_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned n;
    std::cin >> n;
    std::cout << cp::multiplication_table_median(n) << '\n';
}
