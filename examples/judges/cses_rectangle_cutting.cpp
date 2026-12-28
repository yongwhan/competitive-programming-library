// SPDX-License-Identifier: MIT
#include <iostream>

#include "dynamic-programming/interval_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int a, b;
    if (!(std::cin >> a >> b)) return 0;
    std::cout << cp::minimum_rectangle_square_cuts(a, b) << '\n';
}
