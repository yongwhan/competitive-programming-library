// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "introductory/grid_constructions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    const auto distances = cp::corner_knight_distances(n);
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            std::cout << distances[static_cast<std::size_t>(r) * n + c] << (c + 1 == n ? '\n' : ' ');
        }
    }
}
