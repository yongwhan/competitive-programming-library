// SPDX-License-Identifier: MIT
#ifndef CP_DISJOINT_SPARSE_TABLE_HPP
#define CP_DISJOINT_SPARSE_TABLE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

// Fold static ranges with any associative operation, including noncommutative ones.
template <class Value, class Combine>
class DisjointSparseTable {
public:
    DisjointSparseTable(const std::vector<Value>& values, Combine combine)
        : values_(values), combine_(std::move(combine)) {
        const auto n = values_.size();
        std::size_t half = 1;
        for (; half < n; half *= 2) {
            auto& row = levels_.emplace_back(values_);
            for (std::size_t begin = 0; begin < n; begin += 2 * half) {
                const auto mid = begin + half;
                if (mid >= n) {
                    break;
                }
                const auto end = std::min(mid + half, n);
                for (std::size_t i = mid - 1; i > begin; --i) {
                    row[i - 1] = combine_(values_[i - 1], row[i]);
                }
                for (std::size_t i = mid + 1; i < end; ++i) {
                    row[i] = combine_(row[i - 1], values_[i]);
                }
            }
        }
        // The highest set bit of two indices' XOR picks their first separating level.
        log_.resize(half);
        for (std::size_t i = 2; i < half; ++i) {
            log_[i] = static_cast<unsigned char>(log_[i / 2] + 1);
        }
    }

    std::size_t size() const { return values_.size(); }

    Value fold(std::size_t begin, std::size_t end) const {
        assert(begin < end && end <= size());
        const auto last = end - 1;
        if (begin == last) {
            return values_[begin];
        }
        const auto& row = levels_[log_[begin ^ last]];
        return combine_(row[begin], row[last]);
    }

private:
    std::vector<Value> values_;
    std::vector<std::vector<Value>> levels_;
    std::vector<unsigned char> log_;
    Combine combine_;
};

}  // namespace cp
#endif
