// SPDX-License-Identifier: MIT
#ifndef CP_GRID_PATH_DP_HPP
#define CP_GRID_PATH_DP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace cp {

// Rectangular grid, moving right or down. A blocked endpoint yields zero.
template<std::uint32_t Mod>
std::uint32_t monotone_grid_path_count(const std::vector<std::string>& grid, char blocked) {
    static_assert(Mod > 0);
    if (grid.empty() || grid.front().empty()) return 0;
    std::vector<std::uint32_t> paths(grid.front().size());
    paths[0] = 1 % Mod;
    for (const auto& row : grid) {
        for (std::size_t col = 0; col < row.size(); ++col) {
            if (row[col] == blocked) paths[col] = 0;
            else if (col != 0) paths[col] = (std::uint64_t{paths[col]} + paths[col - 1]) % Mod;
        }
    }
    return paths.back();
}

// Lexicographically least right/down path in an obstacle-free rectangular grid.
inline std::string lexicographic_grid_path(const std::vector<std::string>& grid) {
    if (grid.empty() || grid.front().empty()) return {};
    const auto rows = grid.size(), cols = grid.front().size();
    std::vector<std::size_t> frontier{0}, next;
    frontier.reserve(std::min(rows, cols));
    next.reserve(std::min(rows, cols));
    std::string answer(1, grid[0][0]);
    for (std::size_t diagonal = 0; diagonal + 2 < rows + cols; ++diagonal) {
        auto best = std::numeric_limits<unsigned char>::max();
        next.clear();
        const auto consider = [&](std::size_t row, std::size_t col) {
            const auto letter = static_cast<unsigned char>(grid[row][col]);
            if (letter < best) {
                best = letter;
                next.clear();
            }
            if (letter == best && (next.empty() || next.back() != row)) next.push_back(row);
        };
        // Rows stay in ascending order, so any repeated successor is adjacent.
        for (auto row : frontier) {
            const auto col = diagonal - row;
            if (col + 1 < cols) consider(row, col + 1);
            if (row + 1 < rows) consider(row + 1, col);
        }
        answer.push_back(static_cast<char>(best));
        frontier.swap(next);
    }
    return answer;
}

}  // namespace cp
#endif
