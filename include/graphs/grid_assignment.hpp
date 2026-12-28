// SPDX-License-Identifier: MIT
#ifndef CP_GRID_ASSIGNMENT_HPP
#define CP_GRID_ASSIGNMENT_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "graphs/hopcroft_karp.hpp"
#include "graphs/min_cost_flow.hpp"
#include "graphs/two_sat.hpp"

namespace cp {

struct GridCover {
    std::vector<std::size_t> rows, columns;
};

inline GridCover minimum_grid_line_cover(const std::vector<std::string>& grid, char marked) {
    if (grid.empty()) return {};
    const auto n = grid.size(), m = grid.front().size();
    AdjacencyList adjacency(n);
    for (std::size_t i = 0; i < n; ++i) for (std::size_t j = 0; j < m; ++j) {
        if (grid[i][j] == marked) adjacency[i].push_back(j);
    }
    const auto matching = hopcroft_karp(adjacency, m);
    std::vector<bool> reached_rows(n), reached_cols(m);
    std::vector<std::size_t> queue;
    for (std::size_t i = 0; i < n; ++i) if (matching.left_to_right[i] == m) {
        reached_rows[i] = true;
        queue.push_back(i);
    }
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const auto row = queue[i];
        for (auto col : adjacency[row]) {
            if (col == matching.left_to_right[row] || reached_cols[col]) continue;
            reached_cols[col] = true;
            const auto next = matching.right_to_left[col];
            if (next != n && !reached_rows[next]) {
                reached_rows[next] = true;
                queue.push_back(next);
            }
        }
    }
    GridCover cover;
    for (std::size_t i = 0; i < n; ++i) if (!reached_rows[i]) cover.rows.push_back(i);
    for (std::size_t i = 0; i < m; ++i) if (reached_cols[i]) cover.columns.push_back(i);
    return cover;
}

// An original cell and every orthogonally adjacent output cell must differ.
inline std::optional<std::vector<std::string>> recolor_three_letter_grid(const std::vector<std::string>& grid) {
    if (grid.empty() || grid.front().empty()) return grid;
    const auto rows = grid.size(), cols = grid.front().size();
    TwoSat choices(rows * cols);
    std::vector<std::array<char, 2>> options(rows * cols);
    for (std::size_t r = 0; r < rows; ++r) for (std::size_t c = 0; c < cols; ++c) {
        auto& option = options[r * cols + c];
        std::size_t index = 0;
        for (char value : {'A', 'B', 'C'}) if (value != grid[r][c]) option[index++] = value;
    }
    const auto separate = [&](std::size_t a, std::size_t b) {
        for (unsigned i = 0; i < 2; ++i) for (unsigned j = 0; j < 2; ++j) {
            if (options[a][i] == options[b][j]) choices.add_clause({a, i == 0}, {b, j == 0});
        }
    };
    for (std::size_t r = 0; r < rows; ++r) for (std::size_t c = 0; c < cols; ++c) {
        const auto id = r * cols + c;
        if (r != 0) separate(id, id - cols);
        if (c != 0) separate(id, id - 1);
    }
    const auto assignment = choices.solve();
    if (!assignment) return std::nullopt;
    auto result = grid;
    for (std::size_t r = 0; r < rows; ++r) for (std::size_t c = 0; c < cols; ++c) {
        const auto id = r * cols + c;
        result[r][c] = options[id][(*assignment)[id]];
    }
    return result;
}

struct WeightedGridSelection {
    std::int64_t weight;
    std::vector<std::string> cells;
};

inline std::optional<WeightedGridSelection> maximum_weight_grid_selection(
        const std::vector<int>& rows, const std::vector<int>& columns,
        const std::vector<std::vector<int>>& weights) {
    const auto n = rows.size(), m = columns.size();
    assert(weights.size() == n);
    MinCostFlow network(n + m);
    std::vector<MinCostFlow::Integer> supply(n + m);
    for (std::size_t i = 0; i < n; ++i) {
        supply[i] = rows[i];
        for (std::size_t j = 0; j < m; ++j) network.add_arc(i, n + j, 1, -std::int64_t{weights[i][j]});
    }
    for (std::size_t j = 0; j < m; ++j) supply[n + j] = -std::int64_t{columns[j]};
    const auto result = network.solve(std::move(supply));
    if (!result) return std::nullopt;
    WeightedGridSelection answer{-network.total_cost<std::int64_t>(*result), std::vector<std::string>(n, std::string(m, '.'))};
    for (std::size_t i = 0; i < n; ++i) for (std::size_t j = 0; j < m; ++j) {
        if (result->flow[i * m + j] != 0) answer.cells[i][j] = 'X';
    }
    return answer;
}

}  // namespace cp
#endif
