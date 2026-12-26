// SPDX-License-Identifier: MIT
#ifndef CP_HUNGARIAN_ASSIGNMENT_HPP
#define CP_HUNGARIAN_ASSIGNMENT_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace cp {

struct HungarianAssignment {
    std::int64_t cost = 0;
    std::vector<std::size_t> column_for_row;
};

// Minimum-cost injection of rows into columns in a complete rectangular matrix.
inline HungarianAssignment hungarian_assignment(const std::vector<std::vector<std::int64_t>>& costs) {
    const auto rows = costs.size();
    if (rows == 0) {
        return {};
    }
    const auto columns = costs.front().size();
    if (columns < rows || std::any_of(costs.begin(), costs.end(), [&](const auto& row) {
            return row.size() != columns;
        })) {
        throw std::invalid_argument("Hungarian assignment needs a rectangular matrix with rows <= columns");
    }

    using Cost = std::int64_t;
    const auto add = [](Cost a, Cost b) {
        if ((b > 0 && a > std::numeric_limits<Cost>::max() - b) ||
            (b < 0 && a < std::numeric_limits<Cost>::min() - b)) {
            throw std::overflow_error("Hungarian assignment addition overflow");
        }
        return a + b;
    };
    const auto subtract = [](Cost a, Cost b) {
        if ((b > 0 && a < std::numeric_limits<Cost>::min() + b) ||
            (b < 0 && a > std::numeric_limits<Cost>::max() + b)) {
            throw std::overflow_error("Hungarian assignment subtraction overflow");
        }
        return a - b;
    };

    // Column zero is a dummy root for the next unmatched row.
    std::vector<Cost> row_dual(rows + 1), column_dual(columns + 1);
    for (std::size_t r = 1; r <= rows; ++r) {
        row_dual[r] = *std::min_element(costs[r - 1].begin(), costs[r - 1].end());
    }
    std::vector<std::size_t> matched_row(columns + 1), previous(columns + 1);
    std::vector<std::optional<Cost>> slack(columns + 1);
    std::vector<bool> in_tree(columns + 1);
    for (std::size_t r = 1; r <= rows; ++r) {
        matched_row[0] = r;
        std::fill(slack.begin(), slack.end(), std::nullopt);
        std::fill(in_tree.begin(), in_tree.end(), false);
        std::size_t column = 0;
        do {
            in_tree[column] = true;
            const auto row = matched_row[column];
            std::size_t next = 0;
            for (std::size_t c = 1; c <= columns; ++c) {
                if (in_tree[c]) {
                    continue;
                }
                const auto reduced = subtract(subtract(costs[row - 1][c - 1], row_dual[row]), column_dual[c]);
                if (!slack[c] || reduced < *slack[c]) {
                    slack[c] = reduced;
                    previous[c] = column;
                }
                if (next == 0 || *slack[c] < *slack[next]) {
                    next = c;
                }
            }

            const auto adjustment = *slack[next];
            for (std::size_t c = 0; c <= columns; ++c) {
                if (in_tree[c]) {
                    row_dual[matched_row[c]] = add(row_dual[matched_row[c]], adjustment);
                    if (c != 0) {
                        column_dual[c] = subtract(column_dual[c], adjustment);
                    }
                } else {
                    slack[c] = subtract(*slack[c], adjustment);
                }
            }
            column = next;
        } while (matched_row[column] != 0);

        while (column != 0) {
            const auto parent = previous[column];
            matched_row[column] = matched_row[parent];
            column = parent;
        }
    }

    HungarianAssignment result;
    result.column_for_row.resize(rows);
    for (std::size_t c = 1; c <= columns; ++c) {
        if (matched_row[c] != 0) {
            result.column_for_row[matched_row[c] - 1] = c - 1;
        }
    }
    for (std::size_t r = 0; r < rows; ++r) {
        result.cost = add(result.cost, costs[r][result.column_for_row[r]]);
    }
    return result;
}

}  // namespace cp
#endif
