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
    if (!(std::cin >> rows >> columns)) return 0;
    std::vector<std::string> grid(rows);
    std::size_t start = 0, target = 0;
    for (int r = 0; r < rows; ++r) {
        std::cin >> grid[r];
        for (int c = 0; c < columns; ++c) {
            if (grid[r][c] == 'A') start = r * columns + c;
            if (grid[r][c] == 'B') target = r * columns + c;
        }
    }

    constexpr int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    constexpr char reverse_move[] = {'D', 'U', 'R', 'L'};
    const auto neighbors = [&](std::size_t id, auto visit) {
        const int row = static_cast<int>(id / columns);
        const int column = static_cast<int>(id % columns);
        for (int direction = 0; direction < 4; ++direction) {
            const int r = row + dr[direction], c = column + dc[direction];
            if (r >= 0 && r < rows && c >= 0 && c < columns && grid[r][c] != '#') {
                visit(static_cast<std::size_t>(r * columns + c), direction);
            }
        }
    };
    const auto distance = cp::multi_source_breadth_first_distances(
        rows * columns, {start}, [&](std::size_t id, auto emit) {
            neighbors(id, [&](std::size_t next, int) { emit(next); });
        });
    if (!distance[target]) {
        std::cout << "NO\n";
        return 0;
    }
    std::string path;
    for (auto id = target; id != start;) {
        const auto depth = *distance[id];
        auto predecessor = id;
        neighbors(id, [&](std::size_t next, int direction) {
            if (predecessor == id && distance[next] && *distance[next] + 1 == depth) {
                path.push_back(reverse_move[direction]);
                predecessor = next;
            }
        });
        id = predecessor;
    }
    std::reverse(path.begin(), path.end());
    std::cout << "YES\n" << path.size() << '\n' << path << '\n';
}
