// SPDX-License-Identifier: MIT
#ifndef CP_HUNGARIAN_ASSIGNMENT_HPP
#define CP_HUNGARIAN_ASSIGNMENT_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {

template <class Cost>
struct HungarianAssignmentResult {
    Cost cost = 0;
    std::vector<std::size_t> column_for_row;
    std::vector<Cost> row_potential, column_potential;
};

using HungarianAssignment = HungarianAssignmentResult<std::int64_t>;

namespace detail {

template <class Cost>
class HungarianState {
    static_assert((std::is_integral_v<Cost> && std::is_signed_v<Cost>) ||
                  std::is_floating_point_v<Cost>, "Hungarian costs must be signed integers or floating point");

public:
    explicit HungarianState(std::size_t columns)
        : column_dual_(columns + 1), matched_row_(columns + 1) {}

    void augment(const std::vector<std::vector<Cost>>& costs) {
        const auto row = row_dual_.size();
        const auto columns = column_dual_.size() - 1;
        const auto& new_costs = costs[row - 1];
        if constexpr (std::is_floating_point_v<Cost>) {
            if (std::any_of(new_costs.begin(), new_costs.end(), [](Cost value) { return !std::isfinite(value); })) {
                throw std::invalid_argument("Hungarian assignment costs must be finite");
            }
        }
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

    HungarianAssignmentResult<Cost> result(const std::vector<std::vector<Cost>>& costs) const {
        HungarianAssignmentResult<Cost> result;
        result.row_potential.assign(row_dual_.begin() + 1, row_dual_.end());
        result.column_potential.assign(column_dual_.begin() + 1, column_dual_.end());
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
        if constexpr (std::is_integral_v<Cost>) {
            if ((b > 0 && a > std::numeric_limits<Cost>::max() - b) ||
                (b < 0 && a < std::numeric_limits<Cost>::min() - b)) {
                throw std::overflow_error("Hungarian assignment addition overflow");
            }
            return static_cast<Cost>(a + b);
        } else {
            const Cost result = a + b;
            if (!std::isfinite(result)) {
                throw std::overflow_error("Hungarian assignment addition overflow");
            }
            return result;
        }
    }

    static Cost subtract(Cost a, Cost b) {
        if constexpr (std::is_integral_v<Cost>) {
            if ((b > 0 && a < std::numeric_limits<Cost>::min() + b) ||
                (b < 0 && a > std::numeric_limits<Cost>::max() + b)) {
                throw std::overflow_error("Hungarian assignment subtraction overflow");
            }
            return static_cast<Cost>(a - b);
        } else {
            const Cost result = a - b;
            if (!std::isfinite(result)) {
                throw std::overflow_error("Hungarian assignment subtraction overflow");
            }
            return result;
        }
    }

    std::vector<Cost> row_dual_{0}, column_dual_;
    std::vector<std::size_t> matched_row_;
};

}  // namespace detail

// Append rows against a fixed set of columns and query the optimum of the current prefix.
template <class Cost>
class BasicIncrementalHungarianAssignment {
public:
    explicit BasicIncrementalHungarianAssignment(std::size_t columns) : columns_(columns), state_(columns) {
        result_.column_potential.resize(columns);
    }

    void add_row(std::vector<Cost> costs) {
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

    const HungarianAssignmentResult<Cost>& result() const { return result_; }

private:
    std::size_t columns_;
    detail::HungarianState<Cost> state_;
    HungarianAssignmentResult<Cost> result_;
    std::vector<std::vector<Cost>> costs_;
};

using IncrementalHungarianAssignment = BasicIncrementalHungarianAssignment<std::int64_t>;

// Minimum-cost injection of rows into columns in a complete rectangular matrix.
template <class Cost>
HungarianAssignmentResult<Cost> hungarian_assignment(const std::vector<std::vector<Cost>>& costs) {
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

    detail::HungarianState<Cost> state(columns);
    for (std::size_t r = 0; r < rows; ++r) {
        state.augment(costs);
    }
    return state.result(costs);
}

// Preserve signed 64-bit deduction for braced matrix arguments.
inline HungarianAssignment hungarian_assignment(const std::vector<std::vector<std::int64_t>>& costs) {
    return hungarian_assignment<std::int64_t>(costs);
}

}  // namespace cp
#endif
