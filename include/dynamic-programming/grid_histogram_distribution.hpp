// SPDX-License-Identifier: MIT
#ifndef CP_GRID_HISTOGRAM_DISTRIBUTION_HPP
#define CP_GRID_HISTOGRAM_DISTRIBUTION_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace cp {

// Return counts indexed by height-1 and width-1.
inline std::vector<std::vector<std::int64_t>> clear_rectangle_size_distribution(
        const std::vector<std::string>& grid, char clear) {
    if (grid.empty()) return {};
    const auto rows = grid.size(), cols = grid.front().size();
    std::vector<std::vector<std::int64_t>> curvature(rows + 1, std::vector<std::int64_t>(cols + 3));
    std::vector<std::size_t> height(cols), left(cols), stack;
    stack.reserve(cols);
    for (const auto& row : grid) {
        stack.clear();
        for (std::size_t col = 0; col < cols; ++col) {
            height[col] = row[col] == clear ? height[col] + 1 : 0;
            while (!stack.empty() && height[stack.back()] >= height[col]) stack.pop_back();
            left[col] = stack.empty() ? col + 1 : col - stack.back();
            stack.push_back(col);
        }
        stack.clear();
        for (auto col = cols; col-- > 0;) {
            while (!stack.empty() && height[stack.back()] > height[col]) stack.pop_back();
            const auto right = stack.empty() ? cols - col : stack.back() - col;
            if (height[col] != 0) {
                auto& changes = curvature[height[col]];
                ++changes[1];
                --changes[left[col] + 1];
                --changes[right + 1];
                ++changes[left[col] + right + 1];
            }
            stack.push_back(col);
        }
    }
    std::vector<std::vector<std::int64_t>> result(rows, std::vector<std::int64_t>(cols));
    std::vector<std::int64_t> accumulated(cols + 1);
    for (auto height_index = rows; height_index > 0; --height_index) {
        std::int64_t slope = 0, value = 0;
        for (std::size_t width = 1; width <= cols; ++width) {
            accumulated[width] += curvature[height_index][width];
            slope += accumulated[width];
            value += slope;
            result[height_index - 1][width - 1] = value;
        }
    }
    return result;
}

// All coins are indistinguishable; target is one coin in every cell.
inline std::int64_t two_row_coin_redistribution_cost(
        const std::vector<std::int64_t>& top, const std::vector<std::int64_t>& bottom) {
    const auto absolute = [](std::int64_t value) { return value < 0 ? -value : value; };
    std::int64_t up = 0, down = 0, total = 0;
    for (std::size_t col = 0; col < top.size(); ++col) {
        up += top[col] - 1;
        down += bottom[col] - 1;
        if ((up < 0 && down > 0) || (up > 0 && down < 0)) {
            const auto crossing = absolute(up) < absolute(down) ? up : -down;
            total += absolute(crossing);
            up -= crossing;
            down += crossing;
        }
        total += absolute(up) + absolute(down);
    }
    return total;
}

}  // namespace cp
#endif
