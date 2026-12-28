// SPDX-License-Identifier: MIT
#include <iostream>
#include "mathematics/prime_binomial.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned children, apples;
    if (!(std::cin >> children >> apples)) return 0;
    const auto slots = children + apples - 1;
    const cp::PrimeBinomial table(1'000'000'007, slots);
    std::cout << table.choose(slots, children - 1) << '\n';
}
