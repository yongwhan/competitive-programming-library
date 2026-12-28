// SPDX-License-Identifier: MIT
#ifndef CP_GRID_BOARD_CONSTRUCTIONS_HPP
#define CP_GRID_BOARD_CONSTRUCTIONS_HPP

#include <array>
#include <cassert>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

// Use every integer 1..n exactly n times and give all 2n lines distinct sums.
inline std::optional<std::vector<std::vector<int>>> grid_with_distinct_line_sums(int n) {
    assert(n >= 1);
    if (n < 4) return std::nullopt;
    std::vector<std::vector<int>> grid(n);
    for (int i = 0; i < n; ++i) grid[i].assign(n, i + 1);

    const int core_size = n % 2 == 0 ? 4 : 5;
    const int offset = (n - core_size) / 2;
    // Swap opposite diagonal corners outside the core. The affected columns
    // get distinct deviations ±(core_size+1), ±(core_size+3), ... from their mean.
    for (int i = 0; i < offset; ++i) {
        const int opposite = n - 1 - i;
        std::swap(grid[i][i], grid[opposite][opposite]);
    }

    // Reserve the innermost columns for bounded deviations. The core is a
    // rearrangement of the multiset already present in those cells.
    constexpr int multiple_of_four[4][4] = {{2, 1, 2, 1}, {4, 4, 3, 3}, {3, 1, 2, 2}, {4, 3, 4, 1}};
    constexpr int twice_odd[4][4] = {{1, 2, 2, 1}, {1, 3, 2, 1}, {2, 3, 4, 4}, {4, 4, 3, 3}};
    constexpr int odd[5][5] = {
        {5, 5, 2, 4, 2}, {1, 3, 3, 1, 1}, {2, 1, 4, 1, 4}, {4, 3, 5, 2, 2}, {5, 3, 5, 3, 4}
    };
    for (int r = 0; r < core_size; ++r) {
        for (int c = 0; c < core_size; ++c) {
            const int value = core_size == 5 ? odd[r][c]
                : (n % 4 == 0 ? multiple_of_four[r][c] : twice_odd[r][c]);
            grid[offset + r][offset + c] = offset + value;
        }
    }
    return grid;
}

namespace grid_construction_detail {

class TrominoBoard {
public:
    TrominoBoard(int rows, int cols) : ids_(rows, std::vector<int>(cols, -1)) {}

    void block(int row, int col, std::initializer_list<std::string_view> pattern) {
        const int first = next_;
        int r = 0;
        for (const auto line : pattern) {
            for (int c = 0; c < static_cast<int>(line.size()); ++c) {
                const int id = first + line[c] - 'A';
                ids_[row + r][col + c] = id;
                if (id >= next_) next_ = id + 1;
            }
            ++r;
        }
    }

    // One dimension is even, and the area is divisible by three.
    void even_rectangle(int row, int col, int rows, int cols) {
        if (rows == 0 || cols == 0) return;
        if (rows % 2 == 0 && cols % 3 == 0) {
            for (int r = 0; r < rows; r += 2) {
                for (int c = 0; c < cols; c += 3) block(row + r, col + c, {"AAB", "ABB"});
            }
        } else if (rows % 3 == 0 && cols % 2 == 0) {
            for (int r = 0; r < rows; r += 3) {
                for (int c = 0; c < cols; c += 2) block(row + r, col + c, {"AA", "AB", "BB"});
            }
        } else if (rows % 6 == 0) {
            even_rectangle(row, col, rows, 3);
            even_rectangle(row, col + 3, rows, cols - 3);
        } else {
            even_rectangle(row, col, 3, cols);
            even_rectangle(row + 3, col, rows - 3, cols);
        }
    }

    std::vector<std::string> letters() const {
        const auto rows = static_cast<int>(ids_.size());
        const auto cols = static_cast<int>(ids_[0].size());
        std::vector<std::array<std::pair<int, int>, 3>> cells(next_);
        std::vector<int> count(next_);
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                const int id = ids_[r][c];
                cells[id][count[id]++] = {r, c};
            }
        }
        const std::array<std::pair<int, int>, 4> directions{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};
        std::vector<int> colors(next_, -1);
        std::vector<std::string> answer(rows, std::string(cols, ' '));
        for (int id = 0; id < next_; ++id) {
            int used = 0;
            for (const auto& [r, c] : cells[id]) {
                for (const auto& [dr, dc] : directions) {
                    const int nr = r + dr, nc = c + dc;
                    if (0 <= nr && nr < rows && 0 <= nc && nc < cols) {
                        const int color = colors[ids_[nr][nc]];
                        if (color >= 0) used |= 1 << color;
                    }
                }
            }
            int color = 0;
            while ((used >> color & 1) != 0) ++color;
            colors[id] = color;
            for (const auto& [r, c] : cells[id]) answer[r][c] = static_cast<char>('A' + color);
        }
        return answer;
    }

private:
    std::vector<std::vector<int>> ids_;
    int next_ = 0;
};

}  // namespace grid_construction_detail

// Equal letters on edge-adjacent cells indicate the same L-tromino.
inline std::optional<std::vector<std::string>> fill_l_trominos(int rows, int cols) {
    assert(rows >= 1 && cols >= 1);
    if (rows == 1 || cols == 1 || (rows % 3 != 0 && cols % 3 != 0)) return std::nullopt;
    if (rows % 2 == 0 || cols % 2 == 0) {
        grid_construction_detail::TrominoBoard board(rows, cols);
        board.even_rectangle(0, 0, rows, cols);
        return board.letters();
    }
    // Every tile touches the middle of a three-row board. On an odd-width
    // board each would need two cells in an outer row, which has odd length.
    if (rows == 3 || cols == 3) return std::nullopt;
    const bool transpose = rows % 3 != 0;
    if (transpose) std::swap(rows, cols);
    grid_construction_detail::TrominoBoard board(rows, cols);
    board.block(0, 0, {"ABBCC", "AABDC", "EEDDF", "GEHFF", "GGHHI",
                       "JKKII", "JJKLL", "MNNOL", "MMNOO"});
    board.even_rectangle(0, 5, 9, cols - 5);
    board.even_rectangle(9, 0, rows - 9, cols);
    auto answer = board.letters();
    if (!transpose) return answer;
    std::vector<std::string> rotated(cols, std::string(rows, ' '));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) rotated[c][r] = answer[r][c];
    }
    return rotated;
}

}  // namespace cp
#endif
