// SPDX-License-Identifier: MIT
#include <iostream>

#include "introductory/grid_constructions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned n;
    if (!(std::cin >> n)) return 0;
    for (unsigned r = 0; r < n; ++r) {
        for (unsigned c = 0; c < n; ++c) {
            std::cout << cp::mex_grid_entry(r, c) << (c + 1 == n ? '\n' : ' ');
        }
    }
}
