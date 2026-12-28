// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/disjoint_set.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t rows, columns;
    if (!(std::cin >> rows >> columns)) return 0;
    std::vector<std::string> grid(rows);
    for (auto& row : grid) std::cin >> row;

    cp::DisjointSet rooms(rows * columns);
    std::size_t count = 0;
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < columns; ++c) {
            if (grid[r][c] != '.') continue;
            ++count;
            const auto id = r * columns + c;
            if (r > 0 && grid[r - 1][c] == '.' && rooms.unite(id, id - columns)) --count;
            if (c > 0 && grid[r][c - 1] == '.' && rooms.unite(id, id - 1)) --count;
        }
    }
    std::cout << count << '\n';
}
