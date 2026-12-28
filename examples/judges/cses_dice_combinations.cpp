// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "dynamic-programming/counting_recurrences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t target;
    if (!(std::cin >> target)) return 0;
    std::cout << cp::coin_sum_count<1'000'000'007>(target, {1, 2, 3, 4, 5, 6}, true) << '\n';
}
