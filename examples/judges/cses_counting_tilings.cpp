// SPDX-License-Identifier: MIT
#include <iostream>

#include "dynamic-programming/domino_tilings.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::cout << cp::domino_tiling_count<1'000'000'007>(n, m) << '\n';
}
