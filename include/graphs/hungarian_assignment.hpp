// SPDX-License-Identifier: MIT
#ifndef CP_HUNGARIAN_ASSIGNMENT_HPP
#define CP_HUNGARIAN_ASSIGNMENT_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct HungarianAssignment {
    std::int64_t cost = 0;
    std::vector<std::size_t> column_for_row;
};

namespace detail {

class HungarianState {
public:
    using Cost = std::int64_t;

    explicit HungarianState(std::size_t columns)
        : column_dual_(columns + 1), matched_row_(columns + 1) {}

    void augment(const std::vector<std::vector<Cost>>& costs) {
        const auto row = row_dual_.size();
        const auto columns = column_dual_.size() - 1;
        const auto& new_costs = costs[row - 1];
        row_dual_.push_back(*std::min_element(new_costs.begin(), new_costs.end()));

        // Column zero is a dummy root for the next unmatched row.
        std::vector<std::size_t> previous(columns + 1);
        std::vector<std::optional<Cost>> slack(columns + 1);
        std::vector<bool> in_tree(columns + 1);
        matched_row_[0] = row;
        std::size_t column = 0;
        do {
            in_tree[column] = true;
            const auto current_row = matched_row_[column];
            std::size_t next = 0;
            for (std::size_t c = 1; c <= columns; ++c) {
                if (in_tree[c]) {
                    continue;
                }
                const auto reduced = subtract(
                    subtract(costs[current_row - 1][c - 1], row_dual_[current_row]), column_dual_[c]);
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
                    row_dual_[matched_row_[c]] = add(row_dual_[matched_row_[c]], adjustment);
                    if (c != 0) {
                        column_dual_[c] = subtract(column_dual_[c], adjustment);
                    }
                } else {
                    slack[c] = subtract(*slack[c], adjustment);
                }
            }
            column = next;
        } while (matched_row_[column] != 0);

        while (column != 0) {
            const auto parent = previous[column];
            matched_row_[column] = matched_row_[parent];
            column = parent;
        }
    }

    HungarianAssignment result(const std::vector<std::vector<Cost>>& costs) const {
        HungarianAssignment result;
        result.column_for_row.resize(row_dual_.size() - 1);
        for (std::size_t c = 1; c < matched_row_.size(); ++c) {
            if (matched_row_[c] != 0) {
                result.column_for_row[matched_row_[c] - 1] = c - 1;
            }
        }
        for (std::size_t r = 0; r < result.column_for_row.size(); ++r) {
            result.cost = add(result.cost, costs[r][result.column_for_row[r]]);
        }
        return result;
    }

private:
    static Cost add(Cost a, Cost b) {
        if ((b > 0 && a > std::numeric_limits<Cost>::max() - b) ||
            (b < 0 && a < std::numeric_limits<Cost>::min() - b)) {
            throw std::overflow_error("Hungarian assignment addition overflow");
        }
        return a + b;
    }

    static Cost subtract(Cost a, Cost b) {
        if ((b > 0 && a < std::numeric_limits<Cost>::min() + b) ||
            (b < 0 && a > std::numeric_limits<Cost>::max() + b)) {
            throw std::overflow_error("Hungarian assignment subtraction overflow");
        }
        return a - b;
    }

    std::vector<Cost> row_dual_{0}, column_dual_;
    std::vector<std::size_t> matched_row_;
};

}  // namespace detail

// Append rows against a fixed set of columns and query the optimum of the current prefix.
class IncrementalHungarianAssignment {
public:
    explicit IncrementalHungarianAssignment(std::size_t columns) : columns_(columns), state_(columns) {}

    void add_row(std::vector<std::int64_t> costs) {
        if (costs.size() != columns_ || costs_.size() == columns_) {
            throw std::invalid_argument("Hungarian assignment needs fixed-width rows and rows <= columns");
        }
        costs_.push_back(std::move(costs));
        try {
            // Check the prospective state and objective before committing the new row.
            auto candidate = state_;
            candidate.augment(costs_);
            auto result = candidate.result(costs_);
            state_ = std::move(candidate);
            result_ = std::move(result);
        } catch (...) {
            costs_.pop_back();
            throw;
        }
    }

    const HungarianAssignment& result() const { return result_; }

private:
    std::size_t columns_;
    detail::HungarianState state_;
    HungarianAssignment result_;
    std::vector<std::vector<std::int64_t>> costs_;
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

    detail::HungarianState state(columns);
    for (std::size_t r = 0; r < rows; ++r) {
        state.augment(costs);
    }
    return state.result(costs);
}

}  // namespace cp
#endif
