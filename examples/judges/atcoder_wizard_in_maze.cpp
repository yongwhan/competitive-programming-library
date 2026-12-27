// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "graphs/zero_one_bfs.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int height, width, start_row, start_col, end_row, end_col;
    if (!(std::cin >> height >> width >> start_row >> start_col >> end_row >> end_col)) {
        return 0;
    }
    std::vector<std::string> grid(height);
    for (auto& row : grid) {
        std::cin >> row;
    }
    const auto index = [width](int row, int col) {
        return static_cast<std::size_t>(row * width + col);
    };
    const auto distances = cp::zero_one_bfs(
        grid.size() * width, index(start_row - 1, start_col - 1),
        [&](std::size_t vertex, const auto& emit) {
            const auto row = static_cast<int>(vertex / width);
            const auto col = static_cast<int>(vertex % width);
            for (int dr = -2; dr <= 2; ++dr) {
                for (int dc = -2; dc <= 2; ++dc) {
                    const auto r = row + dr;
                    const auto c = col + dc;
                    if ((dr != 0 || dc != 0) && 0 <= r && r < height && 0 <= c && c < width
                        && grid[r][c] == '.') {
                        emit(index(r, c), std::abs(dr) + std::abs(dc) == 1 ? 0 : 1);
                    }
                }
            }
        });
    const auto distance = distances[index(end_row - 1, end_col - 1)];
    if (distance == cp::zero_one_unreachable) {
        std::cout << "-1\n";
    } else {
        std::cout << distance << '\n';
    }
}
