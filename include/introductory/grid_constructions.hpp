// SPDX-License-Identifier: MIT
#ifndef CP_INTRODUCTORY_GRID_CONSTRUCTIONS_HPP
#define CP_INTRODUCTORY_GRID_CONSTRUCTIONS_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace cp {

inline std::int64_t nonattacking_knight_pairs(std::int64_t side) {
    const auto squares = side * side;
    const auto attacks = side > 2 ? 4 * (side - 1) * (side - 2) : 0;
    return squares * (squares - 1) / 2 - attacks;
}

// Mex of all earlier entries in the same row or column of this construction.
inline constexpr unsigned mex_grid_entry(unsigned row, unsigned col) {
    return row ^ col;
}

// Distances from the upper-left corner of a square board, in row-major order.
inline std::vector<int> corner_knight_distances(int side) {
    if (side == 0) return {};
    const auto size = static_cast<std::size_t>(side) * side;
    std::vector<int> distance(size, -1);
    std::vector<std::size_t> queue{0};
    queue.reserve(size);
    distance[0] = 0;
    constexpr std::array<std::pair<int, int>, 8> jumps{{
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}
    }};
    for (std::size_t head = 0; head < queue.size(); ++head) {
        const auto from = queue[head];
        const auto row = static_cast<int>(from / side), col = static_cast<int>(from % side);
        for (const auto& [dr, dc] : jumps) {
            const auto r = row + dr, c = col + dc;
            if (r < 0 || c < 0 || r >= side || c >= side) continue;
            const auto next = static_cast<std::size_t>(r) * side + c;
            if (distance[next] != -1) continue;
            distance[next] = distance[from] + 1;
            queue.push_back(next);
        }
    }
    return distance;
}

// Replace every A..D cell on a rectangular grid. Side neighbors get different colors.
inline std::vector<std::string> recolor_four_color_grid(std::vector<std::string> grid) {
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < grid[r].size(); ++c) {
            for (char candidate = 'A'; candidate <= 'D'; ++candidate) {
                if (candidate == grid[r][c]) continue;
                if (r > 0 && candidate == grid[r - 1][c]) continue;
                if (c > 0 && candidate == grid[r][c - 1]) continue;
                grid[r][c] = candidate;
                break;
            }
        }
    }
    return grid;
}

}  // namespace cp
#endif
