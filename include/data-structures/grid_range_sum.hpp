// SPDX-License-Identifier: MIT
#ifndef CP_GRID_RANGE_SUM_HPP
#define CP_GRID_RANGE_SUM_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

class GridPrefixSum {
public:
    explicit GridPrefixSum(const std::vector<std::vector<std::int64_t>>& values)
        : rows_(values.size()), cols_(values.empty() ? 0 : values.front().size()),
          sums_((rows_ + 1) * (cols_ + 1)) {
        for (std::size_t r = 0; r < rows_; ++r) {
            assert(values[r].size() == cols_);
            std::int64_t row_sum = 0;
            for (std::size_t c = 0; c < cols_; ++c) {
                row_sum += values[r][c];
                sums_[(r + 1) * (cols_ + 1) + c + 1] = at(r, c + 1) + row_sum;
            }
        }
    }

    // Rows [top, bottom) and columns [left, right).
    std::int64_t sum(std::size_t top, std::size_t left,
                     std::size_t bottom, std::size_t right) const {
        assert(top <= bottom && bottom <= rows_ && left <= right && right <= cols_);
        if (top == bottom || left == right) {
            return 0;
        }
        return at(bottom, right) - at(bottom, left) - at(top, right) + at(top, left);
    }

private:
    std::int64_t at(std::size_t row, std::size_t column) const {
        return sums_[row * (cols_ + 1) + column];
    }

    std::size_t rows_, cols_;
    std::vector<std::int64_t> sums_;
};

class GridFenwickTree {
public:
    explicit GridFenwickTree(const std::vector<std::vector<std::int64_t>>& values)
        : rows_(values.size()), cols_(values.empty() ? 0 : values.front().size()),
          sums_((rows_ + 1) * (cols_ + 1)) {
        const GridPrefixSum prefixes(values);
        for (std::size_t r = 1; r <= rows_; ++r) {
            for (std::size_t c = 1; c <= cols_; ++c) {
                sums_[r * (cols_ + 1) + c] = prefixes.sum(r & (r - 1), c & (c - 1), r, c);
            }
        }
    }

    void add(std::size_t row, std::size_t column, std::int64_t delta) {
        assert(row < rows_ && column < cols_);
        for (auto r = row + 1; r <= rows_; r += low_bit(r)) {
            for (auto c = column + 1; c <= cols_; c += low_bit(c)) {
                sums_[r * (cols_ + 1) + c] += delta;
            }
        }
    }

    std::int64_t sum(std::size_t top, std::size_t left,
                     std::size_t bottom, std::size_t right) const {
        assert(top <= bottom && bottom <= rows_ && left <= right && right <= cols_);
        if (top == bottom || left == right) {
            return 0;
        }
        return prefix(bottom, right) - prefix(bottom, left) -
               prefix(top, right) + prefix(top, left);
    }

private:
    static std::size_t low_bit(std::size_t value) {
        return value & (std::size_t{0} - value);
    }

    std::int64_t prefix(std::size_t row, std::size_t column) const {
        std::int64_t total = 0;
        for (auto r = row; r > 0; r &= r - 1) {
            for (auto c = column; c > 0; c &= c - 1) {
                total += sums_[r * (cols_ + 1) + c];
            }
        }
        return total;
    }

    std::size_t rows_, cols_;
    std::vector<std::int64_t> sums_;
};

}  // namespace cp

#endif
