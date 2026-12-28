// SPDX-License-Identifier: MIT
#include <iostream>
#include <array>
#include <cstddef>

#include "graphs/rectangular_hamilton_path.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int cases;
    std::cin >> cases;
    while (cases-- > 0) {
        int rows, cols;
        std::array<int, 2> start, finish;
        std::cin >> rows >> cols >> start[0] >> start[1] >> finish[0] >> finish[1];
        for (auto& coordinate : start) --coordinate;
        for (auto& coordinate : finish) --coordinate;
        const auto path = cp::rectangular_hamilton_path(rows, cols, start, finish);
        if (!path) {
            std::cout << "NO\n";
            continue;
        }
        std::cout << "YES\n";
        for (std::size_t i = 1; i < path->size(); ++i) {
            const auto previous = (*path)[i - 1], next = (*path)[i];
            if (next[0] != previous[0]) std::cout << (next[0] > previous[0] ? 'D' : 'U');
            else std::cout << (next[1] > previous[1] ? 'R' : 'L');
        }
        std::cout << '\n';
    }
}
