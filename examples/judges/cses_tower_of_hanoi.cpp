// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "introductory/constructive_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::cout << (std::uint64_t{1} << n) - 1 << '\n';
    cp::for_each_hanoi_move(n, [](int from, int to) { std::cout << from << ' ' << to << '\n'; });
}
