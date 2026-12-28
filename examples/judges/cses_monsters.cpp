// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int rows, columns;
    if (!(std::cin >> rows >> columns)) {
        return 0;
    }
    const auto cells = static_cast<std::size_t>(rows * columns);
    std::vector<std::string> grid(rows);
    std::vector<std::size_t> monsters;
    std::size_t start = 0;
    for (int row = 0; row < rows; ++row) {
        std::cin >> grid[row];
        for (int col = 0; col < columns; ++col) {
            const auto cell = static_cast<std::size_t>(row * columns + col);
            if (grid[row][col] == 'M') {
                monsters.push_back(cell);
            } else if (grid[row][col] == 'A') {
                start = cell;
            }
        }
    }
    const auto moves = [&](std::size_t cell, auto emit) {
        constexpr int dr[] = {1, -1, 0, 0};
        constexpr int dc[] = {0, 0, 1, -1};
        for (int i = 0; i < 4; ++i) {
            const auto row = static_cast<int>(cell) / columns + dr[i];
            const auto col = static_cast<int>(cell) % columns + dc[i];
            if (row >= 0 && row < rows && col >= 0 && col < columns && grid[row][col] != '#') {
                emit(static_cast<std::size_t>(row * columns + col), "DURL"[i]);
            }
        }
    };
    const auto earliest = cp::multi_source_breadth_first_distances(cells, monsters, [&](auto cell, auto emit) {
        moves(cell, [&](auto to, char) { emit(to); });
    });

    std::vector<std::size_t> depth(cells, cells), parent(cells);
    std::vector<char> direction(cells);
    std::vector<std::size_t> ready{start};
    depth[start] = 0;
    for (std::size_t i = 0; i < ready.size(); ++i) {
        const auto cell = ready[i];
        const auto row = static_cast<int>(cell) / columns;
        const auto col = static_cast<int>(cell) % columns;
        if (row == 0 || row == rows - 1 || col == 0 || col == columns - 1) {
            std::string path;
            for (auto current = cell; current != start; current = parent[current]) {
                path.push_back(direction[current]);
            }
            std::reverse(path.begin(), path.end());
            std::cout << "YES\n" << path.size() << '\n' << path << '\n';
            return 0;
        }
        const auto arrival = depth[cell] + 1;
        moves(cell, [&](std::size_t to, char step) {
            if (depth[to] == cells && (!earliest[to] || arrival < *earliest[to])) {
                depth[to] = arrival;
                parent[to] = cell;
                direction[to] = step;
                ready.push_back(to);
            }
        });
    }
    std::cout << "NO\n";
}
