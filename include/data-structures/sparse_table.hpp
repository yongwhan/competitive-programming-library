// SPDX-License-Identifier: MIT
#ifndef CP_SPARSE_TABLE_HPP
#define CP_SPARSE_TABLE_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

// Combine must be associative and idempotent, as with min, max, and gcd.
template <class Value, class Combine>
class SparseTable {
public:
    SparseTable(const std::vector<Value>& values, Combine combine)
        : log_(values.size() + 1), combine_(std::move(combine)) {
        for (std::size_t i = 2; i < log_.size(); ++i) {
            log_[i] = log_[i / 2] + 1;
        }
        if (values.empty()) {
            return;
        }
        levels_.push_back(values);
        for (std::size_t power = 1; power <= log_.back(); ++power) {
            const auto half = std::size_t{1} << (power - 1);
            const auto& previous = levels_.back();
            std::vector<Value> row;
            row.reserve(values.size() - 2 * half + 1);
            for (std::size_t i = 0; i + half < previous.size(); ++i) {
                row.push_back(combine_(previous[i], previous[i + half]));
            }
            levels_.push_back(std::move(row));
        }
    }

    Value fold(std::size_t begin, std::size_t end) const {
        assert(begin < end && end < log_.size());
        const auto power = log_[end - begin];
        return combine_(levels_[power][begin], levels_[power][end - (std::size_t{1} << power)]);
    }

private:
    std::vector<std::size_t> log_;
    std::vector<std::vector<Value>> levels_;
    Combine combine_;
};

}  // namespace cp
#endif
